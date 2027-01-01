// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_RenderImplem.hpp
 * @brief  Implementation of EBGeometry_Render.hpp
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_RENDERIMPLEM_HPP
#define EBGEOMETRY_RENDERIMPLEM_HPP

// Std includes
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <locale>
#include <mutex>
#include <numeric>
#include <sstream>
#include <string>
#include <thread>
#include <type_traits>
#include <vector>

// Our includes
#include "EBGeometry_Constants.hpp"
#include "EBGeometry_GPUTransform.hpp"
#include "EBGeometry_Macros.hpp"
#include "EBGeometry_Math.hpp"
#include "EBGeometry_RegionView.hpp"
#include "EBGeometry_Render.hpp"

namespace EBGeometry::Render {

namespace RenderDetail {

/**
 * @brief A vector scaled to unit length.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_v Vector (not zero).
 * @return a_v / |a_v|.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline Vec3T<T>
unit(const Vec3T<T>& a_v) noexcept
{
  return a_v / a_v.length();
}

/**
 * @brief A shape cut by a half-space: what the renderer marches.
 * @details Internal helper; not part of the public API. With the cut on, the value is the larger of the
 * shape's and the distance to the plane (positive on the side the normal points to), which keeps the
 * shape's distance quality.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 */
/**
 * @brief Whether a shape reports its distance quality at run time (getDistanceQuality(): a Tape, a view of its
 * regions): the primary template is false.
 * @details Internal helper; not part of the public API.
 * @tparam S Shape type.
 */
template <class S, class = void>
struct HasDistanceQuality : std::false_type
{
};

/**
 * @brief A shape with getDistanceQuality().
 * @tparam S Shape type.
 */
template <class S>
struct HasDistanceQuality<S, std::void_t<decltype(std::declval<const S&>().getDistanceQuality())>> : std::true_type
{
};

/**
 * @brief The distance quality of a shape: its own at run time if it reports one, else its type's.
 * @details Internal helper; not part of the public API.
 * @tparam S Shape type.
 * @param[in] a_shape Shape.
 * @return The quality.
 */
template <class S>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline DistanceQuality
qualityOf(const S& a_shape) noexcept
{
  if constexpr (HasDistanceQuality<S>::value) {
    return a_shape.getDistanceQuality();
  }
  else {
    (void)a_shape;

    return DistanceQualityOf<S>::value;
  }
}

/**
 * @brief Whether a shape names what a point is in, for the section plane's fill (sectionKey()): the primary template is
 * false.
 * @details Internal helper; not part of the public API.
 * @tparam S Shape type.
 * @tparam T Floating-point precision.
 */
template <class S, class T, class = void>
struct HasSectionKey : std::false_type
{
};

/**
 * @brief A shape with sectionKey(point).
 * @tparam S Shape type.
 * @tparam T Floating-point precision.
 */
template <class S, class T>
struct HasSectionKey<S, T, std::void_t<decltype(std::declval<const S&>().sectionKey(std::declval<Vec3T<T>>()))>>
  : std::true_type
{
};

/**
 * @brief Whether a shape has surfaces seen through that a renderer draws translucent (firstSeenThrough()): the primary
 * template is false.
 * @details Internal helper; not part of the public API.
 * @tparam S Shape type.
 * @tparam T Floating-point precision.
 */
template <class S, class T, class = void>
struct HasSeenThrough : std::false_type
{
};

/**
 * @brief A shape with firstSeenThrough(ray, tMin, tMax, options).
 * @tparam S Shape type.
 * @tparam T Floating-point precision.
 */
template <class S, class T>
struct HasSeenThrough<S,
                      T,
                      std::void_t<decltype(std::declval<const S&>().firstSeenThrough(
                        std::declval<RayT<T>>(), T(0), T(0), std::declval<RayOptions<T>>()))>> : std::true_type
{
};

/**
 * @brief Whether a shape has a field of its own for the section plane (contourSample(), negative inside, with lines that
 * may be secondary): the primary template is false.
 * @details Internal helper; not part of the public API.
 * @tparam S Shape type.
 * @tparam T Floating-point precision.
 */
template <class S, class T, class = void>
struct HasContourSample : std::false_type
{
};

/**
 * @brief A shape with contourSample(point).
 * @tparam S Shape type.
 * @tparam T Floating-point precision.
 */
template <class S, class T>
struct HasContourSample<S, T, std::void_t<decltype(std::declval<const S&>().contourSample(std::declval<Vec3T<T>>()))>>
  : std::true_type
{
};

/**
 * @brief Whether a shape has a field of its own for the section plane (contourValue(), negative inside): the primary
 * template is false.
 * @details Internal helper; not part of the public API.
 * @tparam S Shape type.
 * @tparam T Floating-point precision.
 */
template <class S, class T, class = void>
struct HasContourValue : std::false_type
{
};

/**
 * @brief A shape with contourValue(point).
 * @tparam S Shape type.
 * @tparam T Floating-point precision.
 */
template <class S, class T>
struct HasContourValue<S, T, std::void_t<decltype(std::declval<const S&>().contourValue(std::declval<Vec3T<T>>()))>>
  : std::true_type
{
};

/**
 * @brief The shape as the settings show it: a view of regions with the settings' region settings
 * (Settings::m_regions), any other shape as it is.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 * @param[in] a_shape    The shape.
 * @param[in] a_settings The settings.
 * @return The shape to render.
 */
template <class T, class S>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline S
shownAs(const S& a_shape, const Settings<T>& a_settings) noexcept
{
  if constexpr (hasRegionVisibility<S>) {
    return a_shape.withSettings(a_settings.m_regions);
  }
  else {
    return a_shape;
  }
}

template <class T, class S>
struct Sectioned
{
  /**
   * @brief The shape.
   */
  S m_shape;

  /**
   * @brief Whether the plane cuts it.
   */
  bool m_on;

  /**
   * @brief A point on the plane.
   */
  Vec3T<T> m_point;

  /**
   * @brief The plane's unit normal.
   */
  Vec3T<T> m_normal;

  /**
   * @brief How far behind the plane, into the kept side, the cut asks what is there (two march tolerances): a face
   * of the shape lying in the plane has value zero on it, so asking on the plane itself drew no cut face there.
   */
  T m_behind = T(0);

  /**
   * @brief The shape's box, which holds its solid (see isShape): a point outside it is outside the solid. Unbounded
   * unless the renderer sets it.
   */
  Vec3T<T> m_low = Vec3T<T>(-Math::Limits<T>::infinity(), -Math::Limits<T>::infinity(), -Math::Limits<T>::infinity());

  /**
   * @brief See m_low.
   */
  Vec3T<T> m_high = Vec3T<T>(Math::Limits<T>::infinity(), Math::Limits<T>::infinity(), Math::Limits<T>::infinity());

  /**
   * @brief Whether a point is inside the shape, uncut: outside its box it is not, without asking the shape. The cut
   * asks this where a ray's kept interval begins or ends on the plane, for every such ray, near the shape or not; on an
   * assembly of meshes the shape's value there cost ten times the ray's own crossing.
   * @param[in] a_point Point.
   * @return True if the shape's value there is negative.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline bool
  insideAt(const Vec3T<T>& a_point) const noexcept
  {
    for (int k = 0; k < 3; k++) {
      if (a_point[k] < m_low[k] || a_point[k] > m_high[k]) {
        return false;
      }
    }

    return this->shapeDistance(a_point) < T(0);
  }

  /**
   * @brief A point moved behind the plane, into the kept side, where the cut face asks what is there.
   * @param[in] a_point Point on the plane.
   * @return The point behind it.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  behind(const Vec3T<T>& a_point) const noexcept
  {
    return a_point - m_behind * m_normal;
  }

  /**
   * @brief The distance to the plane, positive on the removed side.
   * @param[in] a_point Point.
   * @return The distance.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline T
  plane(const Vec3T<T>& a_point) const noexcept
  {
    return dot(a_point - m_point, m_normal);
  }

  /**
   * @brief The shape's value, uncut.
   * @details Out of line on a device, like shapeHit(): the renderer reaches it from several places, and
   * a copy of a mesh's or a tape's distance inlined at each made the kernels too large to compile.
   * @param[in] a_point Point.
   * @return The value.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline T
  shapeDistance(const Vec3T<T>& a_point) const noexcept
  {
    return m_shape.signedDistance(a_point);
  }

  /**
   * @brief The field the section plane's contours and lines are drawn from, negative inside: the shape's
   * contourSample() or contourValue() when it has one (a region view's, zero on its interfaces too), else its value;
   * out of line on a device, as shapeDistance().
   * @param[in] a_point Point.
   * @return The field, and whether its lines there are secondary.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline ContourSample<T>
  contourDistance(const Vec3T<T>& a_point) const noexcept
  {
    if constexpr (HasContourSample<S, T>::value) {
      return m_shape.contourSample(a_point);
    }
    else if constexpr (HasContourValue<S, T>::value) {
      return ContourSample<T>{m_shape.contourValue(a_point)};
    }
    else {
      return ContourSample<T>{m_shape.signedDistance(a_point)};
    }
  }

  /**
   * @brief What a point is in, for the section plane's fill: the shape's sectionKey() (see HasSectionKey); out of line
   * on a device, as shapeDistance().
   * @param[in] a_point Point.
   * @return The key, or Settings::NoPrimitive for a shape without one.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline uint32_t
  sectionKey(const Vec3T<T>& a_point) const noexcept
  {
    if constexpr (HasSectionKey<S, T>::value) {
      return m_shape.sectionKey(a_point);
    }
    else {
      (void)a_point;

      return 0xFFFFFFFFU;
    }
  }

  /**
   * @brief The shape's first crossing along a ray, uncut (firstHit()); out of line on a device.
   * @param[in] a_ray     Ray, with a unit direction.
   * @param[in] a_tMin    Start of the interval.
   * @param[in] a_tMax    End of the interval.
   * @param[in] a_options How to march the shape.
   * @return The crossing, or a miss.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline HitT<T>
  shapeHit(const RayT<T>& a_ray, const T a_tMin, const T a_tMax, const RayOptions<T>& a_options) const noexcept
  {
    return EBGeometry::firstHit(m_shape, a_ray, a_tMin, a_tMax, a_options);
  }

  /**
   * @brief The first surface seen through along a ray, in front of tMax, on the kept side of the plane (see
   * HasSeenThrough); a miss for a shape without such surfaces. Out of line on a device.
   * @param[in] a_ray     Ray, with a unit direction.
   * @param[in] a_tMin    Start of the interval.
   * @param[in] a_tMax    End of the interval: where the ray meets what it sees.
   * @param[in] a_options How to march the shape.
   * @return The crossing, or a miss.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline HitT<T>
  seenThroughHit(const RayT<T>& a_ray, const T a_tMin, const T a_tMax, const RayOptions<T>& a_options) const noexcept
  {
    if constexpr (HasSeenThrough<S, T>::value) {
      // Only the kept side's part of the ray: a surface the plane removes, opaque or not, is not in front of anything.
      T tMin = a_tMin;
      T tMax = a_tMax;

      if (m_on) {
        const T start = this->plane(a_ray.m_origin);
        const T rate  = dot(a_ray.m_direction, m_normal);

        if (rate == T(0)) {
          if (start > T(0)) {
            return HitT<T>();
          }
        }
        else if (rate > T(0)) {
          tMax = Math::min(tMax, -start / rate);
        }
        else {
          tMin = Math::max(tMin, -start / rate);
        }
      }

      return (tMin < tMax) ? m_shape.firstSeenThrough(a_ray, tMin, tMax, a_options) : HitT<T>();
    }
    else {
      (void)a_ray;
      (void)a_tMin;
      (void)a_tMax;
      (void)a_options;

      return HitT<T>();
    }
  }

  /**
   * @brief The shape's first crossing along a ray without its normal, uncut (firstCrossing()); out of line on a
   * device.
   * @param[in] a_ray     Ray, with a unit direction.
   * @param[in] a_tMin    Start of the interval.
   * @param[in] a_tMax    End of the interval.
   * @param[in] a_options How to march the shape.
   * @return The crossing, or a miss.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline CrossingT<T>
  shapeCrossing(const RayT<T>& a_ray, const T a_tMin, const T a_tMax, const RayOptions<T>& a_options) const noexcept
  {
    return EBGeometry::firstCrossing(m_shape, a_ray, a_tMin, a_tMax, a_options);
  }

  /**
   * @brief The cut shape's value.
   * @param[in] a_point Point.
   * @return The value.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline T
  signedDistance(const Vec3T<T>& a_point) const noexcept
  {
    const T v = this->shapeDistance(a_point);

    return m_on ? Math::max(v, this->plane(a_point)) : v;
  }

  /**
   * @brief The shape's box.
   * @return The box.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline BoundingVolumes::AABBT<T>
  computeBoundingVolume() const noexcept
  {
    return m_shape.computeBoundingVolume();
  }

  /**
   * @brief The shape's distance quality.
   * @return The quality.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline DistanceQuality
  getDistanceQuality() const noexcept
  {
    return RayDetail::qualityOf(m_shape);
  }

  /**
   * @brief The shape's finest element at a point (see HitT::m_primitive).
   * @param[in] a_point Point.
   * @return The element.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline uint32_t
  primitiveAt(const Vec3T<T>& a_point) const noexcept
  {
    return RayDetail::primitiveOf(m_shape, a_point);
  }
};

/**
 * @brief A color for a primitive id: hues spread by the golden ratio, so neighboring ids differ.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_id Primitive id.
 * @return Linear RGB.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline Vec3T<T>
palette(const uint32_t a_id) noexcept
{
  const T h = T(0.08) + T(0.61803398875) * T(a_id % 1024U);
  const T f = T(6) * (h - std::floor(h));
  const T s = T(0.55);
  const T v = T(0.85);

  // HSV to RGB, with the hue's sector picked by its integer part.
  const int sector = static_cast<int>(f) % 6;
  const T   frac   = f - std::floor(f);
  const T   p      = v * (T(1) - s);
  const T   q      = v * (T(1) - s * frac);
  const T   t      = v * (T(1) - s * (T(1) - frac));

  switch (sector) {
  case 0:
    return Vec3T<T>(v, t, p);
  case 1:
    return Vec3T<T>(q, v, p);
  case 2:
    return Vec3T<T>(p, v, t);
  case 3:
    return Vec3T<T>(p, q, v);
  case 4:
    return Vec3T<T>(t, p, v);
  default:
    return Vec3T<T>(v, p, q);
  }
}

/**
 * @brief A color ramp from dark to bright (dark purple, red, orange, pale yellow), as the depth and cost views
 * use it.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_s Where on the ramp, from 0 (dark) to 1 (bright); clamped.
 * @return Display RGB in [0, 1] (gamma-encoded).
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline Vec3T<T>
ramp(const T a_s) noexcept
{
  const Vec3T<T> stops[5] = {Vec3T<T>(T(0.05), T(0.03), T(0.15)),
                             Vec3T<T>(T(0.40), T(0.07), T(0.43)),
                             Vec3T<T>(T(0.78), T(0.22), T(0.33)),
                             Vec3T<T>(T(0.98), T(0.55), T(0.15)),
                             Vec3T<T>(T(0.99), T(0.95), T(0.70))};

  const T   s = T(4) * Math::clamp(a_s, T(0), T(1));
  const int i = Math::min(static_cast<int>(s), 3);
  const T   f = s - T(i);

  return (T(1) - f) * stops[i] + f * stops[i + 1];
}

/**
 * @brief A time stamp for the cost views: the clock cycle counter on a device, nanoseconds on the host.
 * @details Internal helper; not part of the public API.
 * @return The time stamp.
 */
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline uint64_t
timeStamp() noexcept
{
#if defined(EBGEOMETRY_DEVICE_COMPILE)
  return static_cast<uint64_t>(clock64());
#else
  return static_cast<uint64_t>(
    std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count());
#endif
}

/**
 * @brief Where each light of Settings::m_lights is sampled for one camera ray of ViewMode::Physical (see
 * Shader::sampleLights()).
 * @details Internal helper; not part of the public API. Kept apart from the Shader, which every view's kernel builds,
 * so that only the physical view's kernel holds it.
 * @tparam T Floating-point precision.
 */
template <class T>
struct LightSamples
{
  /**
   * @brief The point of each light that lights this ray's surfaces: on one copy of a repeated light, and over a
   * sphere's disc or a rectangle for a light with a size.
   */
  Array<Vec3T<T>, Settings<T>::MaxLights> m_at;

  /**
   * @brief Each light's unit direction (Light::m_direction).
   */
  Array<Vec3T<T>, Settings<T>::MaxLights> m_aim;

  /**
   * @brief The middle of the shape's box, where the lights' intensities are given (Light::m_intensity).
   */
  Vec3T<T> m_middle;

  /**
   * @brief Where the ray is among its pixel's rays, from 0 to 1: the rays' values spread evenly over [0, 1), rotated
   * by an offset of the pixel's own, so that a choice made by comparing it with a probability (Settings::m_tracedGlass)
   * splits the pixel's rays in that proportion.
   */
  T m_path;

  /**
   * @brief How many rays the pixel has (m_path's).
   */
  uint32_t m_paths;

  /**
   * @brief The frame's caustic map (Settings::m_caustics), RGB irradiance per cell, row by row; null for none.
   */
  const float* m_caustics;
};

/**
 * @brief Everything one pixel's rays share: the cut shape, the scene's scale, the floor, the light.
 * @details Internal helper; not part of the public API. Aligned to a cache line: built on the stack for each pixel, its
 * fields read for every ray, it otherwise straddles cache lines or not as each run's stack places it, and host renders
 * of a plain float tape run at two speeds from one run of the same binary to the next.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 */
template <class T, class S>
class alignas(64) Shader
{
public:
  /**
   * @brief How many surfaces seen through are drawn translucent along a camera ray at most, the nearest ones; those
   * behind them are left out.
   */
  static constexpr int SeenThroughLayers = 4;

  /**
   * @brief How close, in pixels, lines of equal distance may lie on screen: where they would lie closer (far along an
   * oblique plane), every second is left out, as often as needed, so that the lines drawn are still multiples of the
   * spacing.
   */
  static constexpr int IsoGapPixels = 4;

  /**
   * @brief Set up the scene for a shape, a camera's view and settings.
   * @param[in] a_shape    Shape.
   * @param[in] a_view     The camera's view.
   * @param[in] a_settings Settings.
   */
  EBGEOMETRY_HOST_DEVICE
  Shader(const S& a_shape, const CameraView<T>& a_view, const Settings<T>& a_settings) noexcept
    : m_object{shownAs(a_shape, a_settings),
               a_settings.m_section,
               a_settings.m_sectionPoint,
               unit(a_settings.m_sectionNormal)},
      m_settings(a_settings),
      m_eye(a_view.m_eye),
      m_up(a_view.m_axis),
      m_baseLight(unit(a_settings.m_lightFromCamera
                         ? a_settings.m_light[0] * a_view.m_right + a_settings.m_light[1] * a_view.m_up -
                             a_settings.m_light[2] * a_view.m_forward
                         : a_settings.m_light)),
      m_light(m_baseLight),
      m_fill(fillDirection(a_view, m_baseLight)),
      m_first(a_view.m_first),
      m_second(a_view.m_second),
      m_forward(a_view.m_forward),
      m_footprint(a_view.m_footprint),
      m_footprintPerLength(a_view.m_footprintPerLength)
  {

    const auto     box = a_shape.computeBoundingVolume();
    const Vec3T<T> lo  = box.getLowCorner();
    const Vec3T<T> hi  = box.getHighCorner();

    const T    diagonal = (hi - lo).length();
    const bool bounded  = std::isfinite(diagonal) && diagonal > T(0);

    m_scale = (a_settings.m_rays.m_scale > T(0)) ? a_settings.m_rays.m_scale : (bounded ? diagonal : a_view.m_distance);
    m_eps   = a_settings.m_rays.m_tolerance * m_scale;

    m_object.m_behind = T(2) * m_eps;
    m_far             = bounded ? ((m_eye - box.getCentroid()).length() + diagonal) : T(50) * m_scale;

    if (bounded) {
      m_object.m_low  = lo;
      m_object.m_high = hi;
    }

    m_distanceLike = RenderDetail::qualityOf(a_shape) != DistanceQuality::NotADistance;

    m_rays         = a_settings.m_rays;
    m_rays.m_scale = m_scale;

    // The floor sits just under the lowest corner along the up axis, of the box given for it or else the shape's.
    const Vec3T<T> floorLo = a_settings.m_floorBox.getLowCorner();
    const Vec3T<T> floorHi = a_settings.m_floorBox.getHighCorner();
    const bool     given   = floorLo[0] <= floorHi[0] && floorLo[1] <= floorHi[1] && floorLo[2] <= floorHi[2];
    const Vec3T<T> underLo = given ? floorLo : lo;
    const Vec3T<T> underHi = given ? floorHi : hi;

    T low = Math::Limits<T>::infinity();

    for (int corner = 0; corner < 8; corner++) {
      const Vec3T<T> c((corner & 1) ? underHi[0] : underLo[0],
                       (corner & 2) ? underHi[1] : underLo[1],
                       (corner & 4) ? underHi[2] : underLo[2]);

      low = Math::min(low, dot(c, m_up));
    }

    m_hasFloor = a_settings.m_floor && std::isfinite(low) && underLo[0] <= underHi[0] && underLo[1] <= underHi[1] &&
                 underLo[2] <= underHi[2];
    m_floorLevel = low - T(0.01) * m_scale;

    // Orthographic rays start far enough behind the plane through the eye that the whole box is in front of
    // them, so that zooming in (the eye nearer) does not cut the shape open.
    T behind = T(0);

    if (a_view.m_orthographic && bounded) {
      for (int corner = 0; corner < 8; corner++) {
        const Vec3T<T> c((corner & 1) ? hi[0] : lo[0], (corner & 2) ? hi[1] : lo[1], (corner & 4) ? hi[2] : lo[2]);

        behind = Math::max(behind, dot(m_eye - c, m_forward));
      }

      behind += T(0.01) * m_scale;
    }

    m_backoff = behind;
    m_far += behind;

    // The section plane's contour and sheet are drawn within the shape's box, a little enlarged.
    const Vec3T<T> margin = T(0.05) * (hi - lo);

    m_boxLow  = lo - margin;
    m_boxHigh = hi + margin;
    m_onPlane = a_settings.m_section && bounded &&
                (a_settings.m_contourWidth > T(0) || a_settings.m_sheetOpacity > T(0) ||
                 a_settings.m_isoSpacing > T(0) || a_settings.m_sectionFill > T(0) || a_settings.m_gridSpacing > T(0));
  }

  /**
   * @brief Whether the eye is inside the (cut) solid.
   * @return True if so.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline bool
  eyeInside() const noexcept
  {
    return m_object.signedDistance(m_eye) < T(0);
  }

  /**
   * @brief Where an orthographic camera ray through a point of the plane through the eye starts: behind the
   * shape's box.
   * @param[in] a_point Point on the plane through the eye.
   * @return The start.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  orthographicStart(const Vec3T<T>& a_point) const noexcept
  {
    return a_point - m_backoff * m_forward;
  }

  /**
   * @brief Where along a camera ray seeing starts: the near clip, measured from the plane through the eye.
   * @param[in] a_nearClip The camera's near clip.
   * @return The distance along the ray from its start.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline T
  nearAlong(const T a_nearClip) const noexcept
  {
    return (a_nearClip > T(0)) ? a_nearClip + m_backoff : T(0);
  }

  /**
   * @brief The cut shape's first crossing along a camera ray (for picking).
   * @param[in] a_origin    Where the ray starts.
   * @param[in] a_direction Unit direction.
   * @param[in] a_near      Where along it to start looking.
   * @return The crossing, or a miss.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline HitT<T>
  cast(const Vec3T<T>& a_origin, const Vec3T<T>& a_direction, const T a_near) const noexcept
  {
    bool through = false;
    T    start   = a_near;

    return this->visible(RayT<T>{a_origin, a_direction}, a_near, through, start);
  }

  /**
   * @brief Every crossing of the cut shape along a camera ray, nearest first, hidden primitives included (for
   * picking through depth).
   * @details Each search starts 4 tolerances past the last crossing, so two crossings closer than that (a sheet
   * thinner than it) count as one; as in visible(), partInside() and the x-ray view.
   * @param[in]  a_origin    Where the ray starts.
   * @param[in]  a_direction Unit direction.
   * @param[in]  a_near      Where along it to start looking.
   * @param[out] a_hits      The crossings, at most Renderer<T>::MaxCrossings, appended.
   */
  EBGEOMETRY_HOST
  inline void
  castAll(const Vec3T<T>& a_origin, const Vec3T<T>& a_direction, const T a_near, std::vector<HitT<T>>& a_hits) const
  {
    const RayT<T> ray{a_origin, a_direction};

    T t = a_near;

    for (uint32_t k = 0; k < Renderer<T>::MaxCrossings; k++) {
      const HitT<T> hit = this->trace(ray, t, m_far);

      if (!hit.hit()) {
        break;
      }

      a_hits.push_back(hit);

      t = this->past(hit);
    }
  }

  /**
   * @brief Move the light a little, for one of a pixel's rays: over a pixel's rays the light then covers a
   * small disc, as a light of some size does, which softens the edges of hard shadows.
   * @param[in] a_dx Where the ray is in its pixel, across (0 to 1).
   * @param[in] a_dy Where the ray is in its pixel, down (0 to 1).
   */
  EBGEOMETRY_HOST_DEVICE
  inline void
  jitterLight(const T a_dx, const T a_dy) noexcept
  {
    const Vec3T<T> t1 = unit(cross(
      (std::abs(m_baseLight[0]) < T(0.9)) ? Vec3T<T>(T(1), T(0), T(0)) : Vec3T<T>(T(0), T(1), T(0)), m_baseLight));
    const Vec3T<T> t2 = cross(m_baseLight, t1);

    m_light = unit(m_baseLight + m_settings.m_lightSize * ((a_dx - T(0.5)) * t1 + (a_dy - T(0.5)) * t2));
  }

  /**
   * @brief Where each light (Settings::m_lights) is sampled for one of a pixel's rays, in ViewMode::Physical.
   * @details Ray a_sample of a_samples takes copy (a_sample + 7 i) mod n of light i's n copies, so that the pixel's
   * rays cover the copies evenly, and a point of that copy: the ray's place in its pixel for a light of one copy,
   * otherwise a point of a Hammersley set over the rays that share the copy, so that where a ray samples a copy does
   * not follow where it is in the pixel. A sphere is sampled over the disc square to the direction from the middle of
   * the scene, a rectangle over its area.
   * @param[out] a_lights  The samples.
   * @param[in]  a_dx      Where the ray is in its pixel, across (0 to 1).
   * @param[in]  a_dy      Where the ray is in its pixel, down (0 to 1).
   * @param[in]  a_sample  Which of the pixel's rays it is.
   * @param[in]  a_samples How many rays the pixel has.
   */
  EBGEOMETRY_HOST_DEVICE
  inline void
  sampleLights(LightSamples<T>& a_lights, const T a_dx, const T a_dy, const uint32_t a_sample, const uint32_t a_samples)
    const noexcept
  {
    a_lights.m_middle = this->middle();

    const uint32_t count =
      (m_settings.m_numLights < Settings<T>::MaxLights) ? m_settings.m_numLights : Settings<T>::MaxLights;

    for (uint32_t i = 0; i < count; i++) {
      const Light<T>& light  = m_settings.m_lights[i];
      const uint32_t  copies = this->copiesOf(light);
      const uint32_t  copy   = (a_sample + 7U * i) % copies;
      const uint32_t  share  = (a_samples + copies - 1U) / copies;
      const uint32_t  index  = a_sample / copies;

      // A point in the unit square: the ray's own, or the index-th of a Hammersley set of the rays sharing the copy.
      T u = a_dx;
      T v = a_dy;

      if (copies > 1U) {
        u = (T(index % share) + T(0.5)) / T(share);
        v = radicalInverse(index % share);
      }

      if (a_samples <= 1U) {
        u = T(0.5);
        v = T(0.5);
      }

      const Vec3T<T> aim    = (light.m_direction.length2() > T(0)) ? unit(light.m_direction) : -m_up;
      const uint32_t perRow = (light.m_copies > 0U) ? light.m_copies : 1U;
      const Vec3T<T> center = light.m_position + T(copy % perRow) * light.m_step + T(copy / perRow) * light.m_rowStep;

      Vec3T<T> across;
      Vec3T<T> along;

      a_lights.m_aim[i] = aim;

      if (light.m_kind == LightKind::Area) {
        this->lightAxes(aim, across, along);

        a_lights.m_at[i] = center + ((u - T(0.5)) * light.m_width) * across + ((v - T(0.5)) * light.m_height) * along;
      }
      else {
        const Vec3T<T> toward = center - a_lights.m_middle;

        lightAxes((toward.length2() > T(0)) ? unit(toward) : m_up, across, along);

        const T r   = light.m_radius * std::sqrt(u);
        const T phi = T(2) * pi<T> * v;

        a_lights.m_at[i] = center + (r * std::cos(phi)) * across + (r * std::sin(phi)) * along;
      }
    }
  }

  /**
   * @brief Whether a caustic pass would reach anything (Settings::m_caustics): a floor under a bounded shape.
   * @return Whether it would.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline bool
  causticsShown() const noexcept
  {
    return m_hasFloor && std::isfinite((m_object.m_high - m_object.m_low).length());
  }

  /**
   * @brief How many rays the caustic pass sends: Settings::m_causticRays squared from the key light and from each of
   * the lights.
   * @return The count.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline uint32_t
  causticRays() const noexcept
  {
    static_assert(Settings<T>::MaxLights < 255U,
                  "the caustic pass's ray count, at most 4096^2 per light, fits 32 bits");

    const uint32_t lights =
      (m_settings.m_numLights < Settings<T>::MaxLights) ? m_settings.m_numLights : Settings<T>::MaxLights;

    return (lights + 1U) * m_settings.m_causticRays * m_settings.m_causticRays;
  }

  /**
   * @brief Follow one ray of the caustic pass from a light through the solids that let light through, and add its
   * light to the map where it reaches the floor, if it went through one (Settings::m_caustics).
   * @details The key light's rays are parallel, over a square across the shape's bounding sphere, each turned within
   * the sun's size; a light's start on it (one of its copies, a point of its sphere's disc or of its rectangle) and go
   * out evenly over the cone around the bounding sphere, carrying its light in that direction (its spot's cone, its
   * rectangle's cosine, falling off as Light::m_intensity says). At a clear surface a ray reflects or refracts, by the
   * reflectance as a probability, and an opaque one stops it. The ray's light is what crosses a unit area square to it
   * on the key light's scale, so that the map holds irradiance as diffuse() takes it. Out of line on a device, called
   * by the pass's kernel only.
   * @param[in]     a_index Ray index, below causticRays(): the light (index / m_causticRays^2), then the ray.
   * @param[in,out] a_map   The map: RGB per cell, row by row, Settings::m_causticSize cells along each side.
   */
  EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline void
  causticRay(const uint32_t a_index, float* a_map) const noexcept
  {
    const uint32_t side   = m_settings.m_causticRays;
    const uint32_t per    = side * side;
    const uint32_t source = a_index / per;
    const uint32_t k      = a_index % per;
    const T        su     = (T(k % side) + hash01(a_index, 1U)) / T(side);
    const T        sv     = (T(k / side) + hash01(a_index, 2U)) / T(side);
    const Vec3T<T> middle = this->middle();
    const T        rho    = T(0.5) * (m_object.m_high - m_object.m_low).length();

    if (!this->causticsShown() || !(rho > T(0))) {
      return;
    }

    RayT<T>  ray{middle, m_up};
    Vec3T<T> weight = Vec3T<T>::zeros();

    if (source == 0U) {
      // The key light, over a square across the bounding sphere, each ray turned within the sun's size.
      if (m_settings.m_lightIntensity <= T(0)) {
        return;
      }

      Vec3T<T> t1;
      Vec3T<T> t2;

      lightAxes(m_baseLight, t1, t2);

      const Vec3T<T> l = unit(m_baseLight + m_settings.m_lightSize * ((hash01(a_index, 3U) - T(0.5)) * t1 +
                                                                      (hash01(a_index, 4U) - T(0.5)) * t2));

      ray    = RayT<T>{middle + (T(3) * rho) * l + (T(2) * rho) * ((su - T(0.5)) * t1 + (sv - T(0.5)) * t2), -l};
      weight = (m_settings.m_lightIntensity * T(4) * rho * rho / T(per)) * m_settings.m_lightColor;
    }
    else {
      const uint32_t i = source - 1U;

      if (i >= m_settings.m_numLights || i >= Settings<T>::MaxLights) {
        return;
      }

      const Light<T>& light = m_settings.m_lights[i];

      if (!light.m_on || light.m_intensity <= T(0)) {
        return;
      }

      // Where on the light: one of its copies, and a point of its rectangle or of its sphere's disc.
      const uint32_t copies = copiesOf(light);
      const uint32_t copy   = uint32_t(hash01(a_index, 5U) * T(copies)) % copies;
      const uint32_t perRow = (light.m_copies > 0U) ? light.m_copies : 1U;
      const Vec3T<T> center = light.m_position + T(copy % perRow) * light.m_step + T(copy / perRow) * light.m_rowStep;
      const Vec3T<T> aim    = (light.m_direction.length2() > T(0)) ? unit(light.m_direction) : -m_up;
      const T        h3     = hash01(a_index, 3U);
      const T        h4     = hash01(a_index, 4U);

      Vec3T<T> across;
      Vec3T<T> along;
      Vec3T<T> from = center;

      if (light.m_kind == LightKind::Area) {
        this->lightAxes(aim, across, along);

        from = center + ((h3 - T(0.5)) * light.m_width) * across + ((h4 - T(0.5)) * light.m_height) * along;
      }
      else {
        const Vec3T<T> toward = center - middle;

        lightAxes((toward.length2() > T(0)) ? unit(toward) : m_up, across, along);

        const T r   = light.m_radius * std::sqrt(h3);
        const T phi = T(2) * pi<T> * h4;

        from = center + (r * std::cos(phi)) * across + (r * std::sin(phi)) * along;
      }

      // Evenly over the cone around the bounding sphere, or every direction from within it.
      const Vec3T<T> axis = middle - from;
      const T        d    = axis.length();

      if (!(d > T(0))) {
        return;
      }

      const T        cosC  = (d > rho) ? std::sqrt(Math::max(T(1) - (rho * rho) / (d * d), T(0))) : T(-1);
      const T        c     = T(1) - su * (T(1) - cosC);
      const T        s     = std::sqrt(Math::max(T(1) - c * c, T(0)));
      const T        phi   = T(2) * pi<T> * sv;
      const T        omega = T(2) * pi<T> * (T(1) - cosC);
      const Vec3T<T> a     = axis / d;

      Vec3T<T> t1;
      Vec3T<T> t2;

      lightAxes(a, t1, t2);

      const Vec3T<T> out = unit(c * a + (s * std::cos(phi)) * t1 + (s * std::sin(phi)) * t2);
      const T        e   = emission(light, aim, out);

      if (e <= T(0)) {
        return;
      }

      LightSamples<T> at{};

      at.m_middle = middle;

      const T d0 = this->referenceDistance2(light, at);

      ray    = RayT<T>{from, out};
      weight = (light.m_intensity * T(copies) * d0 * omega * e / T(per)) * light.m_color;
    }

    bool     passed  = false;
    uint32_t channel = 3U;
    T        reach   = (ray.m_origin - middle).length() + T(2) * rho;

    for (uint32_t event = 0; event < 16U; event++) {
      HitT<T> hit = this->trace(ray, T(0), reach);

      for (uint32_t h = 1; h < Renderer<T>::MaxCrossings && hit.hit() && m_settings.hides(hit.m_primitive); h++) {
        hit = this->trace(ray, this->past(hit), reach);
      }

      if (hit.hit() && m_settings.hides(hit.m_primitive)) {
        hit = HitT<T>{};
      }

      const T down   = dot(ray.m_direction, m_up);
      const T tFloor = (down < T(0)) ? (m_floorLevel - dot(ray.m_origin, m_up)) / down : T(-1);

      if (tFloor > T(0) && (!hit.hit() || tFloor < hit.m_t)) {
        if (passed) {
          this->deposit(ray.at(tFloor), weight, a_map);
        }

        return;
      }

      if (!hit.hit()) {
        return;
      }

      const Finish<T> finish   = this->finishOf(hit.m_primitive);
      const T         metallic = Math::clamp(finish.m_metallic, T(0), T(1));
      const T         trans    = Math::clamp(finish.m_transmission, T(0), T(1)) * (T(1) - metallic);

      if (trans <= T(0)) {
        return;
      }

      const Vec3T<T> p        = hit.m_point;
      const Vec3T<T> n        = (hit.m_normal.length2() > T(0)) ? hit.m_normal : this->normal(p);
      const Vec3T<T> dir      = ray.m_direction;
      const bool     entering = dot(n, dir) < T(0);
      const Vec3T<T> nf       = entering ? n : -n;
      const Vec3T<T> albedo =
        (m_settings.m_colorBy == ColorBy::Primitive) ? this->keyColor(hit.m_primitive) : m_settings.m_color;

      // Tinted by the solid's color over the length inside, as physical() tints what it sees through one; a thin wall
      // tints at each surface and bends nothing, so that the light it lets through reaches the floor as its shadow's.
      const bool thin = finish.m_thin;

      if (!entering && !thin) {
        const T length = hit.m_t / (T(0.2) * m_scale);

        for (int j = 0; j < 3; j++) {
          weight[j] *= std::pow(Math::max(albedo[j], T(1e-3)), length);
        }
      }

      T ior = Math::max(finish.m_ior, T(1));

      // A dispersive solid: the ray carries one channel from there on, so that the colors part.
      if (finish.m_abbe > T(0) && !thin) {
        if (channel == 3U) {
          channel = a_index % 3U;

          for (uint32_t j = 0; j < 3U; j++) {
            weight[j] = (j == channel) ? T(3) * weight[j] : T(0);
          }
        }

        ior = Math::max(channelIndex(ior, finish.m_abbe, channel), T(1));
      }

      const T        cosI   = Math::clamp(-dot(nf, dir), T(0), T(1));
      const T        eta    = thin ? T(1) : (entering ? T(1) / ior : ior);
      const T        sin2T  = eta * eta * (T(1) - cosI * cosI);
      const Vec3T<T> mirror = dir + (T(2) * cosI) * nf;
      const bool     out    = entering || thin;

      if (sin2T >= T(1)) {
        ray = RayT<T>{p + T(4) * m_eps * nf, mirror};
      }
      else if (hash01(a_index, 20U + event) < fresnel(out ? T(1) : ior, out ? ior : T(1), cosI)) {
        ray = RayT<T>{p + T(4) * m_eps * nf, mirror};
      }
      else {
        const T cosT = std::sqrt(T(1) - sin2T);

        weight = trans * weight;

        if (thin) {
          weight = weight * thinTint(albedo);
        }

        ray    = RayT<T>{p - T(4) * m_eps * nf, unit(eta * dir + (eta * cosI - cosT) * nf)};
        passed = true;
      }

      reach = (ray.m_origin - middle).length() + T(2) * rho;

      if (Math::max(weight[0], Math::max(weight[1], weight[2])) <= T(0)) {
        return;
      }
    }
  }

  /**
   * @brief The light bent onto the floor at a point by the solids that let light through (Settings::m_caustics), as
   * irradiance on the key light's scale: the caustic map, filtered by a tent over five by five cells around the point
   * to smooth the pass's noise. Out of line on a device.
   * @param[in] a_point Point on the floor.
   * @param[in] a_map   The map.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline Vec3T<T>
  causticAt(const Vec3T<T>& a_point, const float* a_map) const noexcept
  {
    T u = T(0);
    T v = T(0);

    (void)this->causticCell(a_point, u, v);

    // Off the map (most of a floor reaching far), nothing: tested before the cell is taken as an integer.
    const T n = T(m_settings.m_causticSize);

    if (!(u > T(-3) && u < n + T(3) && v > T(-3) && v < n + T(3))) {
      return Vec3T<T>::zeros();
    }

    const int32_t ci = int32_t(std::floor(u));
    const int32_t cj = int32_t(std::floor(v));

    Vec3T<T> sum  = Vec3T<T>::zeros();
    T        norm = T(0);

    for (int32_t dj = -2; dj <= 2; dj++) {
      for (int32_t di = -2; di <= 2; di++) {
        const int32_t i = ci + di;
        const int32_t j = cj + dj;
        const T       x = std::abs(T(i) + T(0.5) - u) / T(2.5);
        const T       y = std::abs(T(j) + T(0.5) - v) / T(2.5);
        const T       w = Math::max(T(1) - x, T(0)) * Math::max(T(1) - y, T(0));

        norm += w;

        if (i < 0 || j < 0 || i >= int32_t(n) || j >= int32_t(n) || w <= T(0)) {
          continue;
        }

        const float* c = a_map + 3 * (size_t(j) * size_t(n) + size_t(i));

        sum += w * Vec3T<T>(T(c[0]), T(c[1]), T(c[2]));
      }
    }

    return (norm > T(0)) ? sum / norm : sum;
  }

  /**
   * @brief Where the next camera ray crosses the image, for a backdrop that changes across the view.
   * @param[in] a_x Across, from -width/height (left) to width/height (right).
   * @param[in] a_y Up, from -1 (bottom) to 1 (top).
   */
  EBGEOMETRY_HOST_DEVICE
  inline void
  aimAt(const T a_x, const T a_y) noexcept
  {
    m_screenX = a_x;
    m_screenY = a_y;
  }

  /**
   * @brief The color seen along one camera ray, counting what it hit.
   * @param[in]     a_origin    Where the ray starts: the eye, or a point on the plane through it for an
   * orthographic camera.
   * @param[in]     a_direction Unit direction.
   * @param[in]     a_near      How far along the ray it starts to see (the camera's near clip).
   * @param[in,out] a_result    Counts.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  shade(const Vec3T<T>& a_origin, const Vec3T<T>& a_direction, const T a_near, PixelResult& a_result) const noexcept
  {
    const RayT<T> ray{a_origin, a_direction};
    const HitT<T> hit = this->trace(ray, a_near, m_far);

    return this->shadeHit(ray, a_near, hit, a_result);
  }

  /**
   * @brief The color seen along one camera ray in ViewMode::Physical, counting what it hit: the surfaces lit by their
   * finishes, with what they reflect and refract (see physical()), and the section plane's lines and sheet over them.
   * @param[in]     a_origin    Where the ray starts: the eye, or a point on the plane through it for an
   * orthographic camera.
   * @param[in]     a_direction Unit direction.
   * @param[in]     a_near      How far along the ray it starts to see (the camera's near clip).
   * @param[in]     a_dx        Where the ray is in its pixel, across (0 to 1): a rough surface tilts what it reflects
   * and refracts by it.
   * @param[in]     a_dy        Where the ray is in its pixel, down (0 to 1).
   * @param[in]     a_channel   The color channel (0 red, 1 green, 2 blue) the ray follows through a dispersive solid,
   * or 3 to refract every channel alike.
   * @param[in,out] a_result    Counts.
   * @param[out]    a_dispersed Whether the ray went through a dispersive solid: then only a_channel of the color holds.
   * @param[in]     a_lights    Where the lights are sampled for this ray (see sampleLights()).
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  shadePhysical(const Vec3T<T>&        a_origin,
                const Vec3T<T>&        a_direction,
                const T                a_near,
                const T                a_dx,
                const T                a_dy,
                const uint32_t         a_channel,
                PixelResult&           a_result,
                bool&                  a_dispersed,
                const LightSamples<T>& a_lights) const noexcept
  {
    const RayT<T> ray{a_origin, a_direction};
    const HitT<T> hit = this->shown(ray, a_near);

    const T    down    = dot(a_direction, m_up);
    const T    tFloor  = (m_hasFloor && down < T(0)) ? (m_floorLevel - dot(a_origin, m_up)) / down : T(-1);
    const bool onFloor = tFloor > a_near && (!hit.hit() || tFloor < hit.m_t);

    if (hit.m_status == HitStatus::Unresolved) {
      a_result.m_unresolved++;
    }

    if (hit.hit() && !onFloor) {
      a_result.m_hits++;

      if (a_result.m_primitive == 0xFFFFFFFFU) {
        a_result.m_primitive = hit.m_primitive;
      }

      if (!hit.m_entering) {
        a_result.m_insideHits++;
      }
    }

    const Vec3T<T> color = this->physical(ray, a_near, hit, a_dx, a_dy, a_channel, a_dispersed, a_lights);
    const T        front = onFloor ? tFloor : (hit.hit() ? hit.m_t : m_far);

    return m_onPlane ? this->drawOnPlane(ray, a_near, front, color) : color;
  }

  /**
   * @brief What one camera ray shows in the views other than the plain shaded one (see ViewMode), with hidden
   * primitives seen through and a part's inside filled; counts what it hit.
   * @param[in]     a_origin    Where the ray starts: the eye, or a point on the plane through it for an
   * orthographic camera.
   * @param[in]     a_direction Unit direction.
   * @param[in]     a_near      How far along the ray it starts to see (the camera's near clip).
   * @param[in,out] a_result    Counts.
   * @param[in,out] a_cost      In a cost view, the time the ray's query took is added here.
   * @return Linear RGB (black in a cost view, whose color comes from the frame's costs).
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  inspect(const Vec3T<T>& a_origin,
          const Vec3T<T>& a_direction,
          const T         a_near,
          PixelResult&    a_result,
          uint64_t&       a_cost) const noexcept
  {
    const RayT<T>  ray{a_origin, a_direction};
    const ViewMode mode = m_settings.m_viewMode;

    if (mode == ViewMode::CostHit) {
      const uint64_t start = timeStamp();
      const HitT<T>  hit   = this->trace(ray, a_near, m_far);

      a_cost += timeStamp() - start;

      this->count(hit.m_status, hit.m_entering, a_result);

      if (hit.hit() && a_result.m_primitive == 0xFFFFFFFFU) {
        a_result.m_primitive = hit.m_primitive;
      }

      return Vec3T<T>::zeros();
    }

    if (mode == ViewMode::CostCrossing) {
      const uint64_t     start    = timeStamp();
      const CrossingT<T> crossing = this->crossing(ray, a_near, m_far);

      a_cost += timeStamp() - start;

      this->count(crossing.m_status, crossing.m_entering, a_result);

      return Vec3T<T>::zeros();
    }

    if (mode == ViewMode::XRay) {
      // On black, every surface the ray crosses but a hidden one glows faintly, more where it is seen edge-on, with a
      // modest highlight from the light, and lets through 1 - m_xrayOpacity of what lies behind it. The highlighted
      // primitive glows in its color; the first surface is recorded, for outlining a picked object.
      const Vec3T<T> half = unit(m_light - a_direction);

      Vec3T<T> color   = Vec3T<T>::zeros();
      T        through = T(1);
      T        t       = a_near;

      // The surfaces peeled (Settings::m_peel) do not glow.
      uint32_t peeled = 0;

      for (uint32_t k = 0; k < Renderer<T>::MaxCrossings && through > T(1e-3); k++) {
        const HitT<T> hit = this->trace(ray, t, m_far);

        if (k == 0) {
          this->count(hit.m_status, hit.m_entering, a_result);
        }

        if (!hit.hit()) {
          break;
        }

        const bool shown = !m_settings.hides(hit.m_primitive) && peeled >= m_settings.m_peel;

        peeled += m_settings.hides(hit.m_primitive) ? 0U : 1U;

        if (shown && m_settings.m_xrayColored) {
          const T        before = through;
          const Vec3T<T> own    = this->xrayColored(hit, a_direction, half, through);

          color += before * own;

          if (a_result.m_primitive == 0xFFFFFFFFU) {
            a_result.m_primitive = hit.m_primitive;
          }
        }
        else if (shown) {
          const Vec3T<T> n      = (hit.m_normal.length2() > T(0)) ? hit.m_normal : this->normal(hit.m_point);
          const T        facing = std::abs(dot(n, a_direction));
          const T        glow   = m_settings.m_xrayOpacity * (T(0.3) + T(0.7) * (T(1) - facing));
          const T shine = T(0.5) * m_settings.m_specular * std::pow(std::abs(dot(n, half)), m_settings.m_shininess);

          const bool highlighted = m_settings.isHighlighted(hit.m_primitive);

          const Vec3T<T> tint = highlighted ? T(2) * m_settings.m_highlightColor : Vec3T<T>::ones();

          if (a_result.m_primitive == 0xFFFFFFFFU) {
            a_result.m_primitive = hit.m_primitive;
          }

          color += through * (glow * tint + m_settings.m_xrayOpacity * shine * Vec3T<T>::ones());
          through *= T(1) - m_settings.m_xrayOpacity;
        }

        t = this->past(hit);
      }

      // The colored x-ray shows the backdrop through what it lets through.
      if (m_settings.m_xrayColored) {
        color += through * this->background(a_direction);
      }

      return color;
    }

    if (mode == ViewMode::Depth) {
      Vec3T<T> point;
      bool     seen = false;

      if (m_settings.hidesAny() || m_settings.m_peel > 0U) {
        bool          through = false;
        T             start   = a_near;
        const HitT<T> hit     = this->visible(ray, a_near, through, start);

        this->count(hit.m_status, hit.m_entering, a_result);

        seen  = hit.hit();
        point = hit.m_point;
      }
      else {
        const CrossingT<T> crossing = this->crossing(ray, a_near, m_far);

        this->count(crossing.m_status, crossing.m_entering, a_result);

        seen  = crossing.hit();
        point = crossing.m_point;
      }

      return seen ? this->depthColor(point) : this->background(a_direction);
    }

    // The shaded view, looking through hidden primitives and past the surfaces peeled, which are left out with what
    // lies in front of them.
    bool          through = false;
    T             start   = a_near;
    const HitT<T> hit     = this->visible(ray, a_near, through, start);

    Vec3T<T> color;

    if (through && hit.hit()) {
      // Seen through a hidden or peeled surface, a surface is shaded as one seen from outside: from inside the solid,
      // it is the inside of what was hidden.
      HitT<T> seen = hit;

      seen.m_entering = true;

      color = this->shadeHit(ray, start, seen, a_result);
    }
    else {
      color = this->shadeHit(ray, start, hit, a_result);
    }

    if (m_settings.m_volumePrimitive != Settings<T>::NoPrimitive) {
      // Opaque within about a tenth of the scene's scale.
      const T alpha = m_settings.m_volumeOpacity * (T(1) - std::exp(-T(10) / m_scale * this->partInside(ray, a_near)));

      color = (T(1) - alpha) * color + alpha * m_settings.m_volumeColor;
    }

    return color;
  }

private:
  /**
   * @brief The color seen along a camera ray where it found a crossing (or none), counting what it hit.
   * @param[in]     a_ray    The camera ray.
   * @param[in]     a_near   How far along the ray it starts to see.
   * @param[in]     a_hit    What it hit.
   * @param[in,out] a_result Counts.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  shadeHit(const RayT<T>& a_ray, const T a_near, const HitT<T>& a_hit, PixelResult& a_result) const noexcept
  {
    const Vec3T<T>& direction = a_ray.m_direction;

    if (a_hit.m_status == HitStatus::Unresolved) {
      a_result.m_unresolved++;
    }

    // Where the ray meets the floor, if it goes down towards it.
    const T down   = dot(direction, m_up);
    const T tFloor = (m_hasFloor && down < T(0)) ? (m_floorLevel - dot(a_ray.m_origin, m_up)) / down : T(-1);

    const bool onFloor = tFloor > a_near && (!a_hit.hit() || tFloor < a_hit.m_t);

    Vec3T<T> color;

    if (a_hit.hit() && !onFloor) {
      a_result.m_hits++;

      if (a_result.m_primitive == 0xFFFFFFFFU) {
        a_result.m_primitive = a_hit.m_primitive;
      }

      if (!a_hit.m_entering) {
        a_result.m_insideHits++;
      }

      // A face cut by the section plane is where the plane, not the shape, gives the value: a fill, through
      // which the shape's next surface along the ray shows. It lies on the plane: a surface inside the solid (between
      // two regions of a view of regions) has a value below the plane's near the plane too, and is no cut face.
      const Vec3T<T>& p = a_hit.m_point;
      const T         d = m_object.m_on ? m_object.plane(p) : T(0);

      if (m_object.m_on && std::abs(d) <= T(4) * m_eps && d >= m_object.shapeDistance(p)) {
        color = this->shadeCutFace(a_ray, a_hit.m_t);
      }
      else {
        color = this->shadeSurface(a_hit, direction, true);
      }
    }
    else if (onFloor) {
      color = this->shadeFloor(a_ray.at(tFloor), direction, tFloor);
    }
    else {
      color = this->background(direction);
    }

    // What the ray sees lies at the floor, at the hit, or nowhere nearer than the far end.
    const T tFront = onFloor ? tFloor : (a_hit.hit() ? a_hit.m_t : m_far);

    // The surfaces seen through in front of it, up to SeenThroughLayers of them, are drawn translucent over it, back
    // to front, and the section plane in the gap where it lies: under the surfaces in front of it, over those behind.
    if constexpr (HasSeenThrough<S, T>::value) {
      if (m_settings.m_seenThroughOpacity > T(0)) {
        Vec3T<T> shades[SeenThroughLayers];
        T        at[SeenThroughLayers];
        int      layers = 0;
        T        from   = a_near;

        while (layers < SeenThroughLayers) {
          const HitT<T> veil = m_object.seenThroughHit(a_ray, from, tFront, m_rays);

          if (!veil.hit()) {
            break;
          }

          shades[layers] = this->shadeSurface(veil, direction, true);
          at[layers]     = veil.m_t;
          from           = this->past(veil);

          layers++;
        }

        if (layers > 0) {
          const T opacity = m_settings.m_seenThroughOpacity;

          // The gaps between layers: the plane is drawn in the one it lies in. drawOnPlane() takes a plane a little
          // behind the far end too (a face in the plane); a gap ending at a layer ends that much short of it, so that a
          // plane by a layer is drawn once, under it.
          T behind = tFront;

          for (int i = layers - 1; i >= 0; i--) {
            if (m_onPlane) {
              color = this->drawOnPlane(a_ray, at[i], behind, color);
            }

            color  = opacity * shades[i] + (T(1) - opacity) * color;
            behind = at[i] - T(4) * m_eps;
          }

          return m_onPlane ? this->drawOnPlane(a_ray, a_near, behind, color) : color;
        }
      }
    }

    // The removed side drawn translucent in front of the cut (Settings::m_ghostOpacity), with the plane in its place.
    if (m_object.m_on && m_settings.m_ghostOpacity > T(0)) {
      return this->ghosted(a_ray, a_near, tFront, color);
    }

    if (m_onPlane) {
      color = this->drawOnPlane(a_ray, a_near, tFront, color);
    }

    return color;
  }

  /**
   * @brief What a camera ray sees with the side the section plane removes drawn translucent (Settings::m_ghostOpacity):
   * that side's nearest surface in front of what the cut shows, shaded over it, and the plane in the gap where it lies,
   * behind that surface or in front of it. Out of line on a device, like shadeCutFace(): a second trace of the uncut
   * shape and a third shading of a surface, which inlined would grow every render kernel, ghosting or not.
   * @param[in] a_ray    The camera ray.
   * @param[in] a_near   How far along the ray it starts to see.
   * @param[in] a_tFront Where the ray meets what the cut shows.
   * @param[in] a_color  What the cut shows there, without the plane.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline Vec3T<T>
  ghosted(const RayT<T>& a_ray, const T a_near, const T a_tFront, Vec3T<T> a_color) const noexcept
  {
    // The uncut shape's first crossing; one on the kept side is what the cut shows already.
    const HitT<T> hit = m_object.shapeHit(a_ray, a_near, a_tFront, m_rays);

    if (!hit.hit() || !(m_object.plane(hit.m_point) > T(0))) {
      return m_onPlane ? this->drawOnPlane(a_ray, a_near, a_tFront, a_color) : a_color;
    }

    if (m_onPlane) {
      a_color = this->drawOnPlane(a_ray, hit.m_t, a_tFront, a_color);
    }

    const T opacity = m_settings.m_ghostOpacity;

    a_color = opacity * this->shadeSurface(hit, a_ray.m_direction, true) + (T(1) - opacity) * a_color;

    return m_onPlane ? this->drawOnPlane(a_ray, a_near, hit.m_t - T(4) * m_eps, a_color) : a_color;
  }

  /**
   * @brief Count a camera ray's crossing (for the views that do not shade it).
   * @param[in]     a_status   What the query found.
   * @param[in]     a_entering Whether a crossing enters the solid.
   * @param[in,out] a_result   Counts.
   */
  EBGEOMETRY_HOST_DEVICE
  static inline void
  count(const HitStatus a_status, const bool a_entering, PixelResult& a_result) noexcept
  {
    if (a_status == HitStatus::Unresolved) {
      a_result.m_unresolved++;
    }
    else if (a_status == HitStatus::Hit) {
      a_result.m_hits++;

      if (!a_entering) {
        a_result.m_insideHits++;
      }
    }
  }

  /**
   * @brief The first crossing along a camera ray that is not on a hidden primitive (Settings::m_hidden), past the
   * surfaces peeled (Settings::m_peel).
   * @param[in]  a_ray     The camera ray.
   * @param[in]  a_near    Where along it to start looking.
   * @param[out] a_through Whether the ray passed through a hidden or peeled surface first.
   * @param[out] a_start   Where what the ray sees starts: past the last surface peeled, else a_near.
   * @return The crossing, or a miss.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline HitT<T>
  visible(const RayT<T>& a_ray, const T a_near, bool& a_through, T& a_start) const noexcept
  {
    T t = a_near;

    HitT<T> hit = this->trace(a_ray, t, m_far);

    uint32_t peeled = 0;

    a_start = a_near;

    for (uint32_t k = 1; k < Renderer<T>::MaxCrossings && hit.hit(); k++) {
      const bool hidden = m_settings.hides(hit.m_primitive);

      if (!hidden && peeled >= m_settings.m_peel) {
        break;
      }

      peeled += hidden ? 0U : 1U;
      a_through = true;
      t         = this->past(hit);
      a_start   = hidden ? a_start : t;
      hit       = this->trace(a_ray, t, m_far);
    }

    return hit;
  }

  /**
   * @brief How long a camera ray is inside the filled part (Settings::m_volumePrimitive), from a_near to the far
   * end, followed from crossing to crossing: a stretch inside the solid is the part's when the ray enters it through
   * the part's surface.
   * @details A part thinner than 4 tolerances along the ray can be stepped over (see castAll()), and the stretch
   * then runs on to the next crossing.
   * @param[in] a_ray  The camera ray.
   * @param[in] a_near Where along it to start.
   * @return The length.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline T
  partInside(const RayT<T>& a_ray, const T a_near) const noexcept
  {
    const uint32_t filled = m_settings.m_volumePrimitive;

    // A ray that starts inside is inside the part there.
    const Vec3T<T> start = a_ray.at(a_near);

    bool in     = m_object.signedDistance(start) < T(0);
    bool mine   = in && (filled == Settings<T>::AllPrimitives || m_object.primitiveAt(start) == filled);
    T    from   = a_near;
    T    t      = a_near;
    T    length = T(0);

    for (uint32_t k = 0; k < Renderer<T>::MaxCrossings; k++) {
      const HitT<T> hit = this->trace(a_ray, t, m_far);

      if (!hit.hit()) {
        break;
      }

      if (hit.m_entering) {
        in   = true;
        mine = filled == Settings<T>::AllPrimitives || hit.m_primitive == filled;
        from = hit.m_t;
      }
      else if (in) {
        length += mine ? hit.m_t - from : T(0);
        in = false;
      }

      t = this->past(hit);
    }

    if (in && mine) {
      length += m_far - from;
    }

    return length;
  }

  /**
   * @brief The depth view's color of a point: by its distance from the eye along the view, from the nearest to
   * the farthest corner of the shape's box (bright to dark).
   * @param[in] a_point Point.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  depthColor(const Vec3T<T>& a_point) const noexcept
  {
    T lo = Math::Limits<T>::infinity();
    T hi = -Math::Limits<T>::infinity();

    for (int corner = 0; corner < 8; corner++) {
      const Vec3T<T> c((corner & 1) ? m_boxHigh[0] : m_boxLow[0],
                       (corner & 2) ? m_boxHigh[1] : m_boxLow[1],
                       (corner & 4) ? m_boxHigh[2] : m_boxLow[2]);

      const T d = dot(c - m_eye, m_forward);

      lo = Math::min(lo, d);
      hi = Math::max(hi, d);
    }

    lo = Math::max(lo, T(0));

    if (!(std::isfinite(lo) && std::isfinite(hi) && hi > lo)) {
      lo = T(0);
      hi = m_far;
    }

    const Vec3T<T> c = ramp<T>(T(1) - (dot(a_point - m_eye, m_forward) - lo) / (hi - lo));

    // The ramp is in display colors; the pixel's gamma encoding undoes this.
    return Vec3T<T>(std::pow(c[0], T(2.2)), std::pow(c[1], T(2.2)), std::pow(c[2], T(2.2)));
  }

  /**
   * @brief The cut shape.
   */
  Sectioned<T, S> m_object;

  /**
   * @brief The settings.
   */
  const Settings<T>& m_settings;

  /**
   * @brief The eye.
   */
  Vec3T<T> m_eye;

  /**
   * @brief Unit up axis.
   */
  Vec3T<T> m_up;

  /**
   * @brief Unit direction towards the light, as set.
   */
  Vec3T<T> m_baseLight;

  /**
   * @brief Unit direction towards the light, moved a little for each ray of a pixel (see jitterLight()).
   */
  Vec3T<T> m_light;

  /**
   * @brief Unit direction towards the fill light (see Settings::m_fillIntensity and fillDirection()).
   */
  Vec3T<T> m_fill;

  /**
   * @brief Horizontal unit vectors (see Camera::horizontal()).
   */
  Vec3T<T> m_first;

  /**
   * @brief Horizontal unit vectors (see Camera::horizontal()).
   */
  Vec3T<T> m_second;

  /**
   * @brief Unit direction the camera looks in.
   */
  Vec3T<T> m_forward;

  /**
   * @brief Where the camera ray being shaded crosses the image (see aimAt()).
   */
  T m_screenX = T(0);

  /**
   * @brief See m_screenX.
   */
  T m_screenY = T(0);

  /**
   * @brief How far behind the plane through the eye orthographic rays start (0 for a perspective camera).
   */
  T m_backoff;

  /**
   * @brief The scene's length scale.
   */
  T m_scale;

  /**
   * @brief The march's tolerance, as a length.
   */
  T m_eps;

  /**
   * @brief How far camera rays march.
   */
  T m_far;

  /**
   * @brief How rays march, with the scale filled in.
   */
  RayOptions<T> m_rays;

  /**
   * @brief Whether there is a floor.
   */
  bool m_hasFloor;

  /**
   * @brief Height of the floor along the up axis.
   */
  T m_floorLevel;

  /**
   * @brief How wide a pixel is at a distance t along a camera ray: m_footprint + m_footprintPerLength t.
   */
  T m_footprint;

  /**
   * @brief See m_footprint.
   */
  T m_footprintPerLength;

  /**
   * @brief Low corner of the box the section plane's contour and sheet are drawn in.
   */
  Vec3T<T> m_boxLow;

  /**
   * @brief High corner of that box.
   */
  Vec3T<T> m_boxHigh;

  /**
   * @brief Whether to draw anything on the section plane.
   */
  bool m_onPlane;

  /**
   * @brief Whether the shape's value is a distance or a distance bound (not DistanceQuality::NotADistance): its section
   * field then changes by at most 1 per unit length, which lets the plane skip the lines' slope where no line can be.
   */
  bool m_distanceLike = false;

  /**
   * @brief The cut shape's first crossing along a ray (firstHit()).
   * @details Every ray the shader casts goes through here, out of line on a device: inlined at each of
   * its callers, the shape's whole trace was copied once per ray kind and the kernels grew too large to
   * compile.
   * @param[in] a_ray  Ray, with a unit direction.
   * @param[in] a_tMin Where along it to start looking.
   * @param[in] a_tMax How far along it to look.
   * @return The crossing, or a miss.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline HitT<T>
  trace(const RayT<T>& a_ray, const T a_tMin, const T a_tMax) const noexcept
  {
    return firstHit(m_object, a_ray, a_tMin, a_tMax, m_rays);
  }

  /**
   * @brief The cut shape's first crossing along a ray, without its normal (firstCrossing()); out of line on a
   * device, like trace().
   * @param[in] a_ray  Ray, with a unit direction.
   * @param[in] a_tMin Where along it to start looking.
   * @param[in] a_tMax How far along it to look.
   * @return The crossing, or a miss.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline CrossingT<T>
  crossing(const RayT<T>& a_ray, const T a_tMin, const T a_tMax) const noexcept
  {
    return firstCrossing(m_object, a_ray, a_tMin, a_tMax, m_rays);
  }

  /**
   * @brief Whether a ray misses the object's box (uncut: a cut only makes it smaller), padded by the tolerance, in an
   * interval from 0.
   * @details Out of line on a device: inlined into blocked(), the slab test's values add spills to every render
   * kernel, and slow a mesh tape's frames without shadows.
   * @param[in] a_ray  Ray, with a unit direction.
   * @param[in] a_tMax End of the interval.
   * @return True if it misses the box.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline bool
  missesBox(const RayT<T>& a_ray, const T a_tMax) const noexcept
  {
    const Vec3T<T> pad = m_eps * Vec3T<T>::ones();

    T t0 = T(0);
    T t1 = a_tMax;

    return !RayDetail::clip(m_object.m_low - pad, m_object.m_high + pad, a_ray, t0, t1);
  }

  /**
   * @brief The cut shape's unit normal at a point, from finite differences on a tetrahedron.
   * @param[in] a_point Point.
   * @return The normal.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  normal(const Vec3T<T>& a_point) const noexcept
  {
    const T        h = T(5e-4) * m_scale;
    const Vec3T<T> a(T(1), T(-1), T(-1));
    const Vec3T<T> b(T(-1), T(-1), T(1));
    const Vec3T<T> c(T(-1), T(1), T(-1));
    const Vec3T<T> d(T(1), T(1), T(1));

    const Vec3T<T> g = a * m_object.signedDistance(a_point + h * a) + b * m_object.signedDistance(a_point + h * b) +
                       c * m_object.signedDistance(a_point + h * c) + d * m_object.signedDistance(a_point + h * d);

    const T length = g.length();

    return (length > T(0)) ? g / length : m_up;
  }

  /**
   * @brief Where a ray goes on from past a crossing, to find the next one.
   * @details A crossing found exactly (by a ray form) is passed by a tenth of the tolerance; a marched one, placed
   * within the tolerance, by four. Four for both stepped over a surface that close behind an exact crossing: the
   * an inner region's wall just inside an outer region's end face, seen through the outer one.
   * @param[in] a_hit The crossing.
   * @return The distance along the ray.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline T
  past(const HitT<T>& a_hit) const noexcept
  {
    return a_hit.m_t + (a_hit.m_exact ? T(0.1) : T(4)) * m_eps;
  }

  /**
   * @brief Where a ray first meets a surface that is not seen through (Settings::m_hidden) in an interval.
   * @details A ray that misses the shape's box meets nothing, which one slab test says (missesBox()): most of the
   * floor's shadow and occlusion rays miss it, and a shape that tests its own box first (a mesh, at its BVH's root)
   * rejects them as cheaply, but a tape pays its interpreter's fixed cost for each, a large part of a mesh tape's
   * frame on a device. In the renderer, not in the tape: a box test in every
   * tape query costs the random rays of a query, while a frame's floor rays are coherent. With no surface seen through,
   * one crossing without its normal (firstCrossing()), which a shadow does not read: a tape's firstHit() resolves its
   * crossing a second time for the normal. Stepping past surfaces seen through is blockedPastHidden(), out of line on
   * the host: inlined into the lighting of every shaded pixel, it slows host renders of a plain float tape.
   * @param[in] a_ray  Ray, with a unit direction.
   * @param[in] a_tMax End of the interval.
   * @return The distance along the ray, or infinity if it meets none.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline T
  blocked(const RayT<T>& a_ray, const T a_tMax) const noexcept
  {
    if (this->missesBox(a_ray, a_tMax)) {
      return Math::Limits<T>::infinity();
    }

    if (m_settings.hidesAny()) {
      return this->blockedPastHidden(a_ray, a_tMax);
    }

    // A view of regions showing the whole object, uncut: its surface is the tape's, which one trace finds (the view's
    // search for each change of region asks which region a point is in, for keys a shadow does not need: shadows and
    // occlusion took most of such a frame). Not when every shape is marched (m_march), which the trace below honors and
    // the tape's ray program does not. Cut by the section plane, the same trace decides it (blockedUnderCut()).
    if constexpr (hasRegionVisibility<S>) {
      if (!m_rays.m_march && m_object.m_shape.showsWholeObject()) {
        if (!m_object.m_on) {
          const HitT<T> plain = m_object.m_shape.objectHit(a_ray, a_tMax, m_rays);

          return plain.hit() ? plain.m_t : Math::Limits<T>::infinity();
        }

        T t = T(0);

        if (this->blockedUnderCut(a_ray, a_tMax, t)) {
          return t;
        }
      }
    }

    const CrossingT<T> hit = this->crossing(a_ray, T(0), a_tMax);

    return hit.hit() ? hit.m_t : Math::Limits<T>::infinity();
  }

  /**
   * @brief Where a ray starting on the kept side of the section plane first meets the cut object, for a view of regions
   * showing the whole object (see blocked()), from one trace of the whole object, uncut.
   * @details On the kept side the cut object's surface is the object's. Where the ray leaves the kept side, the cut face
   * blocks it if the point there is inside the object. The cut's ray form asks the object's value there, a pass over
   * every region, for every shadow and occlusion ray crossing the plane within the object's box. The trace decides it
   * instead: with no crossing before the plane, the point on the plane is inside the object if the trace's next crossing
   * leaves the object, and outside if that crossing enters it, or if there is none and the ray ends outside the object's
   * box. The value is asked only where none of these decides it. Out of line on both sides, so that the lighting of a
   * frame without a section plane compiles as it does without it.
   * @param[in]  a_ray  Ray, with a unit direction.
   * @param[in]  a_tMax End of the interval, which starts at 0.
   * @param[out] a_t    Where along the ray it is blocked, or infinity.
   * @return False if the ray does not start on the kept side, or the trace did not resolve: the caller asks the cut's
   * ray form instead.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  EBGEOMETRY_HOST_NOINLINE
  bool
  blockedUnderCut(const RayT<T>& a_ray, const T a_tMax, T& a_t) const noexcept
  {
    const T start = m_object.plane(a_ray.m_origin);

    if (!(start <= T(0))) {
      return false;
    }

    // Where the ray leaves the kept side.
    const T rate = dot(a_ray.m_direction, m_object.m_normal);
    const T b    = (rate > T(0)) ? Math::min(a_tMax, -start / rate) : a_tMax;

    const HitT<T> hit = m_object.m_shape.objectHit(a_ray, a_tMax, m_rays);

    if (hit.m_status == HitStatus::Unresolved) {
      return false;
    }

    a_t = Math::Limits<T>::infinity();

    if (hit.hit() && hit.m_t <= b) {
      a_t = hit.m_t;
    }
    else if (b < a_tMax) {
      bool inside = false;

      if (hit.hit()) {
        inside = !hit.m_entering;
      }
      else {
        const Vec3T<T> end = a_ray.at(a_tMax);

        bool outsideBox = false;

        for (int k = 0; k < 3; k++) {
          outsideBox = outsideBox || end[k] < m_object.m_low[k] || end[k] > m_object.m_high[k];
        }

        inside = !outsideBox && m_object.insideAt(m_object.behind(a_ray.at(b)));
      }

      if (inside) {
        a_t = b;
      }
    }

    return true;
  }

  /**
   * @brief Where a ray first meets a surface that is not seen through in an interval, some being seen through: a
   * surface seen through casts no shadow, and the ray goes on past it, as a camera ray does.
   * @param[in] a_ray  Ray, with a unit direction.
   * @param[in] a_tMax End of the interval.
   * @return The distance along the ray, or infinity if it meets none.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_HOST_NOINLINE
  T
  blockedPastHidden(const RayT<T>& a_ray, const T a_tMax) const noexcept
  {
    HitT<T> hit = this->trace(a_ray, T(0), a_tMax);

    for (uint32_t k = 1; k < Renderer<T>::MaxCrossings && hit.hit() && m_settings.hides(hit.m_primitive); k++) {
      hit = this->trace(a_ray, this->past(hit), a_tMax);
    }

    return (hit.hit() && !m_settings.hides(hit.m_primitive)) ? hit.m_t : Math::Limits<T>::infinity();
  }

  /**
   * @brief How much light reaches a point from the light's direction: 0 in shadow, 1 in light.
   * @details One ray towards the light (firstHit()); the light moving a little between a pixel's rays
   * softens the edges. A surface seen through (Settings::m_hidden) casts no shadow.
   * @param[in] a_point  Point.
   * @param[in] a_normal Unit normal there.
   * @return The fraction of light.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline T
  shadow(const Vec3T<T>& a_point, const Vec3T<T>& a_normal) const noexcept
  {
    const Vec3T<T> origin = a_point + T(4) * m_eps * a_normal;

    return (this->blocked(RayT<T>{origin, m_light}, T(2) * m_scale) < Math::Limits<T>::infinity()) ? T(0) : T(1);
  }

  /**
   * @brief Ambient occlusion at a point: 1 in the open, less in creases and corners.
   * @param[in] a_point  Point.
   * @param[in] a_normal Unit normal there.
   * @return The occlusion factor.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline T
  occlusion(const Vec3T<T>& a_point, const Vec3T<T>& a_normal) const noexcept
  {
    // Four short rays, tilted around the normal, each darkening by up to a fifth as its blocker is near: (1 - t/reach)^2,
    // so that a blocker at the surface (a crease, a corner) darkens fully and one near the end of the reach not at all.
    // At a flat fifth for any blocker within reach, a part of a large assembly a reach away (0.07 of the scene's
    // diagonal, a meter on a jet) printed its sharp-edged shape on a thin plate beside it, which read as seeing through.
    const Vec3T<T> t1 =
      unit(cross((std::abs(a_normal[0]) < T(0.9)) ? Vec3T<T>(T(1), T(0), T(0)) : Vec3T<T>(T(0), T(1), T(0)), a_normal));
    const Vec3T<T> t2     = cross(a_normal, t1);
    const Vec3T<T> origin = a_point + T(4) * m_eps * a_normal;

    const T reach = T(0.07) * m_scale;

    T dark = T(0);

    for (int k = 0; k < 4; k++) {
      const T        a = T(0.5) * pi<T> * T(k);
      const Vec3T<T> r = unit(a_normal + T(0.8) * (std::cos(a) * t1 + std::sin(a) * t2));
      const T        t = this->blocked(RayT<T>{origin, r}, reach);

      if (t < reach) {
        const T closeness = T(1) - t / reach;

        dark += closeness * closeness;
      }
    }

    return T(1) - T(0.2) * dark;
  }

  /**
   * @brief The light a surface point with an albedo and a normal reflects towards the eye.
   * @param[in] a_point     Point.
   * @param[in] a_normal    Unit normal, towards the eye.
   * @param[in] a_direction Unit direction of the camera ray.
   * @param[in] a_albedo    Albedo.
   * @param[in] a_shade     Whether shadows and occlusion may darken it (not for a surface seen through the
   * cut face, inside the solid, where they would be everywhere).
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  light(const Vec3T<T>& a_point,
        const Vec3T<T>& a_normal,
        const Vec3T<T>& a_direction,
        const Vec3T<T>& a_albedo,
        const bool      a_shade = true) const noexcept
  {
    const Vec3T<T> half = unit(m_light - a_direction);

    const T lit  = (a_shade && m_settings.m_shadows) ? this->shadow(a_point, a_normal) : T(1);
    const T diff = Math::max(T(0), dot(a_normal, m_light)) * lit;
    const T spec = std::pow(Math::max(T(0), dot(a_normal, half)), m_settings.m_shininess) * diff;
    const T sky  = T(0.5) + T(0.5) * dot(a_normal, m_up);
    const T ao   = (a_shade && m_settings.m_occlusion) ? this->occlusion(a_point, a_normal) : T(1);
    const T fill = m_settings.m_fillIntensity * Math::max(T(0), dot(a_normal, m_fill));

    const Vec3T<T> c = a_albedo * (m_settings.m_lightIntensity * diff + m_settings.m_ambient * sky * ao + fill) +
                       m_settings.m_specular * spec * Vec3T<T>::ones();

    return Vec3T<T>(this->shoulder(c[0]), this->shoulder(c[1]), this->shoulder(c[2]));
  }

  /**
   * @brief One component of a lit surface's color, rolled off towards white above Settings::m_shoulder.
   * @details Above s = m_shoulder, c - (c - s)^2 / (4(1 - s)): the same value and slope as c at s, and 1 with slope
   * 0 at 2 - s. A quadratic, rather than an exponential or rational curve, reaches white exactly, so that a surface
   * lit far past white is white, as with the plain clip; and it costs a multiply-add. At s = 1 nothing changes, and
   * the frame's encoding clips at 1 as before.
   * @param[in] a_c The component, linear.
   * @return The component rolled off.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline T
  shoulder(const T a_c) const noexcept
  {
    const T s = m_settings.m_shoulder;

    if (a_c <= s || s >= T(1)) {
      return a_c;
    }

    if (a_c >= T(2) - s) {
      return T(1);
    }

    const T d = a_c - s;

    return a_c - d * d / (T(4) * (T(1) - s));
  }

  /**
   * @brief The direction towards the fill light: the light's mirrored left to right in the camera's frame, in front,
   * and a little below the scene's horizon.
   * @details In the camera's frame (x right, y up, z towards the viewer), a light at unit (x, y, z) gives
   * (-x, 0, 0.35): the camera's other side, and in front, so that the side the camera sees of a surface the light
   * leaves dark faces it. Its component along the scene's up axis (CameraView::m_axis) is then set to -0.2 before
   * normalizing, about 20 degrees below the horizon for the default light: below the camera's own horizon would not
   * do, since a camera pitched down sees an upward-facing floor lit from there, and the floor is to keep its
   * brightness. A camera looking straight down with the light straight ahead leaves only that component, and the fill
   * comes from straight below. Further forward (0.6 instead of 0.35) lit surfaces facing the camera as much as the
   * sides, and flattened the shading; further to the side lights less of what the camera sees.
   * @param[in] a_view  The camera's view.
   * @param[in] a_light Unit direction towards the light, in the scene.
   * @return Unit direction towards the fill light, in the scene.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline Vec3T<T>
  fillDirection(const CameraView<T>& a_view, const Vec3T<T>& a_light) noexcept
  {
    const Vec3T<T> f = -dot(a_light, a_view.m_right) * a_view.m_right - T(0.35) * a_view.m_forward;

    return unit(f - (dot(f, a_view.m_axis) + T(0.2)) * a_view.m_axis);
  }

  /**
   * @brief The color of the section plane's cut face where a camera ray meets it: the fill, and through it
   * the shape's next surface along the ray.
   * @details Out of line on a device: inlined, this second shading of a surface (and its trace) doubled what
   * the render kernels spill to local memory, for every pixel, section or no section.
   * @param[in] a_ray The camera ray.
   * @param[in] a_t   Where it meets the cut face.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline Vec3T<T>
  shadeCutFace(const RayT<T>& a_ray, const T a_t) const noexcept
  {
    const Vec3T<T> fill = this->shadeCut();

    if (m_settings.m_cutOpacity >= T(1)) {
      return fill;
    }

    const HitT<T>  behind = this->trace(a_ray, a_t + T(4) * m_eps, m_far);
    const Vec3T<T> seen =
      behind.hit() ? this->shadeSurface(behind, a_ray.m_direction, false) : this->background(a_ray.m_direction);

    return m_settings.m_cutOpacity * fill + (T(1) - m_settings.m_cutOpacity) * seen;
  }

  /**
   * @brief The fill of the section plane's cut face: colored as a surface facing along the plane's normal
   * would be, and lit by that normal a little from either side, without shadows, so that a slice reads the
   * same whichever way the light faces. Colored by primitive, it takes the cut color: inside a
   * composition the leaf that decides the value (a subtracted one, near its surface) need not be the
   * material there.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  shadeCut() const noexcept
  {
    const Vec3T<T>& n = m_object.m_normal;

    Vec3T<T> albedo = m_settings.m_color;

    if (m_settings.m_colorBy == ColorBy::Normal) {
      albedo = T(0.5) * (n + Vec3T<T>::ones());
    }
    else if (m_settings.m_colorBy == ColorBy::Primitive) {
      albedo = m_settings.m_cutColor;
    }

    return albedo * (T(0.6) + T(0.4) * std::abs(dot(n, m_light)));
  }

  /**
   * @brief The color of the shape's surface where a ray hit it.
   * @param[in] a_hit       The hit.
   * @param[in] a_direction Unit direction of the ray.
   * @param[in] a_tint      Whether a surface seen from inside the solid is tinted, and shadows and occlusion
   * darken it (not when it is seen through the cut face, which looks into the solid on purpose, and where
   * the solid around it would shadow and occlude it everywhere).
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  shadeSurface(const HitT<T>& a_hit, const Vec3T<T>& a_direction, const bool a_tint) const noexcept
  {
    const Vec3T<T>& p = a_hit.m_point;

    Vec3T<T> n = (a_hit.m_normal.length2() > T(0)) ? a_hit.m_normal : this->normal(p);

    Vec3T<T> albedo = m_settings.m_color;

    if (m_settings.m_colorBy == ColorBy::Primitive) {
      albedo = this->keyColor(a_hit.m_primitive);
    }
    else if (m_settings.m_colorBy == ColorBy::Normal) {
      albedo = T(0.5) * (n + Vec3T<T>::ones());
    }

    // Light the side that faces the eye; for a surface seen from inside that is the inner side.
    if (dot(n, a_direction) > T(0)) {
      n = -n;
    }

    // A surface with no key (a view of regions colored by group shows a surface in no group so) is never the one
    // highlighted.
    if (m_settings.isHighlighted(a_hit.m_primitive)) {
      albedo = T(0.35) * albedo + T(0.65) * m_settings.m_highlightColor;
    }

    // A surface seen from inside: from within the solid, its color grayer and darker, so that the region it
    // belongs to still shows; from outside (faces turned inside out), tinted as a defect. Where the eye is is asked
    // here, for these surfaces only: the shader is made for each pixel, so asking when it is made would cost every
    // pixel a distance.
    if (!a_hit.m_entering && a_tint) {
      if (this->eyeInside()) {
        const T gray = T(0.3) * albedo[0] + T(0.59) * albedo[1] + T(0.11) * albedo[2];

        albedo = m_settings.m_insideBrightness * (m_settings.m_insideSaturation * albedo +
                                                  (T(1) - m_settings.m_insideSaturation) * Vec3T<T>(gray, gray, gray));
      }
      else {
        albedo = T(0.25) * albedo + T(0.75) * m_settings.m_insideColor;
      }
    }

    return this->light(p, n, a_direction, albedo, a_tint);
  }

  /**
   * @brief The color of a key, colored by primitive: the settings' (m_primitiveColors), else the palette's; no key (a
   * view of regions: a surface in no surface group, a region without a material) is a neutral gray.
   * @param[in] a_key The key.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  keyColor(const uint32_t a_key) const noexcept
  {
    return (a_key < Settings<T>::PrimitiveColors && m_settings.m_primitiveColors[a_key][0] >= T(0))
             ? m_settings.m_primitiveColors[a_key]
           : (a_key == Settings<T>::NoPrimitive) ? Vec3T<T>(T(0.6), T(0.6), T(0.6))
                                                 : palette<T>(a_key);
  }

  /**
   * @brief The color of a material, for the section plane's fill: the settings' (m_materialColors), else the
   * palette's; no material is a neutral gray.
   * @param[in] a_material The material's number.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  materialColor(const uint32_t a_material) const noexcept
  {
    return (a_material < Settings<T>::PrimitiveColors && m_settings.m_materialColors[a_material][0] >= T(0))
             ? m_settings.m_materialColors[a_material]
           : (a_material == Settings<T>::NoPrimitive) ? Vec3T<T>(T(0.6), T(0.6), T(0.6))
                                                      : palette<T>(a_material);
  }

  /**
   * @brief How strongly a grid line (Settings::m_gridSpacing) covers a point of the section plane: the strongest
   * line within half its width of it, by its weight (every tenth line 1, every fifth two thirds, the others a third)
   * times m_gridOpacity; 0 off the lines and outside the shape's box.
   * @details The lines are at whole multiples of the spacing along the directions sectionAxes() gives, measured from
   * the scene's origin moved onto the plane, which along those directions is the origin itself (the move is along the
   * normal): the coordinate is the point's dot product with the direction. The shape's box is the renderer's, without
   * the margin the sheet is drawn with.
   * @param[in] a_point A point of the plane.
   * @param[in] a_width A pixel's width there.
   * @return The coverage, from 0 to m_gridOpacity.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  T
  gridAt(const Vec3T<T>& a_point, const T a_width) const noexcept
  {
    // The box: the sheet's, which is the shape's enlarged by a twentieth of its size on each side.
    const Vec3T<T> margin = (m_boxHigh - m_boxLow) * (T(0.05) / T(1.1));

    for (int k = 0; k < 3; k++) {
      if (a_point[k] < m_boxLow[k] + margin[k] || a_point[k] > m_boxHigh[k] - margin[k]) {
        return T(0);
      }
    }

    Vec3T<T> u;
    Vec3T<T> v;

    sectionAxes(m_object.m_normal, u, v);

    const T spacing = m_settings.m_gridSpacing;

    T strongest = T(0);

    for (int d = 0; d < 2; d++) {
      // The nearest line along this direction, its number, and how far the point is from it.
      const T along  = dot(a_point, (d == 0) ? u : v) / spacing;
      const T number = std::floor(along + T(0.5));
      const T off    = std::abs(along - number) * spacing;

      const bool tenth = number - T(10) * std::floor(number / T(10)) == T(0);
      const bool fifth = number - T(5) * std::floor(number / T(5)) == T(0);
      const T    grade = tenth ? T(2) : fifth ? T(1) : T(0);
      const T    half  = T(0.5) * m_settings.m_gridWidth * a_width * (T(1) + T(0.25) * grade);

      if (off < half) {
        strongest = Math::max(strongest, tenth ? T(1) : fifth ? T(2) / T(3) : T(1) / T(3));
      }
    }

    return strongest * m_settings.m_gridOpacity;
  }

  /**
   * @brief What the section plane adds where a camera ray meets it in front of what the ray sees: the
   * shape's contour, a line of constant width on screen where the shape's value is near zero, and outside
   * the shape a faint sheet. Inside the shape the plane is the cut face, already shaded.
   * @param[in] a_ray    The camera ray.
   * @param[in] a_near   Where the ray starts to see.
   * @param[in] a_tFront Where it meets what it sees.
   * @param[in] a_color What it sees.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline Vec3T<T>
  drawOnPlane(const RayT<T>& a_ray, const T a_near, const T a_tFront, const Vec3T<T>& a_color) const noexcept
  {
    const T rate = dot(a_ray.m_direction, m_object.m_normal);

    if (rate == T(0)) {
      return a_color;
    }

    const T t = -m_object.plane(a_ray.m_origin) / rate;

    if (!(t > a_near && t <= a_tFront + T(4) * m_eps)) {
      return a_color;
    }

    const Vec3T<T> p = a_ray.at(t);

    for (int k = 0; k < 3; k++) {
      if (p[k] < m_boxLow[k] || p[k] > m_boxHigh[k]) {
        return a_color;
      }
    }

    const T width = m_footprint + m_footprintPerLength * t;
    const T half  = T(0.5) * m_settings.m_contourWidth * width;

    // What is there is asked a little behind the plane, into the kept side, by the cut's own nudge (two march
    // tolerances), so that a face of the shape lying in the plane is inside the solid there. Asked further behind, a
    // surface meeting the plane at an angle had its contour moved along the plane by the depth over the angle's
    // tangent: several pixels at shallow angles. The face in the plane draws no contour all the same: its field is
    // flat along the plane, and a flat field draws no line (below).
    const Vec3T<T> q = p - m_object.m_behind * m_object.m_normal;

    // The contours and the lines of equal distance follow the shape's contour field (a region view's is zero on its
    // interfaces too); which side of the surface the point is on follows its value. A shape with a contour field of its
    // own has its value asked only where the fill or the sheet reads it: each is a pass over every region of a view of
    // regions, and with the fill covering the plane (the default) nothing reads the value.
    constexpr bool ownField = RenderDetail::HasContourSample<S, T>::value || RenderDetail::HasContourValue<S, T>::value;

    T    value = T(0);
    bool known = !ownField;

    if constexpr (!ownField) {
      value = m_object.shapeDistance(q);
    }

    const auto valueHere = [&]() noexcept {
      if (!known) {
        value = m_object.shapeDistance(q);
        known = true;
      }

      return value;
    };

    const ContourSample<T> sample = ownField ? m_object.contourDistance(q) : ContourSample<T>{value};
    // The field's slope along the plane, from steps of a pixel's width along two directions in it.
    // The field is a distance in space: where a surface meets the plane at a shallow angle it changes along the plane
    // by much less than one per unit of length, and a line drawn where it is small widened into a band. Divided by
    // the slope, it is the distance along the plane, and every line is as wide on screen however the surface meets the
    // plane. Where the field is flat along the plane (a face lying in it) no line is drawn, and elsewhere the slope is kept
    // above a floor (below).
    const Vec3T<T>& n = m_object.m_normal;
    const Vec3T<T>  a = cross(n, Vec3T<T>::unit(n.minDir(true)));
    const Vec3T<T>  u = a / a.length();
    const Vec3T<T>  v = cross(n, u);

    // Each direction takes the steeper of a step forward and one back: the field can have a kink at zero (it is zero on
    // an interface between two regions), and one step across it saw the field come back up to about where it was.
    const T    f     = sample.m_value;
    const bool lines = m_settings.m_isoSpacing > T(0) && (!sample.m_secondary || m_settings.m_isoSecondary);

    // The spacing here: doubled while lines of equal distance could lie closer than IsoGapPixels pixels. A distance
    // changes by at most 1 per unit length, so lines a spacing apart in value are at least a spacing apart on the plane,
    // which the screen shows a pixel per width, shortened by the plane's slant to the ray (at most tenfold here).
    const T gap     = T(IsoGapPixels) * width / Math::max(std::abs(rate), T(0.1));
    T       spacing = m_settings.m_isoSpacing;

    for (int k = 0; lines && k < 30 && spacing < gap; k++) {
      spacing *= T(2);
    }

    const T rest = lines ? f - spacing * std::floor(f / spacing + T(0.5)) : T(0);

    // The four steps cost four of the field's evaluations per pixel of the plane. EBGeometry's distances, and the bounds
    // it composes from them, change by at most 1 per unit length, so their slope is at most sqrt(2), and a pixel whose
    // value, and whose distance to the nearest line of equal distance, are both more than sqrt(2) line widths can have
    // no line: there the slope is not asked, and taken so small that no line is drawn. The contour is safe for any
    // bound (on its line |f| is at most the distance to the surface); a user shape that counts as a bound but changes
    // faster may lose lines of equal distance here, and should declare itself NotADistance. Measured on an assembly of 67 meshes cut by the plane: a third of the frame's time.
    const T    rootTwo = std::sqrt(T(2));
    const bool isNear =
      !m_distanceLike || std::abs(f) < rootTwo * half || (lines && std::abs(rest) < rootTwo * T(0.75) * width);

    T slope = Math::Limits<T>::min();

    if (isNear) {
      const T du = Math::max(std::abs(m_object.contourDistance(q + width * u).m_value - f),
                             std::abs(m_object.contourDistance(q - width * u).m_value - f)) /
                   width;
      const T dv = Math::max(std::abs(m_object.contourDistance(q + width * v).m_value - f),
                             std::abs(m_object.contourDistance(q - width * v).m_value - f)) /
                   width;

      const T steep = std::sqrt(du * du + dv * dv);

      // Flat along the plane (a face lying in it): no line. Otherwise the slope is kept above a floor, so that a
      // surface meeting the plane at a few degrees keeps its contour, and a ridge draws a thin one, not a blob.
      slope = (steep < T(1e-3)) ? Math::Limits<T>::min() : Math::max(steep, T(0.05));
    }

    const T field = sample.m_value / slope;

    if (std::abs(field) < half) {
      return m_settings.m_contourColor;
    }

    // The fill by what the point is in, in place of the sheet. With the removed side ghosted, only the cut is filled:
    // filled outside the shape too, the plane was a wall across the box behind the translucent side. Without the fill
    // outside (m_sectionFillOutside), too, as a CAD section.
    const bool filled = RenderDetail::HasSectionKey<S, T>::value &&
                        ((m_settings.m_ghostOpacity == T(0) && m_settings.m_sectionFillOutside) || valueHere() <= T(0));
    const T  fill  = filled ? m_settings.m_sectionFill : T(0);
    Vec3T<T> color = a_color;

    if (fill > T(0)) {
      const Vec3T<T> what =
        sample.m_secondary ? m_settings.m_fillSecondaryColor : this->materialColor(m_object.sectionKey(q));

      color = (T(1) - fill) * a_color + fill * what;
    }

    // The grid lines, under the lines of equal distance and the contour, over the fill and the sheet.
    const T grid = (m_settings.m_gridSpacing > T(0)) ? this->gridAt(p, width) : T(0);

    if (grid > T(0)) {
      color = (T(1) - grid) * color + grid * m_settings.m_gridColor;
    }

    // Lines of equal distance, every m_isoSpacing, thinner than the contour.
    const bool      onLine = lines && std::abs(rest / slope) < T(0.75) * width;
    const Vec3T<T>& line   = sample.m_secondary ? m_settings.m_isoSecondaryColor : m_settings.m_isoColor;

    // A shape without a field of its own has its value already, and tests it first, as it always has: in that order the
    // host compiler lays out the shading of every camera ray as it did.
    const bool onSheet = ownField ? (m_settings.m_sheetOpacity > T(0) && fill == T(0) && valueHere() > T(0))
                                  : (value > T(0) && m_settings.m_sheetOpacity > T(0) && fill == T(0));

    if (onSheet) {
      // The sheet's edge, a pixel and a half wide, where the plane leaves the box.
      T edge = Math::Limits<T>::infinity();

      for (int k = 0; k < 3; k++) {
        edge = Math::min(edge, Math::min(p[k] - m_boxLow[k], m_boxHigh[k] - p[k]));
      }

      const Vec3T<T>& over = (edge < T(1.5) * width) ? m_settings.m_sheetEdgeColor : m_settings.m_sheetColor;

      const T  opacity = m_settings.m_sheetOpacity;
      Vec3T<T> sheeted = (T(1) - opacity) * color + opacity * over;

      // The grid over the sheet too.
      if (grid > T(0)) {
        sheeted = (T(1) - grid) * sheeted + grid * m_settings.m_gridColor;
      }

      // A line goes over the sheet, as strongly as the sheet is clear: over a white sheet that is the line under it, as
      // drawn inside, but over a dark backdrop the sheet no longer lifts the line to the backdrop's own shade, which
      // made the lines vanish there.
      return onLine ? opacity * sheeted + (T(1) - opacity) * line : sheeted;
    }

    return onLine ? line : color;
  }

  /**
   * @brief The color of the floor where a camera ray hit it, in its style (Settings::m_floorStyle), shadowed by the
   * shape, fading into the backdrop far away.
   * @details The checker and the plain floor are shaded here, inlined into the render kernels; the other styles in
   * shadeStyledFloor(), out of line on a device. Out of line, the checker floor slows a CSG frame on a device; inlined,
   * the other styles (the grid, the shadow-only floor's second lighting, the mirror) take part in every render kernel's
   * register allocation, and the render kernels spill more.
   * @param[in] a_point     Point on the floor.
   * @param[in] a_direction Unit direction of the camera ray.
   * @param[in] a_t         Distance along the ray.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  shadeFloor(const Vec3T<T>& a_point, const Vec3T<T>& a_direction, const T a_t) const noexcept
  {
    const FloorStyle style = m_settings.m_floorStyle;

    if (style != FloorStyle::Checker && style != FloorStyle::Plain) {
      return this->shadeStyledFloor(a_point, a_direction, a_t);
    }

    const T cell  = this->floorCell();
    const T a     = std::floor(dot(a_point, m_first) / cell);
    const T b     = std::floor(dot(a_point, m_second) / cell);
    const T check = (style == FloorStyle::Plain || std::fmod(std::abs(a + b), T(2)) < T(0.5)) ? T(1) : T(0.9);

    const Vec3T<T> lit = this->light(a_point, m_up, a_direction, check * m_settings.m_floorColor);

    const T fade = this->floorFade(a_t);

    return fade * lit + (T(1) - fade) * this->background(a_direction);
  }

  /**
   * @brief The floor's color in a style other than the checker and the plain floor (see shadeFloor()).
   * @details Out of line on a device (see shadeFloor()).
   * @param[in] a_point     Point on the floor.
   * @param[in] a_direction Unit direction of the camera ray.
   * @param[in] a_t         Distance along the ray.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline Vec3T<T>
  shadeStyledFloor(const Vec3T<T>& a_point, const Vec3T<T>& a_direction, const T a_t) const noexcept
  {
    const FloorStyle style = m_settings.m_floorStyle;
    const Vec3T<T>   under = this->background(a_direction);
    const T          fade  = this->floorFade(a_t);

    // Only the shape's shadow and occlusion, as a darkening of the backdrop.
    if (style == FloorStyle::ShadowOnly) {
      const T lit  = m_settings.m_shadows ? this->shadow(a_point, m_up) : T(1);
      const T ao   = m_settings.m_occlusion ? this->occlusion(a_point, m_up) : T(1);
      const T dark = T(1) - (T(0.45) + T(0.55) * lit) * ao;

      return (T(1) - fade * dark) * under;
    }

    Vec3T<T> albedo = m_settings.m_floorColor;

    if (style == FloorStyle::Grid) {
      const T cell = this->floorCell();

      albedo = this->gridColor(
        dot(a_point, m_first) / cell, dot(a_point, m_second) / cell, (m_footprint + m_footprintPerLength * a_t) / cell);
    }

    Vec3T<T> lit = this->light(a_point, m_up, a_direction, albedo);

    if (style == FloorStyle::Mirror) {
      lit = this->mirrored(a_point, a_direction, lit, under);
    }

    return fade * lit + (T(1) - fade) * under;
  }

  /**
   * @brief The side of the floor's checker or grid cell (Settings::m_floorCellSize, or a sixth of the scene's scale).
   * @return The side.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline T
  floorCell() const noexcept
  {
    return (m_settings.m_floorCellSize > T(0)) ? m_settings.m_floorCellSize : m_scale / T(6);
  }

  /**
   * @brief How much of the floor shows at a distance along a camera ray, fading into the backdrop
   * (Settings::m_floorFade).
   * @param[in] a_t Distance along the ray.
   * @return From 1 (near) to 0.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline T
  floorFade(const T a_t) const noexcept
  {
    return std::exp(-(a_t * a_t) / (m_settings.m_floorFade * m_settings.m_floorFade * m_scale * m_scale));
  }

  /**
   * @brief The grid floor's albedo at a point: the floor's color, with its lines drawn over it about a pixel wide (the
   * heavier ones two), each kind left out where its lines would lie within a few pixels of each other.
   * @param[in] a_u     The point's coordinate along the floor's first axis, in grid cells.
   * @param[in] a_v     Along the second axis.
   * @param[in] a_pixel How wide a pixel is there, in grid cells.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  gridColor(const T a_u, const T a_v, const T a_pixel) const noexcept
  {
    // A pixel of no width (a zero footprint set by the caller) would divide zero by zero on a line.
    const T pixel = Math::max(a_pixel, Math::Limits<T>::min());
    const T nu    = std::floor(a_u + T(0.5));
    const T nv    = std::floor(a_v + T(0.5));
    const T du    = std::abs(a_u - nu);
    const T dv    = std::abs(a_v - nv);
    const T every = T(m_settings.m_floorMajorEvery);

    // Lines a cell apart are seen fully at 8 pixels apart or more, and fade out down to 4.
    const T minorSeen = Math::clamp((T(1) / pixel - T(4)) / T(4), T(0), T(1));
    const T minor     = minorSeen * Math::clamp(T(1) - Math::min(du, dv) / pixel, T(0), T(1));

    T major = T(0);

    if (every > T(0)) {
      const T majorSeen = Math::clamp((every / pixel - T(4)) / T(4), T(0), T(1));
      const T onU       = (std::fmod(std::abs(nu), every) < T(0.5)) ? du : Math::Limits<T>::infinity();
      const T onV       = (std::fmod(std::abs(nv), every) < T(0.5)) ? dv : Math::Limits<T>::infinity();

      major = majorSeen * Math::clamp(T(2) - Math::min(onU, onV) / pixel, T(0), T(1));
    }

    const T line = Math::max(T(0.6) * minor, major);

    return (T(1) - line) * m_settings.m_floorColor + line * m_settings.m_floorLineColor;
  }

  /**
   * @brief The mirror floor's color at a point: its own lit color, with the shape's reflection, or the backdrop's,
   * over it by the reflectance, rising towards the horizon (Schlick's approximation).
   * @details A reflected ray that hits nothing shows the backdrop in the reflected direction when the backdrop goes
   * by direction (a sky: its clouds are seen in the floor), and the backdrop behind the floor point (a_under) when
   * it goes by the screen (the plain color, the gradient and the vignette are images of the screen, which a
   * reflection keeps). Out of line on a device, like shadeCutFace(): its trace and second shading, inlined, would
   * take part in the register allocation of every render kernel.
   * @param[in] a_point     Point on the floor.
   * @param[in] a_direction Unit direction of the camera ray.
   * @param[in] a_lit       The floor's own lit color there.
   * @param[in] a_under     The backdrop along the camera ray.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline Vec3T<T>
  mirrored(const Vec3T<T>& a_point,
           const Vec3T<T>& a_direction,
           const Vec3T<T>& a_lit,
           const Vec3T<T>& a_under) const noexcept
  {
    const T        down = -dot(a_direction, m_up);
    const Vec3T<T> r    = a_direction + T(2) * down * m_up;
    const HitT<T>  hit  = this->trace(RayT<T>{a_point + T(4) * m_eps * m_up, r}, T(0), m_far);

    const Vec3T<T> seen =
      hit.hit() ? this->shadeSurface(hit, r, true) : (this->skyLike() ? this->background(r) : a_under);

    const T grazing = T(1) - Math::clamp(down, T(0), T(1));
    const T r0      = m_settings.m_floorReflectance;
    const T k       = r0 + (T(1) - r0) * grazing * grazing * grazing * grazing * grazing;

    return (T(1) - k) * a_lit + k * seen;
  }

  /**
   * @brief Whether the backdrop goes by the ray's direction (a sky), rather than by where the ray crosses the screen.
   * @return True for Backdrop::Sky, Clouds, Overcast and Softboxes.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline bool
  skyLike() const noexcept
  {
    const Backdrop b = m_settings.m_backdrop;

    return b == Backdrop::Sky || b == Backdrop::Clouds || b == Backdrop::Overcast || b == Backdrop::Softboxes;
  }

  /**
   * @brief A hash of a lattice point to [0, 1], for the clouds' noise.
   * @param[in] a_i First coordinate.
   * @param[in] a_j Second coordinate.
   * @return The value.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline T
  latticeValue(const int32_t a_i, const int32_t a_j) noexcept
  {
    uint32_t h = static_cast<uint32_t>(a_i) * 374761393U + static_cast<uint32_t>(a_j) * 668265263U;

    h = (h ^ (h >> 13U)) * 1274126177U;
    h = h ^ (h >> 16U);

    return T(h & 0xFFFFFFU) / T(0xFFFFFF);
  }

  /**
   * @brief Smooth value noise in the plane, from 0 to 1: the lattice's values, interpolated with a smoothstep.
   * @param[in] a_u First coordinate.
   * @param[in] a_v Second coordinate.
   * @return The value.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline T
  valueNoise(const T a_u, const T a_v) noexcept
  {
    const T       fu = std::floor(a_u);
    const T       fv = std::floor(a_v);
    const int32_t i  = static_cast<int32_t>(fu);
    const int32_t j  = static_cast<int32_t>(fv);
    const T       x  = a_u - fu;
    const T       y  = a_v - fv;
    const T       sx = x * x * (T(3) - T(2) * x);
    const T       sy = y * y * (T(3) - T(2) * y);

    const T low  = latticeValue(i, j) + sx * (latticeValue(i + 1, j) - latticeValue(i, j));
    const T high = latticeValue(i, j + 1) + sx * (latticeValue(i + 1, j + 1) - latticeValue(i, j + 1));

    return low + sy * (high - low);
  }

  /**
   * @brief Five octaves of value noise, from 0 to 1.
   * @param[in] a_u First coordinate.
   * @param[in] a_v Second coordinate.
   * @return The value.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline T
  cloudNoise(const T a_u, const T a_v) noexcept
  {
    T sum       = T(0);
    T amplitude = T(0.5);
    T u         = a_u;
    T v         = a_v;

    for (int k = 0; k < 5; k++) {
      sum += amplitude * valueNoise(u, v);

      // Each octave turned and shifted, so that the lattices' axes do not line up.
      const T ru = T(1.6) * u - T(1.2) * v;
      const T rv = T(1.2) * u + T(1.6) * v;

      u = ru + T(17.3);
      v = rv - T(9.1);

      amplitude *= T(0.5);
    }

    // The five amplitudes add up to 31/32.
    return sum / T(0.96875);
  }

  /**
   * @brief Backdrop::Clouds along a direction: the sky's gradient, with clouds on a plane high above that thin out
   * towards the horizon and are lit from the light's side, and a glow around the light.
   * @details The clouds lie on the plane at unit height above the eye, seen through a ray's direction: its coordinates
   * there are the direction's horizontal components over its elevation (plus a little, so that the horizon is
   * finite). Fixed to the scene's horizontal axes, they stay put as the camera turns.
   * @param[in] a_direction Unit direction.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  cloudySky(const Vec3T<T>& a_direction) const noexcept
  {
    const T  e   = dot(a_direction, m_up);
    const T  s   = Math::clamp(e, T(0), T(1));
    Vec3T<T> sky = (T(1) - s) * m_settings.m_skyHorizon + s * m_settings.m_skyZenith;

    if (e > T(0)) {
      const T h = T(0.9) / ((e + T(0.06)) * Math::max(m_settings.m_cloudScale, T(1e-3)));
      const T u = h * dot(a_direction, m_first);
      const T v = h * dot(a_direction, m_second);
      const T c = cloudNoise(u, v);

      // The noise above a threshold set by the cover, eased in, and faded out towards the horizon.
      const T threshold = T(1) - Math::clamp(m_settings.m_cloudCover, T(0), T(1));
      const T x         = Math::clamp((c - threshold) / T(0.25), T(0), T(1));
      const T density   = x * x * (T(3) - T(2) * x) * Math::clamp(e / T(0.12), T(0), T(1));

      // Brighter where the cloud thins towards the light, grayer where it thickens.
      const T c2   = cloudNoise(u + T(0.12) * dot(m_baseLight, m_first), v + T(0.12) * dot(m_baseLight, m_second));
      const T lit  = Math::clamp(T(0.78) + T(2.5) * (c - c2), T(0.45), T(1));
      const T gray = T(0.62) + T(0.38) * lit;

      sky = (T(1) - density) * sky + (density * gray) * Vec3T<T>(T(0.97), T(0.97), T(0.98));
    }

    // A wide, faint glow around the light and a small bright one.
    const T g    = Math::max(dot(a_direction, m_baseLight), T(0));
    const T g2   = g * g;
    const T g4   = g2 * g2;
    const T g16  = g4 * g4 * g4 * g4;
    const T sun  = (g > T(0.99)) ? std::pow(g, T(900)) : T(0); // Below, the bright glow is too faint to show.
    const T glow = T(0.25) * g16 + T(2.5) * sun;

    return sky + glow * (Vec3T<T>(T(1), T(0.93), T(0.82)) * m_settings.m_lightColor);
  }

  /**
   * @brief The first crossing along a ray that is not on a hidden primitive (Settings::m_hidden), for
   * ViewMode::Physical: a hidden surface is seen through.
   * @param[in] a_ray  Ray, with a unit direction.
   * @param[in] a_tMin Where along it to start looking.
   * @return The crossing, or a miss.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline HitT<T>
  shown(const RayT<T>& a_ray, const T a_tMin) const noexcept
  {
    HitT<T> hit = this->trace(a_ray, a_tMin, m_far);

    for (uint32_t k = 1; k < Renderer<T>::MaxCrossings && hit.hit() && m_settings.hides(hit.m_primitive); k++) {
      hit = this->trace(a_ray, this->past(hit), m_far);
    }

    return (hit.hit() && m_settings.hides(hit.m_primitive)) ? HitT<T>{} : hit;
  }

  /**
   * @brief The finish of a key (ViewMode::Physical): its own (Settings::m_finishes), when colored by primitive and it
   * has one, else Settings::m_finish.
   * @param[in] a_key The key.
   * @return The finish.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Finish<T>
  finishOf(const uint32_t a_key) const noexcept
  {
    const bool own = m_settings.m_colorBy == ColorBy::Primitive && a_key < Settings<T>::PrimitiveColors &&
                     m_settings.m_hasFinish[a_key];

    // A ghost (Settings::m_ghost): outside the focus, clear thin-walled glass, tinted by the key's color.
    if (m_settings.m_ghost && m_settings.m_focusPrimitive != Settings<T>::NoPrimitive && !m_settings.isFocused(a_key)) {
      Finish<T> ghost;

      ghost.m_metallic     = T(0);
      ghost.m_roughness    = T(0.05);
      ghost.m_transmission = T(1);
      ghost.m_ior          = T(1.5);
      ghost.m_thin         = true;

      return ghost;
    }

    return own ? m_settings.m_finishes[a_key] : m_settings.m_finish;
  }

  /**
   * @brief How much of the light reaches a point along a ray towards it (ViewMode::Physical): a transmissive solid lets
   * some through, an opaque one none, a hidden one all.
   * @details Up to eight surfaces along the ray, each by its finish's transmission and a loss at its surfaces; the
   * light is not bent: the light a clear solid focuses reaches only the floor, through the caustic map
   * (Settings::m_caustics). Out of line on a device.
   * @param[in] a_point  Point.
   * @param[in] a_normal Unit normal there, on the side the light is to reach.
   * @return The fraction of light, from 0 to 1.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline T
  physicalShadow(const Vec3T<T>& a_point, const Vec3T<T>& a_normal) const noexcept
  {
    return this->shadowTowards(a_point, a_normal, m_light, T(2) * m_scale);
  }

  /**
   * @brief How much of a light reaches a point along a direction, from up to a distance away (see physicalShadow()).
   * @details Out of line on a device, where the key light and each of the lights call it.
   * @param[in] a_point     Point.
   * @param[in] a_normal    Unit normal there, on the side the light is to reach.
   * @param[in] a_direction Unit direction towards the light.
   * @param[in] a_reach     How far the light is.
   * @param[in] a_whole     Whether a solid that lets light through casts a whole shadow, as for the floor under a
   *                        caustic map, which holds the light that comes through.
   * @return The fraction of light, from 0 to 1.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline T
  shadowTowards(const Vec3T<T>& a_point,
                const Vec3T<T>& a_normal,
                const Vec3T<T>& a_direction,
                const T         a_reach,
                const bool      a_whole = false) const noexcept
  {
    const RayT<T> ray{a_point + T(4) * m_eps * a_normal, a_direction};

    T lit = T(1);
    T t   = T(0);

    for (int k = 0; k < 8 && lit > T(1e-3); k++) {
      const HitT<T> hit = this->trace(ray, t, a_reach);

      if (!hit.hit()) {
        break;
      }

      if (!m_settings.hides(hit.m_primitive)) {
        const Finish<T> f = this->finishOf(hit.m_primitive);

        lit *= a_whole
                 ? T(0)
                 : T(0.92) * Math::clamp(f.m_transmission, T(0), T(1)) * (T(1) - Math::clamp(f.m_metallic, T(0), T(1)));
      }

      t = this->past(hit);
    }

    return lit;
  }

  /**
   * @brief What a thin wall (Finish::m_thin) lets through at one surface, of each color: halfway towards its color.
   * @param[in] a_albedo The wall's color.
   * @return The factor of each channel.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline Vec3T<T>
  thinTint(const Vec3T<T>& a_albedo) noexcept
  {
    return T(0.5) * (Vec3T<T>::ones() + a_albedo);
  }

  /**
   * @brief Schlick's approximation of the Fresnel reflectance.
   * @param[in] a_f0  Reflectance looking straight at the surface.
   * @param[in] a_cos Cosine of the angle to the normal.
   * @return The reflectance.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline Vec3T<T>
  schlick(const Vec3T<T>& a_f0, const T a_cos) noexcept
  {
    const T m  = Math::clamp(T(1) - a_cos, T(0), T(1));
    const T m5 = m * m * m * m * m;

    return a_f0 + m5 * (Vec3T<T>::ones() - a_f0);
  }

  /**
   * @brief The light's microfacet highlight (the GGX distribution with Smith's height-correlated visibility), as the
   * light a surface reflects towards the eye, on the scale of the shaded view's diffuse term.
   * @param[in] a_n     Unit normal, towards the eye.
   * @param[in] a_v     Unit direction towards the eye.
   * @param[in] a_alpha Roughness squared.
   * @param[in] a_f0    Reflectance looking straight at the surface.
   * @return Linear RGB, before shadowing.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  highlight(const Vec3T<T>& a_n, const Vec3T<T>& a_v, const T a_alpha, const Vec3T<T>& a_f0) const noexcept
  {
    T hv = T(0);

    const T m = this->microfacet(a_n, a_v, a_alpha, hv);

    return (m > T(0)) ? m * schlick(a_f0, hv) : Vec3T<T>::zeros();
  }

  /**
   * @brief The light's highlight on a transmissive dielectric (see highlight()), by the exact Fresnel reflectance.
   * @param[in] a_n     Unit normal, towards the eye.
   * @param[in] a_v     Unit direction towards the eye.
   * @param[in] a_alpha Roughness squared.
   * @param[in] a_ior   The solid's index of refraction, the eye being outside it.
   * @return Linear RGB, before shadowing.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  clearHighlight(const Vec3T<T>& a_n, const Vec3T<T>& a_v, const T a_alpha, const T a_ior) const noexcept
  {
    T hv = T(0);

    const T m = this->microfacet(a_n, a_v, a_alpha, hv);

    return (m > T(0)) ? (m * fresnel(T(1), a_ior, Math::clamp(hv, T(0), T(1)))) * Vec3T<T>::ones() : Vec3T<T>::zeros();
  }

  /**
   * @brief The exact Fresnel reflectance of unpolarized light at a surface between two indices of refraction, the mean
   * of its two polarizations; 1 past the critical angle.
   * @param[in] a_n1  The index on the side the light comes from.
   * @param[in] a_n2  The index on the other side.
   * @param[in] a_cos Cosine of the angle of incidence.
   * @return The reflectance.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline T
  fresnel(const T a_n1, const T a_n2, const T a_cos) noexcept
  {
    const T eta   = a_n1 / a_n2;
    const T sin2T = eta * eta * (T(1) - a_cos * a_cos);

    if (sin2T >= T(1)) {
      return T(1);
    }

    const T cosT = std::sqrt(T(1) - sin2T);
    const T rs   = (a_n1 * a_cos - a_n2 * cosT) / Math::max(a_n1 * a_cos + a_n2 * cosT, T(1e-12));
    const T rp   = (a_n1 * cosT - a_n2 * a_cos) / Math::max(a_n1 * cosT + a_n2 * a_cos, T(1e-12));

    return T(0.5) * (rs * rs + rp * rp);
  }

  /**
   * @brief The light's microfacet highlight before its Fresnel term (the GGX distribution with Smith's
   * height-correlated visibility), on the scale of the shaded view's diffuse term.
   * @param[in]  a_n     Unit normal, towards the eye.
   * @param[in]  a_v     Unit direction towards the eye.
   * @param[in]  a_alpha Roughness squared.
   * @param[out] a_hv    The cosine between the half vector and a_v, at which the Fresnel term is taken.
   * @return The highlight's strength, 0 where the light is behind the surface.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline T
  microfacet(const Vec3T<T>& a_n, const Vec3T<T>& a_v, const T a_alpha, T& a_hv) const noexcept
  {
    return this->microfacetFrom(a_n, a_v, a_alpha, a_hv, m_light, m_settings.m_lightIntensity);
  }

  /**
   * @brief A light's microfacet highlight before its Fresnel term, from a direction and an intensity (see
   * microfacet()).
   * @param[in]  a_n         Unit normal, towards the eye.
   * @param[in]  a_v         Unit direction towards the eye.
   * @param[in]  a_alpha     Roughness squared.
   * @param[out] a_hv        The cosine between the half vector and a_v.
   * @param[in]  a_l         Unit direction towards the light.
   * @param[in]  a_intensity The light's intensity at the point (the diffuse term's factor).
   * @return The highlight's strength, 0 where the light is behind the surface.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline T
  microfacetFrom(const Vec3T<T>& a_n,
                 const Vec3T<T>& a_v,
                 const T         a_alpha,
                 T&              a_hv,
                 const Vec3T<T>& a_l,
                 const T         a_intensity) const noexcept
  {
    const T nl = dot(a_n, a_l);
    const T nv = Math::max(dot(a_n, a_v), T(1e-4));

    if (nl <= T(0)) {
      return T(0);
    }

    const Vec3T<T> h   = unit(a_l + a_v);
    const T        nh  = Math::max(dot(a_n, h), T(0));
    const T        a2  = a_alpha * a_alpha;
    const T        dd  = nh * nh * (a2 - T(1)) + T(1);
    const T        d   = a2 / (pi<T> * dd * dd);
    const T        gv  = nl * std::sqrt(nv * nv * (T(1) - a2) + a2);
    const T        gl  = nv * std::sqrt(nl * nl * (T(1) - a2) + a2);
    const T        vis = T(0.5) / Math::max(gv + gl, T(1e-6));

    a_hv = dot(h, a_v);

    // The diffuse term is albedo times intensity times the cosine: the light's irradiance is pi times its intensity.
    return pi<T> * a_intensity * d * vis * nl;
  }

  /**
   * @brief A direction tilted by a surface's roughness, by where the ray is in its pixel, so that a pixel's rays spread
   * over a cone around it: how a rough surface blurs what it reflects or refracts.
   * @param[in] a_direction Unit direction.
   * @param[in] a_alpha     Roughness squared.
   * @param[in] a_dx        Where the ray is in its pixel, across (0 to 1).
   * @param[in] a_dy        Where the ray is in its pixel, down (0 to 1).
   * @return Unit direction.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline Vec3T<T>
  tilted(const Vec3T<T>& a_direction, const T a_alpha, const T a_dx, const T a_dy) noexcept
  {
    const Vec3T<T> t1 = unit(cross(
      (std::abs(a_direction[0]) < T(0.9)) ? Vec3T<T>(T(1), T(0), T(0)) : Vec3T<T>(T(0), T(1), T(0)), a_direction));
    const Vec3T<T> t2 = cross(a_direction, t1);

    return unit(a_direction + (T(1.5) * a_alpha) * ((a_dx - T(0.5)) * t1 + (a_dy - T(0.5)) * t2));
  }

  /**
   * @brief The index of refraction of one color channel of a dispersive solid, from its index and Abbe number (Cauchy's
   * two-term formula through the Fraunhofer d, F and C lines).
   * @param[in] a_ior     The index (at the d line).
   * @param[in] a_abbe    The Abbe number, above 0.
   * @param[in] a_channel 0 red, 1 green, 2 blue.
   * @return The channel's index.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline T
  channelIndex(const T a_ior, const T a_abbe, const uint32_t a_channel) noexcept
  {
    // 1/lambda^2 in 1/um^2: the d line (587.6 nm), and red, green and blue at 610, 550 and 465 nm; F minus C is 1.9103.
    const T d    = T(2.8962);
    const T k    = (a_channel == 0U) ? T(2.6874) : ((a_channel == 1U) ? T(3.3058) : T(4.6248));
    const T cauB = (a_ior - T(1)) / (a_abbe * T(1.9103));

    return a_ior + cauB * (k - d);
  }

  /**
   * @brief Smooth value noise in space, from 0 to 1.
   * @param[in] a_q Point.
   * @return The value.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline T
  valueNoise3(const Vec3T<T>& a_q) noexcept
  {
    const T fx = std::floor(a_q[0]);
    const T fy = std::floor(a_q[1]);
    const T fz = std::floor(a_q[2]);

    const int32_t i = static_cast<int32_t>(fx);
    const int32_t j = static_cast<int32_t>(fy);
    const int32_t k = static_cast<int32_t>(fz);

    const T x = a_q[0] - fx;
    const T y = a_q[1] - fy;
    const T z = a_q[2] - fz;

    const T sx = x * x * (T(3) - T(2) * x);
    const T sy = y * y * (T(3) - T(2) * y);
    const T sz = z * z * (T(3) - T(2) * z);

    T layer[2];

    for (int c = 0; c < 2; c++) {
      // The third lattice coordinate folded into the second with a large odd step.
      const int32_t kk = k + c;
      const T       a  = latticeValue(i, j + 7919 * kk);
      const T       b  = latticeValue(i + 1, j + 7919 * kk);
      const T       d  = latticeValue(i, j + 1 + 7919 * kk);
      const T       e  = latticeValue(i + 1, j + 1 + 7919 * kk);

      const T low  = a + sx * (b - a);
      const T high = d + sx * (e - d);

      layer[c] = low + sy * (high - low);
    }

    return layer[0] + sz * (layer[1] - layer[0]);
  }

  /**
   * @brief Four octaves of value noise in space, from 0 to 1.
   * @param[in] a_q Point.
   * @return The value.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline T
  noise3(const Vec3T<T>& a_q) noexcept
  {
    T        sum       = T(0);
    T        amplitude = T(0.5);
    Vec3T<T> q         = a_q;

    for (int k = 0; k < 4; k++) {
      sum += amplitude * valueNoise3(q);
      q = Vec3T<T>(T(1.6) * q[0] - T(1.2) * q[2] + T(5.1), T(2) * q[1] - T(3.7), T(1.2) * q[0] + T(1.6) * q[2]);
      amplitude *= T(0.5);
    }

    return sum / T(0.9375);
  }

  /**
   * @brief The floor's albedo at a point, in its style, for ViewMode::Physical (the shadow-only floor's is unused).
   * @param[in] a_point Point on the floor.
   * @param[in] a_t     Distance along the ray that met it.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  floorAlbedo(const Vec3T<T>& a_point, const T a_t) const noexcept
  {
    const FloorStyle style = m_settings.m_floorStyle;
    const T          cell  = this->floorCell();
    const T          u     = dot(a_point, m_first) / cell;
    const T          v     = dot(a_point, m_second) / cell;

    if (style == FloorStyle::Grid) {
      return this->gridColor(u, v, (m_footprint + m_footprintPerLength * a_t) / cell);
    }

    if (style == FloorStyle::Checker) {
      const T check = (std::fmod(std::abs(std::floor(u) + std::floor(v)), T(2)) < T(0.5)) ? T(1) : T(0.9);

      return check * m_settings.m_floorColor;
    }

    return m_settings.m_floorColor;
  }

  /**
   * @brief The diffuse light a surface point receives (ViewMode::Physical): from the light, through transmissive solids
   * (physicalShadow()), the sky and the fill light, times an albedo.
   * @param[in] a_point  Point.
   * @param[in] a_normal Unit normal, towards the eye.
   * @param[in] a_albedo Albedo.
   * @param[in] a_lit    The fraction of the light that reaches the point.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  diffuse(const Vec3T<T>& a_point, const Vec3T<T>& a_normal, const Vec3T<T>& a_albedo, const T a_lit) const noexcept
  {
    const T diff = Math::max(T(0), dot(a_normal, m_light)) * a_lit;
    const T sky  = T(0.5) + T(0.5) * dot(a_normal, m_up);
    const T ao   = m_settings.m_occlusion ? this->occlusion(a_point, a_normal) : T(1);
    const T fill = m_settings.m_fillIntensity * Math::max(T(0), dot(a_normal, m_fill));

    return ((m_settings.m_lightIntensity * diff) * m_settings.m_lightColor +
            (m_settings.m_ambient * sky * ao + fill) * Vec3T<T>::ones()) *
           a_albedo;
  }

  /**
   * @brief The middle of the shape's box, or a point the camera looks at for an unbounded shape: where the lights'
   * intensities are given (Light::m_intensity).
   * @return The point.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  middle() const noexcept
  {
    const bool bounded = std::isfinite(m_object.m_low[0]) && std::isfinite(m_object.m_high[0]);

    return bounded ? T(0.5) * (m_object.m_low + m_object.m_high) : m_eye + m_scale * m_forward;
  }

  /**
   * @brief How many copies a light has (Light::m_copies times Light::m_rows), at least 1.
   * @param[in] a_light The light.
   * @return The count.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline uint32_t
  copiesOf(const Light<T>& a_light) noexcept
  {
    const uint32_t copies = (a_light.m_copies > 0U) ? a_light.m_copies : 1U;
    const uint32_t rows   = (a_light.m_rows > 0U) ? a_light.m_rows : 1U;

    return copies * rows;
  }

  /**
   * @brief Where a floor point is in the caustic map (Settings::m_caustics), in cells: across and along the floor's
   * horizontal axes, from the corner of the square around the middle of the shape's box.
   * @param[in]  a_point Point on the floor.
   * @param[out] a_u     Across, in cells.
   * @param[out] a_v     Along, in cells.
   * @return The cell size.
   */
  EBGEOMETRY_HOST_DEVICE
  inline T
  causticCell(const Vec3T<T>& a_point, T& a_u, T& a_v) const noexcept
  {
    const T        n      = T(m_settings.m_causticSize);
    const T        cell   = T(2) * m_settings.m_causticExtent * m_scale / n;
    const Vec3T<T> offset = a_point - this->middle();

    a_u = dot(offset, m_first) / cell + T(0.5) * n;
    a_v = dot(offset, m_second) / cell + T(0.5) * n;

    return cell;
  }

  /**
   * @brief Add a caustic ray's light where it reaches the floor, spread over the four nearest cells, as irradiance
   * (per area of a cell); atomically on a device, where the pass's rays share one map.
   * @param[in]     a_point Where it reaches the floor.
   * @param[in]     a_flux  Its light.
   * @param[in,out] a_map   The map.
   */
  EBGEOMETRY_HOST_DEVICE
  inline void
  deposit(const Vec3T<T>& a_point, const Vec3T<T>& a_flux, float* a_map) const noexcept
  {
    T u = T(0);
    T v = T(0);

    const T       cell = this->causticCell(a_point, u, v);
    const int32_t n    = int32_t(m_settings.m_causticSize);

    // Off the map, nothing: tested before the cell is taken as an integer.
    if (!(u > T(-1) && u < T(n) + T(1) && v > T(-1) && v < T(n) + T(1))) {
      return;
    }

    const T        fu = u - T(0.5);
    const T        fv = v - T(0.5);
    const T        iu = std::floor(fu);
    const T        iv = std::floor(fv);
    const T        au = fu - iu;
    const T        av = fv - iv;
    const Vec3T<T> e  = (T(1) / (cell * cell)) * a_flux;

    for (int32_t k = 0; k < 4; k++) {
      const int32_t i = int32_t(iu) + (k & 1);
      const int32_t j = int32_t(iv) + (k >> 1);

      if (i < 0 || j < 0 || i >= n || j >= n) {
        continue;
      }

      const T w = ((k & 1) ? au : T(1) - au) * ((k >> 1) ? av : T(1) - av);

      float* c = a_map + 3 * (size_t(j) * size_t(n) + size_t(i));

      for (int32_t ch = 0; ch < 3; ch++) {
#if defined(EBGEOMETRY_DEVICE_COMPILE)
        atomicAdd(c + ch, float(w * e[ch]));
#else
        c[ch] += float(w * e[ch]);
#endif
      }
    }
  }

  /**
   * @brief A number from 0 to 1 from an index and a salt: a hash, for the caustic pass's rays.
   * @param[in] a_x    Index.
   * @param[in] a_salt Salt.
   * @return The number, in steps of 2^-24.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline T
  hash01(uint32_t a_x, const uint32_t a_salt) noexcept
  {
    a_x ^= a_salt * 0x9E3779B9U;
    a_x ^= a_x >> 16U;
    a_x *= 0x7FEB352DU;
    a_x ^= a_x >> 15U;
    a_x *= 0x846CA68BU;
    a_x ^= a_x >> 16U;

    return T(a_x >> 8U) / T(16777216);
  }

  /**
   * @brief Two unit axes square to a direction: a_across level (square to the up axis), unless the direction is along
   * the up axis, and a_along square to both. A rectangle's width and height lie along them (Light::m_width).
   * @param[in]  a_direction Unit direction.
   * @param[out] a_across    The first axis.
   * @param[out] a_along     The second axis.
   */
  EBGEOMETRY_HOST_DEVICE
  inline void
  lightAxes(const Vec3T<T>& a_direction, Vec3T<T>& a_across, Vec3T<T>& a_along) const noexcept
  {
    const Vec3T<T> side = cross(m_up, a_direction);

    a_across = (side.length2() > T(1e-8)) ? unit(side) : m_first;
    a_along  = cross(a_direction, a_across);
  }

  /**
   * @brief The van der Corput radical inverse of an index in base 2, from 0 to 1: the second coordinate of a Hammersley
   * set.
   * @param[in] a_index The index.
   * @return The value.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline T
  radicalInverse(uint32_t a_index) noexcept
  {
    a_index = (a_index << 16U) | (a_index >> 16U);
    a_index = ((a_index & 0x00FF00FFU) << 8U) | ((a_index & 0xFF00FF00U) >> 8U);
    a_index = ((a_index & 0x0F0F0F0FU) << 4U) | ((a_index & 0xF0F0F0F0U) >> 4U);
    a_index = ((a_index & 0x33333333U) << 2U) | ((a_index & 0xCCCCCCCCU) >> 2U);
    a_index = ((a_index & 0x55555555U) << 1U) | ((a_index & 0xAAAAAAAAU) >> 1U);

    return T(a_index) * T(2.3283064365386963e-10);
  }

  /**
   * @brief How strongly a light shines along a direction, from 0 to 1: a spot's cone, fading out towards its edge, and
   * a rectangle's cosine to its face; 1 for a point.
   * @param[in] a_light The light.
   * @param[in] a_aim   Its unit direction.
   * @param[in] a_out   Unit direction from the light.
   * @return The factor.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline T
  emission(const Light<T>& a_light, const Vec3T<T>& a_aim, const Vec3T<T>& a_out) noexcept
  {
    const T c = dot(a_aim, a_out);

    if (a_light.m_kind == LightKind::Area) {
      return Math::max(c, T(0));
    }

    if (a_light.m_kind == LightKind::Spot) {
      const T edge  = std::cos(a_light.m_cone * pi<T> / T(180));
      const T inner = std::cos((T(1) - Math::clamp(a_light.m_softness, T(0), T(1))) * a_light.m_cone * pi<T> / T(180));

      if (c <= edge) {
        return T(0);
      }

      if (c >= inner) {
        return T(1);
      }

      const T x = (c - edge) / (inner - edge);

      return x * x * (T(3) - T(2) * x);
    }

    return T(1);
  }

  /**
   * @brief The light the lights (Settings::m_lights) give a surface point towards the eye, in ViewMode::Physical:
   * diffuse by an albedo, and a highlight, each through what shadows it.
   * @details Each light from where it is sampled for the ray (sampleLights()): one copy of a repeated light stands for
   * all of them, so it counts as many times. Out of line on a device, where the physical view calls it at each kind of
   * surface.
   * @param[in] a_point  Point.
   * @param[in] a_normal Unit normal, towards the eye.
   * @param[in] a_v      Unit direction towards the eye.
   * @param[in] a_albedo The diffuse albedo, already weighed by what the surface reflects or lets through.
   * @param[in] a_alpha  Roughness squared.
   * @param[in] a_f0     Reflectance looking straight at the surface, for an opaque surface's highlight.
   * @param[in] a_ior    A transmissive solid's index, for its highlight by the exact Fresnel term, or 0 for a_f0's.
   * @param[in] a_shine  Whether there is a highlight.
   * @param[in] a_lights Where the lights are sampled.
   * @param[in] a_whole  Whether a solid that lets light through casts a whole shadow (see shadowTowards()).
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline Vec3T<T>
  lightsAt(const Vec3T<T>&        a_point,
           const Vec3T<T>&        a_normal,
           const Vec3T<T>&        a_v,
           const Vec3T<T>&        a_albedo,
           const T                a_alpha,
           const Vec3T<T>&        a_f0,
           const T                a_ior,
           const bool             a_shine,
           const LightSamples<T>& a_lights,
           const bool             a_whole = false) const noexcept
  {
    Vec3T<T> sum = Vec3T<T>::zeros();

    const uint32_t count =
      (m_settings.m_numLights < Settings<T>::MaxLights) ? m_settings.m_numLights : Settings<T>::MaxLights;

    for (uint32_t i = 0; i < count; i++) {
      const Light<T>& light = m_settings.m_lights[i];

      // The floor hides a light below it from everything it shades.
      if (!light.m_on || (m_hasFloor && dot(a_lights.m_at[i], m_up) < m_floorLevel)) {
        continue;
      }

      const Vec3T<T> d  = a_lights.m_at[i] - a_point;
      const T        r2 = Math::max(d.length2(), T(1e-12) * m_scale * m_scale);
      const T        r  = std::sqrt(r2);
      const Vec3T<T> l  = d / r;
      const T        nl = dot(a_normal, l);

      if (nl <= T(0)) {
        continue;
      }

      const T d0 = this->referenceDistance2(light, a_lights);
      const T e  = light.m_intensity * T(copiesOf(light)) * (d0 / r2) * emission(light, a_lights.m_aim[i], -l);

      if (e <= T(0)) {
        continue;
      }

      const T lit = m_settings.m_shadows ? this->shadowTowards(a_point, a_normal, l, r, a_whole) : T(1);

      if (lit <= T(0)) {
        continue;
      }

      Vec3T<T> c = (e * nl) * a_albedo;

      if (a_shine) {
        T       hv = T(0);
        const T m  = this->microfacetFrom(a_normal, a_v, a_alpha, hv, l, e);

        if (m > T(0)) {
          c += (a_ior > T(0)) ? (m * fresnel(T(1), a_ior, Math::clamp(hv, T(0), T(1)))) * Vec3T<T>::ones()
                              : m * schlick(a_f0, hv);
        }
      }

      sum += lit * (c * light.m_color);
    }

    return sum;
  }

  /**
   * @brief The squared distance at which a light gives its intensity (ViewMode::Physical): from its first copy to the
   * middle of the shape's box, and at least a tenth of the scene's scale, so that a light placed at the middle
   * still lights it.
   * @param[in] a_light  Light.
   * @param[in] a_lights Where the lights are sampled (the middle of the scene).
   * @return The squared distance.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline T
  referenceDistance2(const Light<T>& a_light, const LightSamples<T>& a_lights) const noexcept
  {
    return Math::max((a_light.m_position - a_lights.m_middle).length2(), T(0.01) * m_scale * m_scale);
  }

  /**
   * @brief The nearest light a ray sees within an interval, and its light (ViewMode::Physical): a sphere, or the front
   * of a rectangle, of any copy; a point is never seen.
   * @details A sphere whose light falls off as m_intensity d0^2 / r^2 has the radiance m_intensity d0^2 / (pi R^2), and
   * a rectangle facing the point, m_intensity d0^2 / (width height): what makes the light seen agree with the light
   * cast.
   * @param[in]  a_ray    Ray, with a unit direction.
   * @param[in]  a_from   Where along it to start looking.
   * @param[in]  a_until  Where to stop.
   * @param[in]  a_lights Where the lights are sampled (their directions and the middle of the scene).
   * @param[out] a_glow   The light's radiance, when one is seen.
   * @return Whether one is seen.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline bool
  seesLight(const RayT<T>& a_ray, const T a_from, const T a_until, const LightSamples<T>& a_lights, Vec3T<T>& a_glow)
    const noexcept
  {
    T    best  = a_until;
    bool found = false;

    const uint32_t count =
      (m_settings.m_numLights < Settings<T>::MaxLights) ? m_settings.m_numLights : Settings<T>::MaxLights;

    for (uint32_t i = 0; i < count; i++) {
      const Light<T>& light = m_settings.m_lights[i];
      const bool      area  = light.m_kind == LightKind::Area;

      if (!light.m_on || (area ? (light.m_width <= T(0) || light.m_height <= T(0)) : light.m_radius <= T(0))) {
        continue;
      }

      const Vec3T<T> aim    = a_lights.m_aim[i];
      const T        d0     = this->referenceDistance2(light, a_lights);
      const uint32_t copies = copiesOf(light);
      const uint32_t perRow = (light.m_copies > 0U) ? light.m_copies : 1U;

      Vec3T<T> across;
      Vec3T<T> along;

      if (area) {
        this->lightAxes(aim, across, along);
      }

      for (uint32_t k = 0; k < copies; k++) {
        const Vec3T<T> center = light.m_position + T(k % perRow) * light.m_step + T(k / perRow) * light.m_rowStep;

        T t = T(-1);

        if (area) {
          const T facing = dot(a_ray.m_direction, aim);

          if (facing < T(0)) {
            t = dot(center - a_ray.m_origin, aim) / facing;

            const Vec3T<T> q = a_ray.at(t) - center;

            t =
              (std::abs(dot(q, across)) <= T(0.5) * light.m_width && std::abs(dot(q, along)) <= T(0.5) * light.m_height)
                ? t
                : T(-1);
          }
        }
        else {
          const Vec3T<T> oc   = a_ray.m_origin - center;
          const T        b    = dot(oc, a_ray.m_direction);
          const T        disc = b * b - (oc.length2() - light.m_radius * light.m_radius);

          t = (disc >= T(0)) ? -b - std::sqrt(disc) : T(-1);
        }

        if (t > a_from && t < best) {
          const T size = area ? light.m_width * light.m_height : pi<T> * light.m_radius * light.m_radius;

          best   = t;
          found  = true;
          a_glow = (light.m_intensity * d0 / size * emission(light, aim, -a_ray.m_direction)) * light.m_color;
        }
      }
    }

    return found;
  }

  /**
   * @brief One surface of the colored x-ray (Settings::m_xrayColored): its color lit by the key light, with the
   * light's highlight and the backdrop and its softboxes mirrored by the Fresnel term of glass, the inside of a solid
   * dimmer than its outside. It covers more of what lies behind it where it is seen edge-on, and all of it for a
   * primitive in focus.
   * @details Nothing is traced: the mirrored backdrop is looked up by direction.
   * @param[in]     a_hit       The surface.
   * @param[in]     a_direction The ray's unit direction.
   * @param[in]     a_half      The unit half vector between the light and the eye.
   * @param[in,out] a_through   What the surfaces in front let through, from 1; this surface's share is taken from it.
   * @return The light it sends towards the eye, before a_through on entry.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline Vec3T<T>
  xrayColored(const HitT<T>& a_hit, const Vec3T<T>& a_direction, const Vec3T<T>& a_half, T& a_through) const noexcept
  {
    const Vec3T<T> n      = (a_hit.m_normal.length2() > T(0)) ? a_hit.m_normal : this->normal(a_hit.m_point);
    const bool     front  = dot(n, a_direction) < T(0);
    const Vec3T<T> nf     = front ? n : -n;
    const T        cosI   = Math::clamp(-dot(nf, a_direction), T(0), T(1));
    const bool     solid  = m_settings.isFocused(a_hit.m_primitive);
    const T        edge   = T(1) - cosI;
    const T        a      = Math::clamp(m_settings.m_xrayOpacity, T(0), T(1));
    const T        alpha  = solid ? T(1) : Math::clamp(a + (T(1) - a) * T(0.7) * edge * edge * edge, T(0), T(1));
    const T        diff   = T(0.45) + T(0.55) * Math::max(T(0), dot(nf, m_light));
    const T        shine  = m_settings.m_specular * std::pow(Math::max(T(0), dot(nf, a_half)), m_settings.m_shininess);
    const Vec3T<T> mirror = a_direction + (T(2) * cosI) * nf;
    const T        fr     = fresnel(T(1), T(1.5), cosI);

    Vec3T<T> albedo = m_settings.m_color;

    if (m_settings.m_colorBy == ColorBy::Primitive) {
      albedo = this->keyColor(a_hit.m_primitive);
    }
    else if (m_settings.m_colorBy == ColorBy::Normal) {
      albedo = T(0.5) * (n + Vec3T<T>::ones());
    }
    if (m_settings.isHighlighted(a_hit.m_primitive)) {
      albedo = T(0.35) * albedo + T(0.65) * m_settings.m_highlightColor;
    }

    const T        side     = front ? T(1) : T(0.55);
    const Vec3T<T> seen     = (alpha * side * diff) * albedo + shine * Vec3T<T>::ones();
    const Vec3T<T> mirrored = front ? fr * (this->background(mirror) + this->softboxLight(mirror)) : Vec3T<T>::zeros();

    a_through *= T(1) - alpha;

    return seen + mirrored;
  }

  /**
   * @brief How much of one softbox a direction sees, from 0 to 1: a rectangle on the plane one unit along its center
   * direction, with a soft rim.
   * @param[in] a_direction Unit direction.
   * @param[in] a_center    Unit direction to the softbox's center.
   * @param[in] a_across    Unit direction across it, perpendicular to a_center.
   * @param[in] a_halfWidth Half its width across, one unit away.
   * @param[in] a_halfHeight Half its height (along the cross product of a_center and a_across), one unit away.
   * @return The coverage.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline T
  softbox(const Vec3T<T>& a_direction,
          const Vec3T<T>& a_center,
          const Vec3T<T>& a_across,
          const T         a_halfWidth,
          const T         a_halfHeight) noexcept
  {
    const T z = dot(a_direction, a_center);

    if (z <= T(0)) {
      return T(0);
    }

    // Where the direction crosses the softbox's plane, in half sizes; the rim fades over the outer eighth.
    const Vec3T<T> along = cross(a_center, a_across);
    const T        u     = std::abs(dot(a_direction, a_across)) / (z * a_halfWidth);
    const T        v     = std::abs(dot(a_direction, along)) / (z * a_halfHeight);
    const T        inU   = Math::clamp((T(1) - u) * T(8), T(0), T(1));
    const T        inV   = Math::clamp((T(1) - v) * T(8), T(0), T(1));
    const T        in    = inU * inV;

    return in * in * (T(3) - T(2) * in);
  }

  /**
   * @brief The light of Backdrop::Softboxes' softboxes along a direction (Settings::m_softboxes), none under another
   * backdrop. They are placed around the key light: a large box overhead, a little towards it; a tall strip on its
   * side; a dimmer one opposite it; and a strip on the side away from the camera.
   * @details Out of line on a device, where the physical view calls it from several places.
   * @param[in] a_direction Unit direction.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline Vec3T<T>
  softboxLight(const Vec3T<T>& a_direction) const noexcept
  {
    const uint32_t count = m_settings.m_softboxes;

    if (m_settings.m_backdrop != Backdrop::Softboxes || count == 0U) {
      return Vec3T<T>::zeros();
    }

    // The key's direction along the floor, or towards the camera when the key is straight overhead.
    Vec3T<T> key = m_baseLight - dot(m_baseLight, m_up) * m_up;

    if (key.length2() < T(1e-6)) {
      key = dot(m_forward, m_up) * m_up - m_forward;
    }
    if (key.length2() < T(1e-6)) {
      key = m_first;
    }

    key = unit(key);

    Vec3T<T> side = cross(m_up, key);

    side = (dot(side, m_forward) < T(0)) ? -side : side;

    // Each softbox by its center, the direction across it, its half sizes and its strength.
    const Vec3T<T> overhead = unit(m_up + T(0.2) * key);
    const Vec3T<T> strip    = unit(key + T(0.25) * m_up);
    const Vec3T<T> rim      = unit(T(0.2) * m_up - key);
    const Vec3T<T> back     = unit(side + T(0.2) * m_up);

    T seen = softbox(a_direction, overhead, side, T(0.7), T(0.7));

    if (count > 1U) {
      seen += softbox(a_direction, strip, unit(cross(m_up, strip)), T(0.12), T(0.55));
    }
    if (count > 2U) {
      seen += T(0.6) * softbox(a_direction, rim, unit(cross(m_up, rim)), T(0.10), T(0.55));
    }
    if (count > 3U) {
      seen += T(0.5) * softbox(a_direction, back, unit(cross(m_up, back)), T(0.10), T(0.55));
    }

    return (m_settings.m_softboxIntensity * seen) * Vec3T<T>::ones();
  }

  /**
   * @brief What a ray sees beyond the last surface the physical view follows it to: the nearest light it meets above
   * the floor, or the backdrop with its softboxes (softboxLight()).
   * @param[in] a_origin    Where the ray starts.
   * @param[in] a_direction Unit direction.
   * @param[in] a_lights    Where the lights are sampled.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  beyond(const Vec3T<T>& a_origin, const Vec3T<T>& a_direction, const LightSamples<T>& a_lights) const noexcept
  {
    Vec3T<T> glow = Vec3T<T>::zeros();

    // The floor hides what is below it.
    const T down   = dot(a_direction, m_up);
    const T tFloor = (m_hasFloor && down < T(0)) ? (m_floorLevel - dot(a_origin, m_up)) / down : T(-1);
    const T until  = (tFloor > T(0)) ? tFloor : Math::Limits<T>::infinity();

    if (m_settings.m_numLights > 0U && this->seesLight(RayT<T>{a_origin, a_direction}, T(0), until, a_lights, glow)) {
      return glow;
    }

    return this->background(a_direction) + this->softboxLight(a_direction);
  }

  /**
   * @brief The color seen along a camera ray in ViewMode::Physical: the surface it hits lit by the light, the sky and
   * the fill light by its finish, and what it reflects and refracts, followed up to Settings::m_bounces times.
   * @details A loop, not a recursion, since device code has none: at each surface the ray goes on along one direction,
   * the refracted one through a transmissive solid (whose reflection then sees the backdrop only) and the reflected one
   * otherwise, carrying the weight of what it will see. A rough surface tilts what it reflects or refracts by where the
   * ray is in its pixel, so that a pixel's rays blur it. Leaving a transmissive solid tints the ray by its color over
   * the distance travelled inside, a fifth of the scene's scale giving the color itself: the length of the segment
   * that ends there, which is the length inside when the segment began at the solid's surface (the eye inside the
   * solid, or a hidden surface skipped on the way in, makes it longer). A cut face (the section plane)
   * is opaque, in the cut color, with its key's finish. Called only by PhysicalQuery's kernel, and out of line on a
   * device, so that the other views' kernels hold none of it.
   * @param[in]  a_ray       The camera ray.
   * @param[in]  a_near      How far along it seeing starts.
   * @param[in]  a_hit       What it hit.
   * @param[in]  a_dx        Where the ray is in its pixel, across (0 to 1).
   * @param[in]  a_dy        Where the ray is in its pixel, down (0 to 1).
   * @param[in]  a_channel   The channel followed through a dispersive solid, or 3 for none.
   * @param[out] a_dispersed Whether the ray went through a dispersive solid.
   * @param[in]  a_lights    Where the lights are sampled for this ray (see sampleLights()).
   * @return Linear RGB, exposed and tone mapped (see toneMapped()).
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline Vec3T<T>
  physical(const RayT<T>&         a_ray,
           const T                a_near,
           const HitT<T>&         a_hit,
           const T                a_dx,
           const T                a_dy,
           const uint32_t         a_channel,
           bool&                  a_dispersed,
           const LightSamples<T>& a_lights) const noexcept
  {
    RayT<T>  ray    = a_ray;
    HitT<T>  hit    = a_hit;
    T        seeing = a_near;
    Vec3T<T> color  = Vec3T<T>::zeros();
    Vec3T<T> weight = Vec3T<T>::ones();
    T        before = T(0);

    // The ray's place among the rays of its pixel that took the same path so far, and how many they are.
    T path  = a_lights.m_path;
    T paths = T(a_lights.m_paths);

    // Whether the ray has met the shape: the lights are seen only after it has, in the shape's reflections and
    // refractions, not by the camera itself nor in the floor, as a studio's lights are out of shot.
    bool       touched = false;
    const bool lights  = m_settings.m_numLights > 0U;

    a_dispersed = false;

    // At most MaxBounces, so that a scene of mirrors facing each other ends. Compared by value: a static member bound to
    // a reference (Math::min) is undefined in device code.
    constexpr uint32_t cap     = Settings<T>::MaxBounces;
    const uint32_t     bounces = (m_settings.m_bounces < cap) ? m_settings.m_bounces : cap;

    for (uint32_t bounce = 0; bounce <= bounces; bounce++) {
      const Vec3T<T> dir    = ray.m_direction;
      const T        down   = dot(dir, m_up);
      const T        tFloor = (m_hasFloor && down < T(0)) ? (m_floorLevel - dot(ray.m_origin, m_up)) / down : T(-1);
      const bool     floor  = tFloor > seeing && (!hit.hit() || tFloor < hit.m_t);
      const bool     last   = bounce == bounces;

      if (lights && touched) {
        const T  until = floor ? tFloor : (hit.hit() ? hit.m_t : Math::Limits<T>::infinity());
        Vec3T<T> glow  = Vec3T<T>::zeros();

        if (this->seesLight(ray, seeing, until, a_lights, glow)) {
          color += weight * glow;

          break;
        }
      }

      // The backdrop, and once the ray has met the shape, the softboxes (out of shot, like the lights).
      if (!hit.hit() && !floor) {
        color += weight * (touched ? this->background(dir) + this->softboxLight(dir) : this->background(dir));

        break;
      }

      if (floor) {
        // The floor fades, and its lines are drawn as wide, by the distance along the path from the eye. Under a
        // caustic map, the light that comes through a clear solid is the map's (a floor showing only the shadow takes
        // none).
        const bool     caustic = a_lights.m_caustics != nullptr && m_settings.m_floorStyle != FloorStyle::ShadowOnly;
        const Vec3T<T> p       = ray.at(tFloor);
        const Vec3T<T> under   = this->background(dir);
        const T        fade    = this->floorFade(before + tFloor);
        const T lit = m_settings.m_shadows ? this->shadowTowards(p, m_up, m_light, T(2) * m_scale, caustic) : T(1);

        if (m_settings.m_floorStyle == FloorStyle::ShadowOnly) {
          const T ao   = m_settings.m_occlusion ? this->occlusion(p, m_up) : T(1);
          const T dark = T(1) - (T(0.45) + T(0.55) * lit) * ao;

          color += weight * ((T(1) - fade * dark) * under);

          break;
        }

        const Vec3T<T> albedo = this->floorAlbedo(p, before + tFloor);
        Vec3T<T>       own    = this->diffuse(p, m_up, albedo, lit);

        if (lights) {
          own += this->lightsAt(p, m_up, -dir, albedo, T(1), Vec3T<T>::zeros(), T(0), false, a_lights, caustic);
        }

        if (caustic) {
          own += this->causticAt(p, a_lights.m_caustics) * albedo;
        }

        if (m_settings.m_floorStyle != FloorStyle::Mirror || last) {
          color += weight * (fade * own + (T(1) - fade) * under);

          break;
        }

        // The mirror floor: its own color, and what it reflects by Schlick's term, faded into the backdrop far away.
        const T cosV = Math::clamp(-down, T(0), T(1));
        const T r0   = m_settings.m_floorReflectance;
        const T m    = T(1) - cosV;
        const T k    = r0 + (T(1) - r0) * m * m * m * m * m;

        color += weight * ((T(1) - fade) * under + (fade * (T(1) - k)) * own);
        weight = (fade * k) * weight;
        ray    = RayT<T>{p + T(4) * m_eps * m_up, dir + (T(2) * cosV) * m_up};
        seeing = T(0);
        hit    = this->shown(ray, T(0));
        before += tFloor;

        continue;
      }

      const Vec3T<T> p = hit.m_point;
      const Vec3T<T> v = -dir;

      touched = true;

      Vec3T<T>  n      = (hit.m_normal.length2() > T(0)) ? hit.m_normal : this->normal(p);
      Finish<T> finish = this->finishOf(hit.m_primitive);
      Vec3T<T>  albedo = m_settings.m_color;

      if (m_settings.m_colorBy == ColorBy::Primitive) {
        albedo = this->keyColor(hit.m_primitive);
      }
      else if (m_settings.m_colorBy == ColorBy::Normal) {
        albedo = T(0.5) * (n + Vec3T<T>::ones());
      }

      // A cut face (see shadeHit()): opaque, square to the plane, in the cut color.
      if (m_object.m_on) {
        const T d = m_object.plane(p);

        if (std::abs(d) <= T(4) * m_eps && d >= m_object.shapeDistance(p)) {
          n                     = m_object.m_normal;
          finish.m_transmission = T(0);
          albedo                = (m_settings.m_colorBy == ColorBy::Primitive) ? m_settings.m_cutColor
                                  : (m_settings.m_colorBy == ColorBy::Normal)  ? T(0.5) * (n + Vec3T<T>::ones())
                                                                               : albedo;
        }
      }

      if (m_settings.isHighlighted(hit.m_primitive)) {
        albedo = T(0.35) * albedo + T(0.65) * m_settings.m_highlightColor;
      }

      const bool entering = dot(n, dir) < T(0);
      const T    metallic = Math::clamp(finish.m_metallic, T(0), T(1));
      const T    trans    = Math::clamp(finish.m_transmission, T(0), T(1)) * (T(1) - metallic);

      Vec3T<T> nf    = entering ? n : -n;
      T        rough = Math::clamp(finish.m_roughness, T(0), T(1));

      // Wear, on an opaque surface: a solid noise texture that roughens and darkens it in patches, with a fine grain,
      // and dents its normal a little.
      const T wear = Math::clamp(finish.m_wear, T(0), T(1));

      if (wear > T(0) && trans <= T(0)) {
        const Vec3T<T> q    = p / (T(0.01) * m_scale);
        const T        w    = noise3(q);
        const T        g    = valueNoise3(T(9) * q);
        const T        dark = Math::clamp((w - T(0.55)) / T(0.25), T(0), T(1));

        rough  = Math::clamp(rough + wear * (T(0.45) * (w - T(0.35)) + T(0.2) * (g - T(0.5))), T(0.02), T(1));
        albedo = (T(1) - wear * T(0.45) * dark * dark) * albedo;

        const T        e = T(0.35);
        const Vec3T<T> slope(noise3(q + Vec3T<T>(e, T(0), T(0))) - w,
                             noise3(q + Vec3T<T>(T(0), e, T(0))) - w,
                             noise3(q + Vec3T<T>(T(0), T(0), e)) - w);

        nf = unit(nf - (wear * T(0.12)) * (slope - dot(slope, nf) * nf));
      }

      // Brushing, on an opaque surface: fine streaks along the up axis, in the roughness and a little in the color.
      const T brush = Math::clamp(finish.m_brush, T(0), T(1));

      if (brush > T(0) && trans <= T(0)) {
        const T        k = T(1) / (T(0.0015) * m_scale);
        const Vec3T<T> q(k * dot(p, m_first), T(0.02) * k * dot(p, m_up), k * dot(p, m_second));
        const T        streak = T(0.6) * valueNoise3(q) + T(0.4) * valueNoise3(T(3.1) * q);

        rough  = Math::clamp(rough + brush * T(0.18) * (streak - T(0.5)), T(0.02), T(1));
        albedo = (T(1) + brush * T(0.16) * (streak - T(0.5))) * albedo;
      }

      const T cosI  = Math::clamp(dot(nf, v), T(0), T(1));
      const T alpha = Math::max(rough * rough, T(2e-3));

      // A thin wall (Finish::m_thin) tints at each surface instead, and bends nothing.
      const bool thin = finish.m_thin;

      if (!entering && trans > T(0) && !thin) {
        const T length = hit.m_t / (T(0.2) * m_scale);

        for (int c = 0; c < 3; c++) {
          weight[c] *= std::pow(Math::max(albedo[c], T(1e-3)), length);
        }
      }

      if (trans > T(0)) {
        // A dielectric that lets light through: refract, or reflect all of it past the critical angle. A thin wall
        // reflects as a surface of its index seen from outside, on either side, and lets the rest through unbent.
        T ior = Math::max(finish.m_ior, T(1));

        if (finish.m_abbe > T(0) && a_channel < 3U && !thin) {
          ior         = Math::max(channelIndex(ior, finish.m_abbe, a_channel), T(1));
          a_dispersed = true;
        }

        const T    eta   = thin ? T(1) : (entering ? T(1) / ior : ior);
        const T    sin2T = eta * eta * (T(1) - cosI * cosI);
        const T    cosT  = std::sqrt(Math::max(T(1) - sin2T, T(0)));
        const bool total = sin2T >= T(1);

        // The exact Fresnel reflectance: Schlick's approximation reflects at grazing angles even between equal
        // indices, where nothing is reflected.
        const T fr = total ? T(1) : fresnel((entering || thin) ? T(1) : ior, (entering || thin) ? ior : T(1), cosI);

        const Vec3T<T> mirror = dir + (T(2) * cosI) * nf;

        if (entering) {
          const T lit = m_settings.m_shadows ? this->physicalShadow(p, nf) : T(1);

          color += weight * (lit * this->clearHighlight(nf, v, alpha, ior) * m_settings.m_lightColor);

          if (lights) {
            color +=
              weight * this->lightsAt(p, nf, v, Vec3T<T>::zeros(), alpha, Vec3T<T>::zeros(), ior, true, a_lights);
          }
        }

        if (total) {
          if (last) {
            color += weight * this->beyond(p + T(4) * m_eps * nf, mirror, a_lights);

            break;
          }

          ray = RayT<T>{p + T(4) * m_eps * nf, mirror};
        }
        else {
          // Traced, before the last bounce, the ray follows the reflection or the refraction, a share of the rays
          // that came this way reflecting, each path's weight divided by its share; otherwise the reflection sees
          // what is beyond. The share is the reflectance kept between a quarter and three quarters, so that a faint
          // reflection (a glass's few percent) is not left to one ray in many, and a whole number of those rays: the
          // rays are spread evenly over [0, 1) by place (LightSamples::m_path), so exactly that many lie below it,
          // and the pixel adds up to what the surface reflects and refracts without the noise of the weights. Each
          // side's rays, their places stretched back over [0, 1), are spread evenly again for the next choice.
          const bool traced = m_settings.m_tracedGlass && !last;

          T share = Math::clamp(fr, T(0.25), T(0.75));

          if (traced && paths >= T(2)) {
            const T least = std::ceil(T(0.25) * paths);

            share = Math::clamp(std::round(paths * fr), least, paths - least) / paths;
          }

          const bool reflect = traced && path < share;

          if (traced) {
            path  = reflect ? path / share : (path - share) / (T(1) - share);
            paths = std::round(paths * (reflect ? share : T(1) - share));
          }

          if (!traced) {
            color += weight * fr * this->beyond(p + T(4) * m_eps * nf, mirror, a_lights);
          }

          // What is not reflected: the opaque part lit as a diffuse surface, the rest goes through.
          if (trans < T(1)) {
            const T        lit  = m_settings.m_shadows ? this->physicalShadow(p, nf) : T(1);
            const Vec3T<T> part = ((T(1) - fr) * (T(1) - trans)) * albedo;

            color += weight * this->diffuse(p, nf, part, lit);

            if (lights) {
              color += weight * this->lightsAt(p, nf, v, part, alpha, Vec3T<T>::zeros(), T(0), false, a_lights);
            }
          }

          if (reflect) {
            weight = (fr / share) * weight;
            ray    = RayT<T>{p + T(4) * m_eps * nf, mirror};
          }
          else {
            weight = ((traced ? (T(1) - fr) / (T(1) - share) : T(1) - fr) * trans) * weight;

            if (thin) {
              weight = weight * thinTint(albedo);
            }

            const Vec3T<T> through = unit(eta * dir + (eta * cosI - cosT) * nf);
            const Vec3T<T> blurred = tilted(through, rough * rough, a_dx, a_dy);
            const Vec3T<T> onward  = (dot(blurred, nf) < T(0)) ? blurred : through;

            // The last bounce: what goes through sees the backdrop beyond, or a light.
            if (last) {
              color += weight * this->beyond(p - T(4) * m_eps * nf, onward, a_lights);

              break;
            }

            ray = RayT<T>{p - T(4) * m_eps * nf, onward};
          }
        }
      }
      else {
        // An opaque surface: diffuse (none for a metal), the light's highlight, and its reflection followed.
        const Vec3T<T> f0  = (T(1) - metallic) * T(0.04) * Vec3T<T>::ones() + metallic * albedo;
        const Vec3T<T> fr  = schlick(f0, cosI);
        const T        lit = m_settings.m_shadows ? this->physicalShadow(p, nf) : T(1);

        // Rough surfaces reflect less at grazing angles than Schlick's term gives for a mirror.
        const Vec3T<T> kS   = (T(1) - T(0.7) * rough * rough) * fr;
        const T        most = Math::max(fr[0], Math::max(fr[1], fr[2]));

        const Vec3T<T> part = ((T(1) - metallic) * (T(1) - most)) * albedo;

        if (metallic < T(1)) {
          color += weight * this->diffuse(p, nf, part, lit);
        }

        color += weight * (lit * this->highlight(nf, v, alpha, f0) * m_settings.m_lightColor);

        if (lights) {
          color += weight * this->lightsAt(p, nf, v, part, alpha, f0, T(0), true, a_lights);
        }

        // The reflection, tilted by roughness over the pixel's rays, kept above the surface.
        const Vec3T<T> mirror = dir + (T(2) * cosI) * nf;
        const Vec3T<T> bent   = tilted(mirror, rough * rough, a_dx, a_dy);
        const Vec3T<T> out    = (dot(bent, nf) > T(0)) ? bent : mirror;

        if (last) {
          color += weight * kS * this->beyond(p + T(4) * m_eps * nf, out, a_lights);

          break;
        }

        weight = weight * kS;
        ray    = RayT<T>{p + T(4) * m_eps * nf, out};
      }

      if (Math::max(weight[0], Math::max(weight[1], weight[2])) < T(2e-3)) {
        break;
      }

      before += hit.m_t;
      seeing = T(0);
      hit    = this->shown(ray, T(0));
    }

    return this->toneMapped(color);
  }

  /**
   * @brief The light a camera ray brought back in ViewMode::Physical, exposed (Settings::m_exposure) and tone mapped
   * (Settings::m_toneMap) onto 0 to 1.
   * @details The filmic curve is Narkowicz's fit of the ACES reference rendering transform, x(2.51x + 0.03) / (x(2.43x
   * + 0.59) + 0.14), clamped to 0 to 1: a rational function, so it costs a few multiply-adds and one division per
   * component. The exposure scales by an exact 1 at 0 stops, so the default settings give the shoulder's image as it
   * was without an exposure.
   * @param[in] a_color Linear RGB, as computed.
   * @return Linear RGB from 0 to 1 (up to the shoulder's own range).
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline Vec3T<T>
  toneMapped(const Vec3T<T>& a_color) const noexcept
  {
    const Vec3T<T> c = std::exp2(m_settings.m_exposure) * a_color;

    if (m_settings.m_toneMap == ToneMap::Filmic) {
      Vec3T<T> out;

      for (int k = 0; k < 3; k++) {
        const T x = Math::max(c[k], T(0));

        out[k] = Math::clamp((x * (T(2.51) * x + T(0.03))) / (x * (T(2.43) * x + T(0.59)) + T(0.14)), T(0), T(1));
      }

      return out;
    }

    return Vec3T<T>(this->shoulder(c[0]), this->shoulder(c[1]), this->shoulder(c[2]));
  }

  /**
   * @brief The backdrop along a ray that hits nothing (Settings::m_backdrop): by the ray's direction (the sky), or by
   * where it crosses the image (see aimAt()).
   * @details Out of line on a device, where its callers (a miss, the floor's fade, what the cut face shows through, the
   * depth view) would each hold a copy of every backdrop.
   * @param[in] a_direction Unit direction.
   * @return Linear RGB.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  inline Vec3T<T>
  background(const Vec3T<T>& a_direction) const noexcept
  {
    switch (m_settings.m_backdrop) {
    case Backdrop::Plain: {
      return m_settings.m_background;
    }
    case Backdrop::Gradient: {
      const T s = Math::clamp(T(0.5) - T(0.5) * m_screenY, T(0), T(1));

      return (T(1) - s) * m_settings.m_gradientFrom + s * m_settings.m_gradientTo;
    }
    case Backdrop::Clouds: {
      return this->cloudySky(a_direction);
    }
    case Backdrop::Overcast: {
      // An even gray, from the sky's horizon color's brightness at the horizon to a little more straight up, and a
      // little darker below the horizon.
      const Vec3T<T>& h    = m_settings.m_skyHorizon;
      const T         gray = T(0.3) * h[0] + T(0.59) * h[1] + T(0.11) * h[2];
      const T         e    = Math::clamp(dot(a_direction, m_up), T(-1), T(1));
      const T         lift = (e >= T(0)) ? T(1) + T(0.12) * e : T(1) + T(0.15) * e;

      return (gray * lift) * Vec3T<T>(T(0.98), T(0.99), T(1));
    }
    case Backdrop::Softboxes: {
      // The studio's sweep: from the horizon color up to the top color, and a little darker below the horizon, where
      // it curves into the floor.
      const T e = Math::clamp(dot(a_direction, m_up), T(-1), T(1));

      if (e < T(0)) {
        return (T(1) + T(0.1) * e) * m_settings.m_gradientFrom;
      }

      return (T(1) - e) * m_settings.m_gradientFrom + e * m_settings.m_gradientTo;
    }
    case Backdrop::Vignette: {
      // From the center to the corners, eased in and out.
      const T aspect = T(m_settings.m_width) / T(Math::max(m_settings.m_height, 1U));
      const T r2 = Math::clamp((m_screenX * m_screenX + m_screenY * m_screenY) / (aspect * aspect + T(1)), T(0), T(1));
      const T s  = r2 * r2 * (T(3) - T(2) * r2);

      return (T(1) - s) * m_settings.m_gradientFrom + s * m_settings.m_gradientTo;
    }
    default: {
      const T s = Math::clamp(dot(a_direction, m_up), T(0), T(1));

      return (T(1) - s) * m_settings.m_skyHorizon + s * m_settings.m_skyZenith;
    }
    }
  }
};

/**
 * @brief Count a finished row of a device render: atomically on a device, where the frame's threads add to
 * one counter; a plain increment on the host, where a render's rows are counted one launch at a time.
 * @details Internal helper; not part of the public API.
 * @param[in,out] a_rows The counter.
 * @return The count with this row.
 */
EBGEOMETRY_HOST_DEVICE
inline uint32_t
countRow(uint32_t* a_rows) noexcept
{
#if defined(EBGEOMETRY_DEVICE_COMPILE)
  return atomicAdd(a_rows, 1U) + 1U;
#else
  return ++(*a_rows);
#endif
}

/**
 * @brief The pixels of a device render: pixel a_first + i, for every index i of the launch, into the frame's
 * results, or none of them once the render is canceled.
 * @details Internal helper; not part of the public API. The pixel indices come from the launch, so nothing
 * is copied to the device but the functor. A device render is one launch over the whole frame; a canceled
 * one has its threads read m_cancel, a flag in device memory (copied there by the host while the kernel runs),
 * and skip their pixel once it is set, leaving it black and setting m_skipped, which says whether the render
 * completed. Each row's last pixel counts the row, in m_rows (device memory) and in m_progress (host memory
 * mapped into the device's, for the host to show while the kernel runs). The threads of
 * a row run in no set order, so the count is progress only: a row may be counted before all of its pixels
 * are done.
 * @tparam Q Pixel functor type: PixelQuery for the shaded view, InspectQuery for the others.
 */
template <class Q>
struct FrameOfPixels
{
  /**
   * @brief The pixel functor.
   */
  Q m_query;

  /**
   * @brief The frame's results, in device memory.
   */
  StoredPixel* m_results;

  /**
   * @brief Each pixel's object, in device memory, or null when not recorded.
   */
  uint32_t* m_primitives;

  /**
   * @brief Nonzero once the render is canceled, or null when it cannot be.
   */
  const volatile uint32_t* m_cancel;

  /**
   * @brief Set to nonzero by a pixel that skips its work, in device memory, or null when the render cannot be
   * canceled.
   */
  uint32_t* m_skipped;

  /**
   * @brief The rows whose last pixel is done, in device memory, or null when not counted.
   */
  uint32_t* m_rows;

  /**
   * @brief The finished rows, as last written, in mapped host memory, or null when not shown.
   */
  volatile uint32_t* m_progress;

  /**
   * @brief The launch's first pixel.
   */
  uint32_t m_first;

  /**
   * @brief Pixels per row.
   */
  uint32_t m_width;

  /**
   * @brief Shade pixel m_first + a_index.
   * @param[in] a_index Index within the launch.
   */
  EBGEOMETRY_HOST_DEVICE
  inline void
  operator()(const std::size_t a_index) const noexcept
  {
    const auto pixel = static_cast<uint32_t>(m_first + a_index);

    if (m_cancel != nullptr && *m_cancel != 0U) {
      m_results[pixel] = StoredPixel{};
      *m_skipped       = 1U;

      if (m_primitives != nullptr) {
        m_primitives[pixel] = 0xFFFFFFFFU;
      }

      return;
    }

    const PixelResult result = m_query(pixel);

    m_results[pixel] = StoredPixel::of(result);

    if (m_primitives != nullptr) {
      m_primitives[pixel] = result.m_primitive;
    }

    if (m_rows != nullptr && pixel % m_width == m_width - 1U) {
      const uint32_t rows = countRow(m_rows);

      // The host keeps the largest count it reads, since writes from different threads may arrive out of
      // order.
      if (m_progress != nullptr) {
        *m_progress = rows;
      }
    }
  }
};

} // namespace RenderDetail

} // namespace EBGeometry::Render

namespace EBGeometry {

/**
 * @brief The ray form of a shape cut by the section plane: the intersection of the shape with a
 * half-space, along a ray. firstHit() on the shape (by its own ray form, or by sphere tracing) over the
 * part of the ray on the kept side, and a crossing on the plane where the ray passes through it inside
 * the solid.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 */
template <class T, class S>
struct RayForm<Render::RenderDetail::Sectioned<T, S>>
{
  /**
   * @brief The first crossing of the cut shape along a ray.
   * @param[in] a_cut  The cut shape.
   * @param[in] a_ray  Ray, with a unit direction.
   * @param[in] a_tMin Start of the interval.
   * @param[in] a_tMax End of the interval.
   * @param[in] a_options How to march the shape.
   * @return The crossing, or a miss.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline HitT<T>
  firstHit(const Render::RenderDetail::Sectioned<T, S>& a_cut,
           const RayT<T>&                               a_ray,
           const T                                      a_tMin,
           const T                                      a_tMax,
           const RayOptions<T>&                         a_options) noexcept
  {
    if (!a_cut.m_on) {
      return a_cut.shapeHit(a_ray, a_tMin, a_tMax, a_options);
    }

    // The part [a, b] of the interval on the kept side of the plane.
    const T start = a_cut.plane(a_ray.at(a_tMin));
    const T rate  = dot(a_ray.m_direction, a_cut.m_normal);

    T a = a_tMin;
    T b = a_tMax;

    if (rate == T(0)) {
      if (start > T(0)) {
        return HitT<T>();
      }
    }
    else if (rate > T(0)) {
      b = Math::min(b, a_tMin - start / rate);
    }
    else {
      a = Math::max(a, a_tMin - start / rate);
    }

    if (!(a <= b)) {
      return HitT<T>();
    }

    // A crossing on the cut face: where the ray enters the kept side, or leaves it, inside the solid.
    const auto onPlane = [&a_cut, &a_ray](const T a_t, const bool a_entering) noexcept {
      HitT<T> hit;

      hit.m_status    = HitStatus::Hit;
      hit.m_t         = a_t;
      hit.m_point     = a_ray.at(a_t);
      hit.m_primitive = a_cut.primitiveAt(a_cut.behind(hit.m_point));
      hit.m_entering  = a_entering;
      hit.m_exact     = true;
      hit.m_normal    = a_cut.m_normal;

      return hit;
    };

    if (a > a_tMin && a_cut.insideAt(a_cut.behind(a_ray.at(a)))) {
      return onPlane(a, true);
    }

    const HitT<T> hit = a_cut.shapeHit(a_ray, a, b, a_options);

    if (hit.m_status == HitStatus::Miss && b < a_tMax && a_cut.insideAt(a_cut.behind(a_ray.at(b)))) {
      return onPlane(b, false);
    }

    return hit;
  }

  /**
   * @brief The first crossing of the cut shape along a ray, without its normal and primitive: as firstHit(), with
   * the shape's firstCrossing().
   * @param[in] a_cut  The cut shape.
   * @param[in] a_ray  Ray, with a unit direction.
   * @param[in] a_tMin Start of the interval.
   * @param[in] a_tMax End of the interval.
   * @param[in] a_options How to march the shape.
   * @return The crossing, or a miss.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline CrossingT<T>
  firstCrossing(const Render::RenderDetail::Sectioned<T, S>& a_cut,
                const RayT<T>&                               a_ray,
                const T                                      a_tMin,
                const T                                      a_tMax,
                const RayOptions<T>&                         a_options) noexcept
  {
    if (!a_cut.m_on) {
      return a_cut.shapeCrossing(a_ray, a_tMin, a_tMax, a_options);
    }

    // The part [a, b] of the interval on the kept side of the plane, as in firstHit().
    const T start = a_cut.plane(a_ray.at(a_tMin));
    const T rate  = dot(a_ray.m_direction, a_cut.m_normal);

    T a = a_tMin;
    T b = a_tMax;

    if (rate == T(0)) {
      if (start > T(0)) {
        return CrossingT<T>();
      }
    }
    else if (rate > T(0)) {
      b = Math::min(b, a_tMin - start / rate);
    }
    else {
      a = Math::max(a, a_tMin - start / rate);
    }

    if (!(a <= b)) {
      return CrossingT<T>();
    }

    const auto onPlane = [&a_ray](const T a_t, const bool a_entering) noexcept {
      CrossingT<T> crossing;

      crossing.m_status   = HitStatus::Hit;
      crossing.m_t        = a_t;
      crossing.m_point    = a_ray.at(a_t);
      crossing.m_entering = a_entering;
      crossing.m_exact    = true;

      return crossing;
    };

    if (a > a_tMin && a_cut.insideAt(a_cut.behind(a_ray.at(a)))) {
      return onPlane(a, true);
    }

    const CrossingT<T> crossing = a_cut.shapeCrossing(a_ray, a, b, a_options);

    if (crossing.m_status == HitStatus::Miss && b < a_tMax && a_cut.insideAt(a_cut.behind(a_ray.at(b)))) {
      return onPlane(b, false);
    }

    return crossing;
  }
};

} // namespace EBGeometry

namespace EBGeometry::Render {

template <class T>
EBGEOMETRY_HOST
inline Camera<T>
Camera<T>::fit(const BoundingVolumes::AABBT<T>& a_box, const Vec3T<T>& a_up)
{
  const Vec3T<T> lo = a_box.getLowCorner();
  const Vec3T<T> hi = a_box.getHighCorner();

  const T diagonal = (hi - lo).length();

  EBGEOMETRY_REQUIRE(std::isfinite(diagonal) && lo[0] <= hi[0] && lo[1] <= hi[1] && lo[2] <= hi[2],
                     "Render::Camera: fit() needs a bounded, non-empty box (diagonal %g); give an unbounded "
                     "shape's camera with lookAt() or a box of your own",
                     double(diagonal));
  EBGEOMETRY_REQUIRE(a_up.length() > T(0), "Render::Camera: the up axis must not be zero");

  Camera camera;

  camera.m_target   = T(0.5) * (lo + hi);
  camera.m_up       = a_up;
  camera.m_distance = Math::max(T(0.5) * diagonal, Math::Limits<T>::min()) /
                      std::sin(T(0.5) * camera.m_fieldOfView * pi<T> / T(180)) * T(1.05);

  return camera;
}

template <class T>
EBGEOMETRY_HOST
inline Camera<T>
Camera<T>::lookAt(const Vec3T<T>& a_eye, const Vec3T<T>& a_target, const Vec3T<T>& a_up, const T a_fieldOfView)
{
  Camera camera;

  camera.m_target      = a_target;
  camera.m_up          = a_up;
  camera.m_fieldOfView = a_fieldOfView;

  const Vec3T<T> offset   = a_eye - a_target;
  const T        distance = offset.length();

  EBGEOMETRY_REQUIRE(distance > T(0), "Render::Camera: the eye must not be at the target");
  EBGEOMETRY_REQUIRE(a_up.length() > T(0), "Render::Camera: the up axis must not be zero");

  const Vec3T<T> w = offset / distance;
  const Vec3T<T> u = RenderDetail::unit(a_up);

  Vec3T<T> first;
  Vec3T<T> second;

  camera.horizontal(first, second);

  const T degrees = T(180) / pi<T>;

  camera.m_distance = distance;
  camera.m_pitch    = std::asin(Math::clamp(dot(w, u), T(-1), T(1))) * degrees;

  // Straight along the up axis the yaw is undefined; take 0 rather than whatever rounding leaves.
  const T across = std::sqrt(dot(w, first) * dot(w, first) + dot(w, second) * dot(w, second));

  camera.m_yaw = (across > T(1e-6)) ? std::atan2(dot(w, first), dot(w, second)) * degrees : T(0);

  return camera;
}

template <class T>
EBGEOMETRY_HOST
inline Camera<T>
Camera<T>::fit(const BoundingVolumes::AABBT<T>& a_box, const View a_view, const Vec3T<T>& a_up)
{
  Camera camera = Camera::fit(a_box, a_up);

  switch (a_view) {
  case View::Front: {
    camera.m_yaw   = T(0);
    camera.m_pitch = T(0);

    break;
  }
  case View::Back: {
    camera.m_yaw   = T(180);
    camera.m_pitch = T(0);

    break;
  }
  case View::Right: {
    camera.m_yaw   = T(90);
    camera.m_pitch = T(0);

    break;
  }
  case View::Left: {
    camera.m_yaw   = T(-90);
    camera.m_pitch = T(0);

    break;
  }
  case View::Top: {
    camera.m_yaw   = T(0);
    camera.m_pitch = T(90);

    break;
  }
  case View::Bottom: {
    camera.m_yaw   = T(0);
    camera.m_pitch = T(-90);

    break;
  }
  default: {
    break;
  }
  }

  return camera;
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
Camera<T>::horizontal(Vec3T<T>& a_first, Vec3T<T>& a_second) const noexcept
{
  const Vec3T<T> u = RenderDetail::unit(m_up);

  // The second direction is +z made perpendicular to the up axis (or +x, if up is close to z).
  Vec3T<T> reference(T(0), T(0), T(1));

  if (std::abs(dot(reference, u)) > T(0.9)) {
    reference = Vec3T<T>(T(1), T(0), T(0));
  }

  a_second = RenderDetail::unit(reference - dot(reference, u) * u);
  a_first  = cross(u, a_second);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline Vec3T<T>
Camera<T>::eye() const noexcept
{
  Vec3T<T> first;
  Vec3T<T> second;

  this->horizontal(first, second);

  const T radians = pi<T> / T(180);
  const T y       = m_yaw * radians;
  const T p       = m_pitch * radians;

  const Vec3T<T> w =
    std::cos(p) * std::sin(y) * first + std::sin(p) * RenderDetail::unit(m_up) + std::cos(p) * std::cos(y) * second;

  return m_target + m_distance * w;
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
Camera<T>::frame(Vec3T<T>& a_forward, Vec3T<T>& a_right, Vec3T<T>& a_up) const noexcept
{
  Vec3T<T> first;
  Vec3T<T> second;

  this->horizontal(first, second);

  // The right is horizontal and set by the yaw alone, so it stays defined looking straight along the up axis.
  const T y = m_yaw * pi<T> / T(180);

  a_forward = RenderDetail::unit(m_target - this->eye());
  a_right   = std::cos(y) * first - std::sin(y) * second;
  a_up      = cross(a_right, a_forward);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline Array<Vec3T<T>, Settings<T>::PrimitiveColors>
Settings<T>::unsetColors() noexcept
{
  Array<Vec3T<T>, PrimitiveColors> colors;

  for (uint32_t i = 0; i < PrimitiveColors; i++) {
    colors[i] = Vec3T<T>(T(-1), T(-1), T(-1));
  }

  return colors;
}

namespace RenderDetail {

/**
 * @brief A number as a C++ literal of precision T, with the fewest digits that read back as the same value.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_value Value.
 * @return For example "T(0.25)".
 */
template <class T>
EBGEOMETRY_HOST
inline std::string
literal(const T a_value)
{
  std::string text;

  // Nine significant digits always read back a float, seventeen a double. Written and read in the classic
  // "C" locale, so that the code has a decimal point whatever LC_NUMERIC the program set.
  const int maxDigits = (sizeof(T) <= sizeof(float)) ? 9 : 17;

  for (int digits = 1; digits <= maxDigits; digits++) {
    std::ostringstream out;

    out.imbue(std::locale::classic());

    out.precision(digits);

    out << double(a_value);

    text = out.str();

    std::istringstream in(text);

    in.imbue(std::locale::classic());

    double back = 0.0;

    in >> back;

    if (T(back) == a_value) {
      break;
    }
  }

  return std::string("T(") + text + ")";
}

/**
 * @brief A vector as a C++ expression of precision T.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_v Vector.
 * @return For example "EBGeometry::Vec3T<T>(T(1), T(0), T(0))".
 */
template <class T>
EBGEOMETRY_HOST
inline std::string
literal(const Vec3T<T>& a_v)
{
  return "EBGeometry::Vec3T<T>(" + literal(a_v[0]) + ", " + literal(a_v[1]) + ", " + literal(a_v[2]) + ")";
}

/**
 * @brief A coloring as a C++ expression.
 * @details Internal helper; not part of the public API.
 * @param[in] a_colorBy Coloring.
 * @return For example "EBGeometry::Render::ColorBy::Primitive".
 */
EBGEOMETRY_HOST
inline std::string
literal(const ColorBy a_colorBy)
{
  switch (a_colorBy) {
  case ColorBy::Primitive: {
    return "EBGeometry::Render::ColorBy::Primitive";
  }
  case ColorBy::Normal: {
    return "EBGeometry::Render::ColorBy::Normal";
  }
  default: {
    return "EBGeometry::Render::ColorBy::Uniform";
  }
  }
}

/**
 * @brief A backdrop as a C++ literal.
 * @details Internal helper; not part of the public API.
 * @param[in] a_backdrop Backdrop.
 * @return The enumerator's qualified name.
 */
EBGEOMETRY_HOST
inline std::string
literal(const Backdrop a_backdrop)
{
  switch (a_backdrop) {
  case Backdrop::Plain: {
    return "EBGeometry::Render::Backdrop::Plain";
  }
  case Backdrop::Gradient: {
    return "EBGeometry::Render::Backdrop::Gradient";
  }
  case Backdrop::Vignette: {
    return "EBGeometry::Render::Backdrop::Vignette";
  }
  case Backdrop::Clouds: {
    return "EBGeometry::Render::Backdrop::Clouds";
  }
  case Backdrop::Overcast: {
    return "EBGeometry::Render::Backdrop::Overcast";
  }
  case Backdrop::Softboxes: {
    return "EBGeometry::Render::Backdrop::Softboxes";
  }
  default: {
    return "EBGeometry::Render::Backdrop::Sky";
  }
  }
}

/**
 * @brief A floor style as a C++ literal.
 * @details Internal helper; not part of the public API.
 * @param[in] a_style Floor style.
 * @return The enumerator's qualified name.
 */
EBGEOMETRY_HOST
inline std::string
literal(const FloorStyle a_style)
{
  switch (a_style) {
  case FloorStyle::Grid: {
    return "EBGeometry::Render::FloorStyle::Grid";
  }
  case FloorStyle::Plain: {
    return "EBGeometry::Render::FloorStyle::Plain";
  }
  case FloorStyle::ShadowOnly: {
    return "EBGeometry::Render::FloorStyle::ShadowOnly";
  }
  case FloorStyle::Mirror: {
    return "EBGeometry::Render::FloorStyle::Mirror";
  }
  default: {
    return "EBGeometry::Render::FloorStyle::Checker";
  }
  }
}

/**
 * @brief A view mode as a C++ literal.
 * @details Internal helper; not part of the public API.
 * @param[in] a_mode View mode.
 * @return The enumerator's qualified name.
 */
EBGEOMETRY_HOST
inline std::string
literal(const ViewMode a_mode)
{
  switch (a_mode) {
  case ViewMode::Depth: {
    return "EBGeometry::Render::ViewMode::Depth";
  }
  case ViewMode::XRay: {
    return "EBGeometry::Render::ViewMode::XRay";
  }
  case ViewMode::CostHit: {
    return "EBGeometry::Render::ViewMode::CostHit";
  }
  case ViewMode::CostCrossing: {
    return "EBGeometry::Render::ViewMode::CostCrossing";
  }
  case ViewMode::Physical: {
    return "EBGeometry::Render::ViewMode::Physical";
  }
  default: {
    return "EBGeometry::Render::ViewMode::Shaded";
  }
  }
}

/**
 * @brief A kind of light as a C++ literal.
 * @details Internal helper; not part of the public API.
 * @param[in] a_kind Kind.
 * @return The enumerator's qualified name.
 */
EBGEOMETRY_HOST
inline std::string
literal(const LightKind a_kind)
{
  switch (a_kind) {
  case LightKind::Spot: {
    return "EBGeometry::Render::LightKind::Spot";
  }
  case LightKind::Area: {
    return "EBGeometry::Render::LightKind::Area";
  }
  default: {
    return "EBGeometry::Render::LightKind::Point";
  }
  }
}

/**
 * @brief A tone map as a C++ literal.
 * @details Internal helper; not part of the public API.
 * @param[in] a_toneMap Tone map.
 * @return The enumerator's qualified name.
 */
EBGEOMETRY_HOST
inline std::string
literal(const ToneMap a_toneMap)
{
  return (a_toneMap == ToneMap::Filmic) ? "EBGeometry::Render::ToneMap::Filmic"
                                        : "EBGeometry::Render::ToneMap::Shoulder";
}

/**
 * @brief A flag as a C++ literal.
 * @details Internal helper; not part of the public API.
 * @param[in] a_flag Flag.
 * @return "true" or "false".
 */
EBGEOMETRY_HOST
inline std::string
literal(const bool a_flag)
{
  return a_flag ? "true" : "false";
}

/**
 * @brief A count as a C++ literal.
 * @details Internal helper; not part of the public API.
 * @param[in] a_count Count.
 * @return For example "960".
 */
EBGEOMETRY_HOST
inline std::string
literal(const uint32_t a_count)
{
  return std::to_string(a_count);
}

/**
 * @brief Whether two vectors are equal, component by component.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_a One vector.
 * @param[in] a_b The other.
 * @return True if equal.
 */
template <class T>
EBGEOMETRY_HOST
inline bool
same(const Vec3T<T>& a_a, const Vec3T<T>& a_b)
{
  return a_a[0] == a_b[0] && a_a[1] == a_b[1] && a_a[2] == a_b[2];
}

/**
 * @brief Whether two values are equal.
 * @details Internal helper; not part of the public API.
 * @tparam V Value type.
 * @param[in] a_a One value.
 * @param[in] a_b The other.
 * @return True if equal.
 */
template <class V>
EBGEOMETRY_HOST
inline bool
same(const V& a_a, const V& a_b)
{
  return a_a == a_b;
}

} // namespace RenderDetail

template <class T>
EBGEOMETRY_HOST
inline std::string
toCode(const Camera<T>& a_camera, const Settings<T>& a_settings)
{
  using RenderDetail::literal;
  using RenderDetail::same;

  const Camera<T>   camera;
  const Settings<T> settings;

  std::string code = "EBGeometry::Render::Camera<T> camera;\n";

  // One statement per field that differs from its default.
  const auto field = [&code](const char* a_object, const char* a_name, const auto& a_value, const auto& a_default) {
    if (!same(a_value, a_default)) {
      code += std::string(a_object) + "." + a_name + " = " + literal(a_value) + ";\n";
    }
  };

  field("camera", "m_target", a_camera.m_target, camera.m_target);
  field("camera", "m_yaw", a_camera.m_yaw, camera.m_yaw);
  field("camera", "m_pitch", a_camera.m_pitch, camera.m_pitch);
  field("camera", "m_distance", a_camera.m_distance, camera.m_distance);
  field("camera", "m_fieldOfView", a_camera.m_fieldOfView, camera.m_fieldOfView);
  field("camera", "m_up", a_camera.m_up, camera.m_up);
  field("camera", "m_orthographic", a_camera.m_orthographic, camera.m_orthographic);
  field("camera", "m_nearClip", a_camera.m_nearClip, camera.m_nearClip);

  code += "EBGeometry::Render::Settings<T> settings;\n";

  field("settings", "m_width", a_settings.m_width, settings.m_width);
  field("settings", "m_height", a_settings.m_height, settings.m_height);
  field("settings", "m_supersampling", a_settings.m_supersampling, settings.m_supersampling);
  field("settings", "m_threads", a_settings.m_threads, settings.m_threads);
  field("settings", "m_shadows", a_settings.m_shadows, settings.m_shadows);
  field("settings", "m_occlusion", a_settings.m_occlusion, settings.m_occlusion);
  field("settings", "m_floor", a_settings.m_floor, settings.m_floor);

  const Vec3T<T> floorLo = a_settings.m_floorBox.getLowCorner();
  const Vec3T<T> floorHi = a_settings.m_floorBox.getHighCorner();

  // A box is given when it is not empty, as the shader takes it.
  if (floorLo[0] <= floorHi[0] && floorLo[1] <= floorHi[1] && floorLo[2] <= floorHi[2]) {
    code += "settings.m_floorBox = EBGeometry::BoundingVolumes::AABBT<T>(" + literal(floorLo) + ", " +
            literal(floorHi) + ");\n";
  }

  field("settings", "m_backdrop", a_settings.m_backdrop, settings.m_backdrop);
  field("settings", "m_colorBy", a_settings.m_colorBy, settings.m_colorBy);
  field("settings", "m_color", a_settings.m_color, settings.m_color);

  for (uint32_t i = 0; i < Settings<T>::PrimitiveColors; i++) {
    const std::string name = "m_primitiveColors[" + std::to_string(i) + "]";

    field("settings", name.c_str(), a_settings.m_primitiveColors[i], settings.m_primitiveColors[i]);
  }

  for (uint32_t i = 0; i < Settings<T>::PrimitiveColors; i++) {
    const std::string name = "m_materialColors[" + std::to_string(i) + "]";

    field("settings", name.c_str(), a_settings.m_materialColors[i], settings.m_materialColors[i]);
  }

  field("settings", "m_recordPrimitives", a_settings.m_recordPrimitives, settings.m_recordPrimitives);
  field("settings", "m_highlightPrimitive", a_settings.m_highlightPrimitive, settings.m_highlightPrimitive);
  field("settings", "m_highlightCount", a_settings.m_highlightCount, settings.m_highlightCount);
  field("settings", "m_focusPrimitive", a_settings.m_focusPrimitive, settings.m_focusPrimitive);
  field("settings", "m_focusCount", a_settings.m_focusCount, settings.m_focusCount);
  field("settings", "m_highlightColor", a_settings.m_highlightColor, settings.m_highlightColor);
  field("settings", "m_insideColor", a_settings.m_insideColor, settings.m_insideColor);
  field("settings", "m_insideSaturation", a_settings.m_insideSaturation, settings.m_insideSaturation);
  field("settings", "m_insideBrightness", a_settings.m_insideBrightness, settings.m_insideBrightness);
  field("settings", "m_cutColor", a_settings.m_cutColor, settings.m_cutColor);
  field("settings", "m_cutOpacity", a_settings.m_cutOpacity, settings.m_cutOpacity);
  field("settings", "m_seenThroughOpacity", a_settings.m_seenThroughOpacity, settings.m_seenThroughOpacity);
  field("settings", "m_ghostOpacity", a_settings.m_ghostOpacity, settings.m_ghostOpacity);
  field("settings", "m_floorColor", a_settings.m_floorColor, settings.m_floorColor);
  field("settings", "m_lightFromCamera", a_settings.m_lightFromCamera, settings.m_lightFromCamera);
  field("settings", "m_light", a_settings.m_light, settings.m_light);
  field("settings", "m_lightIntensity", a_settings.m_lightIntensity, settings.m_lightIntensity);
  field("settings", "m_ambient", a_settings.m_ambient, settings.m_ambient);
  field("settings", "m_fillIntensity", a_settings.m_fillIntensity, settings.m_fillIntensity);
  field("settings", "m_shoulder", a_settings.m_shoulder, settings.m_shoulder);
  field("settings", "m_exposure", a_settings.m_exposure, settings.m_exposure);
  field("settings", "m_toneMap", a_settings.m_toneMap, settings.m_toneMap);
  field("settings", "m_specular", a_settings.m_specular, settings.m_specular);
  field("settings", "m_shininess", a_settings.m_shininess, settings.m_shininess);
  field("settings", "m_skyHorizon", a_settings.m_skyHorizon, settings.m_skyHorizon);
  field("settings", "m_skyZenith", a_settings.m_skyZenith, settings.m_skyZenith);
  field("settings", "m_background", a_settings.m_background, settings.m_background);
  field("settings", "m_gradientFrom", a_settings.m_gradientFrom, settings.m_gradientFrom);
  field("settings", "m_gradientTo", a_settings.m_gradientTo, settings.m_gradientTo);
  field("settings", "m_cloudCover", a_settings.m_cloudCover, settings.m_cloudCover);
  field("settings", "m_cloudScale", a_settings.m_cloudScale, settings.m_cloudScale);
  field("settings", "m_softboxes", a_settings.m_softboxes, settings.m_softboxes);
  field("settings", "m_softboxIntensity", a_settings.m_softboxIntensity, settings.m_softboxIntensity);
  field("settings", "m_floorStyle", a_settings.m_floorStyle, settings.m_floorStyle);
  field("settings", "m_floorCellSize", a_settings.m_floorCellSize, settings.m_floorCellSize);
  field("settings", "m_floorLineColor", a_settings.m_floorLineColor, settings.m_floorLineColor);
  field("settings", "m_floorMajorEvery", a_settings.m_floorMajorEvery, settings.m_floorMajorEvery);
  field("settings", "m_floorFade", a_settings.m_floorFade, settings.m_floorFade);
  field("settings", "m_floorReflectance", a_settings.m_floorReflectance, settings.m_floorReflectance);
  field("settings", "m_lightSize", a_settings.m_lightSize, settings.m_lightSize);
  field("settings", "m_section", a_settings.m_section, settings.m_section);
  field("settings", "m_sectionPoint", a_settings.m_sectionPoint, settings.m_sectionPoint);
  field("settings", "m_sectionNormal", a_settings.m_sectionNormal, settings.m_sectionNormal);
  field("settings", "m_contourWidth", a_settings.m_contourWidth, settings.m_contourWidth);
  field("settings", "m_contourColor", a_settings.m_contourColor, settings.m_contourColor);
  field("settings", "m_isoSpacing", a_settings.m_isoSpacing, settings.m_isoSpacing);
  field("settings", "m_isoColor", a_settings.m_isoColor, settings.m_isoColor);
  field("settings", "m_isoSecondaryColor", a_settings.m_isoSecondaryColor, settings.m_isoSecondaryColor);
  field("settings", "m_isoSecondary", a_settings.m_isoSecondary, settings.m_isoSecondary);
  field("settings", "m_gridSpacing", a_settings.m_gridSpacing, settings.m_gridSpacing);
  field("settings", "m_gridColor", a_settings.m_gridColor, settings.m_gridColor);
  field("settings", "m_gridOpacity", a_settings.m_gridOpacity, settings.m_gridOpacity);
  field("settings", "m_gridWidth", a_settings.m_gridWidth, settings.m_gridWidth);
  field("settings", "m_sheetOpacity", a_settings.m_sheetOpacity, settings.m_sheetOpacity);
  field("settings", "m_sectionFill", a_settings.m_sectionFill, settings.m_sectionFill);
  field("settings", "m_sectionFillOutside", a_settings.m_sectionFillOutside, settings.m_sectionFillOutside);
  field("settings", "m_fillSecondaryColor", a_settings.m_fillSecondaryColor, settings.m_fillSecondaryColor);
  field("settings", "m_sheetColor", a_settings.m_sheetColor, settings.m_sheetColor);
  field("settings", "m_sheetEdgeColor", a_settings.m_sheetEdgeColor, settings.m_sheetEdgeColor);
  field("settings", "m_rays.m_tolerance", a_settings.m_rays.m_tolerance, settings.m_rays.m_tolerance);
  field("settings", "m_rays.m_scale", a_settings.m_rays.m_scale, settings.m_rays.m_scale);
  field("settings", "m_rays.m_maxSteps", a_settings.m_rays.m_maxSteps, settings.m_rays.m_maxSteps);
  field("settings", "m_rays.m_step", a_settings.m_rays.m_step, settings.m_rays.m_step);
  field("settings", "m_rays.m_march", a_settings.m_rays.m_march, settings.m_rays.m_march);
  field("settings", "m_rays.m_smoothNormals", a_settings.m_rays.m_smoothNormals, settings.m_rays.m_smoothNormals);
  field("settings", "m_viewMode", a_settings.m_viewMode, settings.m_viewMode);
  field("settings", "m_xrayOpacity", a_settings.m_xrayOpacity, settings.m_xrayOpacity);
  field("settings", "m_xrayColored", a_settings.m_xrayColored, settings.m_xrayColored);

  for (uint32_t i = 0; i < Settings<T>::HiddenPrimitives; i++) {
    const std::string name = "m_hidden[" + std::to_string(i) + "]";

    field("settings", name.c_str(), a_settings.m_hidden[i], settings.m_hidden[i]);
  }

  field("settings", "m_peel", a_settings.m_peel, settings.m_peel);
  field("settings", "m_volumePrimitive", a_settings.m_volumePrimitive, settings.m_volumePrimitive);
  field("settings", "m_volumeColor", a_settings.m_volumeColor, settings.m_volumeColor);
  field("settings", "m_volumeOpacity", a_settings.m_volumeOpacity, settings.m_volumeOpacity);

  const auto finish = [&field](const std::string& a_name, const Finish<T>& a_value, const Finish<T>& a_default) {
    field("settings", (a_name + ".m_metallic").c_str(), a_value.m_metallic, a_default.m_metallic);
    field("settings", (a_name + ".m_roughness").c_str(), a_value.m_roughness, a_default.m_roughness);
    field("settings", (a_name + ".m_transmission").c_str(), a_value.m_transmission, a_default.m_transmission);
    field("settings", (a_name + ".m_ior").c_str(), a_value.m_ior, a_default.m_ior);
    field("settings", (a_name + ".m_wear").c_str(), a_value.m_wear, a_default.m_wear);
    field("settings", (a_name + ".m_brush").c_str(), a_value.m_brush, a_default.m_brush);
    field("settings", (a_name + ".m_abbe").c_str(), a_value.m_abbe, a_default.m_abbe);
    field("settings", (a_name + ".m_thin").c_str(), a_value.m_thin, a_default.m_thin);
  };

  finish("m_finish", a_settings.m_finish, settings.m_finish);

  for (uint32_t i = 0; i < Settings<T>::PrimitiveColors; i++) {
    const std::string index = "[" + std::to_string(i) + "]";

    field("settings", ("m_hasFinish" + index).c_str(), a_settings.m_hasFinish[i], settings.m_hasFinish[i]);
    finish("m_finishes" + index, a_settings.m_finishes[i], settings.m_finishes[i]);
  }

  field("settings", "m_bounces", a_settings.m_bounces, settings.m_bounces);
  field("settings", "m_tracedGlass", a_settings.m_tracedGlass, settings.m_tracedGlass);
  field("settings", "m_ghost", a_settings.m_ghost, settings.m_ghost);
  field("settings", "m_caustics", a_settings.m_caustics, settings.m_caustics);
  field("settings", "m_causticRays", a_settings.m_causticRays, settings.m_causticRays);
  field("settings", "m_causticSize", a_settings.m_causticSize, settings.m_causticSize);
  field("settings", "m_causticExtent", a_settings.m_causticExtent, settings.m_causticExtent);
  field("settings", "m_lightColor", a_settings.m_lightColor, settings.m_lightColor);
  field("settings", "m_numLights", a_settings.m_numLights, settings.m_numLights);

  // The lights in use, each field that differs from a light's defaults.
  const Light<T> plain;

  for (uint32_t i = 0; i < a_settings.m_numLights && i < Settings<T>::MaxLights; i++) {
    const Light<T>&   light = a_settings.m_lights[i];
    const std::string name  = "m_lights[" + std::to_string(i) + "]";

    field("settings", (name + ".m_kind").c_str(), light.m_kind, plain.m_kind);
    field("settings", (name + ".m_on").c_str(), light.m_on, plain.m_on);
    field("settings", (name + ".m_position").c_str(), light.m_position, plain.m_position);
    field("settings", (name + ".m_direction").c_str(), light.m_direction, plain.m_direction);
    field("settings", (name + ".m_color").c_str(), light.m_color, plain.m_color);
    field("settings", (name + ".m_intensity").c_str(), light.m_intensity, plain.m_intensity);
    field("settings", (name + ".m_radius").c_str(), light.m_radius, plain.m_radius);
    field("settings", (name + ".m_width").c_str(), light.m_width, plain.m_width);
    field("settings", (name + ".m_height").c_str(), light.m_height, plain.m_height);
    field("settings", (name + ".m_cone").c_str(), light.m_cone, plain.m_cone);
    field("settings", (name + ".m_softness").c_str(), light.m_softness, plain.m_softness);
    field("settings", (name + ".m_copies").c_str(), light.m_copies, plain.m_copies);
    field("settings", (name + ".m_step").c_str(), light.m_step, plain.m_step);
    field("settings", (name + ".m_rows").c_str(), light.m_rows, plain.m_rows);
    field("settings", (name + ".m_rowStep").c_str(), light.m_rowStep, plain.m_rowStep);
  }

  return code;
}

EBGEOMETRY_HOST
inline const char*
lightKindName(const LightKind a_kind) noexcept
{
  switch (a_kind) {
  case LightKind::Spot: {
    return "spot";
  }
  case LightKind::Area: {
    return "area";
  }
  default: {
    return "point";
  }
  }
}

EBGEOMETRY_HOST
inline const char*
backdropName(const Backdrop a_backdrop) noexcept
{
  switch (a_backdrop) {
  case Backdrop::Plain: {
    return "plain";
  }
  case Backdrop::Gradient: {
    return "gradient";
  }
  case Backdrop::Vignette: {
    return "vignette";
  }
  case Backdrop::Clouds: {
    return "clouds";
  }
  case Backdrop::Overcast: {
    return "overcast";
  }
  case Backdrop::Softboxes: {
    return "softboxes";
  }
  default: {
    return "sky";
  }
  }
}

EBGEOMETRY_HOST
inline const char*
floorStyleName(const FloorStyle a_style) noexcept
{
  switch (a_style) {
  case FloorStyle::Grid: {
    return "grid";
  }
  case FloorStyle::Plain: {
    return "plain";
  }
  case FloorStyle::ShadowOnly: {
    return "shadow_only";
  }
  case FloorStyle::Mirror: {
    return "mirror";
  }
  default: {
    return "checker";
  }
  }
}

EBGEOMETRY_HOST
inline const char*
toneMapName(const ToneMap a_toneMap) noexcept
{
  return (a_toneMap == ToneMap::Filmic) ? "filmic" : "shoulder";
}

EBGEOMETRY_HOST
inline const char*
lookName(const Look a_look) noexcept
{
  switch (a_look) {
  case Look::Dark: {
    return "dark";
  }
  case Look::Gradient: {
    return "gradient";
  }
  case Look::ShadowOnly: {
    return "shadow_only";
  }
  case Look::LightGrid: {
    return "light_grid";
  }
  case Look::Studio: {
    return "studio";
  }
  case Look::Mirror: {
    return "mirror";
  }
  case Look::DarkGrid: {
    return "dark_grid";
  }
  case Look::Blueprint: {
    return "blueprint";
  }
  case Look::LightMirror: {
    return "light_mirror";
  }
  case Look::Softboxes: {
    return "softboxes";
  }
  default: {
    return "sky";
  }
  }
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
sectionAxes(const Vec3T<T>& a_normal, Vec3T<T>& a_u, Vec3T<T>& a_v) noexcept
{
  // Square to y unless the plane is nearly across y, then to z: across an axis, the other two axes.
  const Vec3T<T> n      = a_normal / a_normal.length();
  const Vec3T<T> helper = (std::abs(n[1]) < T(0.9)) ? Vec3T<T>(T(0), T(1), T(0)) : Vec3T<T>(T(0), T(0), T(1));
  const Vec3T<T> u      = cross(helper, n);

  a_u = u / u.length();
  a_v = cross(n, a_u);
}

template <class T>
EBGEOMETRY_HOST
inline void
setLook(Settings<T>& a_settings, const Look a_look) noexcept
{
  // Every look starts from the defaults of what it sets (the sky look is the defaults). The colors are linear: a
  // display shows a value v as about v^(1/2.2).
  const Settings<T> base;

  a_settings.m_backdrop         = base.m_backdrop;
  a_settings.m_skyHorizon       = base.m_skyHorizon;
  a_settings.m_skyZenith        = base.m_skyZenith;
  a_settings.m_background       = base.m_background;
  a_settings.m_gradientFrom     = base.m_gradientFrom;
  a_settings.m_gradientTo       = base.m_gradientTo;
  a_settings.m_cloudCover       = base.m_cloudCover;
  a_settings.m_cloudScale       = base.m_cloudScale;
  a_settings.m_softboxes        = base.m_softboxes;
  a_settings.m_softboxIntensity = base.m_softboxIntensity;
  a_settings.m_floor            = base.m_floor;
  a_settings.m_floorStyle       = base.m_floorStyle;
  a_settings.m_floorColor       = base.m_floorColor;
  a_settings.m_floorCellSize    = base.m_floorCellSize;
  a_settings.m_floorLineColor   = base.m_floorLineColor;
  a_settings.m_floorMajorEvery  = base.m_floorMajorEvery;
  a_settings.m_floorFade        = base.m_floorFade;
  a_settings.m_floorReflectance = base.m_floorReflectance;
  a_settings.m_lightSize        = base.m_lightSize;

  switch (a_look) {
  case Look::Dark: {
    a_settings.m_backdrop = Backdrop::Plain;

    break;
  }
  case Look::Gradient: {
    a_settings.m_backdrop     = Backdrop::Gradient;
    a_settings.m_gradientFrom = Vec3T<T>(T(0.40), T(0.50), T(0.68));
    a_settings.m_gradientTo   = Vec3T<T>(T(0.93), T(0.95), T(0.97));
    a_settings.m_floor        = false;

    break;
  }
  case Look::ShadowOnly: {
    a_settings.m_backdrop     = Backdrop::Gradient;
    a_settings.m_gradientFrom = Vec3T<T>(T(0.89), T(0.90), T(0.91));
    a_settings.m_gradientTo   = Vec3T<T>(T(0.64), T(0.65), T(0.68));
    a_settings.m_floorStyle   = FloorStyle::ShadowOnly;
    a_settings.m_lightSize    = T(0.15);

    break;
  }
  case Look::LightGrid: {
    a_settings.m_backdrop       = Backdrop::Gradient;
    a_settings.m_gradientFrom   = Vec3T<T>(T(0.72), T(0.75), T(0.79));
    a_settings.m_gradientTo     = Vec3T<T>(T(0.89), T(0.90), T(0.91));
    a_settings.m_floorStyle     = FloorStyle::Grid;
    a_settings.m_floorColor     = Vec3T<T>(T(0.85), T(0.86), T(0.88));
    a_settings.m_floorLineColor = Vec3T<T>(T(0.45), T(0.48), T(0.54));
    a_settings.m_lightSize      = T(0.08);

    break;
  }
  case Look::Studio: {
    a_settings.m_backdrop     = Backdrop::Vignette;
    a_settings.m_gradientFrom = Vec3T<T>(T(0.97), T(0.97), T(0.96));
    a_settings.m_gradientTo   = Vec3T<T>(T(0.76), T(0.77), T(0.78));
    a_settings.m_floorStyle   = FloorStyle::ShadowOnly;
    a_settings.m_floorFade    = T(4);
    a_settings.m_lightSize    = T(0.25);

    break;
  }
  case Look::Mirror: {
    a_settings.m_backdrop     = Backdrop::Gradient;
    a_settings.m_gradientFrom = Vec3T<T>(T(0.006), T(0.007), T(0.009));
    a_settings.m_gradientTo   = Vec3T<T>(T(0.036), T(0.039), T(0.052));
    a_settings.m_floorStyle   = FloorStyle::Mirror;
    a_settings.m_floorColor   = Vec3T<T>(T(0.012), T(0.013), T(0.016));

    break;
  }
  case Look::DarkGrid: {
    a_settings.m_backdrop       = Backdrop::Gradient;
    a_settings.m_gradientFrom   = Vec3T<T>(T(0.047), T(0.052), T(0.061));
    a_settings.m_gradientTo     = Vec3T<T>(T(0.015), T(0.017), T(0.020));
    a_settings.m_floorStyle     = FloorStyle::Grid;
    a_settings.m_floorColor     = Vec3T<T>(T(0.06), T(0.063), T(0.07));
    a_settings.m_floorLineColor = Vec3T<T>(T(0.20), T(0.22), T(0.26));

    break;
  }
  case Look::Blueprint: {
    a_settings.m_backdrop       = Backdrop::Vignette;
    a_settings.m_gradientFrom   = Vec3T<T>(T(0.005), T(0.029), T(0.12));
    a_settings.m_gradientTo     = Vec3T<T>(T(0.0014), T(0.0094), T(0.047));
    a_settings.m_floorStyle     = FloorStyle::Grid;
    a_settings.m_floorColor     = Vec3T<T>(T(0.012), T(0.06), T(0.22));
    a_settings.m_floorLineColor = Vec3T<T>(T(0.22), T(0.43), T(0.89));

    break;
  }
  case Look::LightMirror: {
    a_settings.m_backdrop     = Backdrop::Gradient;
    a_settings.m_gradientFrom = Vec3T<T>(T(0.72), T(0.75), T(0.79));
    a_settings.m_gradientTo   = Vec3T<T>(T(0.89), T(0.90), T(0.91));
    a_settings.m_floorStyle   = FloorStyle::Mirror;
    a_settings.m_floorColor   = Vec3T<T>(T(0.70), T(0.72), T(0.75));
    a_settings.m_lightSize    = T(0.08);

    break;
  }
  case Look::Softboxes: {
    a_settings.m_backdrop     = Backdrop::Softboxes;
    a_settings.m_gradientFrom = Vec3T<T>(T(0.42), T(0.42), T(0.43));
    a_settings.m_gradientTo   = Vec3T<T>(T(0.12), T(0.12), T(0.13));
    a_settings.m_floorStyle   = FloorStyle::Plain;
    a_settings.m_floorColor   = Vec3T<T>(T(0.40), T(0.40), T(0.41));

    break;
  }
  default: {
    break;
  }
  }
}

inline double
costPlace(const Stats& a_stats, const double a_cost) noexcept
{
  // The pixels were colored by log2 of their cost, between those of m_costLow and m_costHigh.
  if (a_stats.m_costUnit == CostUnit::None || !(a_stats.m_costLow > 0.0) || !(a_stats.m_costHigh > a_stats.m_costLow) ||
      !(a_cost > 0.0)) {
    return 0.0;
  }

  const double place = std::log2(a_cost / a_stats.m_costLow) / std::log2(a_stats.m_costHigh / a_stats.m_costLow);

  return Math::clamp(place, 0.0, 1.0);
}

inline uint32_t
costColor(const double a_place) noexcept
{
  const double        place = (a_place >= 0.0) ? Math::min(a_place, 1.0) : 0.0;
  const Vec3T<double> c     = RenderDetail::ramp<double>(place);

  uint32_t color = 0xFFU;

  for (int k = 0; k < 3; k++) {
    color |= static_cast<uint32_t>(255.0 * c[k] + 0.5) << (24 - 8 * k);
  }

  return color;
}

inline bool
writeImage(const Image& a_image, const std::string& a_filename)
{
  // An image whose pixels do not fill its size is not written.
  if (a_image.m_pixels.size() < size_t(a_image.m_width) * size_t(a_image.m_height)) {
    return false;
  }

  std::ofstream file(a_filename, std::ios::binary);

  if (!file) {
    return false;
  }

  // The header's numbers in the classic locale, whatever the program's: no digit grouping.
  file.imbue(std::locale::classic());

  file << "P6\n" << a_image.m_width << ' ' << a_image.m_height << "\n255\n";

  std::vector<char> row(3 * size_t(a_image.m_width));

  for (uint32_t r = 0; r < a_image.m_height && file; r++) {
    for (uint32_t c = 0; c < a_image.m_width; c++) {
      const uint32_t rgba = a_image.m_pixels[size_t(r) * a_image.m_width + c];

      row[3 * size_t(c) + 0] = static_cast<char>(static_cast<unsigned char>(rgba >> 24));
      row[3 * size_t(c) + 1] = static_cast<char>(static_cast<unsigned char>(rgba >> 16));
      row[3 * size_t(c) + 2] = static_cast<char>(static_cast<unsigned char>(rgba >> 8));
    }

    file.write(row.data(), static_cast<std::streamsize>(row.size()));
  }

  file.close();

  return !file.fail();
}

inline uint32_t
Image::at(const uint32_t a_column, const uint32_t a_row) const noexcept
{
  EBGEOMETRY_EXPECT(a_column < m_width && a_row < m_height);

  return m_pixels[size_t(a_row) * size_t(m_width) + size_t(a_column)];
}

template <class T, class S>
EBGEOMETRY_HOST_DEVICE
inline PixelQuery<T, S>::PixelQuery(const S& a_shape, const Camera<T>& a_camera, const Settings<T>& a_settings) noexcept
  : m_shape(a_shape), m_camera(a_camera), m_settings(a_settings)
{
  m_view.m_eye      = a_camera.eye();
  m_view.m_axis     = RenderDetail::unit(a_camera.m_up);
  m_view.m_tanHalf  = std::tan(T(0.5) * a_camera.m_fieldOfView * pi<T> / T(180));
  m_view.m_distance = a_camera.m_distance;

  // A pixel spans 2 tan(fov/2) / height of the view's height at unit distance.
  const T pixel = T(2) * m_view.m_tanHalf / T(Math::max(a_settings.m_height, 1U));

  m_view.m_footprint          = a_camera.m_orthographic ? a_camera.m_distance * pixel : T(0);
  m_view.m_footprintPerLength = a_camera.m_orthographic ? T(0) : pixel;
  m_view.m_orthographic       = a_camera.m_orthographic;

  a_camera.frame(m_view.m_forward, m_view.m_right, m_view.m_up);
  a_camera.horizontal(m_view.m_first, m_view.m_second);
}

template <class T, class S>
EBGEOMETRY_HOST_DEVICE
inline PixelResult
PixelQuery<T, S>::operator()(const uint32_t& a_index) const noexcept
{
  RenderDetail::Shader<T, S> shader(m_shape, m_view, m_settings);

  PixelResult result;

  if (a_index == 0U) {
    result.m_cameraInside = shader.eyeInside() ? 1U : 0U;
  }

  const Vec3T<T>& forward = m_view.m_forward;
  const Vec3T<T>& right   = m_view.m_right;
  const Vec3T<T>& up      = m_view.m_up;

  const T tanHalf = m_view.m_tanHalf;
  const T w       = T(m_settings.m_width);
  const T h       = T(m_settings.m_height);
  const T column  = T(a_index % m_settings.m_width);
  const T row     = T(a_index / m_settings.m_width);

  const uint32_t n = m_settings.m_supersampling;

  Vec3T<T> color = Vec3T<T>::zeros();

  for (uint32_t s = 0; s < n * n; s++) {
    const T dx = (T(s % n) + T(0.5)) / T(n);
    const T dy = (T(s / n) + T(0.5)) / T(n);

    // Screen coordinates: x from -w/h to w/h, y from -1 (bottom) to 1 (top), times tan(fov/2).
    const T sx = (T(2) * (column + dx) - w) / h;
    const T sy = (h - T(2) * (row + dy)) / h;
    const T x  = sx * tanHalf;
    const T y  = sy * tanHalf;

    if (n > 1U) {
      shader.jitterLight(dx, dy);
    }

    shader.aimAt(sx, sy);

    // Perspective rays leave the eye; orthographic ones are parallel, behind the shape, spread as far as the
    // perspective rays are at the target. One call to shade(): two (one per kind) copied its whole body into
    // the kernel twice, and doubled what it spills.
    const Vec3T<T> origin    = m_camera.m_orthographic
                                 ? shader.orthographicStart(m_view.m_eye + m_view.m_distance * (x * right + y * up))
                                 : m_view.m_eye;
    const Vec3T<T> direction = m_camera.m_orthographic ? forward : RenderDetail::unit(forward + x * right + y * up);
    const T        nearClip  = m_camera.m_orthographic ? shader.nearAlong(m_camera.m_nearClip) : m_camera.m_nearClip;

    color += shader.shade(origin, direction, nearClip, result);
  }

  color = color / T(n * n);

  uint32_t rgba = 0xFFU;

  for (int k = 0; k < 3; k++) {
    const T g = std::pow(Math::clamp(color[k], T(0), T(1)), T(1) / T(2.2));

    rgba |= static_cast<uint32_t>(T(255) * g + T(0.5)) << (24 - 8 * k);
  }

  result.m_rgba = rgba;

  return result;
}

namespace RenderDetail {

/**
 * @brief One pixel of a rendered image in the views PixelQuery does not draw: the views other than the shaded one
 * (see ViewMode), and the shaded view with hidden primitives or a filled part.
 * @details Internal helper; not part of the public API. A functor of its own, so that the shaded view's kernel
 * holds none of this code: on a device, every function a kernel can reach takes part in its register allocation,
 * run or not. In a cost view, the pixel's m_rgba holds its cost (at least 1; 0 is a pixel a canceled render did
 * not reach), which Renderer turns into a color once the frame's range is known.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 */
template <class T, class S>
struct InspectQuery
{
  /**
   * @brief The shape, the camera and the settings, as the shaded view's functor holds them.
   */
  PixelQuery<T, S> m_base;

  /**
   * @brief Draw pixel a_index (row a_index / width, column a_index % width).
   * @param[in] a_index Pixel index.
   * @return The pixel.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline PixelResult
  operator()(const uint32_t& a_index) const noexcept
  {
    const CameraView<T>& view     = m_base.m_view;
    const Settings<T>&   settings = m_base.m_settings;
    const Camera<T>&     camera   = m_base.m_camera;

    Shader<T, S> shader(m_base.m_shape, view, settings);

    PixelResult result;

    if (a_index == 0U) {
      result.m_cameraInside = shader.eyeInside() ? 1U : 0U;
    }

    const T w      = T(settings.m_width);
    const T h      = T(settings.m_height);
    const T column = T(a_index % settings.m_width);
    const T row    = T(a_index / settings.m_width);

    // A cost view times one ray per pixel, through its center.
    const bool     timed = settings.m_viewMode == ViewMode::CostHit || settings.m_viewMode == ViewMode::CostCrossing;
    const uint32_t n     = timed ? 1U : settings.m_supersampling;

    Vec3T<T> color = Vec3T<T>::zeros();
    uint64_t cost  = 0U;

    for (uint32_t s = 0; s < n * n; s++) {
      const T dx = (T(s % n) + T(0.5)) / T(n);
      const T dy = (T(s / n) + T(0.5)) / T(n);

      // The rays PixelQuery casts.
      const T sx = (T(2) * (column + dx) - w) / h;
      const T sy = (h - T(2) * (row + dy)) / h;
      const T x  = sx * view.m_tanHalf;
      const T y  = sy * view.m_tanHalf;

      if (n > 1U) {
        shader.jitterLight(dx, dy);
      }

      shader.aimAt(sx, sy);

      const Vec3T<T> origin =
        camera.m_orthographic
          ? shader.orthographicStart(view.m_eye + view.m_distance * (x * view.m_right + y * view.m_up))
          : view.m_eye;
      const Vec3T<T> direction =
        camera.m_orthographic ? view.m_forward : unit(view.m_forward + x * view.m_right + y * view.m_up);
      const T nearClip = camera.m_orthographic ? shader.nearAlong(camera.m_nearClip) : camera.m_nearClip;

      color += shader.inspect(origin, direction, nearClip, result, cost);
    }

    if (timed) {
      result.m_rgba = static_cast<uint32_t>(Math::clamp(cost, uint64_t(1), uint64_t(0xFFFFFFFFU)));

      return result;
    }

    color = color / T(n * n);

    uint32_t rgba = 0xFFU;

    for (int k = 0; k < 3; k++) {
      const T g = std::pow(Math::clamp(color[k], T(0), T(1)), T(1) / T(2.2));

      rgba |= static_cast<uint32_t>(T(255) * g + T(0.5)) << (24 - 8 * k);
    }

    result.m_rgba = rgba;

    return result;
  }
};

/**
 * @brief One ray of the physical view's caustic pass (Settings::m_caustics), added into a map.
 * @details Internal helper; not part of the public API. The pass's kernel, apart from the frame's, so that the
 * frame's kernels hold none of its code.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 */
template <class T, class S>
struct CausticQuery
{
  /**
   * @brief The shape, the camera and the settings.
   */
  PixelQuery<T, S> m_base;

  /**
   * @brief The map, where the pass runs.
   */
  float* m_map;

  /**
   * @brief The first ray of this launch: the pass runs in launches of a part of its rays each.
   */
  uint32_t m_first = 0;

  /**
   * @brief Send ray m_first + a_index (Shader::causticRay()).
   * @param[in] a_index Ray index within the launch.
   */
  EBGEOMETRY_HOST_DEVICE
  inline void
  operator()(const uint32_t& a_index) const noexcept
  {
    const Shader<T, S> shader(m_base.m_shape, m_base.m_view, m_base.m_settings);

    shader.causticRay(m_first + a_index, m_map);
  }
};

/**
 * @brief Zero an array of floats where it lives (the caustic map, before its pass).
 * @details Internal helper; not part of the public API.
 */
struct ZeroQuery
{
  /**
   * @brief The array.
   */
  float* m_data;

  /**
   * @brief Zero entry a_index.
   * @param[in] a_index Entry.
   */
  EBGEOMETRY_HOST_DEVICE
  inline void
  operator()(const uint32_t& a_index) const noexcept
  {
    m_data[a_index] = 0.0F;
  }
};

/**
 * @brief One pixel of a rendered image in ViewMode::Physical.
 * @details Internal helper; not part of the public API. A functor of its own, like InspectQuery, so that the other
 * views' kernels hold none of the physical view's code. The pixel's rays are averaged channel by channel: a ray through
 * a dispersive solid counts for the one channel it followed (the rays take the channels in turn), any other ray for
 * all three. With one ray per pixel, no ray disperses.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 */
template <class T, class S>
struct PhysicalQuery
{
  /**
   * @brief The shape, the camera and the settings, as the shaded view's functor holds them.
   */
  PixelQuery<T, S> m_base;

  /**
   * @brief The frame's caustic map (Settings::m_caustics), where the frame is drawn; null for none.
   */
  const float* m_caustics = nullptr;

  /**
   * @brief Draw pixel a_index (row a_index / width, column a_index % width).
   * @param[in] a_index Pixel index.
   * @return The pixel.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  inline PixelResult
  operator()(const uint32_t& a_index) const noexcept
  {
    const CameraView<T>& view     = m_base.m_view;
    const Settings<T>&   settings = m_base.m_settings;
    const Camera<T>&     camera   = m_base.m_camera;

    Shader<T, S> shader(m_base.m_shape, view, settings);

    PixelResult result;

    if (a_index == 0U) {
      result.m_cameraInside = shader.eyeInside() ? 1U : 0U;
    }

    const T w      = T(settings.m_width);
    const T h      = T(settings.m_height);
    const T column = T(a_index % settings.m_width);
    const T row    = T(a_index / settings.m_width);

    const uint32_t n = settings.m_supersampling;

    Vec3T<T> sum   = Vec3T<T>::zeros();
    Vec3T<T> count = Vec3T<T>::zeros();

    LightSamples<T> lights;

    lights.m_caustics = m_caustics;

    for (uint32_t s = 0; s < n * n; s++) {
      const T dx = (T(s % n) + T(0.5)) / T(n);
      const T dy = (T(s / n) + T(0.5)) / T(n);

      // The rays PixelQuery casts.
      const T sx = (T(2) * (column + dx) - w) / h;
      const T sy = (h - T(2) * (row + dy)) / h;
      const T x  = sx * view.m_tanHalf;
      const T y  = sy * view.m_tanHalf;

      if (n > 1U) {
        shader.jitterLight(dx, dy);
      }

      shader.aimAt(sx, sy);

      const Vec3T<T> origin =
        camera.m_orthographic
          ? shader.orthographicStart(view.m_eye + view.m_distance * (x * view.m_right + y * view.m_up))
          : view.m_eye;
      const Vec3T<T> direction =
        camera.m_orthographic ? view.m_forward : unit(view.m_forward + x * view.m_right + y * view.m_up);
      const T nearClip = camera.m_orthographic ? shader.nearAlong(camera.m_nearClip) : camera.m_nearClip;

      // The channels by diagonals of the pixel's grid of rays, so that each takes rays across the whole pixel.
      const uint32_t channel   = (n > 1U) ? (s % n + s / n) % 3U : 3U;
      bool           dispersed = false;

      if (settings.m_numLights > 0U) {
        shader.sampleLights(lights, dx, dy, s, n * n);
      }

      // The ray's place among the pixel's rays, rotated by an offset hashed from the pixel's index (in 24 bits, exact
      // in either precision), so that neighboring pixels' rays do not choose alike.
      uint32_t key = a_index * 0x9E3779B9U;

      key ^= key >> 16U;
      key *= 0x7FEB352DU;
      key ^= key >> 15U;
      key *= 0x846CA68BU;
      key ^= key >> 16U;

      const T offset = T(key >> 8U) / T(16777216);
      const T place  = (T(s) + T(0.5)) / T(n * n) + offset;

      lights.m_path  = place - std::floor(place);
      lights.m_paths = n * n;

      const Vec3T<T> color =
        shader.shadePhysical(origin, direction, nearClip, dx, dy, channel, result, dispersed, lights);

      if (dispersed) {
        sum[channel] += color[channel];
        count[channel] += T(1);
      }
      else {
        sum += color;
        count += Vec3T<T>::ones();
      }
    }

    uint32_t rgba = 0xFFU;

    for (int k = 0; k < 3; k++) {
      const T c = (count[k] > T(0)) ? sum[k] / count[k] : T(0);
      const T g = std::pow(Math::clamp(c, T(0), T(1)), T(1) / T(2.2));

      rgba |= static_cast<uint32_t>(T(255) * g + T(0.5)) << (24 - 8 * k);
    }

    result.m_rgba = rgba;

    return result;
  }
};

} // namespace RenderDetail

template <class T>
EBGEOMETRY_HOST_DEVICE
inline Array<uint32_t, Settings<T>::HiddenPrimitives>
Settings<T>::noneHidden() noexcept
{
  Array<uint32_t, HiddenPrimitives> hidden;

  for (uint32_t i = 0; i < HiddenPrimitives; i++) {
    hidden[i] = NoPrimitive;
  }

  return hidden;
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline bool
Settings<T>::hides(const uint32_t a_primitive) const noexcept
{
  bool hidden = false;

  for (uint32_t i = 0; i < HiddenPrimitives; i++) {
    hidden = hidden || (a_primitive != NoPrimitive && m_hidden[i] == a_primitive);
  }

  return hidden;
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline bool
Settings<T>::hidesAny() const noexcept
{
  bool any = false;

  for (uint32_t i = 0; i < HiddenPrimitives; i++) {
    any = any || m_hidden[i] != NoPrimitive;
  }

  return any;
}

template <class T>
Renderer<T>::Renderer(const Settings<T>& a_settings) noexcept : m_settings(a_settings)
{}

template <class T>
inline Settings<T>&
Renderer<T>::settings() noexcept
{
  return m_settings;
}

template <class T>
inline const Settings<T>&
Renderer<T>::settings() const noexcept
{
  return m_settings;
}

template <class T>
template <class S>
inline HitT<T>
Renderer<T>::pick(const S& a_shape, const Camera<T>& a_camera, const T a_column, const T a_row) const
{
  this->check(a_camera);

  // The ray PixelQuery casts through the point.
  const PixelQuery<T, S>             query(a_shape, a_camera, m_settings);
  const RenderDetail::CameraView<T>& view = query.m_view;
  const RenderDetail::Shader<T, S>   shader(a_shape, view, m_settings);

  const T w = T(m_settings.m_width);
  const T h = T(m_settings.m_height);
  const T x = (T(2) * a_column - w) / h * view.m_tanHalf;
  const T y = (h - T(2) * a_row) / h * view.m_tanHalf;

  if (a_camera.m_orthographic) {
    return shader.cast(shader.orthographicStart(view.m_eye + view.m_distance * (x * view.m_right + y * view.m_up)),
                       view.m_forward,
                       shader.nearAlong(a_camera.m_nearClip));
  }

  return shader.cast(
    view.m_eye, RenderDetail::unit(view.m_forward + x * view.m_right + y * view.m_up), a_camera.m_nearClip);
}

template <class T>
template <class S>
inline std::vector<HitT<T>>
Renderer<T>::pickAll(const S& a_shape, const Camera<T>& a_camera, const T a_column, const T a_row) const
{
  this->check(a_camera);

  // pick()'s ray.
  const PixelQuery<T, S>             query(a_shape, a_camera, m_settings);
  const RenderDetail::CameraView<T>& view = query.m_view;
  const RenderDetail::Shader<T, S>   shader(a_shape, view, m_settings);

  const T w = T(m_settings.m_width);
  const T h = T(m_settings.m_height);
  const T x = (T(2) * a_column - w) / h * view.m_tanHalf;
  const T y = (h - T(2) * a_row) / h * view.m_tanHalf;

  std::vector<HitT<T>> hits;

  if (a_camera.m_orthographic) {
    shader.castAll(shader.orthographicStart(view.m_eye + view.m_distance * (x * view.m_right + y * view.m_up)),
                   view.m_forward,
                   shader.nearAlong(a_camera.m_nearClip),
                   hits);
  }
  else {
    shader.castAll(
      view.m_eye, RenderDetail::unit(view.m_forward + x * view.m_right + y * view.m_up), a_camera.m_nearClip, hits);
  }

  return hits;
}

template <class T>
inline bool
Renderer<T>::inspecting() const noexcept
{
  return m_settings.m_viewMode != ViewMode::Shaded || m_settings.hidesAny() ||
         m_settings.m_volumePrimitive != Settings<T>::NoPrimitive || m_settings.m_peel > 0U;
}

template <class T>
inline void
Renderer<T>::check(const Camera<T>& a_camera) const
{
  EBGEOMETRY_REQUIRE(m_settings.m_width > 0U && m_settings.m_height > 0U,
                     "Render::Renderer: the image must have pixels (%u x %u)",
                     unsigned(m_settings.m_width),
                     unsigned(m_settings.m_height));
  EBGEOMETRY_REQUIRE(m_settings.m_supersampling >= 1U && m_settings.m_supersampling <= 15U,
                     "Render::Renderer: supersampling must be from 1 to 15 (%u)",
                     unsigned(m_settings.m_supersampling));
  EBGEOMETRY_REQUIRE(std::isfinite(a_camera.m_distance) && a_camera.m_distance > T(0),
                     "Render::Renderer: the camera distance must be positive and finite (%g)",
                     double(a_camera.m_distance));
  EBGEOMETRY_REQUIRE(a_camera.m_fieldOfView > T(0) && a_camera.m_fieldOfView < T(180),
                     "Render::Renderer: the field of view must be between 0 and 180 degrees (%g)",
                     double(a_camera.m_fieldOfView));
  EBGEOMETRY_REQUIRE(std::abs(a_camera.m_pitch) <= T(90),
                     "Render::Renderer: the camera pitch must be from -90 to 90 degrees (%g)",
                     double(a_camera.m_pitch));
  EBGEOMETRY_REQUIRE(std::isfinite(a_camera.m_nearClip) && a_camera.m_nearClip >= T(0),
                     "Render::Renderer: the near clip must be finite and not negative (%g)",
                     double(a_camera.m_nearClip));
  EBGEOMETRY_REQUIRE(m_settings.m_peel < MaxCrossings,
                     "Render::Renderer: the surfaces peeled must be fewer than %u (%u)",
                     unsigned(MaxCrossings),
                     unsigned(m_settings.m_peel));
  EBGEOMETRY_REQUIRE(m_settings.m_isoSpacing >= T(0),
                     "Render::Renderer: the iso-line spacing must not be negative (%g)",
                     double(m_settings.m_isoSpacing));
  EBGEOMETRY_REQUIRE(m_settings.m_gridSpacing >= T(0),
                     "Render::Renderer: the grid's spacing must not be negative (%g)",
                     double(m_settings.m_gridSpacing));
  EBGEOMETRY_REQUIRE(m_settings.m_gridOpacity >= T(0) && m_settings.m_gridOpacity <= T(1),
                     "Render::Renderer: the grid's opacity must be from 0 to 1 (%g)",
                     double(m_settings.m_gridOpacity));
  EBGEOMETRY_REQUIRE(m_settings.m_gridWidth > T(0),
                     "Render::Renderer: the grid's width must be positive (%g)",
                     double(m_settings.m_gridWidth));
  EBGEOMETRY_REQUIRE(m_settings.m_sectionFill >= T(0) && m_settings.m_sectionFill <= T(1),
                     "Render::Renderer: the section plane's fill must be from 0 to 1 (%g)",
                     double(m_settings.m_sectionFill));
  EBGEOMETRY_REQUIRE(m_settings.m_cutOpacity >= T(0) && m_settings.m_cutOpacity <= T(1),
                     "Render::Renderer: the cut face's opacity must be from 0 to 1 (%g)",
                     double(m_settings.m_cutOpacity));
  EBGEOMETRY_REQUIRE(m_settings.m_seenThroughOpacity >= T(0) && m_settings.m_seenThroughOpacity <= T(1),
                     "Render::Renderer: the opacity of the surfaces seen through must be from 0 to 1 (%g)",
                     double(m_settings.m_seenThroughOpacity));
  EBGEOMETRY_REQUIRE(m_settings.m_ghostOpacity >= T(0) && m_settings.m_ghostOpacity <= T(1),
                     "Render::Renderer: the opacity of the removed side must be from 0 to 1 (%g)",
                     double(m_settings.m_ghostOpacity));
  EBGEOMETRY_REQUIRE(m_settings.m_contourWidth >= T(0) && m_settings.m_sheetOpacity >= T(0) &&
                       m_settings.m_sheetOpacity <= T(1),
                     "Render::Renderer: the contour width must not be negative, and the sheet's opacity must be "
                     "from 0 to 1 (%g, %g)",
                     double(m_settings.m_contourWidth),
                     double(m_settings.m_sheetOpacity));
  EBGEOMETRY_REQUIRE(m_settings.m_shininess >= T(1),
                     "Render::Renderer: the shininess must be at least 1 (%g)",
                     double(m_settings.m_shininess));
  EBGEOMETRY_REQUIRE(m_settings.m_lightIntensity >= T(0) && m_settings.m_ambient >= T(0) &&
                       m_settings.m_specular >= T(0) && m_settings.m_floorCellSize >= T(0) &&
                       m_settings.m_lightSize >= T(0),
                     "Render::Renderer: the light intensity, ambient level, specular strength, floor cell size and "
                     "light size must not be negative (%g, %g, %g, %g, %g)",
                     double(m_settings.m_lightIntensity),
                     double(m_settings.m_ambient),
                     double(m_settings.m_specular),
                     double(m_settings.m_floorCellSize),
                     double(m_settings.m_lightSize));
  EBGEOMETRY_REQUIRE(m_settings.m_fillIntensity >= T(0),
                     "Render::Renderer: the fill light's intensity must not be negative (%g)",
                     double(m_settings.m_fillIntensity));
  EBGEOMETRY_REQUIRE(m_settings.m_shoulder >= T(0) && m_settings.m_shoulder <= T(1),
                     "Render::Renderer: the shoulder must be from 0 to 1 (%g)",
                     double(m_settings.m_shoulder));
  EBGEOMETRY_REQUIRE(
    m_settings.m_exposure >= T(-32) && m_settings.m_exposure <= T(32) && uint8_t(m_settings.m_toneMap) < NumToneMaps,
    "Render::Renderer: the exposure must be from -32 to 32, and the tone map one of ToneMap's (%g, %u)",
    double(m_settings.m_exposure),
    unsigned(m_settings.m_toneMap));
  EBGEOMETRY_REQUIRE(m_settings.m_causticRays >= 1U && m_settings.m_causticRays <= 4096U &&
                       m_settings.m_causticSize >= 1U && m_settings.m_causticSize <= 4096U &&
                       std::isfinite(m_settings.m_causticExtent) && m_settings.m_causticExtent > T(0),
                     "Render::Renderer: the caustic pass's rays and map size must be from 1 to 4096, and its extent "
                     "positive (%u, %u, %g)",
                     unsigned(m_settings.m_causticRays),
                     unsigned(m_settings.m_causticSize),
                     double(m_settings.m_causticExtent));
  EBGEOMETRY_REQUIRE(m_settings.m_numLights <= Settings<T>::MaxLights,
                     "Render::Renderer: there are at most %u lights (%u)",
                     unsigned(Settings<T>::MaxLights),
                     unsigned(m_settings.m_numLights));

  for (uint32_t i = 0; i < m_settings.m_numLights; i++) {
    const Light<T>& light = m_settings.m_lights[i];

    EBGEOMETRY_REQUIRE(uint8_t(light.m_kind) < NumLightKinds && light.m_intensity >= T(0) && light.m_radius >= T(0) &&
                         light.m_width >= T(0) && light.m_height >= T(0),
                       "Render::Renderer: light %u's kind must be one of LightKind's, and its intensity and size must "
                       "not be negative (%u, %g, %g, %g, %g)",
                       unsigned(i),
                       unsigned(light.m_kind),
                       double(light.m_intensity),
                       double(light.m_radius),
                       double(light.m_width),
                       double(light.m_height));
    EBGEOMETRY_REQUIRE(light.m_kind == LightKind::Point || light.m_direction.length2() > T(0),
                       "Render::Renderer: light %u, a spot or a rectangle, must have a direction",
                       unsigned(i));
    EBGEOMETRY_REQUIRE(light.m_kind != LightKind::Spot || (light.m_cone > T(0) && light.m_cone <= T(90) &&
                                                           light.m_softness >= T(0) && light.m_softness <= T(1)),
                       "Render::Renderer: light %u's cone must be above 0 and at most 90 degrees, and its softness "
                       "from 0 to 1 (%g, %g)",
                       unsigned(i),
                       double(light.m_cone),
                       double(light.m_softness));
    EBGEOMETRY_REQUIRE(light.m_copies >= 1U && light.m_rows >= 1U &&
                         uint64_t(light.m_copies) * uint64_t(light.m_rows) <= Settings<T>::MaxLightCopies,
                       "Render::Renderer: light %u must have at least one copy and one row, and at most %u copies "
                       "(%u x %u)",
                       unsigned(i),
                       unsigned(Settings<T>::MaxLightCopies),
                       unsigned(light.m_copies),
                       unsigned(light.m_rows));
  }
  EBGEOMETRY_REQUIRE(m_settings.m_insideSaturation >= T(0) && m_settings.m_insideSaturation <= T(1) &&
                       m_settings.m_insideBrightness >= T(0) && m_settings.m_insideBrightness <= T(1),
                     "Render::Renderer: the saturation and brightness kept from inside must be from 0 to 1 (%g, %g)",
                     double(m_settings.m_insideSaturation),
                     double(m_settings.m_insideBrightness));
  EBGEOMETRY_REQUIRE(m_settings.m_floorFade > T(0) && m_settings.m_floorReflectance >= T(0) &&
                       m_settings.m_floorReflectance <= T(1),
                     "Render::Renderer: the floor's fade must be positive and its reflectance from 0 to 1 (%g, %g)",
                     double(m_settings.m_floorFade),
                     double(m_settings.m_floorReflectance));
  EBGEOMETRY_REQUIRE(m_settings.m_softboxes <= Settings<T>::MaxSoftboxes && m_settings.m_softboxIntensity >= T(0),
                     "Render::Renderer: there must be at most %u softboxes, of a brightness of 0 or more (%u, %g)",
                     unsigned(Settings<T>::MaxSoftboxes),
                     unsigned(m_settings.m_softboxes),
                     double(m_settings.m_softboxIntensity));
  EBGEOMETRY_REQUIRE(a_camera.m_up.length() > T(0), "Render::Renderer: the camera's up axis must not be zero");
  EBGEOMETRY_REQUIRE(m_settings.m_light.length() > T(0), "Render::Renderer: the light direction must not be zero");
  EBGEOMETRY_REQUIRE(!m_settings.m_section || m_settings.m_sectionNormal.length() > T(0),
                     "Render::Renderer: the section plane's normal must not be zero");
  EBGEOMETRY_REQUIRE(m_settings.m_xrayOpacity >= T(0) && m_settings.m_xrayOpacity <= T(1) &&
                       m_settings.m_volumeOpacity >= T(0) && m_settings.m_volumeOpacity <= T(1),
                     "Render::Renderer: the x-ray's and the fill's opacities must be from 0 to 1 (%g, %g)",
                     double(m_settings.m_xrayOpacity),
                     double(m_settings.m_volumeOpacity));
}

template <class T>
inline Stats
Renderer<T>::collect(const std::vector<RenderDetail::StoredPixel>& a_results,
                     std::vector<uint32_t>&                        a_primitives,
                     Image&                                        a_image,
                     const CostUnit                                a_unit,
                     const double                                  a_seconds) const
{
  a_image.m_width  = m_settings.m_width;
  a_image.m_height = m_settings.m_height;
  a_image.m_pixels.resize(a_results.size());
  a_image.m_primitives.swap(a_primitives);
  a_primitives.clear();

  Stats stats;

  for (size_t i = 0; i < a_results.size(); i++) {
    a_image.m_pixels[i] = a_results[i].m_rgba;

    stats.m_hits += a_results[i].m_hits;
    stats.m_insideHits += a_results[i].m_insideHits;
    stats.m_unresolved += a_results[i].m_unresolved;
  }

  const bool     timed = m_settings.m_viewMode == ViewMode::CostHit || m_settings.m_viewMode == ViewMode::CostCrossing;
  const uint64_t n     = timed ? 1U : m_settings.m_supersampling;

  stats.m_rays         = uint64_t(a_results.size()) * n * n;
  stats.m_cameraInside = !a_results.empty() && a_results.front().m_cameraInside != 0U;

  if (timed) {
    // Each pixel holds its cost (0 where a canceled render did not reach it): colored on a log scale over the
    // frame's costs without the cheapest and the dearest hundredth of its pixels, which a thread interrupted
    // mid-ray (a whole row of slow pixels on the host) would otherwise stretch the scale with. The costs are put in
    // buckets of a sixteenth of a doubling, from their bits alone, so that this pass, run on the host after a
    // device render too, takes no sort and no logarithm per pixel: one pass to count, one to color.
    constexpr uint32_t PerDoubling = 16;
    constexpr uint32_t Buckets     = 32 * PerDoubling;

    // The highest set bit of a cost, and its bucket: that bit and the four below it.
    const auto highestBit = [](uint32_t a_cost) noexcept {
      uint32_t exponent = 0;

      for (uint32_t shift = 16; shift > 0; shift /= 2) {
        if ((a_cost >> shift) != 0U) {
          a_cost >>= shift;
          exponent += shift;
        }
      }

      return exponent;
    };

    const auto bucketOf = [&highestBit](const uint32_t a_cost) noexcept {
      const uint32_t exponent = highestBit(a_cost);
      const uint32_t fraction =
        (exponent >= 4U) ? (a_cost >> (exponent - 4U)) & 15U : (a_cost << (4U - exponent)) & 15U;

      return exponent * PerDoubling + fraction;
    };

    std::vector<uint64_t> counts(Buckets, 0U);

    uint64_t total = 0;

    for (const uint32_t cost : a_image.m_pixels) {
      if (cost != 0U) {
        counts[bucketOf(cost)]++;
        total++;
      }
    }

    // The buckets of the cheapest and the dearest pixel kept, a hundredth of the pixels cut from either end.
    const uint64_t cut  = total / 100U;
    uint32_t       low  = 0;
    uint32_t       high = Buckets - 1U;

    for (uint64_t below = 0; low < Buckets - 1U && below + counts[low] <= cut; low++) {
      below += counts[low];
    }

    for (uint64_t above = 0; high > low && above + counts[high] <= cut; high--) {
      above += counts[high];
    }

    std::vector<uint32_t> colors(Buckets);

    for (uint32_t b = 0; b < Buckets; b++) {
      colors[b] = costColor((high > low) ? (double(b) - double(low)) / double(high - low) : 0.0);
    }

    for (uint32_t& pixel : a_image.m_pixels) {
      if (pixel != 0U) {
        pixel = colors[bucketOf(pixel)];
      }
    }

    // A bucket's cost is that of its lower end: 2^(b / 16).
    const auto costOf = [](const uint32_t a_bucket) { return std::exp2(double(a_bucket) / double(PerDoubling)); };

    stats.m_costUnit = a_unit;
    stats.m_costLow  = (total == 0U) ? 0.0 : costOf(low);
    stats.m_costHigh = (total == 0U) ? 0.0 : costOf(high);

    // The rays traced: those of the pixels reached, which a canceled render does not all reach.
    stats.m_raysPerSecond = (a_seconds > 0.0) ? double(total) / a_seconds : 0.0;
  }

  return stats;
}

template <class T>
template <class S>
inline Stats
Renderer<T>::render(const S& a_shape, const Camera<T>& a_camera, Image& a_image) const
{
  const std::atomic<bool> never{false};

  return this->render(a_shape, a_camera, a_image, never);
}

template <class T>
template <class S>
inline Stats
Renderer<T>::render(const S&                 a_shape,
                    const Camera<T>&         a_camera,
                    Image&                   a_image,
                    const std::atomic<bool>& a_cancel,
                    std::atomic<uint32_t>*   a_rowsDone) const
{
  static_assert(isShape<S>, "Render::Renderer: the object to render must be a shape (see isShape)");

  this->check(a_camera);

  const PixelQuery<T, S> query{a_shape, a_camera, m_settings};

  if (m_settings.m_viewMode == ViewMode::Physical) {
    // The caustic pass first, its map read by the frame's floor.
    const std::vector<float> caustics =
      m_settings.m_caustics ? this->causticMapOnHost(query, &a_cancel) : std::vector<float>();

    return this->renderOnHost(RenderDetail::PhysicalQuery<T, S>{query, caustics.empty() ? nullptr : caustics.data()},
                              a_image,
                              a_cancel,
                              a_rowsDone);
  }

  if (this->inspecting()) {
    return this->renderOnHost(RenderDetail::InspectQuery<T, S>{query}, a_image, a_cancel, a_rowsDone);
  }

  return this->renderOnHost(query, a_image, a_cancel, a_rowsDone);
}

template <class T>
template <class S>
inline std::vector<float>
Renderer<T>::causticMapOnHost(const PixelQuery<T, S>& a_query, const std::atomic<bool>* a_cancel) const
{
  const RenderDetail::Shader<T, S> probe(a_query.m_shape, a_query.m_view, m_settings);

  if (!probe.causticsShown()) {
    return std::vector<float>();
  }

  const uint32_t n        = m_settings.m_causticSize;
  const size_t   cells    = size_t(3) * size_t(n) * size_t(n);
  const uint32_t rays     = probe.causticRays();
  const uint32_t hardware = std::thread::hardware_concurrency();
  const uint32_t asked    = Math::max(1U, (m_settings.m_threads > 0U) ? m_settings.m_threads : hardware);

  // As many maps as fit in a budget of a gigabyte, so that a large map does not take a map's memory per thread.
  constexpr size_t budget  = size_t(1) << 30U;
  const size_t     fitting = budget / (cells * sizeof(float));
  const uint32_t   threads = uint32_t(Math::max(size_t(1), Math::min(size_t(asked), fitting)));

  // Each thread into a map of its own, its share of the rays interleaved with the others', the maps summed after.
  std::vector<std::vector<float>> maps(threads);
  std::vector<std::thread>        pool;

  const auto work = [&](const uint32_t a_thread) {
    const RenderDetail::Shader<T, S> shader(a_query.m_shape, a_query.m_view, m_settings);

    maps[a_thread].assign(cells, 0.0F);

    for (uint32_t i = a_thread; i < rays; i += threads) {
      if ((i / threads) % 4096U == 0U && a_cancel != nullptr && a_cancel->load(std::memory_order_relaxed)) {
        return;
      }

      shader.causticRay(i, maps[a_thread].data());
    }
  };

  pool.reserve(threads - 1U);

  for (uint32_t t = 1; t < threads; t++) {
    pool.emplace_back(work, t);
  }

  work(0U);

  for (std::thread& thread : pool) {
    thread.join();
  }

  for (uint32_t t = 1; t < threads; t++) {
    for (size_t c = 0; c < cells; c++) {
      maps[0][c] += maps[t][c];
    }
  }

  return std::move(maps[0]);
}

template <class T>
template <class Q>
inline Stats
Renderer<T>::renderOnHost(const Q&                 a_query,
                          Image&                   a_image,
                          const std::atomic<bool>& a_cancel,
                          std::atomic<uint32_t>*   a_rowsDone) const
{
  const uint32_t width  = m_settings.m_width;
  const uint32_t height = m_settings.m_height;

  const Q& query = a_query;

  // Pixels not reached by a canceled render stay black.
  std::vector<RenderDetail::StoredPixel> results(size_t(width) * size_t(height));
  std::vector<uint32_t>                  primitives(m_settings.m_recordPrimitives ? results.size() : 0U, 0xFFFFFFFFU);

  // Each thread takes the next row until none are left, so slow rows do not hold the others back.
  std::atomic<uint32_t> next{0};
  std::atomic<bool>     stopped{false};

  const auto work = [&query, &results, &primitives, &next, &stopped, &a_cancel, a_rowsDone, width, height]() {
    for (uint32_t row = next++; row < height; row = next++) {
      for (uint32_t column = 0; column < width; column++) {
        // The flag is read at every pixel, not every row: a row of a full frame with shadows and occlusion can take
        // far longer than a viewer may wait to stop it (a click during refinement).
        if (a_cancel.load(std::memory_order_relaxed)) {
          stopped = true;

          return;
        }

        const uint32_t    index  = row * width + column;
        const PixelResult result = query(index);

        results[index] = RenderDetail::StoredPixel::of(result);

        if (!primitives.empty()) {
          primitives[index] = result.m_primitive;
        }
      }

      if (a_rowsDone != nullptr) {
        (*a_rowsDone)++;
      }
    }
  };

  const uint32_t hardware = std::thread::hardware_concurrency();
  const uint32_t threads =
    Math::min(height, (m_settings.m_threads > 0U) ? m_settings.m_threads : Math::max(1U, hardware));

  std::vector<std::thread> pool;

  pool.reserve(threads - 1U);

  // The tracing only, for Stats::m_raysPerSecond: from the first thread started to the last joined.
  const auto start = std::chrono::steady_clock::now();

  for (uint32_t i = 1; i < threads; i++) {
    pool.emplace_back(work);
  }

  work();

  for (auto& thread : pool) {
    thread.join();
  }

  const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();

  Stats stats = this->collect(results, primitives, a_image, CostUnit::Nanoseconds, seconds);

  stats.m_complete = !stopped;

  return stats;
}

template <class T>
template <class S>
inline Stats
Renderer<T>::renderOnDevice(const S& a_deviceShape, const Camera<T>& a_camera, Image& a_image) const
{
  return this->renderFrameOnDevice(a_deviceShape, a_camera, a_image, nullptr, nullptr);
}

template <class T>
template <class S>
inline Stats
Renderer<T>::renderOnDevice(const S&                 a_deviceShape,
                            const Camera<T>&         a_camera,
                            Image&                   a_image,
                            const std::atomic<bool>& a_cancel,
                            std::atomic<uint32_t>*   a_rowsDone) const
{
  return this->renderFrameOnDevice(a_deviceShape, a_camera, a_image, &a_cancel, a_rowsDone);
}

template <class T>
template <class S>
inline Stats
Renderer<T>::renderFrameOnDevice(const S&                 a_deviceShape,
                                 const Camera<T>&         a_camera,
                                 Image&                   a_image,
                                 const std::atomic<bool>* a_cancel,
                                 std::atomic<uint32_t>*   a_rowsDone) const
{
  static_assert(isShape<S>, "Render::Renderer: the object to render must be a shape (see isShape)");
  static_assert(std::is_trivially_copyable_v<PixelQuery<T, S>>,
                "Render::Renderer: the shape must be trivially copyable to render it on a device");

  this->check(a_camera);

  const PixelQuery<T, S> query{a_deviceShape, a_camera, m_settings};

  if (m_settings.m_viewMode == ViewMode::Physical) {
#if defined(EBGEOMETRY_CUDA) || defined(EBGEOMETRY_HIP)
    // The caustic pass first, in a kernel of its own into one map on the device, which the frame's floor reads.
    if (m_settings.m_caustics && RenderDetail::Shader<T, S>(a_deviceShape, query.m_view, m_settings).causticsShown()) {
      const uint32_t n     = m_settings.m_causticSize;
      const size_t   bytes = sizeof(float) * size_t(3) * size_t(n) * size_t(n);
      const uint32_t rays  = RenderDetail::Shader<T, S>(a_deviceShape, query.m_view, m_settings).causticRays();

      // The map, freed however the frame ends.
      struct DeviceMap
      {
        float* m_data = nullptr;

        ~DeviceMap()
        {
          if (m_data != nullptr) {
            (void)GPU::memFree(m_data);
          }
        }
      } map;

      EBGEOMETRY_GPU_CHECK(GPU::memAlloc(reinterpret_cast<void**>(&map.m_data), bytes));

      GPU::parallelFor(bytes / sizeof(float), RenderDetail::ZeroQuery{map.m_data});

      // The pass in launches of a few million rays, so that a frame asked to stop does not wait for all of it, and
      // a display's device is not held by one long launch.
      constexpr uint32_t chunk = 1U << 22U;

      for (uint32_t first = 0; first < rays; first += chunk) {
        if (a_cancel != nullptr && a_cancel->load(std::memory_order_relaxed)) {
          break;
        }

        const uint32_t count = (rays - first < chunk) ? rays - first : chunk;

        GPU::parallelFor(size_t(count), RenderDetail::CausticQuery<T, S>{query, map.m_data, first});
      }

      return this->renderFrameWith(RenderDetail::PhysicalQuery<T, S>{query, map.m_data}, a_image, a_cancel, a_rowsDone);
    }

    return this->renderFrameWith(RenderDetail::PhysicalQuery<T, S>{query}, a_image, a_cancel, a_rowsDone);
#else
    // Without a device, the pass runs on the host, as render() runs it.
    const std::vector<float> caustics =
      m_settings.m_caustics ? this->causticMapOnHost(query, a_cancel) : std::vector<float>();

    return this->renderFrameWith(RenderDetail::PhysicalQuery<T, S>{query, caustics.empty() ? nullptr : caustics.data()},
                                 a_image,
                                 a_cancel,
                                 a_rowsDone);
#endif
  }

  if (this->inspecting()) {
    return this->renderFrameWith(RenderDetail::InspectQuery<T, S>{query}, a_image, a_cancel, a_rowsDone);
  }

  return this->renderFrameWith(query, a_image, a_cancel, a_rowsDone);
}

template <class T>
template <class Q>
inline Stats
Renderer<T>::renderFrameWith(const Q&                 a_query,
                             Image&                   a_image,
                             const std::atomic<bool>* a_cancel,
                             std::atomic<uint32_t>*   a_rowsDone) const
{
  const uint32_t width  = m_settings.m_width;
  const uint32_t height = m_settings.m_height;
  const size_t   pixels = size_t(width) * size_t(height);

  const Q& query = a_query;

  // Pixels not reached by a canceled render stay black.
  std::vector<RenderDetail::StoredPixel> results(pixels);
  std::vector<uint32_t>                  primitives(m_settings.m_recordPrimitives ? pixels : 0U, 0xFFFFFFFFU);

  bool stopped = false;

  // The tracing only, for Stats::m_raysPerSecond: each launch until it completes (GPU::parallelFor() waits for the
  // device), not allocating the buffers or copying the image back.
  double seconds = 0.0;

  const auto traced = [&seconds](const size_t a_n, const auto& a_frame) {
    const auto start = std::chrono::steady_clock::now();

    GPU::parallelFor(a_n, a_frame);

    seconds += std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
  };

#if defined(EBGEOMETRY_CUDA) || defined(EBGEOMETRY_HIP)
  // One launch over the whole frame, into one buffer in device memory that is copied back once at the end.
  // A launch per band of rows, checking the cancel flag between them, waits for each band's slowest block
  // and leaves the device partly idle at its end: 8 bands took 1.6-2 times as long as one launch. Row-major
  // pixel order measured fastest (tiles, shuffled segments and shuffled pixels were all slower).
  RenderDetail::StoredPixel* buffer = nullptr;
  uint32_t*                  ids    = nullptr;

  RenderDetail::FrameOfPixels<Q> frame{query, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, width};

  const bool launch = (a_cancel == nullptr) || !a_cancel->load(std::memory_order_relaxed);

  if (launch) {
    EBGEOMETRY_GPU_CHECK(GPU::memAlloc(reinterpret_cast<void**>(&buffer), sizeof(RenderDetail::StoredPixel) * pixels));

    if (!primitives.empty()) {
      EBGEOMETRY_GPU_CHECK(GPU::memAlloc(reinterpret_cast<void**>(&ids), sizeof(uint32_t) * pixels));
    }

    frame.m_results    = buffer;
    frame.m_primitives = ids;
  }

  if (a_cancel == nullptr) {
    traced(pixels, frame);
  }
  else if (!launch) {
    stopped = true;
  }
  else {
    // While this thread waits for the launch, another passes the cancel flag to the device and the progress
    // back. The kernel reads the flag from device memory, where that thread copies it on a stream of its own,
    // which runs alongside the kernel; read from host memory mapped into the device's, the flag would cost every
    // pixel a read across the bus, longer than the frame itself. The kernel writes the
    // progress, once a row, to that mapped memory, passed to it as it is, which unified virtual addressing
    // (every 64-bit CUDA and HIP platform) allows. Whether a pixel skipped its work, which says whether the
    // render completed, and the count of rows are in device memory too.
    uint32_t*   mapped = nullptr; // The progress, then a 1 to copy to the device's flag.
    uint32_t*   counts = nullptr; // Whether a pixel skipped its work, the rows, the cancel flag.
    GPU::Stream stream = nullptr;

    const uint32_t zeros[3] = {0U, 0U, 0U};

    EBGEOMETRY_GPU_CHECK(GPU::memAllocHostMapped(reinterpret_cast<void**>(&mapped), 2U * sizeof(uint32_t)));
    EBGEOMETRY_GPU_CHECK(GPU::memAlloc(reinterpret_cast<void**>(&counts), 3U * sizeof(uint32_t)));
    EBGEOMETRY_GPU_CHECK(GPU::memcpy(counts, zeros, 3U * sizeof(uint32_t), GPU::MemcpyHostToDevice));
    EBGEOMETRY_GPU_CHECK(GPU::streamCreateNonBlocking(&stream));

    volatile uint32_t* const progress = mapped;

    *progress = 0U;
    mapped[1] = 1U;

    frame.m_cancel   = counts + 2;
    frame.m_skipped  = counts;
    frame.m_rows     = counts + 1;
    frame.m_progress = progress;

    std::mutex              mutex;
    std::condition_variable wake;
    bool                    finished = false;
    uint32_t                shown    = 0; // Rows added to a_rowsDone.

    const auto report = [a_rowsDone, &shown](const uint32_t a_rows) {
      if (a_rows > shown) {
        if (a_rowsDone != nullptr) {
          (*a_rowsDone) += a_rows - shown;
        }

        shown = a_rows;
      }
    };

    // EBGEOMETRY_GPU_CHECK aborts, never throws, so a failed copy here ends the program rather than this thread.
    std::thread relay([&]() {
      std::unique_lock<std::mutex> lock(mutex);

      bool sent = false;

      while (!finished) {
        if (!sent && a_cancel->load(std::memory_order_relaxed)) {
          EBGEOMETRY_GPU_CHECK(
            GPU::memcpyAsync(counts + 2, mapped + 1, sizeof(uint32_t), GPU::MemcpyHostToDevice, stream));

          sent = true;
        }

        report(*progress);

        wake.wait_for(lock, std::chrono::milliseconds(1));
      }
    });

    traced(pixels, frame);

    {
      const std::lock_guard<std::mutex> lock(mutex);

      finished = true;
    }

    wake.notify_one();
    relay.join();

    uint32_t done[2] = {0U, 0U};

    EBGEOMETRY_GPU_CHECK(GPU::streamSynchronize(stream));
    EBGEOMETRY_GPU_CHECK(GPU::streamDestroy(stream));
    EBGEOMETRY_GPU_CHECK(GPU::memcpy(done, counts, 2U * sizeof(uint32_t), GPU::MemcpyDeviceToHost));
    EBGEOMETRY_GPU_CHECK(GPU::memFree(counts));
    EBGEOMETRY_GPU_CHECK(GPU::memFreeHost(mapped));

    report(done[1]);

    stopped = done[0] != 0U;
  }

  if (launch) {
    EBGEOMETRY_GPU_CHECK(
      GPU::memcpy(results.data(), buffer, sizeof(RenderDetail::StoredPixel) * pixels, GPU::MemcpyDeviceToHost));
    EBGEOMETRY_GPU_CHECK(GPU::memFree(buffer));

    if (ids != nullptr) {
      EBGEOMETRY_GPU_CHECK(GPU::memcpy(primitives.data(), ids, sizeof(uint32_t) * pixels, GPU::MemcpyDeviceToHost));
      EBGEOMETRY_GPU_CHECK(GPU::memFree(ids));
    }
  }
#else
  // A host loop: one launch over the frame, or, when the render can be canceled, one per row, with the flag
  // checked between them.
  RenderDetail::FrameOfPixels<Q> frame{query,
                                       results.data(),
                                       primitives.empty() ? nullptr : primitives.data(),
                                       nullptr,
                                       nullptr,
                                       nullptr,
                                       nullptr,
                                       0U,
                                       width};

  if (a_cancel == nullptr) {
    traced(pixels, frame);
  }
  else {
    for (uint32_t row = 0; row < height; row++) {
      if (a_cancel->load(std::memory_order_relaxed)) {
        stopped = true;

        break;
      }

      frame.m_first = row * width;

      traced(width, frame);

      if (a_rowsDone != nullptr) {
        (*a_rowsDone)++;
      }
    }
  }
#endif

  // A device counts clock cycles, reported as they are; a build without one times its host loop in nanoseconds.
#if defined(EBGEOMETRY_CUDA) || defined(EBGEOMETRY_HIP)
  constexpr CostUnit unit = CostUnit::Cycles;
#else
  constexpr CostUnit unit = CostUnit::Nanoseconds;
#endif

  Stats stats = this->collect(results, primitives, a_image, unit, seconds);

  stats.m_complete = !stopped;

  return stats;
}

} // namespace EBGeometry::Render

#endif
