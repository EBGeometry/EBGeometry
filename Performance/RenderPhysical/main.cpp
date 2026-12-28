// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// Performance cases for the renderer's physical view (ViewMode::Physical): one whole frame of the classic CSG solid
// compiled into a Tape, under the cloudy sky over a mirror floor, with shadows and ambient occlusion, in float and
// double, once in a metal finish (reflections followed) and once in a clear one (refractions followed). A host build
// renders the frame on one thread (Renderer::render()); a CUDA or HIP build shades its pixels as a host/device pair, in
// the row order a device render launches them. The same frame in the shaded view is the RenderSkies probe's. See
// ../README.md and PerformanceTesting.rst.

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include <EBGeometry.hpp>

#include "../Common/PerfHarness.hpp"

namespace {

// How much of the sky the clouds cover.
constexpr double CloudCover = 0.5;

// How many reflections and refractions a camera ray is followed through at most.
constexpr std::uint32_t Bounces = 6;

// The march, for the parts of a shape without a ray form.
constexpr double        Tolerance = 1e-4;
constexpr std::uint32_t MaxSteps  = 512;

// The frame: its side in pixels (host, device pair and smoke), rays per pixel side and host threads.
constexpr std::size_t HostSide      = 192;
constexpr std::size_t PairSide      = 512;
constexpr std::size_t SmokeSide     = 16;
constexpr std::size_t FrameSampling = 2;
constexpr std::size_t FrameThreads  = 1;

template <class T>
using Vec3 = EBGeometry::Vec3T<T>;

// The classic CSG solid: a cube with its corners cut by a ball, drilled through along x, y and z.
template <class T>
EBGeometry::Expr<T>
classicCSG()
{
  const EBGeometry::Expr<T> cube = EBGeometry::BoxSDF<T>(Vec3<T>(T(-1), T(-1), T(-1)), Vec3<T>(T(1), T(1), T(1)));
  const EBGeometry::Expr<T> ball = EBGeometry::SphereSDF<T>(Vec3<T>::zeros(), T(1.35));

  std::vector<EBGeometry::Expr<T>> drills;

  for (std::size_t axis = 0; axis < 3; axis++) {
    drills.push_back(EBGeometry::InfiniteCylinderSDF<T>(Vec3<T>::zeros(), T(0.55), axis));
  }

  return EBGeometry::Difference(EBGeometry::Intersection(cube, ball), EBGeometry::Union(drills));
}

// The renderer's settings for a frame of a_side x a_side pixels.
template <class T>
EBGeometry::Render::Settings<T>
frameSettings(std::size_t a_side, const char* a_finish)
{
  EBGeometry::Render::Settings<T> settings;

  settings.m_width            = static_cast<std::uint32_t>(a_side);
  settings.m_height           = settings.m_width;
  settings.m_supersampling    = FrameSampling;
  settings.m_threads          = FrameThreads;
  settings.m_rays.m_tolerance = T(Tolerance);
  settings.m_rays.m_maxSteps  = MaxSteps;

  // The mirror look's dark floor, under the clouds.
  EBGeometry::Render::setLook(settings, EBGeometry::Render::Look::Mirror);

  settings.m_backdrop   = EBGeometry::Render::Backdrop::Clouds;
  settings.m_cloudCover = T(CloudCover);
  settings.m_viewMode   = EBGeometry::Render::ViewMode::Physical;
  settings.m_bounces    = Bounces;

  (void)EBGeometry::Render::finishByName(a_finish, settings.m_finish);

  return settings;
}

void
frameParams(Perf::Case& c, std::size_t a_side)
{
  c.param("side", a_side);
  c.param("supersampling", FrameSampling);
  c.param("maxSteps", MaxSteps);
  c.param("toleranceE6", static_cast<std::size_t>(Tolerance * 1e6));
  c.param("cloudCoverE2", static_cast<std::size_t>(CloudCover * 100));
  c.param("bounces", Bounces);
}

// A pixel as a number, for the checksum and the host/device comparison: its red, green and blue
// channels, each in [0, 1], in one value.
template <class T>
EBGEOMETRY_HOST_DEVICE
T
pixelValue(std::uint32_t a_rgba)
{
  const T r = T((a_rgba >> 24) & 0xFFU);
  const T g = T((a_rgba >> 16) & 0xFFU);
  const T b = T((a_rgba >> 8) & 0xFFU);

  return (r * T(65536) + g * T(256) + b) / T(16777215);
}

// The physical view's pixel functor, returning the pixel as a number.
template <class T, class S>
struct Pixel
{
  EBGeometry::Render::RenderDetail::PhysicalQuery<T, S> m_query;

  EBGEOMETRY_HOST_DEVICE
  T
  operator()(const std::uint32_t& a_index) const noexcept
  {
    return pixelValue<T>(m_query(a_index).m_rgba);
  }
};

// Whether a host and a device pixel agree: every channel within a tenth of its range. A ray that grazes
// the silhouette can hit on one side and miss on the other, and then they differ.
template <class T>
std::pair<double, bool>
agreePixel(T a_host, T a_device)
{
  const auto channels = [](T a_value) {
    const auto v = static_cast<std::uint32_t>(std::lround(static_cast<double>(a_value) * 16777215.0));

    return std::array<int, 3>{int((v >> 16) & 0xFFU), int((v >> 8) & 0xFFU), int(v & 0xFFU)};
  };

  const auto h = channels(a_host);
  const auto d = channels(a_device);

  int worst = 0;

  for (std::size_t i = 0; i < 3; i++) {
    worst = std::max(worst, std::abs(h[i] - d[i]));
  }

  return {double(worst) / 255.0, worst > 25};
}

// One whole frame of a shape in a finish, under the clouds over a mirror floor: on one host thread through the
// renderer, and its pixels as a host/device pair. a_make(case, pool) builds the shape in the pool.
template <class T, class Shape, class Make>
void
addFrame(Perf::Suite& a_suite, const std::string& a_input, const char* a_finish, Make a_make)
{
  const std::string operation = std::string("frame-") + a_finish;

  const std::string prec = Perf::precisionName<T>();

  a_suite.add(Perf::caseName({"RenderPhysical", a_input, operation, prec, "host"}), [=](Perf::Case& c) {
    EBGeometry::Pool pool(EBGeometry::hostMemoryResource());

    const Shape       shape = a_make(c, pool);
    const std::size_t side  = c.size(HostSide, SmokeSide);

    const EBGeometry::Render::Renderer<T> renderer(frameSettings<T>(side, a_finish));

    const auto camera = EBGeometry::Render::Camera<T>::fit(shape.computeBoundingVolume());

    EBGeometry::Render::Image image;

    c.measure([&] { (void)renderer.render(shape, camera, image); });

    // Every pixel enters the checksum.
    std::vector<T> pixels;

    pixels.reserve(image.m_pixels.size());

    for (const std::uint32_t rgba : image.m_pixels) {
      pixels.push_back(pixelValue<T>(rgba));
    }

    c.checksum(Perf::checksumOf(pixels));
    c.poolBytes(pool.usedBytes());
    c.param("threads", FrameThreads);
    frameParams(c, side);
  });

  a_suite.add(Perf::caseName({"RenderPhysical", a_input, operation, prec, "hostdevice"}), [=](Perf::Case& c) {
    EBGeometry::Pool pool(EBGeometry::hostMemoryResource());

    const Shape       shape    = a_make(c, pool);
    const std::size_t side     = c.size(PairSide, SmokeSide);
    const auto        settings = frameSettings<T>(side, a_finish);

    const auto camera = EBGeometry::Render::Camera<T>::fit(shape.computeBoundingVolume());

    std::vector<std::uint32_t> indices(side * side);

    for (std::size_t i = 0; i < indices.size(); i++) {
      indices[i] = static_cast<std::uint32_t>(i);
    }

    const auto out = Perf::measureHostAndDevice<T>(
      c,
      pool,
      indices,
      [&](const EBGeometry::Pool& a_pool) {
        const EBGeometry::Render::PixelQuery<T, Shape> base{shape.rebasedView(a_pool), camera, settings};

        return Pixel<T, Shape>{EBGeometry::Render::RenderDetail::PhysicalQuery<T, Shape>{base}};
      },
      agreePixel<T>);

    c.checksum(Perf::checksumOf(out));
    frameParams(c, side);
  });
}

template <class T>
void
addPrecision(Perf::Suite& a_suite)
{
  const auto csg = [](Perf::Case&, EBGeometry::Pool& a_pool) { return EBGeometry::Tape<T>(a_pool, classicCSG<T>()); };

  addFrame<T, EBGeometry::Tape<T>>(a_suite, "csg", "metal", csg);
  addFrame<T, EBGeometry::Tape<T>>(a_suite, "csg", "clear", csg);
}

} // namespace

int
main(int argc, char** argv)
{
  Perf::Suite suite(argc, argv, "RenderPhysical");

  addPrecision<float>(suite);
  addPrecision<double>(suite);

  return suite.run();
}
