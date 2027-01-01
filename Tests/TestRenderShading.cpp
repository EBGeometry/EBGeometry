// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// Test suite for the renderer's shading: coloring by primitive color or normal, the light, fill light, ambient level,
// highlights and shoulder, the backdrop and the floor, and the looks that set them.

#include "EBGeometry.hpp"
#include "TestDeath.hpp"
#include "TestFloatingPointUtils.hpp"
#include "TestLocale.hpp"
#include "TestRenderHelpers.hpp"
#include "TestTapeUtils.hpp"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <string>
#include <vector>

#include <catch2/catch_template_test_macros.hpp>

using namespace EBGeometry;
using namespace EBGeometryTestRender;

TEMPLATE_TEST_CASE("Render: a primitive color set in the table replaces the palette's for that primitive only",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  // Leaf 0 is the sphere on the left, leaf 1 the one on the right.
  const TestUtils::Compiled<T> pair(
    Union(SphereSDF<T>(Vec3(T(-1), T(0), T(0)), T(0.6)), SphereSDF<T>(Vec3(T(1), T(0), T(0)), T(0.6))));

  Render::Camera<T> camera = Render::Camera<T>::fit(pair.tape().computeBoundingVolume(), Render::View::Front);

  constexpr uint32_t size = 32;

  Render::Settings<T> settings = plain<T>(size);

  settings.m_light     = Vec3(T(0), T(0), T(1));
  settings.m_shadows   = false;
  settings.m_occlusion = false;
  settings.m_colorBy   = Render::ColorBy::Primitive;

  Render::Image palette;
  Render::Image table;

  Render::Renderer<T> renderer(settings);

  (void)renderer.render(pair.tape(), camera, palette);

  renderer.settings().m_primitiveColors[0] = Vec3(T(0), T(0), T(1));

  (void)renderer.render(pair.tape(), camera, table);

  // The center of each sphere along the middle row: a quarter and three quarters across.
  const Channels left  = channels(table.at(size / 2 - size / 4, size / 2));
  const Channels right = channels(table.at(size / 2 + size / 4, size / 2));

  CHECK(left.b > left.r + 60);
  CHECK(left.b > left.g + 60);
  CHECK(table.at(size / 2 + size / 4, size / 2) == palette.at(size / 2 + size / 4, size / 2));
  CHECK(right.r + right.g + right.b > 0);
}

TEMPLATE_TEST_CASE("Render: coloring by normal shows the surface's direction", "[Render]", EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));

  // Looking along -z: the center's normal is +z (blue), the left rim's -x (no red).
  const auto camera = Render::Camera<T>::fit(sphere.computeBoundingVolume(), Render::View::Front);

  constexpr uint32_t size = 32;

  Render::Settings<T> settings = plain<T>(size);

  // The light at the eye, and no fill light, which would light the center from there too and wash its color out.
  settings.m_light         = Vec3(T(0), T(0), T(1));
  settings.m_fillIntensity = T(0);
  settings.m_shadows       = false;
  settings.m_occlusion     = false;
  settings.m_specular      = T(0);
  settings.m_colorBy       = Render::ColorBy::Normal;

  Render::Image image;

  (void)Render::Renderer<T>(settings).render(sphere, camera, image);

  const Channels center = channels(image.at(size / 2, size / 2));
  const Channels left   = channels(image.at(size / 2 - size / 5, size / 2));

  CHECK(center.b > center.r + 40);
  CHECK(center.b > center.g + 40);
  CHECK(left.g > left.r + 20);
}

TEMPLATE_TEST_CASE("Render: the light's intensity, the ambient level, the highlights and the background are settings",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));

  const auto camera = Render::Camera<T>::fit(sphere.computeBoundingVolume(), Render::View::Front);

  constexpr uint32_t size = 24;

  Render::Settings<T> settings = plain<T>(size);

  settings.m_shadows    = false;
  settings.m_occlusion  = false;
  settings.m_background = Vec3(T(1), T(0), T(0));

  Render::Image lit;
  Render::Image dark;

  Render::Renderer<T> renderer(settings);

  (void)renderer.render(sphere, camera, lit);

  // With no light of any kind the surface is black; the background is the color set.
  renderer.settings().m_lightIntensity = T(0);
  renderer.settings().m_ambient        = T(0);
  renderer.settings().m_fillIntensity  = T(0);
  renderer.settings().m_specular       = T(0);

  (void)renderer.render(sphere, camera, dark);

  const Channels corner = channels(dark.at(0, 0));
  const Channels center = channels(dark.at(size / 2, size / 2));

  CHECK(corner.r == 255);
  CHECK(corner.g == 0);
  CHECK(corner.b == 0);
  CHECK(center.r + center.g + center.b == 0);

  const Channels bright = channels(lit.at(size / 2, size / 2));

  CHECK(bright.r + bright.g + bright.b > 200);

  // A sky of one color fills the background with it.
  renderer.settings().m_backdrop   = Render::Backdrop::Sky;
  renderer.settings().m_skyHorizon = Vec3(T(0), T(1), T(0));
  renderer.settings().m_skyZenith  = Vec3(T(0), T(1), T(0));

  Render::Image sky;

  (void)renderer.render(sphere, camera, sky);

  const Channels green = channels(sky.at(0, 0));

  CHECK(green.g == 255);
  CHECK(green.r == 0);
}

TEMPLATE_TEST_CASE("Render: the fill light lights the side the light leaves dark, and not the floor",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));

  constexpr uint32_t size = 32;

  // Only the light and the fill light, on a red background: a pixel of the sphere the light does not reach is black
  // without the fill.
  Render::Settings<T> settings = plain<T>(size);

  settings.m_shadows    = false;
  settings.m_occlusion  = false;
  settings.m_ambient    = T(0);
  settings.m_specular   = T(0);
  settings.m_background = Vec3(T(1), T(0), T(0));

  const auto front = Render::Camera<T>::fit(sphere.computeBoundingVolume(), Render::View::Front);

  Render::Image without;
  Render::Image with;

  settings.m_fillIntensity = T(0);
  (void)Render::Renderer<T>(settings).render(sphere, front, without);

  settings.m_fillIntensity = T(0.3);
  (void)Render::Renderer<T>(settings).render(sphere, front, with);

  int dark   = 0;
  int filled = 0;

  for (uint32_t row = 0; row < size; row++) {
    for (uint32_t column = 0; column < size; column++) {
      const Channels a = channels(without.at(column, row));

      if (a.r + a.g + a.b == 0) {
        const Channels b = channels(with.at(column, row));

        dark++;
        filled += (b.r + b.g + b.b > 30) ? 1 : 0;
      }
    }
  }

  CHECK(dark > 20);
  CHECK(filled == dark);

  // The floor seen from above, as the default camera sees it: the fill light comes from below the horizon, so the
  // floor's pixels (the bottom row, far from the sphere) are the same with and without it.
  settings.m_floor   = true;
  settings.m_shadows = true;
  settings.m_ambient = T(0.35);

  const auto above = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  settings.m_fillIntensity = T(0);
  (void)Render::Renderer<T>(settings).render(sphere, above, without);

  settings.m_fillIntensity = T(1);
  (void)Render::Renderer<T>(settings).render(sphere, above, with);

  for (uint32_t column = 0; column < size; column++) {
    CHECK(with.at(column, size - 1) == without.at(column, size - 1));
  }

  // Straight down the up axis, with the light straight ahead: the fill comes from straight below, and the upper half of
  // the sphere, all the camera sees, gets none of it (and no pixel is lost to a direction of zero length).
  const auto top = Render::Camera<T>::fit(sphere.computeBoundingVolume(), Render::View::Top);

  settings.m_floor   = false;
  settings.m_shadows = false;
  settings.m_light   = Vec3(T(0), T(0), T(1));

  settings.m_fillIntensity = T(0);
  (void)Render::Renderer<T>(settings).render(sphere, top, without);

  settings.m_fillIntensity = T(1);
  (void)Render::Renderer<T>(settings).render(sphere, top, with);

  CHECK(with.m_pixels == without.m_pixels);
  CHECK(channels(with.at(size / 2, size / 2)).r > 100);
}

TEMPLATE_TEST_CASE("Render: the shoulder rolls lit surfaces off towards white, and 1 clips them",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));

  // An odd size, so that the center pixel's ray meets the sphere where its normal faces the camera, square to the up
  // axis: there, a white surface lit by the ambient term alone reflects c = ambient / 2.
  constexpr uint32_t size = 33;

  Render::Settings<T> settings = plain<T>(size);

  settings.m_shadows        = false;
  settings.m_occlusion      = false;
  settings.m_lightIntensity = T(0);
  settings.m_fillIntensity  = T(0);
  settings.m_specular       = T(0);
  settings.m_colorBy        = Render::ColorBy::Uniform;
  settings.m_color          = Vec3::ones();

  const auto camera = Render::Camera<T>::fit(sphere.computeBoundingVolume(), Render::View::Front);

  // The byte a linear value is encoded to.
  const auto encoded = [](const double a_c) -> int {
    return int(255.0 * std::pow(std::min(a_c, 1.0), 1.0 / 2.2) + 0.5);
  };

  // The center pixel's red channel for a reflected c.
  const auto center = [&](const T a_c) -> int {
    settings.m_ambient = T(2) * a_c;

    Render::Image image;

    (void)Render::Renderer<T>(settings).render(sphere, camera, image);

    return channels(image.at(size / 2, size / 2)).r;
  };

  // The shoulder at 0.8: c - (c - 0.8)^2 / 0.8 from 0.8 to 1.2, and 1 above. Increasing, and white only at 1.2.
  settings.m_shoulder = T(0.8);

  const int below = center(T(0.7));
  const int at09  = center(T(0.9));
  const int at11  = center(T(1.1));
  const int above = center(T(1.3));

  CHECK(std::abs(below - encoded(0.7)) <= 1);
  CHECK(std::abs(at09 - encoded(0.9 - 0.01 / 0.8)) <= 1);
  CHECK(std::abs(at11 - encoded(1.1 - 0.09 / 0.8)) <= 1);
  CHECK(above == 255);
  CHECK(below < at09);
  CHECK(at09 < at11);
  CHECK(at11 < 255);

  // At 1, no roll-off: the value itself, clipped at white.
  settings.m_shoulder = T(1);

  CHECK(std::abs(center(T(0.9)) - encoded(0.9)) <= 1);
  CHECK(center(T(1.1)) == 255);
}

TEMPLATE_TEST_CASE("Render: the floor's checkerboard can be turned off and resized",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));

  const auto camera = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  Render::Settings<T> settings = plain<T>(32);

  settings.m_floor     = true;
  settings.m_shadows   = false;
  settings.m_occlusion = false;

  Render::Image checked;
  Render::Image plainFloor;
  Render::Image larger;

  Render::Renderer<T> renderer(settings);

  (void)renderer.render(sphere, camera, checked);

  renderer.settings().m_floorCellSize = T(1.7);

  (void)renderer.render(sphere, camera, larger);

  renderer.settings().m_floorStyle = Render::FloorStyle::Plain;

  (void)renderer.render(sphere, camera, plainFloor);

  CHECK(checked.m_pixels != plainFloor.m_pixels);
  CHECK(checked.m_pixels != larger.m_pixels);
  CHECK(larger.m_pixels != plainFloor.m_pixels);
}

TEMPLATE_TEST_CASE("Render: a gradient runs from the top of the view to its bottom, a vignette from its center out",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  // A small sphere in the middle, so that the image's edges and corners are the backdrop.
  const SphereSDF<T> sphere(Vec3::zeros(), T(0.1));

  const auto camera = Render::Camera<T>::fit(SphereSDF<T>(Vec3::zeros(), T(1)).computeBoundingVolume());

  constexpr uint32_t size = 40;

  Render::Settings<T> settings = plain<T>(size);

  settings.m_backdrop     = Render::Backdrop::Gradient;
  settings.m_gradientFrom = Vec3(T(1), T(0), T(0));
  settings.m_gradientTo   = Vec3(T(0), T(0), T(1));

  Render::Renderer<T> renderer(settings);
  Render::Image       gradient;
  Render::Image       vignette;

  (void)renderer.render(sphere, camera, gradient);

  // Red at the top, blue at the bottom, the same across each row, and halfway (gamma-encoded) in between.
  const Channels top    = channels(gradient.at(3, 0));
  const Channels bottom = channels(gradient.at(3, size - 1));
  const Channels middle = channels(gradient.at(3, size / 2));

  CHECK(top.r > 245);
  CHECK(top.b < 50);
  CHECK(bottom.b > 245);
  CHECK(bottom.r < 50);
  CHECK(gradient.at(0, 7) == gradient.at(size - 1, 7));
  CHECK(std::abs(middle.r - middle.b) < 12);
  CHECK(middle.r > 150);

  renderer.settings().m_backdrop = Render::Backdrop::Vignette;

  (void)renderer.render(sphere, camera, vignette);

  // Red in the middle of an edge (a little way out), blue in the corners, alike in all four.
  const Channels corner = channels(vignette.at(0, 0));
  const Channels edge   = channels(vignette.at(size / 2, 0));

  CHECK(corner.b > 240);
  CHECK(corner.r < 60);
  CHECK(edge.r > corner.r);
  CHECK(vignette.at(0, 0) == vignette.at(size - 1, size - 1));
  CHECK(vignette.at(0, size - 1) == vignette.at(size - 1, 0));
}

TEMPLATE_TEST_CASE("Render: a floor of only the shadow is the backdrop, darkened under the shape",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));

  auto camera = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  camera.m_pitch = T(40);

  constexpr uint32_t size = 48;

  Render::Settings<T> settings = plain<T>(size);

  settings.m_floor           = true;
  settings.m_floorStyle      = Render::FloorStyle::ShadowOnly;
  settings.m_backdrop        = Render::Backdrop::Plain;
  settings.m_background      = Vec3(T(0.5), T(0.5), T(0.5));
  settings.m_lightFromCamera = false;
  settings.m_light           = Vec3(T(0), T(1), T(0));
  settings.m_colorBy         = Render::ColorBy::Uniform;
  settings.m_color           = Vec3(T(1), T(0), T(0));

  Render::Renderer<T> renderer(settings);
  Render::Image       image;

  (void)renderer.render(sphere, camera, image);

  // The light is straight above: the shadow lies under the (red) sphere, the floor elsewhere is exactly the backdrop.
  const uint32_t backdrop = image.at(0, 0);

  uint32_t darker  = 0;
  uint32_t lighter = 0;

  for (uint32_t row = 0; row < size; row++) {
    for (uint32_t column = 0; column < size; column++) {
      const Channels c = channels(image.at(column, row));

      if (image.at(column, row) != backdrop && c.r == c.g && c.g == c.b) {
        (c.r < channels(backdrop).r) ? darker++ : lighter++;
      }
    }
  }

  CHECK(image.at(0, size - 1) == backdrop);
  CHECK(image.at(size - 1, size - 1) == backdrop);
  CHECK(darker > 20);
  CHECK(lighter == 0);
}

TEMPLATE_TEST_CASE("Render: a grid floor draws its lines, and a mirror floor reflects the shape",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));

  auto camera = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  camera.m_pitch = T(20);

  constexpr uint32_t size = 64;

  Render::Settings<T> settings = plain<T>(size);

  settings.m_floor          = true;
  settings.m_shadows        = false;
  settings.m_occlusion      = false;
  settings.m_floorStyle     = Render::FloorStyle::Grid;
  settings.m_floorColor     = Vec3(T(0.5), T(0.5), T(0.5));
  settings.m_floorLineColor = Vec3(T(1), T(0), T(0));
  settings.m_floorCellSize  = T(0.5);
  settings.m_colorBy        = Render::ColorBy::Uniform;
  settings.m_color          = Vec3(T(0), T(1), T(0));

  Render::Renderer<T> renderer(settings);
  Render::Image       grid;
  Render::Image       mirror;
  Render::Image       matte;

  (void)renderer.render(sphere, camera, grid);

  // Lines are red on a gray floor: some floor pixels are redder than they are blue.
  uint32_t lines = 0;

  for (const uint32_t pixel : grid.m_pixels) {
    const Channels c = channels(pixel);

    lines += (c.r > c.b + 20 && c.g < c.r) ? 1U : 0U;
  }

  CHECK(lines > 20);

  // On a mirror floor, the green sphere shows below itself; with no reflectance, the floor there is gray.
  renderer.settings().m_floorStyle       = Render::FloorStyle::Mirror;
  renderer.settings().m_floorReflectance = T(1);

  (void)renderer.render(sphere, camera, mirror);

  renderer.settings().m_floorReflectance = T(0);

  (void)renderer.render(sphere, camera, matte);

  uint32_t reflected = 0;

  for (uint32_t row = size / 2; row < size; row++) {
    for (uint32_t column = 0; column < size; column++) {
      const Channels m = channels(mirror.at(column, row));
      const Channels d = channels(matte.at(column, row));

      reflected += (m.g > m.r + 30 && !(d.g > d.r + 30)) ? 1U : 0U;
    }
  }

  CHECK(reflected > 20);
}

TEMPLATE_TEST_CASE("Render: a larger light softens the shadow's edge over a pixel's rays",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));

  auto camera = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  camera.m_pitch = T(60);

  constexpr uint32_t size = 64;

  Render::Settings<T> settings = plain<T>(size);

  settings.m_floor         = true;
  settings.m_floorStyle    = Render::FloorStyle::Plain;
  settings.m_occlusion     = false;
  settings.m_supersampling = 4;
  settings.m_lightSize     = T(0);

  Render::Renderer<T> renderer(settings);
  Render::Image       hard;
  Render::Image       soft;

  (void)renderer.render(sphere, camera, hard);

  renderer.settings().m_lightSize = T(0.4);

  (void)renderer.render(sphere, camera, soft);

  // The floor's shades: with a point light, its pixels are lit, shadowed, or (at the shadow's edge, split among a
  // pixel's rays) between; a large light widens the edge, so more pixels lie between.
  const auto between = [&](const Render::Image& a_image) {
    std::vector<uint32_t> shades(a_image.m_pixels.begin(), a_image.m_pixels.end());

    std::sort(shades.begin(), shades.end());

    return std::unique(shades.begin(), shades.end()) - shades.begin();
  };

  CHECK(between(soft) > between(hard));
}

TEMPLATE_TEST_CASE("Render: every look has its own name, and sets the backdrop and the floor alone",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  std::vector<std::string> names;
  std::vector<std::string> codes;

  for (uint8_t k = 0; k < Render::NumLooks; k++) {
    Render::Settings<T> settings;

    settings.m_color         = Vec3(T(0.1), T(0.2), T(0.3));
    settings.m_supersampling = 3;

    Render::setLook(settings, Render::Look(k));

    names.emplace_back(Render::lookName(Render::Look(k)));
    codes.push_back(Render::toCode(Render::Camera<T>(), settings));

    // What a look does not set stays.
    CHECK(settings.m_supersampling == 3U);
    CHECK(settings.m_color[2] == T(0.3));
  }

  CHECK(names[0] == "sky");
  CHECK(names[5] == "studio");
  CHECK(names[9] == "light_mirror");
  CHECK(names[10] == "softboxes");

  // The sky is the defaults; any look over another gives the same settings as over the defaults.
  Render::Settings<T> sky;

  Render::setLook(sky, Render::Look::Blueprint);
  Render::setLook(sky, Render::Look::Sky);

  CHECK(Render::toCode(Render::Camera<T>(), sky) == Render::toCode(Render::Camera<T>(), Render::Settings<T>()));

  std::sort(names.begin(), names.end());
  std::sort(codes.begin(), codes.end());

  CHECK(std::unique(names.begin(), names.end()) == names.end());
  CHECK(std::unique(codes.begin(), codes.end()) == codes.end());
}

TEMPLATE_TEST_CASE("Render: every backdrop and floor style has its own name", "[Render]", EBGEOMETRY_TEST_PRECISIONS)
{
  std::vector<std::string> backdrops;
  std::vector<std::string> floors;

  for (uint8_t b = 0; b < Render::NumBackdrops; b++) {
    backdrops.emplace_back(Render::backdropName(Render::Backdrop(b)));
  }
  for (uint8_t f = 0; f < Render::NumFloorStyles; f++) {
    floors.emplace_back(Render::floorStyleName(Render::FloorStyle(f)));
  }

  CHECK(backdrops[0] == "sky");
  CHECK(backdrops[4] == "clouds");
  CHECK(backdrops[5] == "overcast");
  CHECK(backdrops[6] == "softboxes");
  CHECK(floors[0] == "checker");
  CHECK(floors[4] == "mirror");

  std::sort(backdrops.begin(), backdrops.end());
  std::sort(floors.begin(), floors.end());

  CHECK(std::unique(backdrops.begin(), backdrops.end()) == backdrops.end());
  CHECK(std::unique(floors.begin(), floors.end()) == floors.end());
}

TEMPLATE_TEST_CASE("Render: the clouds lie on the sky, fixed to the scene, and none at no cover",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  // A small sphere far below the view: the image is all sky.
  const SphereSDF<T> sphere(Vec3(T(0), T(-100), T(0)), T(0.1));

  Render::Camera<T> camera;

  camera.m_target   = Vec3::zeros();
  camera.m_pitch    = T(-40);
  camera.m_distance = T(4);

  constexpr uint32_t size = 48;

  Render::Settings<T> settings = plain<T>(size);

  // The light from below, so that its glow is not on the sky looked at.
  settings.m_lightFromCamera = false;
  settings.m_light           = Vec3(T(0), T(-1), T(0));
  settings.m_backdrop        = Render::Backdrop::Sky;

  Render::Renderer<T> renderer(settings);
  Render::Image       sky;
  Render::Image       none;
  Render::Image       cloudy;
  Render::Image       turned;

  (void)renderer.render(sphere, camera, sky);

  renderer.settings().m_backdrop   = Render::Backdrop::Clouds;
  renderer.settings().m_cloudCover = T(0);

  (void)renderer.render(sphere, camera, none);

  renderer.settings().m_cloudCover = T(0.6);

  (void)renderer.render(sphere, camera, cloudy);

  // With no cover, the clouds' sky is the sky.
  CHECK(none.m_pixels == sky.m_pixels);

  // With some, it is not: more shades, and lighter where the clouds are.
  const auto shades = [](const Render::Image& a_image) {
    std::vector<uint32_t> s(a_image.m_pixels.begin(), a_image.m_pixels.end());

    std::sort(s.begin(), s.end());

    return std::unique(s.begin(), s.end()) - s.begin();
  };

  CHECK(shades(cloudy) > shades(sky) + 20);

  // The sky alone depends only on a direction's height, so turning the camera about the up axis keeps it; the clouds
  // are fixed to the scene and turn out of the view.
  camera.m_yaw += T(90);

  (void)renderer.render(sphere, camera, turned);

  CHECK(turned.m_pixels != cloudy.m_pixels);

  renderer.settings().m_backdrop = Render::Backdrop::Sky;

  Render::Image skyTurned;

  (void)renderer.render(sphere, camera, skyTurned);

  CHECK(skyTurned.m_pixels == sky.m_pixels);
}

TEMPLATE_TEST_CASE("Render: the overcast sky is an even gray, lighter above the horizon than below",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3(T(0), T(-100), T(0)), T(0.1));

  Render::Camera<T> camera;

  camera.m_target   = Vec3::zeros();
  camera.m_pitch    = T(0);
  camera.m_distance = T(4);

  constexpr uint32_t size = 48;

  Render::Settings<T> settings = plain<T>(size);

  settings.m_backdrop = Render::Backdrop::Overcast;

  const Render::Renderer<T> renderer(settings);
  Render::Image             image;

  (void)renderer.render(sphere, camera, image);

  const Channels top    = channels(image.at(size / 2, 0));
  const Channels bottom = channels(image.at(size / 2, size - 1));

  CHECK(top.r > bottom.r);
  CHECK(std::abs(top.r - top.b) <= 6);
  CHECK(std::abs(top.r - top.g) <= 6);
}

TEMPLATE_TEST_CASE("Render: a mirror floor under the clouds shows them", "[Render]", EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(0.2));

  Render::Camera<T> camera = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  camera.m_pitch    = T(25);
  camera.m_distance = T(3);

  constexpr uint32_t size = 64;

  Render::Settings<T> settings = plain<T>(size);

  settings.m_floor            = true;
  settings.m_floorStyle       = Render::FloorStyle::Mirror;
  settings.m_floorColor       = Vec3(T(0.02), T(0.02), T(0.02));
  settings.m_floorReflectance = T(1);
  settings.m_floorFade        = T(50);
  settings.m_shadows          = false;
  settings.m_occlusion        = false;
  settings.m_lightFromCamera  = false;
  settings.m_light            = Vec3(T(0), T(-1), T(0));
  settings.m_backdrop         = Render::Backdrop::Overcast;

  Render::Renderer<T> renderer(settings);
  Render::Image       overcast;
  Render::Image       cloudy;

  (void)renderer.render(sphere, camera, overcast);

  renderer.settings().m_backdrop   = Render::Backdrop::Clouds;
  renderer.settings().m_cloudCover = T(0.7);

  (void)renderer.render(sphere, camera, cloudy);

  // The floor fills the lower half: under the even overcast sky it is nearly one shade, under the clouds many.
  const auto shades = [&](const Render::Image& a_image) {
    std::vector<uint32_t> s;

    for (uint32_t row = size - size / 4; row < size; row++) {
      for (uint32_t column = 0; column < size; column++) {
        s.push_back(a_image.at(column, row));
      }
    }

    std::sort(s.begin(), s.end());

    return std::unique(s.begin(), s.end()) - s.begin();
  };

  CHECK(shades(cloudy) > 2 * shades(overcast));
}

TEMPLATE_TEST_CASE("Render: a mirror floor under the plain sky reflects the sky",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(0.2));

  Render::Camera<T> camera = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  camera.m_pitch    = T(25);
  camera.m_distance = T(3);

  constexpr uint32_t size = 32;

  Render::Settings<T> settings = plain<T>(size);

  settings.m_floor            = true;
  settings.m_floorStyle       = Render::FloorStyle::Mirror;
  settings.m_floorColor       = Vec3(T(0.02), T(0.02), T(0.02));
  settings.m_floorReflectance = T(1);
  settings.m_floorFade        = T(50);
  settings.m_shadows          = false;
  settings.m_occlusion        = false;
  settings.m_backdrop         = Render::Backdrop::Sky;
  settings.m_skyHorizon       = Vec3(T(0), T(0), T(1));
  settings.m_skyZenith        = Vec3(T(0), T(0), T(1));

  Render::Renderer<T> renderer(settings);
  Render::Image       image;

  (void)renderer.render(sphere, camera, image);

  // A pure blue sky: the floor's bottom row, away from the sphere's reflection, is blue, not the dark floor.
  const uint32_t pixel = image.at(1, size - 1);
  const uint32_t red   = (pixel >> 24U) & 255U;
  const uint32_t blue  = (pixel >> 8U) & 255U;

  CHECK(blue > 128U);
  CHECK(red < 64U);
}

TEMPLATE_TEST_CASE("Render: on every look, the section plane's lines of equal distance stand out from the plane",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  // A torus cut in half through its ring, seen from straight above: most of the plane within its box lies outside it,
  // under the sheet and over the backdrop.
  const TorusSDF<T> torus(Vec3::zeros(), T(1), T(0.2));

  constexpr uint32_t size = 48;

  const auto camera = Render::Camera<T>::fit(torus.computeBoundingVolume(), Render::View::Top);

  for (uint8_t k = 0; k < Render::NumLooks; k++) {
    Render::Settings<T> settings;

    Render::setLook(settings, Render::Look(k));

    settings.m_width         = size;
    settings.m_height        = size;
    settings.m_supersampling = 1;
    settings.m_threads       = 3;
    settings.m_floor         = false;
    settings.m_section       = true;
    settings.m_sectionNormal = Vec3(T(0), T(1), T(0));
    settings.m_contourWidth  = T(0);

    Render::Image without;
    Render::Image with;

    (void)Render::Renderer<T>(settings).render(torus, camera, without);

    settings.m_isoSpacing = T(0.15);

    (void)Render::Renderer<T>(settings).render(torus, camera, with);

    // The pixels the lines changed, by how much: the median is that of a line outside the torus.
    std::vector<int> changes;

    for (size_t i = 0; i < with.m_pixels.size(); i++) {
      const Channels a = channels(without.m_pixels[i]);
      const Channels b = channels(with.m_pixels[i]);
      const int      d = std::abs(a.r - b.r) + std::abs(a.g - b.g) + std::abs(a.b - b.b);

      if (d > 0) {
        changes.push_back(d);
      }
    }

    REQUIRE(changes.size() > 20);

    std::sort(changes.begin(), changes.end());

    INFO("look " << Render::lookName(Render::Look(k)));
    CHECK(changes[changes.size() / 2] > 90);
  }
}

TEMPLATE_TEST_CASE(
  "Render: the section plane's grid lines fall at whole multiples of the spacing, within the shape's box",
  "[Render]",
  EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  // A cube cut across z through its middle, seen from the front: the cut face fills a square, and the grid is drawn on
  // it and nowhere else.
  const BoxSDF<T> cube(Vec3(T(-1), T(-1), T(-1)), Vec3(T(1), T(1), T(1)));

  constexpr uint32_t size = 64;

  const auto camera = Render::Camera<T>::fit(cube.computeBoundingVolume(), Render::View::Front);

  Render::Settings<T> settings = plain<T>(size);

  settings.m_section       = true;
  settings.m_sectionNormal = Vec3(T(0), T(0), T(1));
  settings.m_contourWidth  = T(0);

  Render::Image without;
  Render::Image with;

  (void)Render::Renderer<T>(settings).render(cube, camera, without);

  settings.m_gridSpacing = T(0.5);
  settings.m_gridOpacity = T(1);
  settings.m_gridWidth   = T(1.5);

  (void)Render::Renderer<T>(settings).render(cube, camera, with);

  // Each pixel the grid changed: where its ray meets the plane, a line is within a pixel and a half on the plane, and
  // the point is in the cube's box.
  Vec3T<T> forward;
  Vec3T<T> right;
  Vec3T<T> up;

  camera.frame(forward, right, up);

  const Vec3 eye   = camera.eye();
  const T    pixel = T(2) * std::tan(T(0.5) * camera.m_fieldOfView * pi<T> / T(180)) * std::abs(eye[2]) / T(size);

  uint32_t changed = 0;

  for (uint32_t row = 0; row < size; row++) {
    for (uint32_t column = 0; column < size; column++) {
      const size_t i = size_t(row) * size + column;

      if (with.m_pixels[i] == without.m_pixels[i]) {
        continue;
      }

      changed++;

      const Vec3 d = pixelRay(camera, size, column, row);
      const Vec3 p = eye - (eye[2] / d[2]) * d;

      const T offX = std::abs(p[0] / T(0.5) - std::round(p[0] / T(0.5))) * T(0.5);
      const T offY = std::abs(p[1] / T(0.5) - std::round(p[1] / T(0.5))) * T(0.5);

      INFO("pixel " << column << ", " << row << " at " << p);
      CHECK(Math::min(offX, offY) < T(1.5) * pixel);
      CHECK(std::abs(p[0]) < T(1) + pixel);
      CHECK(std::abs(p[1]) < T(1) + pixel);
    }
  }

  CHECK(changed > size);
}

TEMPLATE_TEST_CASE("Render: sectionAxes() gives the scene's axes for a plane across one, and square directions for any",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  Vec3 u;
  Vec3 v;

  // Across z: x and y; across x: z and y; across y: x and z (up to sign).
  Render::sectionAxes(Vec3(T(0), T(0), T(2)), u, v);
  CHECK(std::abs(u[0]) == T(1));
  CHECK(std::abs(v[1]) == T(1));

  Render::sectionAxes(Vec3(T(-1), T(0), T(0)), u, v);
  CHECK(std::abs(u[2]) == T(1));
  CHECK(std::abs(v[1]) == T(1));

  Render::sectionAxes(Vec3(T(0), T(1), T(0)), u, v);
  CHECK(std::abs(u[0]) == T(1));
  CHECK(std::abs(v[2]) == T(1));

  // At an angle: unit, square to each other and to the normal.
  const Vec3 n = Vec3(T(1), T(2), T(-0.5));

  Render::sectionAxes(n, u, v);
  CHECK_THAT(u.length(), withinAbsT<T>(T(1), looseMargin<T>()));
  CHECK_THAT(v.length(), withinAbsT<T>(T(1), looseMargin<T>()));
  CHECK_THAT(dot(u, v), withinAbsT<T>(T(0), looseMargin<T>()));
  CHECK_THAT(dot(u, n), withinAbsT<T>(T(0), looseMargin<T>()));
  CHECK_THAT(dot(v, n), withinAbsT<T>(T(0), looseMargin<T>()));
}

TEST_CASE("Render: every finish has a unique name that gives it back, and other names give none", "[Render]")
{
  std::vector<std::string> names;

  for (uint32_t i = 0; i < Render::NumFinishes; i++) {
    const std::string name = Render::finishName(i);

    CHECK_FALSE(name.empty());

    Render::Finish<double> finish;

    CHECK(Render::finishByName(name, finish));

    names.push_back(name);
  }

  std::sort(names.begin(), names.end());

  CHECK(std::unique(names.begin(), names.end()) == names.end());
  CHECK(std::string(Render::finishName(Render::NumFinishes)).empty());

  Render::Finish<double> finish;

  finish.m_roughness = 0.123;

  CHECK_FALSE(Render::finishByName("gold", finish));
  CHECK(finish.m_roughness == 0.123);

  // The placeholders' kinds: the metals reflect in their color, the clear ones let light through.
  REQUIRE(Render::finishByName("polished_metal", finish));
  CHECK(finish.m_metallic == 1.0);
  REQUIRE(Render::finishByName("liquid", finish));
  CHECK(finish.m_transmission == 1.0);
  CHECK(std::abs(finish.m_ior - 1.33) < 1e-12);
}

namespace {

// A sphere in the physical view, on a plain backdrop with no floor, shadows or occlusion: the settings the physical
// tests start from.
template <class T>
Render::Settings<T>
physicalScene(const uint32_t a_size)
{
  Render::Settings<T> settings = plain<T>(a_size);

  settings.m_viewMode  = Render::ViewMode::Physical;
  settings.m_shadows   = false;
  settings.m_occlusion = false;

  return settings;
}

// How many pixels of two images differ by more than a few levels in a channel.
inline size_t
differing(const Render::Image& a_a, const Render::Image& a_b)
{
  size_t count = 0;

  for (size_t i = 0; i < a_a.m_pixels.size(); i++) {
    const Channels a = channels(a_a.m_pixels[i]);
    const Channels b = channels(a_b.m_pixels[i]);

    if (std::abs(a.r - b.r) > 3 || std::abs(a.g - b.g) > 3 || std::abs(a.b - b.b) > 3) {
      count++;
    }
  }

  return count;
}

} // namespace

TEMPLATE_TEST_CASE("Render: in the physical view, a polished metal shows the sky it reflects, and a matte surface does "
                   "not",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));
  const auto         camera = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  constexpr uint32_t size = 32;

  Render::Settings<T> settings = physicalScene<T>(size);

  // A white sphere under a pure blue sky.
  settings.m_backdrop   = Render::Backdrop::Sky;
  settings.m_skyHorizon = Vec3(T(0), T(0), T(1));
  settings.m_skyZenith  = Vec3(T(0), T(0), T(1));
  settings.m_color      = Vec3(T(1), T(1), T(1));

  REQUIRE(Render::finishByName("polished_metal", settings.m_finish));

  Render::Image metal;

  (void)Render::Renderer<T>(settings).render(sphere, camera, metal);

  REQUIRE(Render::finishByName("matte", settings.m_finish));

  Render::Image matte;

  (void)Render::Renderer<T>(settings).render(sphere, camera, matte);

  // The center of the sphere, away from the light's highlight: blue in the metal, white light on the matte one.
  const Channels m = channels(metal.at(size / 2, size / 2 + 4));
  const Channels d = channels(matte.at(size / 2, size / 2 + 4));

  CHECK(m.b > m.r + 100);
  CHECK(std::abs(d.r - d.g) < 40);
}

TEMPLATE_TEST_CASE("Render: in the physical view, a clear solid of index 1 lets the floor through unchanged, one of "
                   "index 1.5 bends it, and a hidden solid is seen through",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(0.5));

  Render::Camera<T> camera = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  camera.m_pitch = T(30);

  constexpr uint32_t size = 48;

  Render::Settings<T> settings = physicalScene<T>(size);

  settings.m_floor      = true;
  settings.m_floorStyle = Render::FloorStyle::Grid;
  settings.m_floorFade  = T(50);

  settings.m_colorBy = Render::ColorBy::Uniform;
  settings.m_color   = Vec3(T(1), T(1), T(1));

  REQUIRE(Render::finishByName("clear", settings.m_finish));

  // A clear solid of index 1, which neither reflects nor bends, and white, so untinted: it shows nothing of itself.
  settings.m_finish.m_ior = T(1);

  Render::Image unbent;
  Render::Image bent;
  Render::Image hidden;

  (void)Render::Renderer<T>(settings).render(sphere, camera, unbent);

  settings.m_finish.m_ior = T(1.5);

  (void)Render::Renderer<T>(settings).render(sphere, camera, bent);

  settings.m_hidden[0] = 0U;

  (void)Render::Renderer<T>(settings).render(sphere, camera, hidden);

  CHECK(differing(unbent, hidden) <= size * size / 100);
  CHECK(differing(bent, hidden) > size * size / 20);
}

TEMPLATE_TEST_CASE("Render: in the physical view, traced glass keeps the light that a clear solid reflects and "
                   "refracts, and shows the floor in its reflection",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(0.5));

  Render::Camera<T> camera = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  camera.m_pitch = T(30);

  constexpr uint32_t size = 48;

  // A white clear solid, lit by nothing but a plain gray backdrop: whatever share of each ray reflects or refracts,
  // every path ends in the backdrop, so every pixel is the backdrop's gray, traced or not (to the outline's noise).
  Render::Settings<T> settings = physicalScene<T>(size);

  settings.m_colorBy        = Render::ColorBy::Uniform;
  settings.m_color          = Vec3(T(1), T(1), T(1));
  settings.m_background     = Vec3(T(0.5), T(0.5), T(0.5));
  settings.m_lightIntensity = T(0);
  settings.m_ambient        = T(0);
  settings.m_fillIntensity  = T(0);
  settings.m_supersampling  = 4;

  REQUIRE(Render::finishByName("clear", settings.m_finish));

  for (const bool traced : {false, true}) {
    INFO("traced " << traced);

    settings.m_tracedGlass = traced;

    Render::Image image;

    (void)Render::Renderer<T>(settings).render(sphere, camera, image);

    const Channels gray = channels(image.at(0, 0));

    size_t off   = 0;
    int    worst = 0;
    long   drift = 0;

    for (const uint32_t pixel : image.m_pixels) {
      const Channels c = channels(pixel);

      const int d = std::max(std::abs(c.r - gray.r), std::max(std::abs(c.g - gray.g), std::abs(c.b - gray.b)));

      off += (d > 2) ? 1U : 0U;
      worst = std::max(worst, d);
      drift += c.g - gray.g;
    }

    // Traced, a whole number of each pixel's rays reflect where they meet the solid alike, so the pixel adds up to the
    // gray; on its outline, where they meet it at very different angles, a pixel is some levels off, either way, and
    // the image as a whole keeps its light.
    CHECK(off <= (traced ? size_t(2 * size) : 0U));
    CHECK(worst <= (traced ? 16 : 2));
    CHECK(std::abs(double(drift)) <= 0.5 * double(size * size));
  }

  // Lit, over a floor: traced, the solid's reflections show the floor where they showed the backdrop, and nothing
  // changes away from it.
  settings = physicalScene<T>(size);

  settings.m_floor         = true;
  settings.m_floorStyle    = Render::FloorStyle::Grid;
  settings.m_colorBy       = Render::ColorBy::Uniform;
  settings.m_color         = Vec3(T(1), T(1), T(1));
  settings.m_background    = Vec3::zeros();
  settings.m_supersampling = 4;

  REQUIRE(Render::finishByName("clear", settings.m_finish));

  Render::Image plain;
  Render::Image traced;

  (void)Render::Renderer<T>(settings).render(sphere, camera, plain);

  settings.m_tracedGlass = true;

  (void)Render::Renderer<T>(settings).render(sphere, camera, traced);

  CHECK(differing(plain, traced) > size_t(size));
  const auto green = [](const Render::Image& a_image) {
    long sum = 0;

    for (const uint32_t pixel : a_image.m_pixels) {
      sum += channels(pixel).g;
    }

    return sum;
  };

  CHECK(green(traced) > green(plain));
  CHECK(plain.at(0, 0) == traced.at(0, 0));
  CHECK(Render::toCode(camera, settings).find("m_tracedGlass = true") != std::string::npos);
}

TEMPLATE_TEST_CASE("Render: in the physical view, caustics focus the light a clear solid bends onto the floor, and "
                   "change nothing away from it",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  // A clear sphere over a plain floor, lit by a sun from above and to the side, seen from the front and above. A ball
  // of index 1.5 focuses the sun about one and a half radii from its center, so the floor is put there (under a box
  // reaching below the sphere), where the focus is beside the sphere and in view.
  const SphereSDF<T> sphere(Vec3::zeros(), T(1));

  Render::Camera<T> camera = Render::Camera<T>::fit(sphere.computeBoundingVolume(), Render::View::Front);

  camera.m_pitch    = T(40);
  camera.m_distance = T(1.4) * camera.m_distance;

  constexpr uint32_t size = 48;

  Render::Settings<T> settings = physicalScene<T>(size);

  settings.m_floor           = true;
  settings.m_floorStyle      = Render::FloorStyle::Plain;
  settings.m_floorBox        = BoundingVolumes::AABBT<T>(Vec3(T(-1), T(-1.4), T(-1)), Vec3::ones());
  settings.m_shadows         = true;
  settings.m_colorBy         = Render::ColorBy::Uniform;
  settings.m_color           = Vec3(T(1), T(1), T(1));
  settings.m_lightFromCamera = false;
  settings.m_light           = Vec3(T(-0.4), T(1), T(0));
  settings.m_lightIntensity  = T(0.5);
  settings.m_ambient         = T(0.1);
  settings.m_fillIntensity   = T(0);
  settings.m_causticRays     = 256;
  settings.m_causticSize     = 128;

  REQUIRE(Render::finishByName("clear", settings.m_finish));

  Render::Image plain;
  Render::Image focused;

  (void)Render::Renderer<T>(settings).render(sphere, camera, plain);

  settings.m_caustics = true;

  (void)Render::Renderer<T>(settings).render(sphere, camera, focused);

  // Somewhere on the floor the focused light is far brighter than the light the sphere's shadow let through.
  int brightest = 0;

  for (size_t i = 0; i < plain.m_pixels.size(); i++) {
    brightest = std::max(brightest, channels(focused.m_pixels[i]).g - channels(plain.m_pixels[i]).g);
  }

  CHECK(brightest > 60);

  // Away from the sphere and its shadow, the floor is as it was, but for the little light the sphere's rim bends far.
  CHECK(differing(plain, focused) < plain.m_pixels.size() / 4);

  CHECK(Render::toCode(camera, settings).find("m_caustics = true") != std::string::npos);

  // A map so small that the floor away from it lies further in cells than an integer reaches: the floor there takes
  // nothing from it, as without caustics.
  settings.m_causticExtent = T(1e-9);

  Render::Image tiny;

  (void)Render::Renderer<T>(settings).render(sphere, camera, tiny);

  CHECK(tiny.at(1, size - 2) == plain.at(1, size - 2));
}

TEMPLATE_TEST_CASE("Render: in the physical view, the caustic map brings back exactly the light a clear solid of "
                   "index 1 lets through",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  // A clear white slab of index 1, which neither bends nor reflects, under a sun straight above, seen from above: under
  // it, the floor's sunlight is all the map's (the slab's shadow is whole), so it must be as bright as the open floor.
  const BoxSDF<T> slab(Vec3(T(-1), T(0.2), T(-1)), Vec3(T(1), T(0.4), T(1)));

  Render::Camera<T> camera = Render::Camera<T>::fit(slab.computeBoundingVolume(), Render::View::Top);

  camera.m_distance = T(2) * camera.m_distance;

  constexpr uint32_t size = 48;

  Render::Settings<T> settings = physicalScene<T>(size);

  settings.m_floor           = true;
  settings.m_floorStyle      = Render::FloorStyle::Plain;
  settings.m_shadows         = true;
  settings.m_colorBy         = Render::ColorBy::Uniform;
  settings.m_color           = Vec3(T(1), T(1), T(1));
  settings.m_lightFromCamera = false;
  settings.m_light           = Vec3(T(0), T(1), T(0));
  settings.m_lightIntensity  = T(0.5);
  settings.m_ambient         = T(0);
  settings.m_fillIntensity   = T(0);
  settings.m_caustics        = true;
  settings.m_causticRays     = 1024;
  settings.m_causticSize     = 128;

  REQUIRE(Render::finishByName("clear", settings.m_finish));

  settings.m_finish.m_ior = T(1);

  Render::Image image;

  (void)Render::Renderer<T>(settings).render(slab, camera, image);

  // The floor seen through the slab's middle, and the open floor beside it.
  const Channels under = channels(image.at(size / 2, size / 2));
  const Channels open  = channels(image.at(2, 2));

  CHECK(open.g > 60);
  CHECK(std::abs(under.g - open.g) <= 4);
}

TEMPLATE_TEST_CASE("Render: in the physical view, wear and brushing change a surface, and a key without a finish of "
                   "its own takes the settings' finish",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));
  const auto         camera = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  constexpr uint32_t size = 48;

  Render::Settings<T> settings = physicalScene<T>(size);

  settings.m_colorBy = Render::ColorBy::Primitive;

  REQUIRE(Render::finishByName("metal", settings.m_finish));

  Render::Image byDefault;

  (void)Render::Renderer<T>(settings).render(sphere, camera, byDefault);

  // The sphere's key given the same finish as its own: the same image.
  settings.m_finishes[0]  = settings.m_finish;
  settings.m_hasFinish[0] = true;

  Render::Image own;

  (void)Render::Renderer<T>(settings).render(sphere, camera, own);

  CHECK(differing(byDefault, own) == 0U);

  // Worn, then brushed instead.
  settings.m_finishes[0].m_wear = T(1);

  Render::Image worn;

  (void)Render::Renderer<T>(settings).render(sphere, camera, worn);

  settings.m_finishes[0].m_wear  = T(0);
  settings.m_finishes[0].m_brush = T(1);

  Render::Image brushed;

  (void)Render::Renderer<T>(settings).render(sphere, camera, brushed);

  CHECK(differing(byDefault, worn) > size * size / 50);
  CHECK(differing(byDefault, brushed) > size * size / 50);
  CHECK(differing(worn, brushed) > size * size / 50);
}

TEMPLATE_TEST_CASE("Render: in the physical view, a dispersive solid separates the colors with several rays per pixel "
                   "and not with one",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(0.5));

  Render::Camera<T> camera = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  camera.m_pitch = T(30);

  constexpr uint32_t size = 40;

  Render::Settings<T> settings = physicalScene<T>(size);

  settings.m_floor      = true;
  settings.m_floorStyle = Render::FloorStyle::Grid;
  settings.m_floorFade  = T(50);
  settings.m_color      = Vec3(T(1), T(1), T(1));

  REQUIRE(Render::finishByName("clear", settings.m_finish));

  const auto render = [&](const T a_abbe, const uint32_t a_rays) {
    Render::Settings<T> s = settings;

    s.m_finish.m_abbe = a_abbe;
    s.m_supersampling = a_rays;

    Render::Image image;

    (void)Render::Renderer<T>(s).render(sphere, camera, image);

    return image;
  };

  CHECK(differing(render(T(0), 1), render(T(20), 1)) == 0U);
  CHECK(differing(render(T(0), 3), render(T(20), 3)) > 0U);
}

TEMPLATE_TEST_CASE("Render: finishes change only the physical view, and the physical view cuts with the section plane",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));
  const auto         camera = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  constexpr uint32_t size = 32;

  Render::Settings<T> settings = plain<T>(size);

  Render::Image shaded;

  (void)Render::Renderer<T>(settings).render(sphere, camera, shaded);

  REQUIRE(Render::finishByName("polished_metal", settings.m_finish));

  settings.m_finishes[0]  = settings.m_finish;
  settings.m_hasFinish[0] = true;
  settings.m_bounces      = 2;

  Render::Image finished;

  (void)Render::Renderer<T>(settings).render(sphere, camera, finished);

  CHECK(shaded.m_pixels == finished.m_pixels);

  // Cut across the view's depth through the center: the cut face fills the middle, in the cut color (yellow), matte.
  REQUIRE(Render::finishByName("matte", settings.m_finishes[0]));

  settings.m_viewMode      = Render::ViewMode::Physical;
  settings.m_colorBy       = Render::ColorBy::Primitive;
  settings.m_section       = true;
  settings.m_sectionPoint  = Vec3::zeros();
  settings.m_sectionNormal = camera.eye() - camera.m_target;
  settings.m_shadows       = false;
  settings.m_occlusion     = false;
  settings.m_contourWidth  = T(0);
  settings.m_sheetOpacity  = T(0);
  settings.m_isoSpacing    = T(0);
  settings.m_gridSpacing   = T(0);
  settings.m_sectionFill   = T(0);

  Render::Image cut;

  (void)Render::Renderer<T>(settings).render(sphere, camera, cut);

  const Channels c = channels(cut.at(size / 2, size / 2));

  CHECK(c.r > c.b + 40);
}

TEMPLATE_TEST_CASE("Render: toCode() writes the physical view's finishes and bounces that differ from their defaults",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Render::Settings<T> settings;

  settings.m_viewMode           = Render::ViewMode::Physical;
  settings.m_finish.m_metallic  = T(1);
  settings.m_finishes[2].m_ior  = T(1.25);
  settings.m_finishes[2].m_abbe = T(30);
  settings.m_hasFinish[2]       = true;
  settings.m_bounces            = 3;
  settings.m_finishes[2].m_thin = true;
  settings.m_focusPrimitive     = 2U;
  settings.m_xrayColored        = true;
  settings.m_ghost              = true;

  const std::string code = Render::toCode(Render::Camera<T>(), settings);

  CHECK(code.find("settings.m_finishes[2].m_thin = true;\n") != std::string::npos);
  CHECK(code.find("settings.m_focusPrimitive = 2") != std::string::npos);
  CHECK(code.find("settings.m_xrayColored = true;\n") != std::string::npos);
  CHECK(code.find("settings.m_ghost = true;\n") != std::string::npos);

  CHECK(code.find("settings.m_viewMode = EBGeometry::Render::ViewMode::Physical;\n") != std::string::npos);
  CHECK(code.find("settings.m_finish.m_metallic = T(1);\n") != std::string::npos);
  CHECK(code.find("settings.m_hasFinish[2] = true;\n") != std::string::npos);
  CHECK(code.find("settings.m_finishes[2].m_ior = T(1.25);\n") != std::string::npos);
  CHECK(code.find("settings.m_finishes[2].m_abbe = T(") != std::string::npos);
  CHECK(code.find("settings.m_bounces = 3;\n") != std::string::npos);

  // Only those: no other key's finish, and no field of a finish left at its default.
  CHECK(code.find("m_finishes[0]") == std::string::npos);
  CHECK(code.find("m_finish.m_roughness") == std::string::npos);
}

TEMPLATE_TEST_CASE("Render: in the physical view, the exposure scales the light in stops before the tone map, the "
                   "shoulder or the filmic curve",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));
  const auto         camera = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  constexpr uint32_t size = 16;

  // A corner pixel misses the sphere and sees the plain background: its value, exposed and tone mapped, is known in
  // closed form.
  Render::Settings<T> settings = physicalScene<T>(size);

  const double background[3] = {0.1, 0.3, 0.5};

  settings.m_background = Vec3(T(background[0]), T(background[1]), T(background[2]));

  // The two curves, written out: the shoulder above s = 0.8, and the fitted ACES curve.
  const auto shoulder = [](const double a_c) {
    const double s = 0.8;

    return (a_c <= s) ? a_c : (a_c >= 2.0 - s) ? 1.0 : a_c - (a_c - s) * (a_c - s) / (4.0 * (1.0 - s));
  };
  const auto filmic = [](const double a_c) {
    return std::min(1.0, std::max(0.0, a_c * (2.51 * a_c + 0.03) / (a_c * (2.43 * a_c + 0.59) + 0.14)));
  };
  const auto level = [](const double a_c) { return int(255.0 * std::pow(a_c, 1.0 / 2.2) + 0.5); };

  struct Case
  {
    double          exposure;
    Render::ToneMap toneMap;
  };

  for (const Case& c : {Case{0.0, Render::ToneMap::Shoulder},
                        Case{1.0, Render::ToneMap::Shoulder},
                        Case{-1.0, Render::ToneMap::Shoulder},
                        Case{0.0, Render::ToneMap::Filmic},
                        Case{1.5, Render::ToneMap::Filmic}}) {
    INFO("exposure " << c.exposure << ", " << Render::toneMapName(c.toneMap));

    settings.m_exposure = T(c.exposure);
    settings.m_toneMap  = c.toneMap;

    Render::Image image;

    (void)Render::Renderer<T>(settings).render(sphere, camera, image);

    const Channels pixel  = channels(image.at(0, 0));
    const int      got[3] = {pixel.r, pixel.g, pixel.b};

    for (int k = 0; k < 3; k++) {
      const double x        = std::exp2(c.exposure) * background[k];
      const double expected = (c.toneMap == Render::ToneMap::Filmic) ? filmic(x) : shoulder(x);

      CHECK(std::abs(got[k] - level(expected)) <= 1);
    }
  }
}

TEMPLATE_TEST_CASE("Render: the exposure and the tone map change only the physical view, and toCode() writes them",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));
  const auto         camera = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  Render::Settings<T> settings = plain<T>(24);

  Render::Image before;

  (void)Render::Renderer<T>(settings).render(sphere, camera, before);

  settings.m_exposure = T(2);
  settings.m_toneMap  = Render::ToneMap::Filmic;

  Render::Image after;

  (void)Render::Renderer<T>(settings).render(sphere, camera, after);

  CHECK(before.m_pixels == after.m_pixels);

  const std::string code = Render::toCode(Render::Camera<T>(), settings);

  CHECK(code.find("settings.m_exposure = T(2);\n") != std::string::npos);
  CHECK(code.find("settings.m_toneMap = EBGeometry::Render::ToneMap::Filmic;\n") != std::string::npos);

  // At their defaults, neither is written.
  const std::string defaults = Render::toCode(Render::Camera<T>(), Render::Settings<T>());

  CHECK(defaults.find("m_exposure") == std::string::npos);
  CHECK(defaults.find("m_toneMap") == std::string::npos);

  CHECK(std::string(Render::toneMapName(Render::ToneMap::Shoulder)) == "shoulder");
  CHECK(std::string(Render::toneMapName(Render::ToneMap::Filmic)) == "filmic");
}

// A matte white sphere in the physical view, lit by nothing but the lights given to it (no key light, sky or fill),
// before a black background, which it reflects a little.
template <class T>
Render::Settings<T>
lightsOnly(const uint32_t a_size)
{
  Render::Settings<T> settings = physicalScene<T>(a_size);

  settings.m_color          = Vec3T<T>::ones();
  settings.m_lightIntensity = T(0);
  settings.m_ambient        = T(0);
  settings.m_fillIntensity  = T(0);
  settings.m_background     = Vec3T<T>::zeros();

  REQUIRE(Render::finishByName("matte", settings.m_finish));

  return settings;
}

// The sum of a channel over an image.
inline long
channelSum(const Render::Image& a_image, const int a_channel)
{
  long sum = 0;

  for (const uint32_t pixel : a_image.m_pixels) {
    const Channels c = channels(pixel);

    sum += (a_channel == 0) ? c.r : ((a_channel == 1) ? c.g : c.b);
  }

  return sum;
}

TEMPLATE_TEST_CASE("Render: in the physical view, a light lights the side of the shape facing it, in its color, and a "
                   "light turned off or aimed away lights nothing",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));
  const auto         camera = Render::Camera<T>::fit(sphere.computeBoundingVolume(), Render::View::Front);

  constexpr uint32_t size = 32;

  const Render::Settings<T> dark = lightsOnly<T>(size);

  Render::Image none;

  (void)Render::Renderer<T>(dark).render(sphere, camera, none);

  // A red point light to the camera's right (the camera looks along -z from +z, right is +x).
  Render::Settings<T> settings = dark;
  Render::Light<T>    light;

  light.m_position = Vec3(T(4), T(0), T(2));
  light.m_color    = Vec3(T(1), T(0.2), T(0.2));

  settings.m_lights[0] = light;
  settings.m_numLights = 1;

  Render::Image lit;

  (void)Render::Renderer<T>(settings).render(sphere, camera, lit);

  const Channels right = channels(lit.at(size / 2 + 5, size / 2));
  const Channels left  = channels(lit.at(size / 2 - 5, size / 2));

  CHECK(right.r > left.r + 60);
  CHECK(right.r > right.b + 60);
  CHECK(channels(none.at(size / 2 + 5, size / 2)).r < 10);

  // Turned off, or a spot or a rectangle aimed away from the sphere: the image without it.
  for (int variant = 0; variant < 3; variant++) {
    Render::Settings<T> other = settings;
    Render::Light<T>&   l     = other.m_lights[0];

    l.m_on = variant != 0;

    if (variant == 1) {
      l.m_kind      = Render::LightKind::Spot;
      l.m_direction = Vec3(T(1), T(0), T(0));
    }
    if (variant == 2) {
      l.m_kind      = Render::LightKind::Area;
      l.m_direction = Vec3(T(1), T(0), T(0));
      l.m_width     = T(1);
      l.m_height    = T(1);
    }

    Render::Image image;

    (void)Render::Renderer<T>(other).render(sphere, camera, image);

    INFO("variant " << variant);
    CHECK(image.m_pixels == none.m_pixels);
  }

  // The key light's color tints what it lights: a blue key light on the white sphere.
  Render::Settings<T> blue = physicalScene<T>(size);

  blue.m_color      = Vec3::ones();
  blue.m_lightColor = Vec3(T(0.1), T(0.2), T(1));

  Render::Image tinted;

  (void)Render::Renderer<T>(blue).render(sphere, camera, tinted);

  CHECK(channelSum(tinted, 2) > channelSum(tinted, 0) + long(size) * size * 20);
}

TEMPLATE_TEST_CASE("Render: in the physical view, n copies of a light in one place light as one light n times as "
                   "strong, and a light's brightness is given at the middle of the shape",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));
  const auto         camera = Render::Camera<T>::fit(sphere.computeBoundingVolume(), Render::View::Front);

  constexpr uint32_t size = 24;

  Render::Settings<T> settings = lightsOnly<T>(size);

  settings.m_supersampling = 2;
  settings.m_numLights     = 1;

  Render::Light<T>& light = settings.m_lights[0];

  light.m_position  = Vec3(T(3), T(2), T(4));
  light.m_intensity = T(0.2);
  light.m_copies    = 2;
  light.m_rows      = 2;

  Render::Image copies;

  (void)Render::Renderer<T>(settings).render(sphere, camera, copies);

  light.m_intensity = T(0.8);
  light.m_copies    = 1;
  light.m_rows      = 1;

  Render::Image single;

  (void)Render::Renderer<T>(settings).render(sphere, camera, single);

  CHECK(differing(copies, single) == 0U);

  // As bright at the middle wherever it is along a line through it: the sphere's center pixel, lit head on.
  Render::Settings<T> close = lightsOnly<T>(size);
  Render::Settings<T> away  = close;

  close.m_numLights             = 1;
  close.m_lights[0].m_position  = Vec3(T(0), T(0), T(3));
  close.m_lights[0].m_intensity = T(0.4);
  away.m_numLights              = 1;
  away.m_lights[0].m_position   = Vec3(T(0), T(0), T(30));
  away.m_lights[0].m_intensity  = T(0.4);

  Render::Image closeImage;
  Render::Image awayImage;

  (void)Render::Renderer<T>(close).render(sphere, camera, closeImage);
  (void)Render::Renderer<T>(away).render(sphere, camera, awayImage);

  // The front of the sphere is 1 from the middle: lit by d0^2 / (d0 - 1)^2 of the intensity, 2.25 close and 1.07 away.
  const Channels n = channels(closeImage.at(size / 2, size / 2));
  const Channels f = channels(awayImage.at(size / 2, size / 2));

  CHECK(n.g > f.g + 30);
}

TEMPLATE_TEST_CASE("Render: in the physical view, a polished metal reflects a light with a size, which the camera does "
                   "not see itself",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));
  const auto         camera = Render::Camera<T>::fit(sphere.computeBoundingVolume(), Render::View::Front);

  constexpr uint32_t size = 32;

  Render::Settings<T> settings = lightsOnly<T>(size);

  REQUIRE(Render::finishByName("polished_metal", settings.m_finish));

  settings.m_backdrop   = Render::Backdrop::Plain;
  settings.m_background = Vec3::zeros();

  Render::Image none;

  (void)Render::Renderer<T>(settings).render(sphere, camera, none);

  // An area light behind the camera, facing the sphere, which the sphere's front mirrors; and a lamp to its upper left,
  // in view of the camera but off the sphere.
  Render::Light<T> area;

  area.m_kind      = Render::LightKind::Area;
  area.m_position  = camera.eye() + T(0.5) * (camera.eye() - Vec3::zeros()) / camera.eye().length();
  area.m_direction = -camera.eye();
  area.m_width     = T(4);
  area.m_height    = T(4);
  area.m_intensity = T(0.5);

  Render::Light<T> lamp;

  lamp.m_position = Vec3(T(-1.6), T(1.6), T(0));
  lamp.m_radius   = T(0.3);

  settings.m_lights[0] = area;
  settings.m_lights[1] = lamp;
  settings.m_numLights = 2;

  Render::Image lit;

  (void)Render::Renderer<T>(settings).render(sphere, camera, lit);

  const Channels mirrored = channels(lit.at(size / 2, size / 2));

  CHECK(mirrored.g > channels(none.at(size / 2, size / 2)).g + 100);

  // The lamp's pixels away from the sphere show the backdrop, as without it.
  CHECK(lit.at(1, 1) == none.at(1, 1));
}

TEMPLATE_TEST_CASE("Render: in the physical view, a light at the middle of the shape's box still lights it",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  // A ring around its box's middle, seen from above at an angle, lit by a point at the middle, its far inner side in
  // view.
  const TorusSDF<T> ring(Vec3::zeros(), T(1), T(0.3));
  const auto        camera = Render::Camera<T>::fit(ring.computeBoundingVolume());

  constexpr uint32_t size = 32;

  Render::Settings<T> settings = lightsOnly<T>(size);
  Render::Light<T>    light;

  light.m_position = Vec3::zeros();

  settings.m_lights[0] = light;
  settings.m_numLights = 1;

  Render::Image lit;

  (void)Render::Renderer<T>(settings).render(ring, camera, lit);

  CHECK(channelSum(lit, 1) > long(size) * 50);
}

TEMPLATE_TEST_CASE("Render: in the physical view, a light below the floor is not seen in a reflection",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));
  const auto         camera = Render::Camera<T>::fit(sphere.computeBoundingVolume(), Render::View::Front);

  constexpr uint32_t size = 32;

  // A mirror sphere on a floor, whose last reflection sees what is beyond it; its lower half reflects the floor.
  Render::Settings<T> settings = lightsOnly<T>(size);

  REQUIRE(Render::finishByName("polished_metal", settings.m_finish));

  settings.m_floor   = true;
  settings.m_bounces = 0;

  Render::Image none;

  (void)Render::Renderer<T>(settings).render(sphere, camera, none);

  // An area light under the floor, facing up.
  Render::Light<T> below;

  below.m_kind      = Render::LightKind::Area;
  below.m_position  = Vec3(T(0), T(-3), T(0));
  below.m_direction = Vec3(T(0), T(1), T(0));
  below.m_width     = T(6);
  below.m_height    = T(6);
  below.m_intensity = T(4);

  settings.m_lights[0] = below;
  settings.m_numLights = 1;

  Render::Image lit;

  (void)Render::Renderer<T>(settings).render(sphere, camera, lit);

  CHECK(differing(lit, none) == 0);
}

TEMPLATE_TEST_CASE("Render: a triangle mesh is shaded with smooth normals by default, and face by face without them",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  // The library's ray queries keep the face's normal unless asked; the renderer asks.
  CHECK(!RayOptions<T>().m_smoothNormals);
  CHECK(Render::Settings<T>().m_rays.m_smoothNormals);

  Pool       pool(hostMemoryResource());
  const auto mesh = Parser::readIntoTriMeshSDF<T, 4, 4>(
    std::string(EBGEOMETRY_TEST_DATA_DIR) + "/dodecahedron.obj", pool, BVH::Construction::SAH);
  const auto camera = Render::Camera<T>::fit(mesh.computeBoundingVolume());

  constexpr uint32_t size = 48;

  Render::Settings<T> settings = plain<T>(size);

  settings.m_shadows   = false;
  settings.m_occlusion = false;

  Render::Image smooth;

  (void)Render::Renderer<T>(settings).render(mesh, camera, smooth);

  settings.m_rays.m_smoothNormals = false;

  Render::Image flat;

  (void)Render::Renderer<T>(settings).render(mesh, camera, flat);

  // Face by face, each face is one shade (the highlight aside), so the mesh shows few colors; smooth, the shade turns
  // across each face, in many more.
  const auto shades = [](const Render::Image& a_image) {
    std::vector<uint32_t> seen(a_image.m_pixels.begin(), a_image.m_pixels.end());

    std::sort(seen.begin(), seen.end());

    return size_t(std::unique(seen.begin(), seen.end()) - seen.begin());
  };

  CHECK(differing(smooth, flat) > size_t(size));
  CHECK(shades(smooth) > 2 * shades(flat));

  // toCode() writes the option only when it is off.
  CHECK(Render::toCode(camera, settings).find("m_rays.m_smoothNormals = false") != std::string::npos);
  CHECK(Render::toCode(camera, Render::Settings<T>()).find("m_smoothNormals") == std::string::npos);
}

TEMPLATE_TEST_CASE("Render: toCode() writes the lights in use and the key light's color",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  Render::Settings<T> settings;

  settings.m_lightColor            = Vec3(T(1), T(0.5), T(0.25));
  settings.m_numLights             = 1;
  settings.m_lights[0].m_kind      = Render::LightKind::Spot;
  settings.m_lights[0].m_cone      = T(15);
  settings.m_lights[0].m_copies    = 3;
  settings.m_lights[1].m_intensity = T(7); // Not in use: not written.

  const std::string code = Render::toCode(Render::Camera<T>(), settings);

  CHECK(code.find("settings.m_lightColor = ") != std::string::npos);
  CHECK(code.find("settings.m_numLights = 1;\n") != std::string::npos);
  CHECK(code.find("settings.m_lights[0].m_kind = EBGeometry::Render::LightKind::Spot;\n") != std::string::npos);
  CHECK(code.find("settings.m_lights[0].m_cone = T(15);\n") != std::string::npos);
  CHECK(code.find("settings.m_lights[0].m_copies = 3;\n") != std::string::npos);
  CHECK(code.find("m_lights[0].m_radius") == std::string::npos);
  CHECK(code.find("m_lights[1]") == std::string::npos);

  CHECK(std::string(Render::lightKindName(Render::LightKind::Point)) == "point");
  CHECK(std::string(Render::lightKindName(Render::LightKind::Spot)) == "spot");
  CHECK(std::string(Render::lightKindName(Render::LightKind::Area)) == "area");
}

TEMPLATE_TEST_CASE("Render: in the physical view, a polished metal reflects the softboxes, and the camera never sees "
                   "them",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));
  const auto         camera = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  constexpr uint32_t size = 48;

  Render::Settings<T> settings = physicalScene<T>(size);

  Render::setLook(settings, Render::Look::Softboxes);

  REQUIRE(settings.m_backdrop == Render::Backdrop::Softboxes);
  REQUIRE(Render::finishByName("polished_metal", settings.m_finish));

  settings.m_floor = false;

  const auto rendered = [&sphere, &camera](const Render::Settings<T>& a_settings) {
    Render::Image image;

    (void)Render::Renderer<T>(a_settings).render(sphere, camera, image);

    return image;
  };

  const Render::Image lit = rendered(settings);

  settings.m_softboxes = 0U;

  const Render::Image none = rendered(settings);

  settings.m_softboxes        = 3U;
  settings.m_softboxIntensity = T(0);

  const Render::Image dark = rendered(settings);

  // The sphere reflects them; none, and three of no brightness, give the same image.
  CHECK(differing(lit, none) > size * size / 200);
  CHECK(differing(none, dark) == 0U);

  // The corners see the backdrop alone, with or without the softboxes.
  for (const uint32_t y : {0U, size - 1U}) {
    for (const uint32_t x : {0U, size - 1U}) {
      CHECK(lit.at(x, y) == none.at(x, y));
    }
  }

  // They only add light.
  long sum[2] = {0, 0};

  for (size_t i = 0; i < lit.m_pixels.size(); i++) {
    sum[0] += channels(lit.m_pixels[i]).g;
    sum[1] += channels(none.m_pixels[i]).g;
  }

  CHECK(sum[0] > sum[1] + 20L * long(size));
}

TEMPLATE_TEST_CASE("Render: the studio sweep is lighter at the horizon than straight up",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3(T(0), T(-100), T(0)), T(0.1));

  Render::Camera<T> camera;

  camera.m_target      = Vec3::zeros();
  camera.m_pitch       = T(-60);
  camera.m_distance    = T(4);
  camera.m_fieldOfView = T(100);

  constexpr uint32_t size = 48;

  Render::Settings<T> settings = plain<T>(size);

  Render::setLook(settings, Render::Look::Softboxes);

  settings.m_floor = false;

  Render::Image image;

  (void)Render::Renderer<T>(settings).render(sphere, camera, image);

  // Looking up from below: the top of the view is near straight up, its bottom near the horizon.
  const Channels top    = channels(image.at(size / 2, 0));
  const Channels bottom = channels(image.at(size / 2, size - 1));

  CHECK(bottom.g > top.g + 20);
}

namespace {

// A box in front of a sphere, seen along z: the box key 0, the sphere key 1, and a camera looking at the box's
// middle, whose pixel is in front of the sphere.
template <class T>
struct BoxBeforeSphere
{
  BoxBeforeSphere()
    : m_pool(hostMemoryResource()),
      m_tape(m_pool,
             Union(BoxSDF<T>(Vec3T<T>(T(-0.6), T(-0.6), T(0.4)), Vec3T<T>(T(0.6), T(0.6), T(0.8))),
                   SphereSDF<T>(Vec3T<T>(T(0), T(0), T(-0.5)), T(0.4))))
  {
    m_camera             = Render::Camera<T>::lookAt(Vec3T<T>(T(0), T(0), T(4)), Vec3T<T>::zeros());
    m_settings           = physicalScene<T>(32);
    m_settings.m_floor   = false;
    m_settings.m_colorBy = Render::ColorBy::Primitive;

    m_settings.m_primitiveColors[0] = Vec3T<T>(T(0.9), T(0.6), T(0.3));
    m_settings.m_primitiveColors[1] = Vec3T<T>(T(0.1), T(0.3), T(0.9));
  }

  Render::Image
  render(const Render::Settings<T>& a_settings) const
  {
    Render::Image image;

    (void)Render::Renderer<T>(a_settings).render(m_tape, m_camera, image);

    return image;
  }

  Pool                m_pool;
  Tape<T>             m_tape;
  Render::Camera<T>   m_camera;
  Render::Settings<T> m_settings;
};

} // namespace

TEMPLATE_TEST_CASE("Render: the colored x-ray shows what lies behind a surface, except behind the primitive in focus, "
                   "which is solid",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  BoxBeforeSphere<T> scene;

  Render::Settings<T> settings = scene.m_settings;

  settings.m_viewMode    = Render::ViewMode::XRay;
  settings.m_xrayColored = true;

  const uint32_t middle = 16U;

  const Render::Image seen = scene.render(settings);

  // The box in focus: solid, so that the sphere behind it changes nothing, as with the sphere hidden.
  settings.m_focusPrimitive = 0U;

  const Render::Image boxSolid = scene.render(settings);

  Render::Settings<T> hiding = settings;

  hiding.m_hidden[0] = 1U;

  const Render::Image noSphere = scene.render(hiding);

  // The sphere in focus: it shows solid through the see-through box.
  settings.m_focusPrimitive = 1U;

  const Render::Image sphereSolid = scene.render(settings);

  // The blue sphere shows through the orange box, more when it is in focus; the box in focus hides it.
  const Channels through = channels(seen.at(middle, middle));
  const Channels hidden  = channels(boxSolid.at(middle, middle));
  const Channels focused = channels(sphereSolid.at(middle, middle));

  CHECK(through.b > hidden.b + 5);
  CHECK(focused.b > through.b + 5);
  CHECK(hidden.r > hidden.b);
  CHECK(boxSolid.at(middle, middle) == noSphere.at(middle, middle));
}

TEMPLATE_TEST_CASE("Render: in the physical view, the ghosts let the primitive in focus show through, and without a "
                   "focus nothing is a ghost",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  BoxBeforeSphere<T> scene;

  Render::Settings<T> settings = scene.m_settings;

  const uint32_t middle = 16U;

  const Render::Image opaque = scene.render(settings);

  // Ghosts asked for, but no focus: the same image.
  settings.m_ghost = true;

  const Render::Image noFocus = scene.render(settings);

  CHECK(differing(opaque, noFocus) == 0U);

  // The sphere in focus: the box a ghost in front of it, so that the blue sphere shows.
  settings.m_focusPrimitive = 1U;

  const Render::Image ghosted = scene.render(settings);

  const Channels before = channels(opaque.at(middle, middle));
  const Channels after  = channels(ghosted.at(middle, middle));

  CHECK(before.r > before.b);
  CHECK(after.b > after.r);
}

TEMPLATE_TEST_CASE("Render: in the physical view, a thin wall lets what is behind it through unbent, where a clear "
                   "solid bends it",
                   "[Render]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const SphereSDF<T> sphere(Vec3::zeros(), T(1));

  // Looking up at it, so that it is seen against the sky above the horizon, which changes with the direction.
  auto camera = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  camera.m_pitch = T(-30);

  constexpr uint32_t size = 48;

  Render::Settings<T> settings = physicalScene<T>(size);

  // A white solid.
  settings.m_backdrop = Render::Backdrop::Sky;
  settings.m_colorBy  = Render::ColorBy::Uniform;
  settings.m_color    = Vec3(T(1), T(1), T(1));

  REQUIRE(Render::finishByName("clear", settings.m_finish));

  Render::Image solid;

  (void)Render::Renderer<T>(settings).render(sphere, camera, solid);

  REQUIRE(Render::finishByName("thin_glass", settings.m_finish));
  REQUIRE(settings.m_finish.m_thin);

  Render::Image thin;

  (void)Render::Renderer<T>(settings).render(sphere, camera, thin);

  // The sky alone: the sphere far out of view.
  const SphereSDF<T> away(Vec3(T(0), T(1000), T(0)), T(1));

  Render::Image sky;

  (void)Render::Renderer<T>(settings).render(away, camera, sky);

  // How far an image is from the sky's, summed over every pixel and channel.
  const auto apart = [&sky](const Render::Image& a_image) {
    long sum = 0;

    for (size_t i = 0; i < sky.m_pixels.size(); i++) {
      const Channels a = channels(a_image.m_pixels[i]);
      const Channels b = channels(sky.m_pixels[i]);

      sum += std::abs(a.r - b.r) + std::abs(a.g - b.g) + std::abs(a.b - b.b);
    }

    return sum;
  };

  CHECK(apart(thin) * 3L < apart(solid));

  // Through a thin wall the sky keeps its way up; a clear solid, a lens, turns it over.
  const uint32_t mid  = size / 2U;
  const auto     rise = [mid](const Render::Image& a_image) {
    return channels(a_image.at(mid, mid - 8U)).r - channels(a_image.at(mid, mid + 8U)).r;
  };

  INFO("sky " << rise(sky) << ", thin " << rise(thin) << ", solid " << rise(solid));
  CHECK(rise(sky) < -5);
  CHECK(std::abs(rise(thin) - rise(sky)) <= 4);
  CHECK(rise(solid) > 5);
}
