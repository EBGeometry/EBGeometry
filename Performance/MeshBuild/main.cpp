// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// Performance cases for TriMeshSDF::build(), the Morton build where the pool's memory is, on the armadillo mesh (the
// dodecahedron under --smoke), in float and double: the build on the host, the build in device memory as a host/device
// pair, and the signed distances on the Morton tree, on the host and as host/device pairs, to set beside the SAH
// tree's in the Mesh probe. A host build runs the host cases; a CUDA or HIP build runs the pairs. See ../README.md
// and PerformanceTesting.rst.

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include <EBGeometry.hpp>

#include "../Common/PerfHarness.hpp"

namespace {

// The parameters that select code, spelled out rather than taken from the defaults (the Mesh probe's).
constexpr std::size_t K             = 4;
constexpr std::size_t W             = 4;
constexpr std::size_t MaxLeafGroups = 4;

// The numbers of queries, at full and at smoke size (the Mesh probe's).
constexpr std::size_t HostQueries  = 100000;
constexpr std::size_t PairQueries  = 262144;
constexpr std::size_t SmokeQueries = 1000;

template <class T>
using SDF = EBGeometry::TriMeshSDF<T, K, W>;

template <class T>
using Vec3 = EBGeometry::Vec3T<T>;

// Random points in the mesh's bounding box grown to 1.5 times its size, as in the Mesh probe.
template <class T>
std::vector<Vec3<T>>
queryPoints(const EBGeometry::BoundingVolumes::AABBT<T>& a_box,
            std::size_t                                  a_n,
            std::uint64_t                                a_seed = Perf::Seed::MeshQueries)
{
  const auto c = T(0.5) * (a_box.getLowCorner() + a_box.getHighCorner());
  const auto h = T(0.75) * (a_box.getHighCorner() - a_box.getLowCorner());

  return Perf::pointsInBox<T>(EBGeometry::BoundingVolumes::AABBT<T>(c - h, c + h), a_n, a_seed);
}

// The signed distances of a built mesh at the build checks' points, on the host: a mesh in device memory is read
// through a host mirror of its frozen pool.
template <class T>
std::vector<T>
answers(const SDF<T>& a_sdf, EBGeometry::Pool& a_pool)
{
  if (!a_pool.isFrozen()) {
    a_pool.freeze();
  }

  const EBGeometry::Pool host = EBGeometry::Pool::mirror(a_pool, EBGeometry::hostMemoryResource());
  const SDF<T>           view = a_sdf.rebasedView(host);

  const auto queries = queryPoints<T>(view.computeBoundingVolume(), Perf::BuildCheckPoints, Perf::Seed::BuildChecks);

  return Perf::queryAll(Perf::SignedDistance<SDF<T>, T>{view}, queries);
}

// The triangles in device memory, where the device build reads them.
template <class T>
struct OnDevice
{
  EBGeometry::Pool                                   host;
  EBGeometry::Pool                                   device;
  EBGeometry::PODVector<EBGeometry::Triangle<T>>     triangles;
  EBGeometry::PointCloudDetail::TriangleFromArray<T> source;

  explicit OnDevice(const std::vector<EBGeometry::Triangle<T>>& a_triangles)
    : host(EBGeometry::hostMemoryResource()), device(EBGeometry::hostMemoryResource())
  {
    const auto n = static_cast<std::uint32_t>(a_triangles.size());

    triangles.reserveFrom(host, n);
    triangles.assign(host.base(), a_triangles.data(), n);
    host.freeze();

    device = EBGeometry::Pool::mirror(host, EBGeometry::GPU::memoryResource());
    source = EBGeometry::PointCloudDetail::TriangleFromArray<T>{triangles.data(device.base())};
  }
};

template <class T>
void
addCases(Perf::Suite& a_suite)
{
  const std::string prefix = "MeshBuild/armadillo";
  const std::string prec   = Perf::precisionName<T>();

  const auto params = [](Perf::Case& c, const std::size_t a_triangles) {
    c.param("K", K);
    c.param("W", W);
    c.param("maxLeafGroups", MaxLeafGroups);
    c.param("triangles", a_triangles);
  };

  // ── Host: the Morton build in host memory, and the signed distances on its tree ──

  a_suite.add(Perf::caseName({prefix, "build-morton", prec, "host"}), [=](Perf::Case& c) {
    const auto triangles = EBGeometry::Parser::readIntoTriangles<T>(Perf::meshFile(c.smoke()));
    const auto built     = Perf::measureBuild<SDF<T>>(
      c, [&](EBGeometry::Pool& a_pool) { return SDF<T>::build(a_pool, triangles, MaxLeafGroups); });

    c.poolBytes(built.pool->usedBytes());
    c.checksum(Perf::checksumOf(answers(*built.object, *built.pool)));
    params(c, triangles.size());
  });

  a_suite.add(Perf::caseName({prefix, "query-random-morton", prec, "host"}), [=](Perf::Case& c) {
    const auto       triangles = EBGeometry::Parser::readIntoTriangles<T>(Perf::meshFile(c.smoke()));
    EBGeometry::Pool pool(EBGeometry::hostMemoryResource());
    const SDF<T>     sdf = SDF<T>::build(pool, triangles, MaxLeafGroups);
    const auto       q   = queryPoints<T>(sdf.computeBoundingVolume(), c.size(HostQueries, SmokeQueries));
    std::vector<T>   distances;

    Perf::measureHostQuery(c, Perf::SignedDistance<SDF<T>, T>{sdf}, q, distances);

    c.checksum(Perf::checksumOf(distances));
    c.poolBytes(pool.usedBytes());
    params(c, triangles.size());
  });

  // ── Host/device pairs: the build in device memory against the host's, and the signed distances on the tree ──

  a_suite.add(Perf::caseName({prefix, "build-morton", prec, "hostdevice"}), [=](Perf::Case& c) {
    const auto triangles = EBGeometry::Parser::readIntoTriangles<T>(Perf::meshFile(c.smoke()));
    const auto n         = static_cast<std::uint32_t>(triangles.size());

    const OnDevice<T> input(triangles);

    // The device: a fresh pool and a one-off build each time.
    std::unique_ptr<EBGeometry::Pool> devicePool;
    std::unique_ptr<SDF<T>>           deviceSDF;

    c.measure(
      [&] {
        deviceSDF.reset();
        devicePool = std::make_unique<EBGeometry::Pool>(EBGeometry::GPU::memoryResource());
        deviceSDF  = std::make_unique<SDF<T>>(SDF<T>::build(*devicePool, input.source, n, MaxLeafGroups));
      },
      n);

    c.poolBytes(devicePool->usedBytes());

    // The host: the same build in host memory.
    std::unique_ptr<EBGeometry::Pool> hostPool;
    std::unique_ptr<SDF<T>>           hostSDF;

    const std::vector<double> hostTimes = c.repeat([&] {
      hostSDF.reset();
      hostPool = std::make_unique<EBGeometry::Pool>(EBGeometry::hostMemoryResource());
      hostSDF  = std::make_unique<SDF<T>>(SDF<T>::build(*hostPool, triangles, MaxLeafGroups));
    });

    const auto hostAnswers   = answers(*hostSDF, *hostPool);
    const auto deviceAnswers = answers(*deviceSDF, *devicePool);

    double mismatches = 0.0;
    double maxDiff    = 0.0;

    for (std::size_t i = 0; i < hostAnswers.size(); i++) {
      const auto [diff, disagrees] = Perf::agreeDistance<T>(hostAnswers[i], deviceAnswers[i]);

      mismatches += disagrees ? 1.0 : 0.0;
      maxDiff = diff > maxDiff ? diff : maxDiff;
    }

    const double hostMs   = Perf::median(hostTimes);
    const double deviceMs = c.summary().median;

    c.metric(Perf::Key::HostMs, hostMs);
    c.metric(Perf::Key::HostThreads, 1.0);
    c.metric(Perf::Key::HostOverDevice, deviceMs > 0.0 ? hostMs / deviceMs : 0.0);
    c.metric(Perf::Key::MaxDiff, maxDiff);
    c.metric(Perf::Key::Mismatches, mismatches);
    c.checksum(Perf::checksumOf(hostAnswers));
    params(c, triangles.size());
  });

  for (const Perf::Order order : Perf::Orders) {
    a_suite.add(
      Perf::caseName({prefix, std::string("query-morton-") + Perf::orderName(order), prec, "hostdevice"}),
      [=](Perf::Case& c) {
        const auto       triangles = EBGeometry::Parser::readIntoTriangles<T>(Perf::meshFile(c.smoke()));
        EBGeometry::Pool pool(EBGeometry::hostMemoryResource());
        const SDF<T>     sdf = SDF<T>::build(pool, triangles, MaxLeafGroups);
        const auto       q =
          Perf::inOrder(order, queryPoints<T>(sdf.computeBoundingVolume(), c.size(PairQueries, SmokeQueries)));

        const auto distances = Perf::measureHostAndDevice<T>(
          c,
          pool,
          q,
          [&](const EBGeometry::Pool& a_pool) { return Perf::SignedDistance<SDF<T>, T>{sdf.rebasedView(a_pool)}; },
          Perf::agreeDistance<T>);

        c.checksum(Perf::checksumOf(distances));
        params(c, triangles.size());
      });
  }
}

} // namespace

int
main(int argc, char** argv)
{
  Perf::Suite suite(argc, argv, "MeshBuild");

  addCases<float>(suite);
  addCases<double>(suite);

  return suite.run();
}
