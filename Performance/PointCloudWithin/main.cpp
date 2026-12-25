// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// Performance cases for forEachWithin() on PointCloudHashGrid and PointCloudBVH, over 500,000 points, in float and
// double: what a particle code's step does, each particle's neighbors within a cutoff and a density summed over them,
// one particle per query, the particles in Morton order. Two clouds: uniform in the unit cube, and clustered (all but
// a hundred points in a cube a tenth as wide, the rest spread over the unit cube), whose box's average density is far
// below its cluster's. The grid is built twice, with its cells at the cutoff (CellSize) and with its default cells
// (about one point per cell at the box's average density), since the cell size selects how many points a query
// reads. A host build runs the cases on the host; a CUDA or HIP build runs them as host/device
// pairs. The cases live apart from Performance/PointCloud so that they cannot move the inlining of its cases. See
// ../README.md and PerformanceTesting.rst.

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include <EBGeometry.hpp>

#include "../Common/PerfHarness.hpp"

namespace {

// The parameters that select code, spelled out rather than taken from the defaults: the BVH's branching factor,
// group width and target points per leaf (its default, 16 W), and the grid's default target points per cell.
constexpr std::size_t K              = 4;
constexpr std::size_t W              = 4;
constexpr std::size_t TargetLeafSize = 16 * W;
constexpr std::size_t TargetPerCell  = 1;

// The cloud's size, at full and at smoke size.
constexpr std::size_t CloudPoints      = 500000;
constexpr std::size_t SmokeCloudPoints = 2000;

// The mean number of neighbors within the cutoff, which sets the cutoff from the cloud's density: about what a
// three-dimensional SPH code keeps.
constexpr std::size_t MeanNeighbors = 40;

// The clustered cloud: the points outside the cluster, and the cluster's width.
constexpr std::size_t Outliers     = 100;
constexpr double      ClusterWidth = 0.1;

template <class T>
using Grid = EBGeometry::PointCloudHashGrid<T>;

template <class T>
using BVH = EBGeometry::PointCloudBVH<T, K, W>;

template <class T>
using Hit = EBGeometry::PointCloud::Hit<T>;

template <class T>
using Vec3 = EBGeometry::Vec3T<T>;

// The cutoff that holds MeanNeighbors points on average, for a_n points spread over a cube of side a_width.
template <class T>
T
cutoff(const std::size_t a_n, const double a_width)
{
  constexpr double pi = 3.14159265358979323846;

  return static_cast<T>(a_width *
                        std::cbrt(static_cast<double>(MeanNeighbors) / (4.0 / 3.0 * pi * static_cast<double>(a_n))));
}

// A cloud and its cutoff.
template <class T>
struct Input
{
  std::vector<Vec3<T>> points;
  T                    cutoff;
};

// The uniform cloud, or the clustered one, of a_n points.
template <class T>
Input<T>
makeInput(const bool a_clustered, const std::size_t a_n)
{
  if (!a_clustered) {
    return Input<T>{Perf::pointsInBox<T>(Perf::cube(T(0), T(1)), a_n, Perf::Seed::Cloud), cutoff<T>(a_n, 1.0)};
  }

  const std::size_t outliers = std::min(Outliers, a_n / 10);

  std::vector<Vec3<T>> points =
    Perf::pointsInBox<T>(Perf::cube(T(0), static_cast<T>(ClusterWidth)), a_n - outliers, Perf::Seed::Cloud);
  const std::vector<Vec3<T>> spread = Perf::pointsInBox<T>(Perf::cube(T(0), T(1)), outliers, Perf::Seed::Outliers);

  points.insert(points.end(), spread.begin(), spread.end());

  return Input<T>{points, cutoff<T>(a_n - outliers, ClusterWidth)};
}

// What one particle's query gives: its neighbors' count and the sum of their indices (wrapping), how many of them lie
// in a band just inside the cutoff, and a density, the sum over them of (1 - d^2/h^2)^3 (an SPH kernel's shape,
// without its constant). A neighbor within rounding of the cutoff can be visited on one side and not the other (a
// device compiler may fuse the squared distance's multiply-adds); the band, far wider than rounding, bounds how many.
template <class T>
struct Density
{
  std::uint32_t count;
  std::uint32_t indexSum;
  std::uint32_t nearCutoff;
  T             rho;
};

// The band just inside the cutoff, as a fraction of the cutoff squared.
constexpr double CutoffBand = 1e-4;

template <class Cloud, class T>
struct DensityQuery
{
  Cloud m_cloud;
  T     m_cutoff;

  EBGEOMETRY_HOST_DEVICE
  Density<T>
  operator()(const std::uint32_t a_index) const noexcept
  {
    const T invH2 = T(1) / (m_cutoff * m_cutoff);
    const T band  = T(1) - static_cast<T>(CutoffBand);

    Density<T> result{0U, 0U, 0U, T(0)};

    m_cloud.forEachWithin(a_index, m_cutoff, [invH2, band, &result](const Hit<T>& a_hit) {
      const T r2 = a_hit.distanceSquared * invH2;
      const T q  = T(1) - r2;

      result.count += 1U;
      result.indexSum += a_hit.index;
      result.nearCutoff += (r2 >= band) ? 1U : 0U;
      result.rho += q * q * q;
    });

    return result;
  }
};

// Whether a host and a device result agree: the same neighbors exactly, or counts differing by no more than the
// neighbors in the band just inside the cutoff (where rounding decides), and the densities within
// agreementTolerance(), which a neighbor in the band hardly moves. When the counts differ, the index sums are not
// compared, so a wrong neighbor traded for another goes unseen for that particle; the density check and every other
// particle's exact match still see it.
template <class T>
std::pair<double, bool>
agreeDensity(const Density<T>& a_host, const Density<T>& a_device)
{
  const double diff = std::abs(static_cast<double>(a_host.rho) - static_cast<double>(a_device.rho));

  const std::uint32_t countDiff =
    (a_host.count > a_device.count) ? a_host.count - a_device.count : a_device.count - a_host.count;
  const std::uint32_t band = std::max(a_host.nearCutoff, a_device.nearCutoff);

  const bool sameNeighbors = (countDiff == 0) ? a_host.indexSum == a_device.indexSum : countDiff <= band;

  return {diff, !sameNeighbors || diff > Perf::agreementTolerance<T>(static_cast<double>(a_host.rho))};
}

// A case's checksums: the sum of the densities, and an exact hash of every particle's neighbors.
template <class T>
void
record(Perf::Case& a_case, const std::vector<Density<T>>& a_results)
{
  std::vector<T>      densities;
  Perf::IndexChecksum indices;

  densities.reserve(a_results.size());

  for (const auto& r : a_results) {
    densities.push_back(r.rho);
    indices.add(r.count);
    indices.add(r.indexSum);
  }

  a_case.checksum(Perf::checksumOf(densities));
  a_case.indexChecksum(indices.value());
}

// The cases of one structure: a_build(pool, points, cutoff) builds it, and a_params records its parameters. A case
// named in a_relativeTo (a structure's name) computes the same densities, and the comparison notes the ratio.
template <class T, class Cloud, class Build, class Params>
void
addStructure(Perf::Suite&       a_suite,
             const std::string& a_name,
             const bool         a_clustered,
             const Build&       a_build,
             const Params&      a_params,
             const std::string& a_relativeTo = "")
{
  const std::string input  = a_clustered ? "clustered" : "uniform";
  const std::string prefix = Perf::caseName({"PointCloudWithin", a_name, input});
  const std::string prec   = Perf::precisionName<T>();

  const auto cloud = [a_params, a_clustered](Perf::Case& c) {
    const std::size_t n = c.size(CloudPoints, SmokeCloudPoints);

    c.param("points", n);
    c.param("meanNeighbors", MeanNeighbors);
    a_params(c);

    return makeInput<T>(a_clustered, n);
  };

  a_suite.add(Perf::caseName({prefix, "density-morton", prec, "host"}), [=](Perf::Case& c) {
    const auto              in     = cloud(c);
    const auto&             points = in.points;
    const T                 h      = in.cutoff;
    EBGeometry::Pool        pool(EBGeometry::hostMemoryResource());
    std::vector<Density<T>> results;

    Perf::measureHostQuery(c, DensityQuery<Cloud, T>{a_build(pool, points, h), h}, Perf::mortonOrder(points), results);
    c.poolBytes(pool.usedBytes());
    record(c, results);

    if (!a_relativeTo.empty()) {
      c.relativeTo(Perf::caseName({"PointCloudWithin", a_relativeTo, input, "density-morton", prec, "host"}),
                   a_relativeTo + "/" + a_name);
    }
  });

  a_suite.add(Perf::caseName({prefix, "density-morton", prec, "hostdevice"}), [=](Perf::Case& c) {
    const auto       in     = cloud(c);
    const auto&      points = in.points;
    const T          h      = in.cutoff;
    EBGeometry::Pool pool(EBGeometry::hostMemoryResource());
    const Cloud      built = a_build(pool, points, h);

    c.poolBytes(pool.usedBytes());

    const auto results = Perf::measureHostAndDevice<Density<T>>(
      c,
      pool,
      Perf::mortonOrder(points),
      [&](const EBGeometry::Pool& a_pool) { return DensityQuery<Cloud, T>{built.rebasedView(a_pool), h}; },
      agreeDensity<T>);

    record(c, results);
  });
}

template <class T>
void
addCases(Perf::Suite& a_suite, const bool a_clustered)
{
  addStructure<T, Grid<T>>(
    a_suite,
    "grid-cutoff",
    a_clustered,
    [](EBGeometry::Pool& a_pool, const std::vector<Vec3<T>>& a_points, const T a_cutoff) {
      return Grid<T>::build(a_pool, a_points, typename Grid<T>::CellSize{a_cutoff});
    },
    [](Perf::Case& c) { c.param("cellSizeIsCutoff", 1); },
    "grid");

  addStructure<T, Grid<T>>(
    a_suite,
    "grid",
    a_clustered,
    [](EBGeometry::Pool& a_pool, const std::vector<Vec3<T>>& a_points, const T /*a_cutoff*/) {
      return Grid<T>::build(a_pool, a_points, static_cast<T>(TargetPerCell));
    },
    [](Perf::Case& c) { c.param("targetPerCell", TargetPerCell); });

  addStructure<T, BVH<T>>(
    a_suite,
    "bvh",
    a_clustered,
    [](EBGeometry::Pool& a_pool, const std::vector<Vec3<T>>& a_points, const T /*a_cutoff*/) {
      return BVH<T>::build(a_pool, a_points, TargetLeafSize);
    },
    [](Perf::Case& c) {
      c.param("K", K);
      c.param("W", W);
      c.param("targetLeafSize", TargetLeafSize);
    },
    "grid-cutoff");
}

} // namespace

int
main(int argc, char** argv)
{
  Perf::Suite suite(argc, argv, "PointCloudWithin");

  for (const bool clustered : {false, true}) {
    addCases<float>(suite, clustered);
    addCases<double>(suite, clustered);
  }

  return suite.run();
}
