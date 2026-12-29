// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// Performance cases for the viewer's exploded view: one whole frame of an assembly of 48 overlapping regions shown as a
// view of regions (RegionView), assembled and exploded (each region moved away from the middle, traced on its own as
// the viewer draws it), with shadows and ambient occlusion, in float and double. A host build renders each frame on one
// thread (Renderer::render()); a CUDA or HIP build shades its pixels as a host/device pair, in the row order a device
// render launches them. See ../README.md and PerformanceTesting.rst.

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

// The assembly: a grid of Side x Side x Layers blocks, every other one a ball overlapping its neighbors.
constexpr std::size_t Side   = 4;
constexpr std::size_t Layers = 3;

// How far apart the exploded frame moves the regions (the viewer's first factor).
constexpr double Explode = 0.5;

constexpr double        Tolerance = 1e-4;
constexpr std::uint32_t MaxSteps  = 512;

constexpr std::size_t HostSide      = 192;
constexpr std::size_t PairSide      = 512;
constexpr std::size_t SmokeSide     = 16;
constexpr std::size_t FrameSampling = 1;
constexpr std::size_t FrameThreads  = 1;

template <class T>
using Vec3 = EBGeometry::Vec3T<T>;

template <class T>
using View = EBGeometry::RegionView<EBGeometry::Tape<T>>;

template <class T>
using Exploded = EBGeometry::Render::ViewerDetail::ExplodedView<View<T>>;

// The assembly's regions, in priority order.
template <class T>
EBGeometry::Expr<T>
assembly()
{
  std::vector<EBGeometry::Expr<T>> parts;

  for (std::size_t i = 0; i < Side; i++) {
    for (std::size_t j = 0; j < Layers; j++) {
      for (std::size_t k = 0; k < Side; k++) {
        const Vec3<T> center{T(i), T(j), T(k)};

        if ((i + j + k) % 2 == 0) {
          parts.emplace_back(
            EBGeometry::BoxSDF<T>(center - T(0.45) * Vec3<T>::ones(), center + T(0.45) * Vec3<T>::ones()));
        }
        else {
          parts.emplace_back(EBGeometry::SphereSDF<T>(center, T(0.6)));
        }
      }
    }
  }

  return EBGeometry::Overlay(parts);
}

// The renderer's settings for a frame of a_side x a_side pixels.
template <class T>
EBGeometry::Render::Settings<T>
frameSettings(std::size_t a_side)
{
  EBGeometry::Render::Settings<T> settings;

  settings.m_width            = static_cast<std::uint32_t>(a_side);
  settings.m_height           = settings.m_width;
  settings.m_supersampling    = FrameSampling;
  settings.m_threads          = FrameThreads;
  settings.m_rays.m_tolerance = T(Tolerance);
  settings.m_rays.m_maxSteps  = MaxSteps;

  return settings;
}

void
frameParams(Perf::Case& c, std::size_t a_side)
{
  c.param("side", a_side);
  c.param("regions", Side * Side * Layers);
  c.param("supersampling", FrameSampling);
  c.param("maxSteps", MaxSteps);
  c.param("toleranceE6", static_cast<std::size_t>(Tolerance * 1e6));
}

// The exploded view of a_view, its moved regions written to a_pool.
template <class T>
Exploded<T>
explode(EBGeometry::Pool& a_pool, const View<T>& a_view)
{
  return Exploded<T>(a_pool, a_view, EBGeometry::Render::ViewerDetail::regionBoxes(assembly<T>()), T(Explode));
}

// A pixel as a number, for the checksum and the host/device comparison: its red, green and blue channels, each in
// [0, 1], in one value.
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

// The renderer's pixel functor, returning the pixel as a number.
template <class T, class S>
struct Pixel
{
  EBGeometry::Render::PixelQuery<T, S> m_query;

  EBGEOMETRY_HOST_DEVICE
  T
  operator()(const std::uint32_t& a_index) const noexcept
  {
    return pixelValue<T>(m_query(a_index).m_rgba);
  }
};

// Whether a host and a device pixel agree: every channel within a tenth of its range. A ray that grazes an edge can
// hit on one side and miss on the other, and then they differ.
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

// A host frame of a shape made from the tape's view: every pixel enters the checksum.
template <class T, class Make>
void
hostFrame(Perf::Case& c, Make&& a_make)
{
  EBGeometry::Pool pool(EBGeometry::hostMemoryResource());

  const EBGeometry::Tape<T> tape(pool, assembly<T>());
  const View<T>             view(tape);
  const auto                shape = a_make(pool, view);
  const std::size_t         side  = c.size(HostSide, SmokeSide);

  const EBGeometry::Render::Renderer<T> renderer(frameSettings<T>(side));

  const auto camera = EBGeometry::Render::Camera<T>::fit(shape.computeBoundingVolume());

  EBGeometry::Render::Image image;

  c.measure([&] { (void)renderer.render(shape, camera, image); });

  std::vector<T> pixels;

  pixels.reserve(image.m_pixels.size());

  for (const std::uint32_t rgba : image.m_pixels) {
    pixels.push_back(pixelValue<T>(rgba));
  }

  c.checksum(Perf::checksumOf(pixels));
  c.poolBytes(pool.usedBytes());
  c.param("threads", FrameThreads);
  frameParams(c, side);
}

// A frame's pixels as a host/device pair; a_rebase gives the shape on a pool (the host's, or its mirror).
template <class T, class S, class Rebase>
void
pairFrame(Perf::Case& c, EBGeometry::Pool& a_pool, const S& a_shape, Rebase&& a_rebase)
{
  const std::size_t side     = c.size(PairSide, SmokeSide);
  const auto        settings = frameSettings<T>(side);
  const auto        camera   = EBGeometry::Render::Camera<T>::fit(a_shape.computeBoundingVolume());

  std::vector<std::uint32_t> indices(side * side);

  for (std::size_t i = 0; i < indices.size(); i++) {
    indices[i] = static_cast<std::uint32_t>(i);
  }

  const auto makePixel = [&](const EBGeometry::Pool& a_on) {
    return Pixel<T, S>{EBGeometry::Render::PixelQuery<T, S>{a_rebase(a_on), camera, settings}};
  };

  // A pixel also agrees when the device drew what the host drew at a neighboring pixel: a ray that grazes the edge
  // between two parts can land on either, and the moved regions' rounding differs between the two sides. The host's
  // neighbors are rendered again only for a pixel that disagrees.
  const auto hostPixel = makePixel(a_pool);

  const auto agree = [&](T a_host, T a_device, std::uint32_t a_index) {
    auto result = agreePixel<T>(a_host, a_device);

    const auto x = static_cast<std::int64_t>(a_index % side);
    const auto y = static_cast<std::int64_t>(a_index / side);
    const auto n = static_cast<std::int64_t>(side);

    for (std::int64_t dy = -1; dy <= 1 && result.second; dy++) {
      for (std::int64_t dx = -1; dx <= 1 && result.second; dx++) {
        const std::int64_t nx = x + dx;
        const std::int64_t ny = y + dy;

        if ((dx != 0 || dy != 0) && nx >= 0 && ny >= 0 && nx < n && ny < n) {
          const auto neighbor = agreePixel<T>(hostPixel(static_cast<std::uint32_t>(ny * n + nx)), a_device);

          if (!neighbor.second) {
            result = neighbor;
          }
        }
      }
    }

    return result;
  };

  const auto out = Perf::measureHostAndDevice<T>(c, a_pool, indices, makePixel, agree);

  c.checksum(Perf::checksumOf(out));
  frameParams(c, side);
}

template <class T>
void
addPrecision(Perf::Suite& a_suite)
{
  const std::string prec = Perf::precisionName<T>();

  a_suite.add(Perf::caseName({"RenderExploded", "assembly", "frame-assembled", prec, "host"}),
              [=](Perf::Case& c) { hostFrame<T>(c, [](EBGeometry::Pool&, const View<T>& a_view) { return a_view; }); });

  a_suite.add(Perf::caseName({"RenderExploded", "assembly", "frame-exploded", prec, "host"}), [=](Perf::Case& c) {
    hostFrame<T>(c, [](EBGeometry::Pool& a_pool, const View<T>& a_view) { return explode<T>(a_pool, a_view); });
    c.param("explodeE2", static_cast<std::size_t>(Explode * 100));
  });

  a_suite.add(
    Perf::caseName({"RenderExploded", "assembly", "frame-assembled", prec, "hostdevice"}), [=](Perf::Case& c) {
      EBGeometry::Pool pool(EBGeometry::hostMemoryResource());

      const EBGeometry::Tape<T> tape(pool, assembly<T>());
      const View<T>             view(tape);

      pairFrame<T, View<T>>(c, pool, view, [&](const EBGeometry::Pool& a_on) { return view.rebasedView(a_on); });
    });

  a_suite.add(Perf::caseName({"RenderExploded", "assembly", "frame-exploded", prec, "hostdevice"}), [=](Perf::Case& c) {
    EBGeometry::Pool pool(EBGeometry::hostMemoryResource());

    // The moved regions in the tape's pool, so that one mirror holds both.
    const EBGeometry::Tape<T> tape(pool, assembly<T>());
    const View<T>             view(tape);
    const Exploded<T>         exploded = explode<T>(pool, view);

    pairFrame<T, Exploded<T>>(
      c, pool, exploded, [&](const EBGeometry::Pool& a_on) { return exploded.withView(view.rebasedView(a_on), a_on); });
    c.param("explodeE2", static_cast<std::size_t>(Explode * 100));
  });
}

} // namespace

int
main(int argc, char** argv)
{
  Perf::Suite suite(argc, argv, "RenderExploded");

  addPrecision<float>(suite);
  addPrecision<double>(suite);

  return suite.run();
}
