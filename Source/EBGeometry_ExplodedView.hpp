// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_ExplodedView.hpp
 * @brief  The viewer's exploded view of regions: each region moved by its own offset, as in an assembly drawing.
 * @details Internal to the viewer; not part of the public API.
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_EXPLODEDVIEW_HPP
#define EBGEOMETRY_EXPLODEDVIEW_HPP

// Std includes
#include <cmath>
#include <cstdint>
#include <vector>

// Our includes
#include "EBGeometry_Array.hpp"
#include "EBGeometry_BoundingVolumes.hpp"
#include "EBGeometry_Expr.hpp"
#include "EBGeometry_GPU.hpp"
#include "EBGeometry_LeafRef.hpp"
#include "EBGeometry_Math.hpp"
#include "EBGeometry_RegionNeighborhood.hpp"
#include "EBGeometry_RegionSettings.hpp"
#include "EBGeometry_RegionView.hpp"
#include "EBGeometry_Vec.hpp"

namespace EBGeometry::Render::ViewerDetail {

/**
 * @brief A view of regions drawn exploded, as in an assembly drawing: each region moved by its own offset. A shape
 * (isShape) that a renderer draws, picks and cuts with the section plane like any other, traced along rays by its own
 * firstHit() (RayForm).
 * @details Internal to the viewer; not part of the public API.
 *
 * Its value at p is the least, over the visible regions k (the background excepted), of region k's function at
 * p - offset_k with only the later regions whose boxes overlap k's counted (Tape::signedDistance(point, region,
 * later)): each region keeps its own surface, its interfaces with the regions it overlaps included, so that a jacket
 * moved off its core shows its bore. A later region whose box does not overlap k's has a positive solid all over k's
 * box, so leaving it out leaves k's sign and zero set unchanged; inside k, the value is then k's own depth, not
 * shallowed by a region that lies apart from it. A region whose moved box lies farther from p than the least value so
 * far is not asked: its surface is at least that far, so the least value so far is still a bound on the distance to
 * the exploded surface, and its zero set is unchanged (a region is always asked near its own surface, inside its box).
 *
 * A ray is traced exactly (where the regions' operands have ray forms): it is clipped to each moved region's box, and
 * the region's surface found along it moved back by the offset (Tape::firstRegionSurface()), the nearest kept. Each
 * region is asked only within its box and before the nearest surface found so far, as the tape's own crossings ask
 * each region's solid (Tape::firstRegionChange()), so a frame costs about what the view's put together does.
 *
 * A surface's key (closestLeaf(), and a hit's m_primitive, for coloring and picking) is the one the view gives region
 * k's surface at the point moved back by k's offset (regionAt()). The moved regions (their offsets, boxes and the
 * later regions each counts) are held in a pool of their own, built on the host for each factor and each set of
 * visible regions, so that their number is not bounded; it must outlive the view, and
 * on a device it is mirrored (withView()), as the view's own pool is.
 *
 * Its render kernels are its own: a renderer instantiates them only where an ExplodedView is drawn (the viewer of a
 * view of regions), and no other render's code changes.
 * @tparam V A view of regions (RegionView of a Tape).
 */
template <class V>
class ExplodedView : public PoolHandle
{
public:
  /**
   * @brief Floating-point precision.
   */
  using T = typename V::T;

  /**
   * @brief A region's box, or none.
   */
  using Box = RegionNeighborhoodDetail::Box<T>;

  /**
   * @brief A moved region: its number, its offset and box (unmoved), and where its counted later regions are listed.
   */
  struct Moved
  {
    /**
     * @brief Its offset.
     */
    Vec3T<T> m_offset;

    /**
     * @brief Its box's low corner, unmoved.
     */
    Vec3T<T> m_low;

    /**
     * @brief Its box's high corner, unmoved.
     */
    Vec3T<T> m_high;

    /**
     * @brief The region.
     */
    uint32_t m_region;

    /**
     * @brief The first of its counted later regions in the list.
     */
    uint32_t m_firstLater;

    /**
     * @brief How many.
     */
    uint32_t m_numLater;
  };

  /**
   * @brief Each region moved away from the middle: by a_factor times its box's center less the center of the boxes of
   * all regions but the background.
   * @param[in,out] a_pool  The pool the moved regions are written to (open; it must outlive the view).
   * @param[in] a_view   The view, with the region settings it is drawn with (which regions are visible, the coloring).
   * @param[in] a_boxes  Each region's box, by region number (see regionBoxes()); a region without one, or with an
   * unbounded one, stays where it is.
   * @param[in] a_factor How far apart: 0 moves none; 1 moves each center away from the middle by its distance from it.
   */
  EBGEOMETRY_HOST
  ExplodedView(Pool& a_pool, const V& a_view, const std::vector<Box>& a_boxes, const T a_factor)
    : ExplodedView(a_pool, a_view, a_boxes, offsetsOf(a_boxes, a_factor))
  {}

  /**
   * @brief Each region moved by its own offset.
   * @param[in,out] a_pool   The pool the moved regions are written to (open; it must outlive the view).
   * @param[in] a_view    The view, with the region settings it is drawn with.
   * @param[in] a_boxes   Each region's box, by region number (see regionBoxes()).
   * @param[in] a_offsets Each region's offset, by region number (missing ones are zero).
   */
  EBGEOMETRY_HOST
  ExplodedView(Pool& a_pool, const V& a_view, const std::vector<Box>& a_boxes, const std::vector<Vec3T<T>>& a_offsets)
    : m_view(a_view)
  {
    const uint32_t numRegions = a_view.getNumRegions();

    // A region's box, unmoved: its own, all of space for one without (an unbounded one), none for one the clipping
    // above it leaves nothing of.
    const auto boxOf = [&](const uint32_t a_k, Vec3T<T>& a_lo, Vec3T<T>& a_hi) {
      if (a_k < a_boxes.size() && !a_boxes[a_k].m_some) {
        return false;
      }

      const bool hasBox = a_k < a_boxes.size();

      a_lo = hasBox ? a_boxes[a_k].m_lo : -Vec3T<T>::infinity();
      a_hi = hasBox ? a_boxes[a_k].m_hi : Vec3T<T>::infinity();

      return true;
    };

    // Boxes that touch overlap: a later region flush with k bounds it there. A small slack keeps a touch that rounding
    // moved apart.
    const BoundingVolumes::AABBT<T> whole = a_view.computeBoundingVolume();

    const T diagonal = (whole.getHighCorner() - whole.getLowCorner()).length();
    const T slack    = (diagonal > T(0) && diagonal < Math::Limits<T>::max()) ? T(1e-6) * diagonal : T(0);

    std::vector<Moved>    moved;
    std::vector<uint32_t> later;

    BoundingVolumes::AABBT<T> box;

    bool any = false;

    for (uint32_t k = 1; k < numRegions; k++) {
      Vec3T<T> lo;
      Vec3T<T> hi;

      if (!a_view.isVisible(k) || !boxOf(k, lo, hi)) {
        continue;
      }

      Moved m;

      m.m_offset     = (k < a_offsets.size()) ? a_offsets[k] : Vec3T<T>::zeros();
      m.m_low        = lo;
      m.m_high       = hi;
      m.m_region     = k;
      m.m_firstLater = static_cast<uint32_t>(later.size());

      // The later regions that can bound it: visible or not, every later solid takes its part of k's.
      for (uint32_t j = k + 1U; j < numRegions; j++) {
        Vec3T<T> jlo;
        Vec3T<T> jhi;

        bool overlaps = boxOf(j, jlo, jhi);

        for (int d = 0; d < 3 && overlaps; d++) {
          overlaps = jlo[d] <= hi[d] + slack && lo[d] <= jhi[d] + slack;
        }

        if (overlaps) {
          later.push_back(j);
        }
      }

      m.m_numLater = static_cast<uint32_t>(later.size()) - m.m_firstLater;

      moved.push_back(m);

      const BoundingVolumes::AABBT<T> shifted(lo + m.m_offset, hi + m.m_offset);

      box = any ? BoundingVolumes::AABBT<T>(min(box.getLowCorner(), shifted.getLowCorner()),
                                            max(box.getHighCorner(), shifted.getHighCorner()))
                : shifted;
      any = true;
    }

    m_box = any ? box : BoundingVolumes::AABBT<T>(Vec3T<T>::zeros(), Vec3T<T>::zeros());

    // The pool's arrays, sized and filled once.
    this->attach(a_pool, "ExplodedView");

    m_moved = PODVector<Moved>();
    m_later = PODVector<uint32_t>();

    m_moved.reserveSizedFrom(a_pool, static_cast<uint32_t>(moved.size()));
    m_later.reserveSizedFrom(a_pool, static_cast<uint32_t>(later.size()));

    for (uint32_t i = 0; i < m_moved.size(); i++) {
      m_moved.at(this->base(), i) = moved[i];
    }

    for (uint32_t i = 0; i < m_later.size(); i++) {
      m_later.at(this->base(), i) = later[i];
    }
  }

  /**
   * @brief The value: the least function of a visible region at the point moved back by the region's offset.
   * @param[in] a_point Point.
   * @return The value.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline T
  signedDistance(const Vec3T<T>& a_point) const noexcept
  {
    Vec3T<T> back;

    return this->decide(a_point, back).m_value;
  }

  /**
   * @brief The distance quality: the view's, since the value is made of its regions' functions.
   * @return The quality.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline DistanceQuality
  getDistanceQuality() const noexcept
  {
    return m_view.getDistanceQuality();
  }

  /**
   * @brief The box of the moved regions.
   * @return The box.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline BoundingVolumes::AABBT<T>
  computeBoundingVolume() const noexcept
  {
    return m_box;
  }

  /**
   * @brief The region that decides the value at a point, and the point moved back into the view's frame.
   * @param[in]  a_point Point.
   * @param[out] a_back  The point moved back by the region's offset.
   * @return The region; the background where no visible region is.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline uint32_t
  regionAt(const Vec3T<T>& a_point, Vec3T<T>& a_back) const noexcept
  {
    const Decided decided = this->decide(a_point, a_back);

    return (decided.m_region != RegionSettings::None) ? decided.m_region : 0U;
  }

  /**
   * @brief The key of the surface that decides the value at a point, as the view names it, as a leaf reference (only
   * m_leaf is set).
   * @param[in] a_point Point.
   * @return The key in m_leaf; none where no visible region is.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline LeafRef<T>
  closestLeaf(const Vec3T<T>& a_point) const noexcept
  {
    Vec3T<T>      back;
    const Decided decided = this->decide(a_point, back);

    LeafRef<T> ref;

    if (decided.m_region != RegionSettings::None) {
      ref.m_leaf = this->keyOf(m_view.getTape().closestSurface(back, decided.m_region), decided.m_region);
    }

    ref.m_localPoint = a_point;

    return ref;
  }

  /**
   * @brief What a point is in, for a section plane's fill: the material of the region the point is in, moved; the
   * background's outside them all.
   * @param[in] a_point Point.
   * @return The material's number, or none.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline uint32_t
  sectionKey(const Vec3T<T>& a_point) const noexcept
  {
    Vec3T<T>      back;
    const Decided decided = this->decide(a_point, back);

    const bool in = decided.m_region != RegionSettings::None && decided.m_value <= T(0);

    return m_view.getTape().getMaterialOf(in ? decided.m_region : 0U).value();
  }

  /**
   * @brief The first surface of a moved region along a ray: each region whose moved box the ray crosses before the
   * nearest surface so far, traced along the ray moved back by its offset.
   * @param[in] a_ray     The ray, with a unit direction.
   * @param[in] a_tMin    Start of the interval.
   * @param[in] a_tMax    End of the interval.
   * @param[in] a_options How to march the parts without a ray form.
   * @return The crossing: its normal outward of the region, m_primitive the coloring's key; or a miss.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline HitT<T>
  firstHit(const RayT<T>& a_ray, const T a_tMin, const T a_tMax, const RayOptions<T>& a_options) const noexcept
  {
    const void* base = this->base();

    HitT<T>       best;
    SurfaceRef<T> surface;
    uint32_t      region = RegionSettings::None;
    Vec3T<T>      offset = Vec3T<T>::zeros();
    T             end    = a_tMax;

    for (uint32_t i = 0; i < m_moved.size(); i++) {
      const Moved& m = m_moved.at(base, i);

      T t0 = a_tMin;
      T t1 = end;

      if (!RayDetail::clip(m.m_low + m.m_offset, m.m_high + m.m_offset, a_ray, t0, t1)) {
        continue;
      }

      // The region's surface along the ray moved back; the interval kept from a_tMin, so that a surface the ray
      // starts on is passed over as the tape passes it.
      const RayT<T> back{a_ray.m_origin - m.m_offset, a_ray.m_direction};

      const SurfaceHitT<T> hit = m_view.getTape().firstRegionSurface(
        back, a_tMin, end, m.m_region, m_later.data(base) + m.m_firstLater, m.m_numLater, a_options);

      if (hit.m_hit.hit() && hit.m_hit.m_t < end) {
        best    = hit.m_hit;
        surface = hit.m_surface;
        region  = m.m_region;
        offset  = m.m_offset;
        end     = hit.m_hit.m_t;
      }
    }

    if (region != RegionSettings::None) {
      best.m_point     = best.m_point + offset;
      best.m_primitive = this->keyOf(surface, region);
    }

    return best;
  }

  /**
   * @brief The same exploded view of another view of the same regions, on mirrors of both pools: the view on a mirror
   * of its pool (whose memory may not be readable on the host), and the moved regions in a_pool, a mirror of theirs.
   * @param[in] a_view The view.
   * @param[in] a_pool A mirror of the pool the moved regions were written to.
   * @return The exploded view.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  inline ExplodedView
  withView(const V& a_view, const Pool& a_pool) const noexcept
  {
    ExplodedView exploded = *this;

    exploded.m_view = a_view;
    exploded.setLocation(this->rebasedLocation(a_pool, this->endByte(), "ExplodedView"));

    return exploded;
  }

  /**
   * @brief The view drawn exploded.
   * @return The view.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline const V&
  getView() const noexcept
  {
    return m_view;
  }

  /**
   * @brief How many regions are moved (the visible ones with a box).
   * @return The number.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline uint32_t
  getNumMoved() const noexcept
  {
    return m_moved.size();
  }

  /**
   * @brief Each region's offset for a factor: a_factor times its box's center less the center of all boxes but the
   * background's; zero for a region without a bounded box.
   * @param[in] a_boxes  Each region's box, by region number.
   * @param[in] a_factor How far apart.
   * @return The offsets, by region number.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  static inline std::vector<Vec3T<T>>
  offsetsOf(const std::vector<Box>& a_boxes, const T a_factor)
  {
    const auto bounded = [](const Box& a_box) {
      const Vec3T<T>& lo = a_box.m_lo;
      const Vec3T<T>& hi = a_box.m_hi;

      bool finite = a_box.m_some;

      for (int d = 0; d < 3; d++) {
        finite = finite && std::isfinite(lo[d]) && std::isfinite(hi[d]) && lo[d] <= hi[d];
      }

      return finite;
    };

    Vec3T<T> lo = Vec3T<T>::infinity();
    Vec3T<T> hi = -Vec3T<T>::infinity();

    for (std::size_t k = 1; k < a_boxes.size(); k++) {
      if (bounded(a_boxes[k])) {
        lo = min(lo, a_boxes[k].m_lo);
        hi = max(hi, a_boxes[k].m_hi);
      }
    }

    std::vector<Vec3T<T>> offsets(a_boxes.size(), Vec3T<T>::zeros());

    const Vec3T<T> middle = T(0.5) * (lo + hi);

    for (std::size_t k = 1; k < a_boxes.size(); k++) {
      if (bounded(a_boxes[k])) {
        offsets[k] = a_factor * (T(0.5) * (a_boxes[k].m_lo + a_boxes[k].m_hi) - middle);
      }
    }

    return offsets;
  }

private:
  /**
   * @brief The least value and the region that gives it (None: no visible region).
   */
  struct Decided
  {
    /**
     * @brief The value.
     */
    T m_value;

    /**
     * @brief The region.
     */
    uint32_t m_region;
  };

  /**
   * @brief One past the last byte of the moved regions' arrays.
   * @return The byte.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  inline uint64_t
  endByte() const noexcept
  {
    return Math::max(m_moved.endByte(), m_later.endByte());
  }

  /**
   * @brief The least function of a visible region at the point moved back by its offset, the region, and the point
   * moved back.
   * @param[in]  a_point Point.
   * @param[out] a_back  The point moved back by the deciding region's offset (a_point for none).
   * @return The value and the region.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Decided
  decide(const Vec3T<T>& a_point, Vec3T<T>& a_back) const noexcept
  {
    const void* base = this->base();

    Decided best{Math::Limits<T>::max(), RegionSettings::None};

    a_back = a_point;

    for (uint32_t i = 0; i < m_moved.size(); i++) {
      const Moved&   m = m_moved.at(base, i);
      const Vec3T<T> q = a_point - m.m_offset;

      // The distance from q to the region's box: nothing nearer than that can come from it.
      T outside = T(0);

      for (int d = 0; d < 3; d++) {
        const T beyond = Math::max(m.m_low[d] - q[d], q[d] - m.m_high[d]);

        outside += (beyond > T(0)) ? beyond * beyond : T(0);
      }

      if ((best.m_value > T(0)) ? (outside >= best.m_value * best.m_value) : (outside > T(0))) {
        continue;
      }

      const T value = m_view.getTape().signedDistance(q, m.m_region, m_later.data(base) + m.m_firstLater, m.m_numLater);

      if (value < best.m_value) {
        best   = Decided{value, m.m_region};
        a_back = q;
      }
    }

    return best;
  }

  /**
   * @brief A region's surface's key, by the view's coloring, as the view names it.
   * @param[in] a_surface The surface.
   * @param[in] a_region  The region whose surface it is.
   * @return The key.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline uint32_t
  keyOf(const SurfaceRef<T>& a_surface, const uint32_t a_region) const noexcept
  {
    const RegionSettings& settings = m_view.getSettings();

    switch (settings.m_coloring) {
    case RegionColoring::Interface: {
      return RegionSettings::interfaceKey(a_surface.m_ownerRegion, a_surface.m_neighborRegion);
    }
    case RegionColoring::SurfaceGroup: {
      return settings.m_surfaceGroups.surfaceGroupOf(a_surface);
    }
    case RegionColoring::Material: {
      return m_view.getTape().getMaterialOf(a_region).value();
    }
    case RegionColoring::SurfaceLabel: {
      return a_surface.m_surfaceLabel.value();
    }
    case RegionColoring::Surface: {
      return a_surface.m_surface;
    }
    case RegionColoring::Part: {
      return a_surface.m_part;
    }
    default: {
      return a_region;
    }
    }
  }

  /**
   * @brief The view.
   */
  V m_view;

  /**
   * @brief The moved regions, in region order.
   */
  PODVector<Moved> m_moved;

  /**
   * @brief The later regions each moved region counts, one list after another.
   */
  PODVector<uint32_t> m_later;

  /**
   * @brief The box of the exploded view.
   */
  BoundingVolumes::AABBT<T> m_box;
};

/**
 * @brief An ExplodedView traced along a ray by its own firstHit() (see ExplodedView).
 * @details Internal to the viewer; not part of the public API.
 * @tparam V A view of regions.
 */
template <class V>
struct ExplodedRayForm
{
  /**
   * @brief Floating-point precision.
   */
  using T = typename V::T;

  /**
   * @brief The first surface of a moved region along a ray (ExplodedView::firstHit()).
   * @param[in] a_view    The exploded view.
   * @param[in] a_ray     The ray, with a unit direction.
   * @param[in] a_tMin    Start of the interval.
   * @param[in] a_tMax    End of the interval.
   * @param[in] a_options How to march the parts without a ray form.
   * @return The crossing, or a miss.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline HitT<T>
  firstHit(const ExplodedView<V>& a_view,
           const RayT<T>&         a_ray,
           const T                a_tMin,
           const T                a_tMax,
           const RayOptions<T>&   a_options) noexcept
  {
    return a_view.firstHit(a_ray, a_tMin, a_tMax, a_options);
  }
};

} // namespace EBGeometry::Render::ViewerDetail

namespace EBGeometry {

/**
 * @brief An exploded view is traced along a ray by its own firstHit() (see Render::ViewerDetail::ExplodedView).
 * @tparam V A view of regions.
 */
template <class V>
struct RayForm<Render::ViewerDetail::ExplodedView<V>> : Render::ViewerDetail::ExplodedRayForm<V>
{
};

} // namespace EBGeometry

namespace EBGeometry::Render::ViewerDetail {

/**
 * @brief Each region's box, by region number, from the expression a tape was compiled from (the background's, region
 * 0, is empty; so is one that the clipping above it leaves nothing of).
 * @details Internal to the viewer; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_expr The expression.
 * @return The boxes.
 */
template <class T>
[[nodiscard]] inline std::vector<RegionNeighborhoodDetail::Box<T>>
regionBoxes(const Expr<T>& a_expr)
{
  std::vector<RegionNeighborhoodDetail::Box<T>> boxes(
    1, RegionNeighborhoodDetail::Box<T>{Vec3T<T>::zeros(), Vec3T<T>::zeros(), false});

  RegionNeighborhoodDetail::regionBoxes(a_expr, boxes);

  return boxes;
}

} // namespace EBGeometry::Render::ViewerDetail

#endif
