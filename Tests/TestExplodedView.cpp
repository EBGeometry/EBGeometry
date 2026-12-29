// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// The viewer's exploded view of regions (Render::ViewerDetail::ExplodedView): its value against the closed form of the
// moved balls, the region and the point moved back, a bore left where a nested region moved out, hidden regions, the
// boxes, more regions than a kernel's parameters could hold, rays against the moved balls' crossings, and a device
// render against the host's.

#include "EBGeometry.hpp"
#include "TestFloatingPointUtils.hpp"
#include "TestGPU.hpp"
#include "TestRenderHelpers.hpp"

#include <cstdint>
#include <vector>

#include <catch2/catch_template_test_macros.hpp>

using namespace EBGeometry;
using namespace EBGeometryTestRender;

namespace {

// Two balls of radius 0.5 at x = -1 (steel, region 1) and x = 1 (copper, region 2).
template <class T>
Expr<T>
twoBalls()
{
  using Vec3 = Vec3T<T>;

  return Overlay(MaterialLabel(SphereSDF<T>(Vec3(T(-1), T(0), T(0)), T(0.5)), "steel"),
                 MaterialLabel(SphereSDF<T>(Vec3(T(1), T(0), T(0)), T(0.5)), "copper"));
}

} // namespace

TEMPLATE_TEST_CASE("ExplodedView: moves each region away from the middle by the factor",
                   "[ExplodedView]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;
  using Tape = Tape<T>;

  Pool pool(hostMemoryResource());

  const Expr<T>          expr = twoBalls<T>();
  const Tape             tape(pool, expr);
  const RegionView<Tape> view(tape);

  const auto boxes = Render::ViewerDetail::regionBoxes(expr);

  // The moved regions' own pool.
  Pool moved(hostMemoryResource());

  // The background has no box; each ball's is its own.
  REQUIRE(boxes.size() == 3U);
  CHECK_FALSE(boxes[0].m_some);
  CHECK_THAT(boxes[1].m_lo[0], withinAbsT<T>(T(-1.5), 1e-6));
  CHECK_THAT(boxes[2].m_hi[0], withinAbsT<T>(T(1.5), 1e-6));

  // Factor 1: the centers at -1 and 1 move away from the middle (0) by their distance from it, to -2 and 2.
  const Render::ViewerDetail::ExplodedView<RegionView<Tape>> exploded(moved, view, boxes, T(1));

  const auto ball = [](const Vec3& a_point, const T a_x) {
    return (a_point - Vec3(a_x, T(0), T(0))).length() - T(0.5);
  };

  for (const Vec3& p : {Vec3(T(2), T(0), T(0)),
                        Vec3(T(0), T(0), T(0)),
                        Vec3(T(-2.3), T(0.1), T(0)),
                        Vec3(T(1), T(1), T(0)),
                        Vec3(T(2), T(0.3), T(-0.2))}) {
    const T expected = Math::min(ball(p, T(-2)), ball(p, T(2)));

    CHECK_THAT(exploded.signedDistance(p), withinAbsT<T>(expected, 1e-4));
  }

  // The region at a point, and the point moved back into the view's frame.
  Vec3 back;

  CHECK(exploded.regionAt(Vec3(T(2.2), T(0), T(0)), back) == 2U);
  CHECK_THAT(back[0], withinAbsT<T>(T(1.2), 1e-6));
  CHECK(exploded.regionAt(Vec3(T(-2.2), T(0), T(0)), back) == 1U);
  CHECK_THAT(back[0], withinAbsT<T>(T(-1.2), 1e-6));

  // Midway between the moved balls both give the same value: the lower region is named.
  CHECK(exploded.regionAt(Vec3::zeros(), back) == 1U);

  // The box holds the moved balls.
  const auto box = exploded.computeBoundingVolume();

  CHECK_THAT(box.getLowCorner()[0], withinAbsT<T>(T(-2.5), 1e-6));
  CHECK_THAT(box.getHighCorner()[0], withinAbsT<T>(T(2.5), 1e-6));

  // The section's fill: the material of the moved region a point is in.
  CHECK(exploded.sectionKey(Vec3(T(2), T(0), T(0))) == tape.getMaterialOf(2U).value());

  // Factor 0 moves nothing: the regions' surfaces where they are.
  const Render::ViewerDetail::ExplodedView<RegionView<Tape>> still(moved, view, boxes, T(0));

  CHECK_THAT(still.signedDistance(Vec3(T(1), T(0), T(0))), withinAbsT<T>(T(-0.5), 1e-4));
  CHECK_THAT(still.signedDistance(Vec3(T(0), T(0), T(0))), withinAbsT<T>(T(0.5), 1e-4));
}

TEMPLATE_TEST_CASE("ExplodedView: a region moved out of another leaves its bore, and hidden regions are not drawn",
                   "[ExplodedView]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;
  using Tape = Tape<T>;

  // A jacket (region 1, radius 1) around a core (region 2, radius 0.4), both at the origin.
  Pool pool(hostMemoryResource());

  const Expr<T>          expr = Overlay(MaterialLabel(SphereSDF<T>(Vec3::zeros(), T(1)), "PTFE"),
                               MaterialLabel(SphereSDF<T>(Vec3::zeros(), T(0.4)), "copper"));
  const Tape             tape(pool, expr);
  const RegionView<Tape> view(tape);

  const auto boxes = Render::ViewerDetail::regionBoxes(expr);

  // The moved regions' own pool.
  Pool moved(hostMemoryResource());

  // The core moved 3 along x, the jacket left where it is.
  const std::vector<Vec3> offsets{Vec3::zeros(), Vec3::zeros(), Vec3(T(3), T(0), T(0))};

  const Render::ViewerDetail::ExplodedView<RegionView<Tape>> exploded(moved, view, boxes, offsets);

  // At the center the jacket's bore: 0.4 from its wall; inside the jacket's wall, negative; the core at x = 3.
  CHECK_THAT(exploded.signedDistance(Vec3::zeros()), withinAbsT<T>(T(0.4), 1e-4));
  CHECK_THAT(exploded.signedDistance(Vec3(T(0.7), T(0), T(0))), withinAbsT<T>(T(-0.3), 1e-4));
  CHECK_THAT(exploded.signedDistance(Vec3(T(3), T(0), T(0))), withinAbsT<T>(T(-0.4), 1e-4));

  // With the core hidden, it is not drawn where it moved to: the jacket's outside is all there is.
  const Render::ViewerDetail::ExplodedView<RegionView<Tape>> jacketOnly(
    moved, view.withVisible(2U, false), boxes, offsets);

  CHECK_THAT(jacketOnly.signedDistance(Vec3(T(3), T(0), T(0))), withinAbsT<T>(T(2), 1e-4));

  // One table of boxes and overlaps, found once, serves every set of visible regions: the jacket keeps its bore with
  // the core hidden, and the core alone is drawn where it moved to.
  const Render::ViewerDetail::ExplodeTable<T> table(boxes, view.getNumRegions(), tape.getInterfaceTolerance());

  CHECK(table.getNumLater(1U) == 1U);
  CHECK(table.getLater()[table.getFirstLater(1U)] == 2U);
  CHECK(table.getNumLater(2U) == 0U);

  const Render::ViewerDetail::ExplodedView<RegionView<Tape>> fromTable(moved, view, table, offsets);
  const Render::ViewerDetail::ExplodedView<RegionView<Tape>> boredOnly(
    moved, view.withVisible(2U, false), table, offsets);
  const Render::ViewerDetail::ExplodedView<RegionView<Tape>> coreOnly(
    moved, view.withVisible(1U, false), table, offsets);

  CHECK_THAT(fromTable.signedDistance(Vec3::zeros()), withinAbsT<T>(T(0.4), 1e-4));
  CHECK_THAT(fromTable.signedDistance(Vec3(T(3), T(0), T(0))), withinAbsT<T>(T(-0.4), 1e-4));
  CHECK_THAT(boredOnly.signedDistance(Vec3::zeros()), withinAbsT<T>(T(0.4), 1e-4));
  CHECK_THAT(boredOnly.signedDistance(Vec3(T(0.7), T(0), T(0))), withinAbsT<T>(T(-0.3), 1e-4));
  CHECK_THAT(coreOnly.signedDistance(Vec3(T(3), T(0), T(0))), withinAbsT<T>(T(-0.4), 1e-4));
  CHECK_THAT(coreOnly.signedDistance(Vec3::zeros()), withinAbsT<T>(T(2.6), 1e-4));
}

TEMPLATE_TEST_CASE("ExplodedView: any number of regions, each moved, its value and its ray crossings exact",
                   "[ExplodedView][Ray]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;
  using Tape = Tape<T>;

  // A row of 80 balls of radius 0.3, one apart along x, each a region of its own.
  constexpr int Balls = 80;

  std::vector<Expr<T>> balls;

  for (int i = 0; i < Balls; i++) {
    balls.push_back(MaterialLabel(SphereSDF<T>(Vec3(T(i), T(0), T(0)), T(0.3)), "steel"));
  }

  Pool pool(hostMemoryResource());

  const Expr<T>          expr = Overlay(balls);
  const Tape             tape(pool, expr);
  const RegionView<Tape> view(tape);

  const auto boxes = Render::ViewerDetail::regionBoxes(expr);

  REQUIRE(boxes.size() == std::size_t(Balls) + 1U);

  // Ball i moved by (0, 0.5 i, 0): a diagonal row.
  std::vector<Vec3> offsets(boxes.size(), Vec3::zeros());

  for (int i = 0; i < Balls; i++) {
    offsets[std::size_t(i) + 1U] = Vec3(T(0), T(0.5) * T(i), T(0));
  }

  Pool moved(hostMemoryResource());

  const Render::ViewerDetail::ExplodedView<RegionView<Tape>> exploded(moved, view, boxes, offsets);

  CHECK(exploded.getNumMoved() == uint32_t(Balls));

  const auto nearest = [&](const Vec3& a_point) {
    T best = Math::Limits<T>::max();

    for (int i = 0; i < Balls; i++) {
      best = Math::min(best, (a_point - Vec3(T(i), T(0.5) * T(i), T(0))).length() - T(0.3));
    }

    return best;
  };

  for (int k = 0; k < 50; k++) {
    const Vec3 p(T(1.7) * T(k) - T(3), T(0.9) * T(k) - T(1), T(0.2) * T(k % 5) - T(0.4));

    INFO("point " << p);

    CHECK_THAT(exploded.signedDistance(p), withinAbsT<T>(nearest(p), looseMargin<T>()));
  }

  // Rays along +x at the height of ball i (y = 0.5 i, z = 0.1): the first crossing is ball i's, entering, at its
  // front, its normal against the ray; the key is the region's (colored by region).
  const RayOptions<T> options;

  for (const int i : {0, 7, 63, 64, 79}) {
    INFO("ball " << i);

    const RayT<T> ray{Vec3(T(-5), T(0.5) * T(i), T(0.1)), Vec3(T(1), T(0), T(0))};

    const HitT<T> hit = exploded.firstHit(ray, T(0), T(200), options);

    const T front = T(i) - std::sqrt(T(0.09) - T(0.01)) + T(5);

    REQUIRE(hit.hit());
    CHECK_THAT(hit.m_t, withinAbsT<T>(front, looseMargin<T>()));
    CHECK(hit.m_entering);
    CHECK(dot(hit.m_normal, ray.m_direction) < T(0));
    CHECK(hit.m_primitive == uint32_t(i) + 1U);
  }

  // A ray between the rows meets nothing.
  CHECK(!exploded.firstHit(RayT<T>{Vec3(T(-5), T(0.25), T(5)), Vec3(T(1), T(0), T(0))}, T(0), T(200), options).hit());
}

TEMPLATE_TEST_CASE("ExplodedView: a region without a bounded box stays, and the bounded ones move around it",
                   "[ExplodedView][Ray]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;
  using Tape = Tape<T>;

  // A floor (the half-space z < 0, unbounded) under two balls of radius 0.5 at x = -2 and x = 2, z = 3.
  Pool pool(hostMemoryResource());

  const Expr<T>          expr = Overlay(MaterialLabel(PlaneSDF<T>(Vec3::zeros(), Vec3(T(0), T(0), T(1))), "floor"),
                               MaterialLabel(SphereSDF<T>(Vec3(T(-2), T(0), T(3)), T(0.5)), "steel"),
                               MaterialLabel(SphereSDF<T>(Vec3(T(2), T(0), T(3)), T(0.5)), "copper"));
  const Tape             tape(pool, expr);
  const RegionView<Tape> view(tape);

  const auto boxes = Render::ViewerDetail::regionBoxes(expr);

  // Factor 1: the balls move away from their middle (x = 0) by their distance from it, to x = -4 and x = 4; the floor,
  // without a bounded box, stays.
  Pool moved(hostMemoryResource());

  const Render::ViewerDetail::ExplodedView<RegionView<Tape>> exploded(moved, view, boxes, T(1));

  CHECK(exploded.getNumMoved() == 3U);

  CHECK_THAT(exploded.signedDistance(Vec3(T(0), T(0), T(-1))), withinAbsT<T>(T(-1), 1e-4));
  CHECK_THAT(exploded.signedDistance(Vec3(T(0), T(0), T(1))), withinAbsT<T>(T(1), 1e-4));
  CHECK_THAT(exploded.signedDistance(Vec3(T(4), T(0), T(3))), withinAbsT<T>(T(-0.5), 1e-4));

  Vec3 back;

  CHECK(exploded.regionAt(Vec3(T(0), T(0), T(-1)), back) == 1U);
  CHECK(exploded.regionAt(Vec3(T(-4), T(0), T(3)), back) == 2U);

  // Straight down onto the floor, and along x at the balls' height onto the moved first ball.
  const RayOptions<T> options;

  const HitT<T> down =
    exploded.firstHit(RayT<T>{Vec3(T(0), T(0), T(5)), Vec3(T(0), T(0), T(-1))}, T(0), T(20), options);

  REQUIRE(down.hit());
  CHECK_THAT(down.m_t, withinAbsT<T>(T(5), looseMargin<T>()));
  CHECK(down.m_primitive == 1U);

  const HitT<T> along =
    exploded.firstHit(RayT<T>{Vec3(T(-10), T(0), T(3)), Vec3(T(1), T(0), T(0))}, T(0), T(20), options);

  REQUIRE(along.hit());
  CHECK_THAT(along.m_t, withinAbsT<T>(T(5.5), looseMargin<T>()));
  CHECK(along.m_primitive == 2U);
}

TEMPLATE_TEST_CASE("ExplodedView: a region welded across a gap to a later one keeps the weld",
                   "[ExplodedView][Ray]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;
  using Tape = Tape<T, TapeFeature::Weld>;

  // Two balls with a gap of 0.02 between them along x, thinner than the interface tolerance (0.05): their boxes do
  // not overlap, but the weld gives the gap to the first ball.
  Pool pool(hostMemoryResource());

  const Expr<T> expr = Overlay(MaterialLabel(SphereSDF<T>(Vec3(T(-0.5), T(0), T(0)), T(0.49)), "steel"),
                               MaterialLabel(SphereSDF<T>(Vec3(T(0.5), T(0), T(0)), T(0.49)), "copper"));

  TapeOptions options;

  options.m_interfaceLength = 0.05;

  const Tape             tape(pool, expr, options);
  const RegionView<Tape> view(tape);

  const auto boxes = Render::ViewerDetail::regionBoxes(expr);

  // Factor 0: nothing moves, so the exploded view is the regions where they are, welded as the tape welds them.
  Pool moved(hostMemoryResource());

  const Render::ViewerDetail::ExplodedView<RegionView<Tape>> still(moved, view, boxes, T(0));

  for (const Vec3& p : {Vec3::zeros(), Vec3(T(0.005), T(0), T(0)), Vec3(T(-0.005), T(0.01), T(0))}) {
    INFO("point " << p);

    const T expected = Math::min(tape.signedDistance(p, 1U), tape.signedDistance(p, 2U));

    CHECK_THAT(still.signedDistance(p), withinAbsT<T>(expected, looseMargin<T>()));
  }

  // From inside the first ball along +x: its surface is where the tape leaves it, across the welded gap.
  const RayOptions<T> rays;
  const RayT<T>       ray{Vec3(T(-0.3), T(0), T(0)), Vec3(T(1), T(0), T(0))};

  const SurfaceHitT<T> change = tape.firstRegionChange(ray, T(0), T(2), rays);
  const HitT<T>        hit    = still.firstHit(ray, T(0), T(2), rays);

  REQUIRE(change.m_hit.hit());
  REQUIRE(hit.hit());
  CHECK_THAT(hit.m_t, withinAbsT<T>(change.m_hit.m_t, looseMargin<T>()));
}

TEMPLATE_TEST_CASE("ExplodedView: a ray through a jacket whose core moved out crosses its bore",
                   "[ExplodedView][Ray]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;
  using Tape = Tape<T>;

  // A jacket (region 1, radius 1) around a core (region 2, radius 0.4); the core moved 3 along x.
  Pool pool(hostMemoryResource());

  const Expr<T>          expr = Overlay(MaterialLabel(SphereSDF<T>(Vec3::zeros(), T(1)), "PTFE"),
                               MaterialLabel(SphereSDF<T>(Vec3::zeros(), T(0.4)), "copper"));
  const Tape             tape(pool, expr);
  const RegionView<Tape> view(tape);

  const auto boxes = Render::ViewerDetail::regionBoxes(expr);

  const std::vector<Vec3> offsets{Vec3::zeros(), Vec3::zeros(), Vec3(T(3), T(0), T(0))};

  Pool moved(hostMemoryResource());

  const Render::ViewerDetail::ExplodedView<RegionView<Tape>> exploded(moved, view, boxes, offsets);

  // Along +x through the centers: into the jacket at -1, into its bore at -0.4, out of it at 0.4, out of the jacket
  // at 1, into the core at 2.6 and out of it at 3.4.
  const RayT<T>       ray{Vec3(T(-5), T(0), T(0)), Vec3(T(1), T(0), T(0))};
  const RayOptions<T> options;

  const T    ts[]       = {T(4), T(4.6), T(5.4), T(6), T(7.6), T(8.4)};
  const bool entering[] = {true, false, true, false, true, false};

  T t = T(0);

  for (int i = 0; i < 6; i++) {
    INFO("crossing " << i);

    const HitT<T> hit = exploded.firstHit(ray, t, T(20), options);

    REQUIRE(hit.hit());
    CHECK_THAT(hit.m_t, withinAbsT<T>(ts[i], looseMargin<T>()));
    CHECK(hit.m_entering == entering[i]);

    t = hit.m_t;
  }

  CHECK(!exploded.firstHit(ray, t, T(20), options).hit());
}

TEMPLATE_TEST_CASE("ExplodedView: renders, and a device render matches the host's",
                   "[ExplodedView][gpu]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Tape = Tape<T>;

  using namespace EBGeometryTestGPU;

  Pool pool(hostMemoryResource());

  const Expr<T>          expr = twoBalls<T>();
  const Tape             tape(pool, expr);
  const RegionView<Tape> view(tape);

  const auto boxes = Render::ViewerDetail::regionBoxes(expr);

  // The moved regions' own pool.
  Pool moved(hostMemoryResource());

  const Render::ViewerDetail::ExplodedView<RegionView<Tape>> exploded(moved, view, boxes, T(1));

  Render::Settings<T> settings;

  settings.m_width         = 40;
  settings.m_height        = 24;
  settings.m_supersampling = 1;
  settings.m_colorBy       = Render::ColorBy::Primitive;

  const auto                camera = Render::Camera<T>::fit(exploded.computeBoundingVolume());
  const Render::Renderer<T> renderer(settings);

  Render::Image       host;
  const Render::Stats hostStats = renderer.render(exploded, camera, host);

  // The moved balls are seen, on both sides of the middle, which the unmoved ones leave empty.
  CHECK(hostStats.m_hits > 0U);

  if (!deviceAvailable()) {
    SKIP("no GPU device available");
  }

  pool.freeze();

  const Pool devicePool = Pool::mirror(pool, deviceTestResource());

  // Built on the host, then given the view on the mirror (whose memory the host cannot read).
  moved.freeze();

  const Pool movedDevice = Pool::mirror(moved, deviceTestResource());

  const Render::ViewerDetail::ExplodedView<RegionView<Tape>> onDevice =
    exploded.withView(view.rebasedView(devicePool), movedDevice);

  Render::Image       device;
  const Render::Stats deviceStats = renderer.renderOnDevice(onDevice, camera, device);

  REQUIRE(host.m_pixels.size() == device.m_pixels.size());

  size_t different = 0;

  for (size_t i = 0; i < host.m_pixels.size(); i++) {
    const Channels a = channels(host.m_pixels[i]);
    const Channels b = channels(device.m_pixels[i]);

    if (std::abs(a.r - b.r) > 3 || std::abs(a.g - b.g) > 3 || std::abs(a.b - b.b) > 3) {
      different++;
    }
  }

  CHECK(different <= host.m_pixels.size() / 50);
  CHECK(std::abs(double(hostStats.m_hits) - double(deviceStats.m_hits)) <= double(hostStats.m_rays) / 50);
}
