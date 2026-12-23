// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file    EBGeometry_TriMeshBuild.hpp
 * @brief   The Morton (linear BVH) build of TriMeshSDF::build(): the cloud BVH build over triangles.
 * @author  Robert Marskar
 */

#ifndef EBGEOMETRY_TRIMESHBUILD_HPP
#define EBGEOMETRY_TRIMESHBUILD_HPP

// Std includes
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vector>

// Our includes
#include "EBGeometry_CloudBVH.hpp"
#include "EBGeometry_GPU.hpp"
#include "EBGeometry_Macros.hpp"
#include "EBGeometry_PackedBVH.hpp"
#include "EBGeometry_Pool.hpp"
#include "EBGeometry_Triangle.hpp"
#include "EBGeometry_TriangleAoSoA.hpp"
#include "EBGeometry_Vec.hpp"

namespace EBGeometry {

namespace PointCloudDetail {

/**
 * @brief A source of triangles reading one array, indexed by triangle index.
 * @details Internal; not part of the public API. What TriMeshSDF::build() reads a host array through, once it is
 * where the pool's memory is.
 * @tparam T Floating-point precision.
 */
template <class T>
struct TriangleFromArray
{
  /**
   * @brief The triangles.
   */
  const Triangle<T>* m_triangles = nullptr;

  /**
   * @brief The triangle with an index.
   * @param[in] a_index Triangle index.
   * @return The triangle.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  Triangle<T>
  operator()(const uint32_t a_index) const noexcept
  {
    return m_triangles[a_index];
  }
};

/**
 * @brief The primitive of TriMeshSDF::build(): a triangle, keyed at its centroid and packed into TriangleAoSoA
 * groups.
 * @details Internal; not part of the public API. See PointPrimitive for what a cloud BVH's primitive type gives.
 * Unlike a point or a sphere cloud, the mesh keeps only the tree: its groups hold the triangles (KeepsItems), and
 * a group is packed straight from the source (pack()). It reads the triangles' members directly, being their friend,
 * since a kernel cannot call their accessors or TriangleAoSoA::pack(); the groups it packs hold what pack() would
 * write for the same triangles.
 * @tparam T Floating-point precision.
 * @tparam W Triangles per group.
 */
template <class T, size_t W>
struct TrianglePrimitive
{
  /// @brief What the source returns: a triangle.
  using Item = Triangle<T>;

  /// @brief The leaf group.
  using Group = TriangleAoSoA<T, W>;

  /// @brief The source reading an array of triangles.
  using FromArray = TriangleFromArray<T>;

  /// @brief The mesh keeps only the tree.
  static constexpr bool KeepsItems = false;

  /// @brief The class built, for the messages.
  static constexpr const char* ClassName = "TriMeshSDF";

  /// @brief One primitive, for the messages.
  static constexpr const char* Singular = "triangle";

  /// @brief Primitives, for the messages.
  static constexpr const char* Plural = "triangles";

  /// @brief A rebuild's parameter, for the messages (a mesh has no rebuild).
  static constexpr const char* MaxParameter = "a_maxTriangles";

  /**
   * @brief The point a triangle's Morton key is taken at: its centroid.
   * @param[in] a_item The triangle.
   * @return Its centroid.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline Vec3T<T>
  center(const Item& a_item) noexcept
  {
    const auto& v = a_item.m_vertexPositions;

    return (v[0] + v[1] + v[2]) / T(3);
  }

  /**
   * @brief Grow a box to hold a triangle.
   * @param[in,out] a_lo   The box's lower corner.
   * @param[in,out] a_hi   The box's upper corner.
   * @param[in]     a_item The triangle.
   */
  EBGEOMETRY_HOST_DEVICE
  static inline void
  grow(Vec3T<T>& a_lo, Vec3T<T>& a_hi, const Item& a_item) noexcept
  {
    for (size_t v = 0; v < 3; v++) {
      a_lo = min(a_lo, a_item.m_vertexPositions[v]);
      a_hi = max(a_hi, a_item.m_vertexPositions[v]);
    }
  }

  /**
   * @brief Abort with a message unless the triangles of a host array can be built over: finite vertices.
   * @param[in] a_who   The calling function, for the message.
   * @param[in] a_items The triangles.
   */
  EBGEOMETRY_HOST
  static inline void
  requireValid(const char* a_who, const std::vector<Item>& a_items) noexcept
  {
    for (std::size_t i = 0; i < a_items.size(); i++) {
      for (size_t v = 0; v < 3; v++) {
        const Vec3T<T>& x = a_items[i].m_vertexPositions[v];

        EBGEOMETRY_REQUIRE(std::isfinite(x[0]) && std::isfinite(x[1]) && std::isfinite(x[2]),
                           "%s: triangle %zu of %zu has a non-finite vertex",
                           a_who,
                           i,
                           a_items.size());
      }
    }
  }

  /**
   * @brief Check, where the build runs, what the box of the centroids does not: nothing, since a non-finite vertex
   * makes the centroid non-finite.
   * @tparam Source The triangles' source.
   */
  template <class Source>
  EBGEOMETRY_HOST
  static inline void
  requireValidWhereBuilt(const Source&, uint32_t, bool, Vec3T<T>*, const char*) noexcept
  {}

  /**
   * @brief Pack a group from the source: the triangles of the sorted keys, padded as TriangleAoSoA::pack() pads
   * (the lanes past the last repeat it).
   * @tparam Source The triangles' source.
   * @param[out] a_group  The group.
   * @param[in]  a_source The triangles.
   * @param[in]  a_keys   The group's sorted keys; their indices name the triangles.
   * @param[in]  a_count  Number of triangles in the group, 1 to W.
   */
  template <class Source>
  EBGEOMETRY_HOST_DEVICE
  static inline void
  pack(Group& a_group, const Source& a_source, const MortonKey* a_keys, const uint32_t a_count) noexcept
  {
    EBGEOMETRY_EXPECT(a_count >= 1U && a_count <= W);

    TriangleSoAT<T, W>& soa = a_group.m_triangles;

    for (uint32_t j = 0; j < W; j++) {
      const uint32_t src = (j < a_count) ? j : (a_count - 1U);
      const Item     tri = a_source(a_keys[src].m_index);

      for (uint32_t v = 0; v < 3; v++) {
        soa.m_vx[v][j] = tri.m_vertexPositions[v][0];
        soa.m_vy[v][j] = tri.m_vertexPositions[v][1];
        soa.m_vz[v][j] = tri.m_vertexPositions[v][2];
      }

      soa.m_nx[j] = tri.m_triangleNormal[0];
      soa.m_ny[j] = tri.m_triangleNormal[1];
      soa.m_nz[j] = tri.m_triangleNormal[2];

      for (uint32_t v = 0; v < 3; v++) {
        soa.m_vnx[v][j] = tri.m_vertexNormals[v][0];
        soa.m_vny[v][j] = tri.m_vertexNormals[v][1];
        soa.m_vnz[v][j] = tri.m_vertexNormals[v][2];
      }

      for (uint32_t e = 0; e < 3; e++) {
        soa.m_enx[e][j] = tri.m_edgeNormals[e][0];
        soa.m_eny[e][j] = tri.m_edgeNormals[e][1];
        soa.m_enz[e][j] = tri.m_edgeNormals[e][2];
      }

      a_group.m_faceIds[j] = tri.m_faceId;
    }

    soa.m_validCount     = a_count;
    a_group.m_validCount = a_count;
  }
};

/**
 * @brief The Morton build of TriMeshSDF::build(): a cloud BVH over triangles, which keeps only the tree.
 * @details Internal; not part of the public API.
 * @tparam T Floating-point precision.
 * @tparam K BVH branching factor.
 * @tparam W Triangles per group.
 */
template <class T, size_t K, size_t W>
class TriMeshBuild : public CloudBVH<T, K, W, TrianglePrimitive<T, W>>
{
public:
  /// @brief The packed BVH over the groups.
  using Packed = typename CloudBVH<T, K, W, TrianglePrimitive<T, W>>::Packed;

  /**
   * @brief Build over the triangles of a source, where the pool's memory is.
   * @tparam Source The triangles' source.
   * @param[in,out] a_pool          Pool the tree's arrays are reserved from.
   * @param[in]     a_source        The triangles.
   * @param[in]     a_numTriangles  Number of triangles.
   * @param[in]     a_maxLeafGroups Most groups per leaf.
   * @return The tree.
   */
  template <class Source>
  [[nodiscard]] EBGEOMETRY_HOST
  static inline Packed
  build(Pool& a_pool, const Source& a_source, const uint32_t a_numTriangles, const std::size_t a_maxLeafGroups)
  {
    TriMeshBuild built;

    built.initialize(a_pool, a_source, a_numTriangles, a_maxLeafGroups * W, 0, "TriMeshSDF::build");

    return Packed(built.m_bvhLayout, built.location());
  }

  /**
   * @brief Build over the triangles of a host array, where the pool's memory is.
   * @param[in,out] a_pool          Pool the tree's arrays are reserved from.
   * @param[in]     a_triangles     The triangles.
   * @param[in]     a_maxLeafGroups Most groups per leaf.
   * @return The tree.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  static inline Packed
  build(Pool& a_pool, const std::vector<Triangle<T>>& a_triangles, const std::size_t a_maxLeafGroups)
  {
    TriMeshBuild built;

    built.initialize(a_pool, a_triangles, a_maxLeafGroups * W, 0, "TriMeshSDF::build");

    return Packed(built.m_bvhLayout, built.location());
  }
};

} // namespace PointCloudDetail

} // namespace EBGeometry

#endif
