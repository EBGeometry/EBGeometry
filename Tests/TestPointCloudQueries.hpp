// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
// SPDX-License-Identifier: BSD-3-Clause

// Shared by the PointCloudBVH and PointCloudHashGrid tests: random clouds, an independent brute-force
// oracle, and query functors over either structure. The two answer the same queries with the same
// PointCloud::Hit, so every functor below is templated on the cloud type and the same checks run on
// both, on the host and in a device kernel. Test infrastructure only.

#ifndef EBGEOMETRY_TEST_POINTCLOUDQUERIES_HPP
#define EBGEOMETRY_TEST_POINTCLOUDQUERIES_HPP

#include "EBGeometry.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

#include <catch2/catch_test_macros.hpp>

namespace EBGeometryTestPointCloud {

using namespace EBGeometry;

// A fixed, reproducible random cloud of n points in the unit cube.
template <class T>
std::vector<Vec3T<T>>
makeCloud(std::size_t a_n, unsigned a_seed)
{
  std::mt19937                      rng(a_seed);
  std::uniform_real_distribution<T> dist(T(0), T(1));
  std::vector<Vec3T<T>>             pos(a_n);

  for (std::size_t i = 0; i < a_n; i++) {
    pos[i] = Vec3T<T>(dist(rng), dist(rng), dist(rng));
  }

  return pos;
}

// Brute-force k nearest (squared) distances to a_query, optionally excluding one index. Sorted. An
// oracle independent of the library, including of PointCloud::closestPointsBruteForce().
template <class T>
std::vector<T>
bruteForce(const std::vector<Vec3T<T>>& a_pos, const Vec3T<T>& a_query, std::size_t a_k, std::size_t a_exclude)
{
  std::vector<T> d2;

  d2.reserve(a_pos.size());

  for (std::size_t i = 0; i < a_pos.size(); i++) {
    if (i == a_exclude) {
      continue;
    }

    d2.push_back((a_pos[i] - a_query).length2());
  }

  std::sort(d2.begin(), d2.end());
  d2.resize(std::min(a_k, d2.size()));

  return d2;
}

// The cloud queries the functors below run. The first three take an arbitrary query point, the last
// three a cloud point's own index. The brute-force ones run PointCloud::closestPoint(s)BruteForce()
// over the cloud's own stored positions, which are contiguous in its pool.
enum class CloudQuery
{
  ClosestPoint,
  ClosestPointBruteForce,
  ClosestPoints,
  NearestNeighbor,
  NearestNeighborBruteForce,
  NearestNeighbors
};

// k for the k-nearest queries (closestPoints/nearestNeighbors).
constexpr std::size_t g_cloudK = 3;

/**
 * @brief The cloud point nearest a_point by brute force over position(i) for every cloud index i (the structures
 * need not store the positions in cloud-index order), never reporting a_exclude.
 */
template <class Cloud, class T>
EBGEOMETRY_HOST_DEVICE
PointCloud::Hit<T>
bruteForceHit(const Cloud& a_cloud, const Vec3T<T>& a_point, const uint32_t a_exclude) noexcept
{
  PointCloud::Hit<T> best;

  for (uint32_t i = 0; i < uint32_t(a_cloud.numPoints()); i++) {
    const T d = (a_cloud.position(i) - a_point).length2();

    if (i != a_exclude && d < best.distanceSquared) {
      best = PointCloud::Hit<T>{i, d};
    }
  }

  return best;
}

/**
 * @brief One hit of a query at an arbitrary point: the nearest, or the a_rank-th nearest (0 = nearest)
 * for ClosestPoints. A self query, or a rank past the hits found, gives an invalid Hit.
 */
template <class Cloud, class T>
EBGEOMETRY_HOST_DEVICE
PointCloud::Hit<T>
cloudHit(const Cloud& a_cloud, const CloudQuery a_query, const std::size_t a_rank, const Vec3T<T>& a_point) noexcept
{
  PointCloud::Hit<T> out[g_cloudK];

  switch (a_query) {
  case CloudQuery::ClosestPoint:
    return a_cloud.closestPoint(a_point);
  case CloudQuery::ClosestPointBruteForce:
    return bruteForceHit(a_cloud, a_point, PointCloud::InvalidIndex);
  case CloudQuery::ClosestPoints:
    return (a_rank < a_cloud.closestPoints(a_point, g_cloudK, out)) ? out[a_rank] : PointCloud::Hit<T>{};
  default:
    return PointCloud::Hit<T>{};
  }
}

/**
 * @brief One hit of a query about cloud point a_point: its nearest other point, or the a_rank-th nearest
 * (0 = nearest) for NearestNeighbors. A point query, or a rank past the hits found, gives an invalid Hit.
 */
template <class Cloud, class T>
EBGEOMETRY_HOST_DEVICE
PointCloud::Hit<T>
cloudHit(const Cloud& a_cloud, const CloudQuery a_query, const std::size_t a_rank, const uint32_t a_point) noexcept
{
  PointCloud::Hit<T> out[g_cloudK];

  switch (a_query) {
  case CloudQuery::NearestNeighbor:
    return a_cloud.nearestNeighbor(a_point);
  case CloudQuery::NearestNeighborBruteForce:
    return bruteForceHit(a_cloud, a_cloud.position(a_point), a_point);
  case CloudQuery::NearestNeighbors:
    return (a_rank < a_cloud.nearestNeighbors(a_point, g_cloudK, out)) ? out[a_rank] : PointCloud::Hit<T>{};
  default:
    return PointCloud::Hit<T>{};
  }
}

// The functors below are what the device tests evaluate, one query (a point, or a cloud index) per
// thread. They are plain host-device code so the host suite runs exactly the same code. Each holds
// the cloud by value, as a kernel receives it.

// The matched point's index for each query (Q = Vec3T<T> for the point queries, uint32_t for the self
// queries).
template <class Cloud, class T, class Q>
struct CloudHitIndexQuery
{
  Cloud       m_cloud;
  CloudQuery  m_query;
  std::size_t m_rank;

  EBGEOMETRY_HOST_DEVICE
  std::size_t
  operator()(const Q& a_q) const noexcept
  {
    return cloudHit<Cloud, T>(m_cloud, m_query, m_rank, a_q).index;
  }
};

// The squared distance to the matched point for each query.
template <class Cloud, class T, class Q>
struct CloudHitDistanceQuery
{
  Cloud       m_cloud;
  CloudQuery  m_query;
  std::size_t m_rank;

  EBGEOMETRY_HOST_DEVICE
  T
  operator()(const Q& a_q) const noexcept
  {
    return cloudHit<Cloud, T>(m_cloud, m_query, m_rank, a_q).distanceSquared;
  }
};

// The number of hits closestPoints() returns for each query point.
template <class Cloud, class T>
struct ClosestPointsFoundQuery
{
  Cloud m_cloud;

  EBGEOMETRY_HOST_DEVICE
  std::size_t
  operator()(const Vec3T<T>& a_point) const noexcept
  {
    PointCloud::Hit<T> out[g_cloudK];

    return m_cloud.closestPoints(a_point, g_cloudK, out);
  }
};

// The number of hits nearestNeighbors() returns for each cloud point.
template <class Cloud, class T>
struct NearestNeighborsFoundQuery
{
  Cloud m_cloud;

  EBGEOMETRY_HOST_DEVICE
  std::size_t
  operator()(const uint32_t& a_point) const noexcept
  {
    PointCloud::Hit<T> out[g_cloudK];

    return m_cloud.nearestNeighbors(a_point, g_cloudK, out);
  }
};

// Component m_axis of each cloud point's stored position.
template <class Cloud, class T>
struct CloudPositionQuery
{
  Cloud       m_cloud;
  std::size_t m_axis;

  EBGEOMETRY_HOST_DEVICE
  T
  operator()(const uint32_t& a_point) const noexcept
  {
    return m_cloud.position(a_point)[m_axis];
  }
};

// The cloud's size, whatever the query.
template <class Cloud>
struct CloudSizeQuery
{
  Cloud m_cloud;

  EBGEOMETRY_HOST_DEVICE
  std::size_t
  operator()(const uint32_t& /*a_point*/) const noexcept
  {
    return m_cloud.numPoints();
  }
};

/**
 * @brief Compare two clouds through every functor above.
 * @details For each functor, calls a_sameIndices(fFirst, fSecond, queries) for an integer result and
 * a_sameValues(fFirst, fSecond, queries) for a floating-point one, where fFirst holds a_first and
 * fSecond holds a_second. The callables decide where each runs and how closely the results must agree.
 */
template <class Cloud, class T, class SameIndices, class SameValues>
void
compareCloudQueries(const Cloud&                 a_first,
                    const Cloud&                 a_second,
                    const std::vector<Vec3T<T>>& a_points,
                    const std::vector<uint32_t>& a_indices,
                    const SameIndices&           a_sameIndices,
                    const SameValues&            a_sameValues)
{
  using Vec3 = Vec3T<T>;

  const auto rankCount = [](const CloudQuery a_query) {
    return (a_query == CloudQuery::ClosestPoints || a_query == CloudQuery::NearestNeighbors) ? g_cloudK : 1;
  };

  for (const auto query : {CloudQuery::ClosestPoint, CloudQuery::ClosestPointBruteForce, CloudQuery::ClosestPoints}) {
    for (std::size_t rank = 0; rank < rankCount(query); rank++) {
      INFO("point query " << static_cast<int>(query) << ", rank " << rank);
      a_sameIndices(CloudHitIndexQuery<Cloud, T, Vec3>{a_first, query, rank},
                    CloudHitIndexQuery<Cloud, T, Vec3>{a_second, query, rank},
                    a_points);
      a_sameValues(CloudHitDistanceQuery<Cloud, T, Vec3>{a_first, query, rank},
                   CloudHitDistanceQuery<Cloud, T, Vec3>{a_second, query, rank},
                   a_points);
    }
  }

  for (const auto query :
       {CloudQuery::NearestNeighbor, CloudQuery::NearestNeighborBruteForce, CloudQuery::NearestNeighbors}) {
    for (std::size_t rank = 0; rank < rankCount(query); rank++) {
      INFO("self query " << static_cast<int>(query) << ", rank " << rank);
      a_sameIndices(CloudHitIndexQuery<Cloud, T, uint32_t>{a_first, query, rank},
                    CloudHitIndexQuery<Cloud, T, uint32_t>{a_second, query, rank},
                    a_indices);
      a_sameValues(CloudHitDistanceQuery<Cloud, T, uint32_t>{a_first, query, rank},
                   CloudHitDistanceQuery<Cloud, T, uint32_t>{a_second, query, rank},
                   a_indices);
    }
  }

  a_sameIndices(ClosestPointsFoundQuery<Cloud, T>{a_first}, ClosestPointsFoundQuery<Cloud, T>{a_second}, a_points);
  a_sameIndices(
    NearestNeighborsFoundQuery<Cloud, T>{a_first}, NearestNeighborsFoundQuery<Cloud, T>{a_second}, a_indices);

  for (std::size_t axis = 0; axis < 3; axis++) {
    INFO("axis " << axis);
    a_sameValues(CloudPositionQuery<Cloud, T>{a_first, axis}, CloudPositionQuery<Cloud, T>{a_second, axis}, a_indices);
  }

  a_sameIndices(CloudSizeQuery<Cloud>{a_first}, CloudSizeQuery<Cloud>{a_second}, a_indices);
}

// The cloud the query-functor tests share: 500 points in the unit cube.
template <class T>
std::vector<Vec3T<T>>
functorTestCloud()
{
  return makeCloud<T>(500, 4321u);
}

// Every cloud index of a cloud of a_n points.
inline std::vector<uint32_t>
allIndices(const std::size_t a_n)
{
  std::vector<uint32_t> indices(a_n);

  for (std::size_t i = 0; i < a_n; i++) {
    indices[i] = static_cast<uint32_t>(i);
  }

  return indices;
}

// Query points around and inside the unit-cube cloud.
template <class T>
std::vector<Vec3T<T>>
functorTestPoints()
{
  std::vector<Vec3T<T>> points;

  // A grid over [-0.25, 1.25]^3, offset so that no point lies on a grid-aligned plane.
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      for (int k = 0; k < 10; k++) {
        points.emplace_back(T(-0.25) + T(0.15) * (T(i) + T(0.37)),
                            T(-0.25) + T(0.15) * (T(j) + T(0.53)),
                            T(-0.25) + T(0.15) * (T(k) + T(0.61)));
      }
    }
  }

  return points;
}

// Brute-force radius search: the cloud indices whose squared distance to a_x is at most a_radius^2, excluding
// a_exclude, ascending. An oracle independent of the library.
template <class T>
std::vector<uint32_t>
bruteForceWithin(const std::vector<Vec3T<T>>& a_pos, const Vec3T<T>& a_x, const T a_radius, const uint32_t a_exclude)
{
  std::vector<uint32_t> found;

  for (std::size_t i = 0; i < a_pos.size(); i++) {
    if (i != a_exclude && (a_pos[i] - a_x).length2() <= a_radius * a_radius) {
      found.push_back(static_cast<uint32_t>(i));
    }
  }

  return found;
}

// What forEachWithin() visited: the cloud indices, ascending (a point visited twice shows twice), and whether
// every hit's squared distance is the point's own, within a_tolerance relative to the radius squared.
struct Visited
{
  std::vector<uint32_t> indices;
  bool                  distancesMatch = true;
};

template <class T>
Visited
sortVisited(std::vector<PointCloud::Hit<T>> a_hits,
            const std::vector<Vec3T<T>>&    a_pos,
            const Vec3T<T>&                 a_x,
            const T                         a_radius)
{
  Visited visited;

  const T tolerance = T(64) * std::numeric_limits<T>::epsilon() * Math::max(T(1), a_radius * a_radius);

  for (const auto& hit : a_hits) {
    visited.indices.push_back(hit.index);

    if (!(std::abs(hit.distanceSquared - (a_pos[hit.index] - a_x).length2()) <= tolerance)) {
      visited.distancesMatch = false;
    }
  }

  std::sort(visited.indices.begin(), visited.indices.end());

  return visited;
}

// forEachWithin() on a_cloud, for every cloud index and for every point of a_points, at each radius, visits exactly
// the points brute force finds, each once, with their squared distances.
template <class Cloud, class T>
void
requireWithinMatchesBruteForce(const Cloud&                 a_cloud,
                               const std::vector<Vec3T<T>>& a_pos,
                               const std::vector<Vec3T<T>>& a_points,
                               const std::vector<T>&        a_radii)
{
  for (const T radius : a_radii) {
    INFO("radius " << radius);

    for (uint32_t i = 0; i < static_cast<uint32_t>(a_pos.size()); i++) {
      std::vector<PointCloud::Hit<T>> hits;

      a_cloud.forEachWithin(i, radius, [&hits](const PointCloud::Hit<T>& a_hit) { hits.push_back(a_hit); });

      const Visited visited = sortVisited(hits, a_pos, a_pos[i], radius);

      INFO("cloud point " << i);
      REQUIRE(visited.indices == bruteForceWithin(a_pos, a_pos[i], radius, i));
      REQUIRE(visited.distancesMatch);
    }

    for (std::size_t q = 0; q < a_points.size(); q++) {
      std::vector<PointCloud::Hit<T>> hits;

      a_cloud.forEachWithin(a_points[q], radius, [&hits](const PointCloud::Hit<T>& a_hit) { hits.push_back(a_hit); });

      const Visited visited = sortVisited(hits, a_pos, a_points[q], radius);

      INFO("query point " << q);
      REQUIRE(visited.indices == bruteForceWithin(a_pos, a_points[q], radius, PointCloud::InvalidIndex));
      REQUIRE(visited.distancesMatch);
    }
  }
}

// The edge cases of forEachWithin() on clouds built by a_build(pool, positions): a point exactly on the radius is
// visited, a radius of 0 visits coincident points only, the position form skips a_exclude only, and an empty cloud
// visits nothing.
template <class T, class Build>
void
requireWithinEdgeCases(const Build& a_build)
{
  using Hit = PointCloud::Hit<T>;

  // Distances squared exactly representable: 1, 0.25 and 0, and a point beyond 1 by far more than rounding.
  const std::vector<Vec3T<T>> pos = {Vec3T<T>(T(0), T(0), T(0)),
                                     Vec3T<T>(T(1), T(0), T(0)),
                                     Vec3T<T>(T(0), T(0.5), T(0)),
                                     Vec3T<T>(T(0), T(0), T(0)),
                                     Vec3T<T>(T(0), T(0), T(1.25))};

  Pool       pool(hostMemoryResource());
  const auto cloud = a_build(pool, pos);

  const auto visit = [&cloud](const auto& a_where, const T a_radius, const uint32_t a_exclude) {
    std::vector<uint32_t> found;

    cloud.forEachWithin(a_where, a_radius, [&found](const Hit& a_hit) { found.push_back(a_hit.index); }, a_exclude);

    std::sort(found.begin(), found.end());

    return found;
  };

  const auto visitSelf = [&cloud](const uint32_t a_point, const T a_radius) {
    std::vector<uint32_t> found;

    cloud.forEachWithin(a_point, a_radius, [&found](const Hit& a_hit) { found.push_back(a_hit.index); });

    std::sort(found.begin(), found.end());

    return found;
  };

  // On the radius: inclusive.
  REQUIRE(visitSelf(0U, T(1)) == std::vector<uint32_t>{1U, 2U, 3U});
  REQUIRE(visitSelf(0U, T(0.5)) == std::vector<uint32_t>{2U, 3U});

  // A radius of 0: the coincident point only, never the query point itself.
  REQUIRE(visitSelf(0U, T(0)) == std::vector<uint32_t>{3U});
  REQUIRE(visitSelf(3U, T(0)) == std::vector<uint32_t>{0U});
  REQUIRE(visitSelf(1U, T(0)).empty());

  // The position form skips a_exclude only.
  REQUIRE(visit(Vec3T<T>::zeros(), T(0), PointCloud::InvalidIndex) == std::vector<uint32_t>{0U, 3U});
  REQUIRE(visit(Vec3T<T>::zeros(), T(0), 3U) == std::vector<uint32_t>{0U});
  REQUIRE(visit(Vec3T<T>::zeros(), T(2), PointCloud::InvalidIndex) == std::vector<uint32_t>{0U, 1U, 2U, 3U, 4U});

  // A radius as large as the precision allows: every other point.
  REQUIRE(visitSelf(0U, std::numeric_limits<T>::max()) == std::vector<uint32_t>{1U, 2U, 3U, 4U});
  REQUIRE(visit(Vec3T<T>(T(-1), T(2), T(3)), std::numeric_limits<T>::max(), PointCloud::InvalidIndex) ==
          std::vector<uint32_t>{0U, 1U, 2U, 3U, 4U});

  // A ball holding no point, and an empty cloud.
  REQUIRE(visit(Vec3T<T>(T(5), T(5), T(5)), T(1), PointCloud::InvalidIndex).empty());

  Pool       emptyPool(hostMemoryResource());
  const auto empty = a_build(emptyPool, std::vector<Vec3T<T>>{});

  std::size_t calls = 0;

  empty.forEachWithin(Vec3T<T>::zeros(), T(10), [&calls](const Hit&) { calls++; });

  REQUIRE(calls == 0);
}

// The number of points forEachWithin() visits around each query, at m_radius (Q = Vec3T<T> for a position,
// uint32_t for a cloud index).
template <class Cloud, class T, class Q>
struct WithinCountQuery
{
  Cloud m_cloud;
  T     m_radius;

  EBGEOMETRY_HOST_DEVICE
  std::size_t
  operator()(const Q& a_q) const noexcept
  {
    std::size_t count = 0;

    m_cloud.forEachWithin(a_q, m_radius, [&count](const PointCloud::Hit<T>&) { count++; });

    return count;
  }
};

// The sum of the cloud indices forEachWithin() visits around each query, so that two sides visiting different
// points of the same count disagree.
template <class Cloud, class T, class Q>
struct WithinIndexSumQuery
{
  Cloud m_cloud;
  T     m_radius;

  EBGEOMETRY_HOST_DEVICE
  std::size_t
  operator()(const Q& a_q) const noexcept
  {
    std::size_t sum = 0;

    m_cloud.forEachWithin(a_q, m_radius, [&sum](const PointCloud::Hit<T>& a_hit) { sum += a_hit.index; });

    return sum;
  }
};

// The sum of the squared distances forEachWithin() reports around each query.
template <class Cloud, class T, class Q>
struct WithinDistanceSumQuery
{
  Cloud m_cloud;
  T     m_radius;

  EBGEOMETRY_HOST_DEVICE
  T
  operator()(const Q& a_q) const noexcept
  {
    T sum = T(0);

    m_cloud.forEachWithin(a_q, m_radius, [&sum](const PointCloud::Hit<T>& a_hit) { sum += a_hit.distanceSquared; });

    return sum;
  }
};

/**
 * @brief Compare forEachWithin() on two clouds, through the functors above, at each radius; as compareCloudQueries().
 */
template <class Cloud, class T, class SameIndices, class SameValues>
void
compareWithinQueries(const Cloud&                 a_first,
                     const Cloud&                 a_second,
                     const std::vector<Vec3T<T>>& a_points,
                     const std::vector<uint32_t>& a_indices,
                     const std::vector<T>&        a_radii,
                     const SameIndices&           a_sameIndices,
                     const SameValues&            a_sameValues)
{
  using Vec3 = Vec3T<T>;

  for (const T radius : a_radii) {
    INFO("radius " << radius);
    a_sameIndices(
      WithinCountQuery<Cloud, T, Vec3>{a_first, radius}, WithinCountQuery<Cloud, T, Vec3>{a_second, radius}, a_points);
    a_sameIndices(WithinIndexSumQuery<Cloud, T, Vec3>{a_first, radius},
                  WithinIndexSumQuery<Cloud, T, Vec3>{a_second, radius},
                  a_points);
    a_sameValues(WithinDistanceSumQuery<Cloud, T, Vec3>{a_first, radius},
                 WithinDistanceSumQuery<Cloud, T, Vec3>{a_second, radius},
                 a_points);
    a_sameIndices(WithinCountQuery<Cloud, T, uint32_t>{a_first, radius},
                  WithinCountQuery<Cloud, T, uint32_t>{a_second, radius},
                  a_indices);
    a_sameIndices(WithinIndexSumQuery<Cloud, T, uint32_t>{a_first, radius},
                  WithinIndexSumQuery<Cloud, T, uint32_t>{a_second, radius},
                  a_indices);
    a_sameValues(WithinDistanceSumQuery<Cloud, T, uint32_t>{a_first, radius},
                 WithinDistanceSumQuery<Cloud, T, uint32_t>{a_second, radius},
                 a_indices);
  }
}

} // namespace EBGeometryTestPointCloud

#endif
