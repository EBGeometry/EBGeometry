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
#include <utility>
#include <vector>

// Our includes
#include "EBGeometry_Array.hpp"
#include "EBGeometry_BVHBuild.hpp"
#include "EBGeometry_BoundingVolumes.hpp"
#include "EBGeometry_Expr.hpp"
#include "EBGeometry_GPU.hpp"
#include "EBGeometry_LeafRef.hpp"
#include "EBGeometry_Math.hpp"
#include "EBGeometry_PackedBVH.hpp"
#include "EBGeometry_RegionNeighborhood.hpp"
#include "EBGeometry_RegionSettings.hpp"
#include "EBGeometry_RegionView.hpp"
#include "EBGeometry_Vec.hpp"

namespace EBGeometry::Render::ViewerDetail {

/**
 * @brief A region's box, unmoved: its low and high corners.
 * @details Internal to the viewer; not part of the public API.
 * @tparam T Floating-point precision.
 */
template <class T>
struct ExplodeBounds
{
  /**
   * @brief Its low corner.
   */
  Vec3T<T> m_low;

  /**
   * @brief Its high corner.
   */
  Vec3T<T> m_high;
};

/**
 * @brief What an exploded view needs of the regions that changes with neither the factor nor the visible regions:
 * each region's box, unmoved, and the later regions whose boxes overlap it.
 * @details Internal to the viewer; not part of the public API.
 *
 * Finding the overlapping pairs compares every pair of boxes, so it is done once for a set of boxes (the viewer keeps
 * the table beside the shape it was found for), and an ExplodedView, built for each frame and each pick, only moves
 * the regions and builds its BVH. Boxes that touch overlap: a later region flush with k bounds it there. A small slack
 * keeps a touch that rounding moved apart. In a tape that welds, a later region within the interface tolerance of k
 * can weld it, so its box is taken that much larger, here and in ExplodedView's per-ray filter. Both widenings only
 * list more regions, never fewer: a pair is listed within the tolerance plus the slack. Every region has a list, the
 * hidden ones too, so that the table does not depend on which are visible.
 * @tparam T Floating-point precision.
 */
template <class T>
class ExplodeTable
{
public:
  /**
   * @brief A region's box, or none.
   */
  using Box = RegionNeighborhoodDetail::Box<T>;

  /**
   * @brief A box, unmoved.
   */
  using Bounds = ExplodeBounds<T>;

  /**
   * @brief The later regions overlapping each region.
   * @param[in] a_boxes      Each region's box, by region number (see regionBoxes()); a region past the end has an
   * unbounded one.
   * @param[in] a_numRegions The number of regions of the view it is for.
   * @param[in] a_weld       The interface tolerance of the view's tape (Tape::getInterfaceTolerance()).
   */
  EBGEOMETRY_HOST
  ExplodeTable(std::vector<Box> a_boxes, const uint32_t a_numRegions, const T a_weld)
    : m_boxes(std::move(a_boxes)), m_numRegions(a_numRegions), m_weld(a_weld)
  {
    // The slack is a small part of the bounded boxes' extent.
    Vec3T<T> low  = Vec3T<T>::infinity();
    Vec3T<T> high = -Vec3T<T>::infinity();

    bool any = false;

    for (uint32_t k = 1; k < m_numRegions; k++) {
      Vec3T<T> lo;
      Vec3T<T> hi;

      if (this->boxOf(k, lo, hi) && isBounded(lo, hi)) {
        low  = min(low, lo);
        high = max(high, hi);
        any  = true;
      }
    }

    const T diagonal = any ? (high - low).length() : T(0);
    const T slack    = ((diagonal > T(0) && diagonal < Math::Limits<T>::max()) ? T(1e-6) * diagonal : T(0)) + m_weld;

    m_firstLater.assign(m_numRegions, 0U);
    m_numLater.assign(m_numRegions, 0U);

    for (uint32_t k = 1; k < m_numRegions; k++) {
      m_firstLater[k] = static_cast<uint32_t>(m_later.size());

      Vec3T<T> lo;
      Vec3T<T> hi;

      if (!this->boxOf(k, lo, hi)) {
        continue;
      }

      // The later regions that can bound it: visible or not, every later solid takes its part of k's.
      for (uint32_t j = k + 1U; j < m_numRegions; j++) {
        Vec3T<T> jlo;
        Vec3T<T> jhi;

        bool overlaps = this->boxOf(j, jlo, jhi);

        for (int d = 0; d < 3 && overlaps; d++) {
          overlaps = jlo[d] <= hi[d] + slack && lo[d] <= jhi[d] + slack;
        }

        if (overlaps) {
          m_later.push_back(j);
          m_laterBoxes.push_back(
            Bounds{jlo - Vec3T<T>(m_weld, m_weld, m_weld), jhi + Vec3T<T>(m_weld, m_weld, m_weld)});
        }
      }

      m_numLater[k] = static_cast<uint32_t>(m_later.size()) - m_firstLater[k];
    }
  }

  /**
   * @brief A region's box, unmoved: its own, all of space for one without (an unbounded one), none for one the
   * clipping above it leaves nothing of.
   * @param[in]  a_region The region.
   * @param[out] a_low    The box's low corner.
   * @param[out] a_high   The box's high corner.
   * @return False for none.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  inline bool
  boxOf(const uint32_t a_region, Vec3T<T>& a_low, Vec3T<T>& a_high) const noexcept
  {
    if (a_region < m_boxes.size() && !m_boxes[a_region].m_some) {
      return false;
    }

    const bool hasBox = a_region < m_boxes.size();

    a_low  = hasBox ? m_boxes[a_region].m_lo : -Vec3T<T>::infinity();
    a_high = hasBox ? m_boxes[a_region].m_hi : Vec3T<T>::infinity();

    return true;
  }

  /**
   * @brief Each region's box, by region number, as given.
   * @return The boxes.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  inline const std::vector<Box>&
  getBoxes() const noexcept
  {
    return m_boxes;
  }

  /**
   * @brief The number of regions of the view it is for.
   * @return The number.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  inline uint32_t
  getNumRegions() const noexcept
  {
    return m_numRegions;
  }

  /**
   * @brief The interface tolerance it was found with.
   * @return The tolerance.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  inline T
  getWeld() const noexcept
  {
    return m_weld;
  }

  /**
   * @brief Where a region's later regions start in getLater().
   * @param[in] a_region The region (below getNumRegions()).
   * @return The index.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  inline uint32_t
  getFirstLater(const uint32_t a_region) const noexcept
  {
    return m_firstLater[a_region];
  }

  /**
   * @brief How many later regions overlap a region.
   * @param[in] a_region The region (below getNumRegions()).
   * @return The number.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  inline uint32_t
  getNumLater(const uint32_t a_region) const noexcept
  {
    return m_numLater[a_region];
  }

  /**
   * @brief The later regions overlapping each region, one list after another, in increasing order in each.
   * @return The lists.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  inline const std::vector<uint32_t>&
  getLater() const noexcept
  {
    return m_later;
  }

  /**
   * @brief The box of each region in getLater(), unmoved and widened by the interface tolerance.
   * @return The boxes.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  inline const std::vector<Bounds>&
  getLaterBoxes() const noexcept
  {
    return m_laterBoxes;
  }

  /**
   * @brief Whether a box is bounded: an unbounded one (a half-space's, a complement's) reaches the largest values, or
   * infinity.
   * @param[in] a_low  Its low corner.
   * @param[in] a_high Its high corner.
   * @return True for a bounded box.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline bool
  isBounded(const Vec3T<T>& a_low, const Vec3T<T>& a_high) noexcept
  {
    const T reach = T(0.5) * Math::Limits<T>::max();

    bool bounded = true;

    for (int d = 0; d < 3; d++) {
      bounded = bounded && std::abs(a_low[d]) < reach && std::abs(a_high[d]) < reach;
    }

    return bounded;
  }

private:
  /**
   * @brief Each region's box, as given.
   */
  std::vector<Box> m_boxes;

  /**
   * @brief The number of regions.
   */
  uint32_t m_numRegions;

  /**
   * @brief The interface tolerance.
   */
  T m_weld;

  /**
   * @brief Where each region's list starts.
   */
  std::vector<uint32_t> m_firstLater;

  /**
   * @brief How long each region's list is.
   */
  std::vector<uint32_t> m_numLater;

  /**
   * @brief The lists, one after another.
   */
  std::vector<uint32_t> m_later;

  /**
   * @brief The later regions' boxes, widened.
   */
  std::vector<Bounds> m_laterBoxes;
};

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
 * shallowed by a region that lies apart from it.
 *
 * It is a BVH union of the moved regions: a BVH over their moved boxes (the regions without a bounded box are asked
 * first, outside it) is traversed nearest first, as a BVH union's is. A region whose moved box lies farther from p
 * than the least value so far is not asked: its surface is at least that far, so the least value so far is still a
 * bound on the distance to the exploded surface, and its zero set is unchanged (a region is always asked near its own
 * surface, inside its box). A ray is traced exactly (where the regions' operands have ray forms): the boxes it enters
 * are visited in the order it enters them, each region's surface found along the ray moved back by its offset
 * (Tape::firstRegionSurface()), and a box it enters beyond the nearest surface so far is not visited. Of two regions
 * giving the same value or the same crossing, the lower is kept, as a scan in region order would.
 *
 * A surface's key (closestLeaf(), and a hit's m_primitive, for coloring and picking) is the one the view gives region
 * k's surface at the point moved back by k's offset (regionAt()). The later regions each region counts are found once
 * for a set of boxes (ExplodeTable). The moved regions (their offsets, boxes and those lists) are held in a pool of
 * their own, built on the host for each factor and each set of visible regions, so that their number is not bounded;
 * it must outlive the view, and on a device it is mirrored (withView()), as the view's own pool is.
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
   * @brief The BVH over the moved regions' boxes, of their indices.
   */
  using Bvh = BVH::PackedBVH<T, uint32_t, 4>;

  /**
   * @brief A box, unmoved.
   */
  using Bounds = ExplodeBounds<T>;

  /**
   * @brief The later regions overlapping each region, found once for a set of boxes.
   */
  using Table = ExplodeTable<T>;

  /**
   * @brief The most later regions a ray's region is given after leaving out those whose boxes the ray misses; a region
   * that counts more is given them all.
   */
  static constexpr uint32_t MaxLaterOnRay = 16U;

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
   * @param[in] a_table  The regions' boxes and the later regions overlapping each, found for the view's regions and
   * its tape's interface tolerance; a region without a box, or with an unbounded one, stays where it is.
   * @param[in] a_factor How far apart: 0 moves none; 1 moves each center away from the middle by its distance from it.
   */
  EBGEOMETRY_HOST
  ExplodedView(Pool& a_pool, const V& a_view, const Table& a_table, const T a_factor)
    : ExplodedView(a_pool, a_view, a_table, offsetsOf(a_table.getBoxes(), a_factor))
  {}

  /**
   * @brief Each region moved away from the middle, its later regions found here (see the constructor from a table).
   * @param[in,out] a_pool  The pool the moved regions are written to (open; it must outlive the view).
   * @param[in] a_view   The view, with the region settings it is drawn with.
   * @param[in] a_boxes  Each region's box, by region number (see regionBoxes()).
   * @param[in] a_factor How far apart.
   */
  EBGEOMETRY_HOST
  ExplodedView(Pool& a_pool, const V& a_view, const std::vector<Box>& a_boxes, const T a_factor)
    : ExplodedView(a_pool, a_view, tableOf(a_view, a_boxes), a_factor)
  {}

  /**
   * @brief Each region moved by its own offset, its later regions found here (see the constructor from a table).
   * @param[in,out] a_pool   The pool the moved regions are written to (open; it must outlive the view).
   * @param[in] a_view    The view, with the region settings it is drawn with.
   * @param[in] a_boxes   Each region's box, by region number (see regionBoxes()).
   * @param[in] a_offsets Each region's offset, by region number (missing ones are zero).
   */
  EBGEOMETRY_HOST
  ExplodedView(Pool& a_pool, const V& a_view, const std::vector<Box>& a_boxes, const std::vector<Vec3T<T>>& a_offsets)
    : ExplodedView(a_pool, a_view, tableOf(a_view, a_boxes), a_offsets)
  {}

  /**
   * @brief Each region moved by its own offset.
   * @param[in,out] a_pool   The pool the moved regions are written to (open; it must outlive the view).
   * @param[in] a_view    The view, with the region settings it is drawn with.
   * @param[in] a_table   The regions' boxes and the later regions overlapping each, found for the view's regions and
   * its tape's interface tolerance.
   * @param[in] a_offsets Each region's offset, by region number (missing ones are zero).
   */
  EBGEOMETRY_HOST
  ExplodedView(Pool& a_pool, const V& a_view, const Table& a_table, const std::vector<Vec3T<T>>& a_offsets)
    : m_view(a_view)
  {
    const uint32_t numRegions = a_view.getNumRegions();

    EBGEOMETRY_EXPECT(a_table.getNumRegions() == numRegions);
    EBGEOMETRY_EXPECT(a_table.getWeld() == a_view.getTape().getInterfaceTolerance());

    std::vector<Moved> moved;

    BoundingVolumes::AABBT<T> box;

    bool any = false;

    for (uint32_t k = 1; k < numRegions; k++) {
      Vec3T<T> lo;
      Vec3T<T> hi;

      if (!a_view.isVisible(k) || !a_table.boxOf(k, lo, hi)) {
        continue;
      }

      Moved m;

      m.m_offset     = (k < a_offsets.size()) ? a_offsets[k] : Vec3T<T>::zeros();
      m.m_low        = lo;
      m.m_high       = hi;
      m.m_region     = k;
      m.m_firstLater = a_table.getFirstLater(k);
      m.m_numLater   = a_table.getNumLater(k);

      moved.push_back(m);

      const BoundingVolumes::AABBT<T> shifted(lo + m.m_offset, hi + m.m_offset);

      box = any ? BoundingVolumes::AABBT<T>(min(box.getLowCorner(), shifted.getLowCorner()),
                                            max(box.getHighCorner(), shifted.getHighCorner()))
                : shifted;
      any = true;
    }

    const std::vector<uint32_t>& later      = a_table.getLater();
    const std::vector<Bounds>&   laterBoxes = a_table.getLaterBoxes();

    m_box = any ? box : BoundingVolumes::AABBT<T>(Vec3T<T>::zeros(), Vec3T<T>::zeros());

    // The moved boxes the BVH is built over; a region without a bounded box is asked outside it.
    std::vector<std::pair<uint32_t, BoundingVolumes::AABBT<T>>> bounded;
    std::vector<uint32_t>                                       unbounded;

    for (uint32_t i = 0; i < static_cast<uint32_t>(moved.size()); i++) {
      const Moved& m = moved[i];

      if (Table::isBounded(m.m_low, m.m_high)) {
        bounded.emplace_back(i, BoundingVolumes::AABBT<T>(m.m_low + m.m_offset, m.m_high + m.m_offset));
      }
      else {
        unbounded.push_back(i);
      }
    }

    // The pool's arrays, sized and filled once.
    this->attach(a_pool, "ExplodedView");

    m_moved      = PODVector<Moved>();
    m_later      = PODVector<uint32_t>();
    m_laterBoxes = PODVector<Bounds>();
    m_unbounded  = PODVector<uint32_t>();

    m_moved.reserveSizedFrom(a_pool, static_cast<uint32_t>(moved.size()));
    m_later.reserveSizedFrom(a_pool, static_cast<uint32_t>(later.size()));
    m_laterBoxes.reserveSizedFrom(a_pool, static_cast<uint32_t>(laterBoxes.size()));
    m_unbounded.reserveSizedFrom(a_pool, static_cast<uint32_t>(unbounded.size()));

    for (uint32_t i = 0; i < m_moved.size(); i++) {
      m_moved.at(this->base(), i) = moved[i];
    }

    for (uint32_t i = 0; i < m_later.size(); i++) {
      m_later.at(this->base(), i)      = later[i];
      m_laterBoxes.at(this->base(), i) = laterBoxes[i];
    }

    for (uint32_t i = 0; i < m_unbounded.size(); i++) {
      m_unbounded.at(this->base(), i) = unbounded[i];
    }

    m_numBounded = static_cast<uint32_t>(bounded.size());

    if (m_numBounded > 0U) {
      m_bvh = Bvh::build(a_pool, std::move(bounded), BVH::Construction::SAH).layout();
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

    // A moved region's surface along the ray, if it is nearer than the nearest so far.
    const auto trace = [&](const uint32_t a_index) {
      const Moved& m = m_moved.at(base, a_index);

      T t0 = a_tMin;
      T t1 = end;

      if (!RayDetail::clip(m.m_low + m.m_offset, m.m_high + m.m_offset, a_ray, t0, t1)) {
        return;
      }

      // The region's surface along the ray moved back; the interval kept from a_tMin, so that a surface the ray
      // starts on is passed over as the tape passes it.
      const RayT<T> back{a_ray.m_origin - m.m_offset, a_ray.m_direction};

      // Of the later regions it counts, only those whose boxes the ray meets inside the region's own box can bound it
      // along the ray; more than a few are passed on as they are.
      const uint32_t* later    = m_later.data(base) + m.m_firstLater;
      uint32_t        numLater = m.m_numLater;

      Array<uint32_t, MaxLaterOnRay> met;

      if (numLater <= MaxLaterOnRay) {
        uint32_t numMet = 0U;

        for (uint32_t i = 0; i < m.m_numLater; i++) {
          const Bounds& box = m_laterBoxes.at(base, m.m_firstLater + i);

          T s0 = t0;
          T s1 = t1;

          if (!Table::isBounded(box.m_low, box.m_high) || RayDetail::clip(box.m_low, box.m_high, back, s0, s1)) {
            met[numMet] = later[i];
            numMet++;
          }
        }

        later    = &met[0];
        numLater = numMet;
      }

      const SurfaceHitT<T> hit =
        m_view.getTape().firstRegionSurface(back, a_tMin, end, m.m_region, later, numLater, a_options);

      const bool nearer =
        hit.m_hit.hit() &&
        (hit.m_hit.m_t < end || (region != RegionSettings::None && hit.m_hit.m_t == end && m.m_region < region));

      if (nearer) {
        best    = hit.m_hit;
        surface = hit.m_surface;
        region  = m.m_region;
        offset  = m.m_offset;
        end     = hit.m_hit.m_t;
      }
    };

    for (uint32_t i = 0; i < m_unbounded.size(); i++) {
      trace(m_unbounded.at(base, i));
    }

    if (m_numBounded > 0U) {
      const Bvh  bvh(m_bvh, this->location());
      const auto primitives = bvh.getPrimitives();

      const auto leaf = [&primitives, &trace](T& /*a_end*/, const size_t a_offset, const size_t a_count) noexcept {
        for (size_t i = a_offset; i < a_offset + a_count; i++) {
          trace(primitives[static_cast<uint32_t>(i)]);
        }
      };

      // A box the ray enters beyond the nearest surface so far holds nothing nearer.
      const auto bound = [](const T& a_end) noexcept -> T { return a_end; };

      bvh.traverse(BVH::RayQuery<T>(a_ray.m_origin, a_ray.m_direction, a_tMin), end, leaf, bound);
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
      bool ordered = a_box.m_some;

      for (int d = 0; d < 3; d++) {
        ordered = ordered && a_box.m_lo[d] <= a_box.m_hi[d];
      }

      return ordered && Table::isBounded(a_box.m_lo, a_box.m_hi);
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
   * @brief The table of a view's regions, found here.
   * @param[in] a_view  The view.
   * @param[in] a_boxes Each region's box, by region number.
   * @return The table.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  static inline Table
  tableOf(const V& a_view, const std::vector<Box>& a_boxes)
  {
    return Table(a_boxes, a_view.getNumRegions(), a_view.getTape().getInterfaceTolerance());
  }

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
    const uint64_t arrays = Math::max(Math::max(m_moved.endByte(), m_later.endByte()),
                                      Math::max(m_laterBoxes.endByte(), m_unbounded.endByte()));
    const uint64_t bvh    = Math::max(Math::max(m_bvh.m_linearNodes.endByte(), m_bvh.m_primitives.endByte()),
                                   Math::max(m_bvh.m_childAabbSoA.endByte(), m_bvh.m_rootBox.endByte()));

    return Math::max(arrays, bvh);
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

    const auto ask = [&](const uint32_t a_index) {
      const Moved&   m = m_moved.at(base, a_index);
      const Vec3T<T> q = a_point - m.m_offset;

      const T value = m_view.getTape().signedDistance(q, m.m_region, m_later.data(base) + m.m_firstLater, m.m_numLater);

      if (value < best.m_value || (value == best.m_value && m.m_region < best.m_region)) {
        best   = Decided{value, m.m_region};
        a_back = q;
      }
    };

    for (uint32_t i = 0; i < m_unbounded.size(); i++) {
      ask(m_unbounded.at(base, i));
    }

    if (m_numBounded > 0U) {
      const Bvh  bvh(m_bvh, this->location());
      const auto primitives = bvh.getPrimitives();

      const auto leaf = [&primitives, &ask](Decided& /*a_best*/, const size_t a_offset, const size_t a_count) noexcept {
        for (size_t i = a_offset; i < a_offset + a_count; i++) {
          ask(primitives[static_cast<uint32_t>(i)]);
        }
      };

      // A box farther than the least value so far holds nothing less; inside a region (a negative value), only the
      // boxes holding the point.
      const auto bound = [](const Decided& a_best) noexcept -> T {
        const T reach = Math::max(T(0), a_best.m_value);

        return reach * reach;
      };

      bvh.traverse(BVH::PointQuery<T>{a_point}, best, leaf, bound);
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
   * @brief The box of each region in m_later, unmoved.
   */
  PODVector<Bounds> m_laterBoxes;

  /**
   * @brief The moved regions without a bounded box, by their index in m_moved.
   */
  PODVector<uint32_t> m_unbounded;

  /**
   * @brief The BVH over the other moved regions' moved boxes, of their indices in m_moved.
   */
  typename Bvh::Layout m_bvh;

  /**
   * @brief How many moved regions it holds (none: no BVH).
   */
  uint32_t m_numBounded = 0U;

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
