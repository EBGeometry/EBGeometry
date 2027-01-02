// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_RenderFinish.hpp
 * @brief  Render::Finish, how a surface reflects and transmits light in the physical view, and the named finishes.
 * @details Apart from EBGeometry_Render.hpp, which includes it, so that what only names finishes (RegionNames, the
 * .ebg language) does not include the renderer.
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_RENDERFINISH_HPP
#define EBGEOMETRY_RENDERFINISH_HPP

// Std includes
#include <cstdint>
#include <string_view>

// Our includes
#include "EBGeometry_GPU.hpp"

namespace EBGeometry::Render {

/**
 * @brief How a surface reflects and transmits light in ViewMode::Physical (a metallic-roughness model); its color is
 * the one it has in the other views.
 * @tparam T Floating-point precision.
 */
template <class T>
struct Finish
{
  /**
   * @brief From 0, a dielectric (paint, plastic, glass), to 1, a metal, reflecting in its color.
   */
  T m_metallic = T(0);

  /**
   * @brief From 0, a mirror, to 1, fully rough. A rougher surface blurs what it reflects, or refracts, over a pixel's
   * rays (Settings::m_supersampling).
   */
  T m_roughness = T(0.5);

  /**
   * @brief From 0, opaque, to 1, clear (a dielectric only): the solid is tinted by its color with the depth light
   * travels through it.
   */
  T m_transmission = T(0);

  /**
   * @brief The index of refraction of a transmissive solid (water 1.33, glass about 1.5).
   */
  T m_ior = T(1.5);

  /**
   * @brief From 0, new, to 1, worn: patches rougher and darker, a fine grain and small dents (opaque surfaces).
   */
  T m_wear = T(0);

  /**
   * @brief From 0 to 1, brushed: fine streaks along the scene's up axis (opaque surfaces).
   */
  T m_brush = T(0);

  /**
   * @brief The Abbe number of a transmissive solid's dispersion (crown glass about 58, flint glass about 30), or 0 for
   * none. A dispersive solid refracts red, green and blue by slightly different indices around m_ior; each of a pixel's
   * rays follows one of them, so the colors separate only with Settings::m_supersampling above 1.
   */
  T m_abbe = T(0);

  /**
   * @brief A thin-walled solid (transmissive only): a pane, a bottle's wall, a bubble. It reflects by the Fresnel term
   * of m_ior, but lets light through unbent, tinted halfway towards its color at each surface it crosses rather than by
   * depth; it disperses nothing and focuses no caustics.
   */
  bool m_thin = false;
};

/**
 * @brief How many named finishes there are (see finishName(), finishByName()).
 */
inline constexpr uint32_t NumFinishes = 14;

/**
 * @brief A named finish's name, as the .ebg view block writes it: "polished_metal", "metal", "brushed_metal",
 * "worn_metal", "rough_metal", "glossy", "satin", "matte", "rubber", "weathered", "clear", "frosted", "liquid" or
 * "thin_glass" (clear and thin-walled, Finish::m_thin). Each
 * takes the surface's color, so one finish serves many materials (a metal in gold or in steel gray).
 * @param[in] a_finish The finish's number, from 0 to NumFinishes - 1.
 * @return Its name, or an empty string past the last.
 */
EBGEOMETRY_HOST
inline const char*
finishName(uint32_t a_finish) noexcept;

/**
 * @brief The named finish of a name (see finishName()).
 * @details Sets every field of a_finish; none of the named finishes disperses (m_abbe 0), and only "thin_glass" is
 * thin-walled.
 * @tparam T Floating-point precision.
 * @param[in]  a_name   The name.
 * @param[out] a_finish The finish, if the name is one; unchanged otherwise.
 * @return True if the name is a finish's.
 */
template <class T>
EBGEOMETRY_HOST
inline bool
finishByName(std::string_view a_name, Finish<T>& a_finish) noexcept;

namespace RenderDetail {

/**
 * @brief The named finishes, in the order of their numbers (see finishName()).
 * @details Internal helper; not part of the public API.
 */
struct NamedFinish
{
  /**
   * @brief The name.
   */
  const char* m_name;

  /**
   * @brief Finish::m_metallic.
   */
  double m_metallic;

  /**
   * @brief Finish::m_roughness.
   */
  double m_roughness;

  /**
   * @brief Finish::m_transmission.
   */
  double m_transmission;

  /**
   * @brief Finish::m_ior.
   */
  double m_ior;

  /**
   * @brief Finish::m_wear.
   */
  double m_wear;

  /**
   * @brief Finish::m_brush.
   */
  double m_brush;

  /**
   * @brief Finish::m_thin.
   */
  bool m_thin;
};

/**
 * @brief The named finish of a number.
 * @param[in] a_finish The number, below NumFinishes.
 * @return The finish.
 */
EBGEOMETRY_HOST
inline const NamedFinish&
namedFinish(const uint32_t a_finish) noexcept
{
  static const NamedFinish finishes[NumFinishes] = {{"polished_metal", 1.0, 0.05, 0.0, 1.5, 0.0, 0.0, false},
                                                    {"metal", 1.0, 0.25, 0.0, 1.5, 0.0, 0.0, false},
                                                    {"brushed_metal", 1.0, 0.35, 0.0, 1.5, 0.0, 1.0, false},
                                                    {"worn_metal", 1.0, 0.35, 0.0, 1.5, 0.6, 0.0, false},
                                                    {"rough_metal", 1.0, 0.6, 0.0, 1.5, 0.0, 0.0, false},
                                                    {"glossy", 0.0, 0.1, 0.0, 1.5, 0.0, 0.0, false},
                                                    {"satin", 0.0, 0.35, 0.0, 1.5, 0.0, 0.0, false},
                                                    {"matte", 0.0, 0.7, 0.0, 1.5, 0.0, 0.0, false},
                                                    {"rubber", 0.0, 0.9, 0.0, 1.5, 0.0, 0.0, false},
                                                    {"weathered", 0.0, 0.8, 0.0, 1.5, 0.5, 0.0, false},
                                                    {"clear", 0.0, 0.0, 1.0, 1.5, 0.0, 0.0, false},
                                                    {"frosted", 0.0, 0.4, 1.0, 1.5, 0.0, 0.0, false},
                                                    {"liquid", 0.0, 0.0, 1.0, 1.33, 0.0, 0.0, false},
                                                    {"thin_glass", 0.0, 0.0, 1.0, 1.5, 0.0, 0.0, true}};

  return finishes[a_finish];
}

} // namespace RenderDetail

EBGEOMETRY_HOST
inline const char*
finishName(const uint32_t a_finish) noexcept
{
  return (a_finish < NumFinishes) ? RenderDetail::namedFinish(a_finish).m_name : "";
}

template <class T>
EBGEOMETRY_HOST
inline bool
finishByName(const std::string_view a_name, Finish<T>& a_finish) noexcept
{
  for (uint32_t i = 0; i < NumFinishes; i++) {
    const RenderDetail::NamedFinish& named = RenderDetail::namedFinish(i);

    if (a_name == named.m_name) {
      a_finish.m_metallic     = T(named.m_metallic);
      a_finish.m_roughness    = T(named.m_roughness);
      a_finish.m_transmission = T(named.m_transmission);
      a_finish.m_ior          = T(named.m_ior);
      a_finish.m_wear         = T(named.m_wear);
      a_finish.m_brush        = T(named.m_brush);
      a_finish.m_abbe         = T(0);
      a_finish.m_thin         = named.m_thin;

      return true;
    }
  }

  return false;
}

} // namespace EBGeometry::Render

#endif
