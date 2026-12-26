// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file    EBGeometry_GPUAlgorithms.hpp
 * @brief   Building blocks for builds that run with GPU::parallelFor(): a bounding-box reduction, a bitonic
 *          sort, an exclusive scan, and the radix sort the library's builds use.
 * @details Each runs one or more GPU::parallelFor() launches, so it runs on the device in a CUDA or HIP
 *          translation unit and as host loops otherwise, and returns once the work is done. The arrays
 *          they read and write must be memory the launch can reach: device-accessible in a CUDA or HIP
 *          build (device memory will do), and host memory otherwise. They use no atomics, so their results
 *          do not depend on thread scheduling.
 * @author  Robert Marskar
 */

#ifndef EBGEOMETRY_GPUALGORITHMS_HPP
#define EBGEOMETRY_GPUALGORITHMS_HPP

// Std includes
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <type_traits>

// Our includes
#include "EBGeometry_BoundingVolumes.hpp"
#include "EBGeometry_GPU.hpp"
#include "EBGeometry_GPURuntime.hpp"
#include "EBGeometry_GPUTransform.hpp"
#include "EBGeometry_Macros.hpp"
#include "EBGeometry_Math.hpp"
#include "EBGeometry_Vec.hpp"

namespace EBGeometry {

namespace GPU {

/**
 * @brief Values per chunk in exclusiveScan()'s passes.
 */
inline constexpr uint32_t ScanChunk = 256;

/**
 * @brief Scratch elements exclusiveScan() needs for @p a_count values: one per chunk, and one for the total.
 * @param[in] a_count Number of values.
 * @return The scratch size, in uint32_t elements.
 */
[[nodiscard]] EBGEOMETRY_HOST
inline uint32_t
exclusiveScanScratchSize(const uint32_t a_count) noexcept
{
  return (a_count + ScanChunk - 1) / ScanChunk + 1U;
}

/**
 * @brief Points per chunk in boundingBox()'s first pass.
 */
inline constexpr uint32_t BoundingBoxChunk = 256;

/**
 * @brief Scratch elements boundingBox() needs for @p a_count points: two corners per chunk.
 * @param[in] a_count Number of points.
 * @return The scratch size, in Vec3T elements.
 */
[[nodiscard]] EBGEOMETRY_HOST
inline uint32_t
boundingBoxScratchSize(const uint32_t a_count) noexcept
{
  return 2U * Math::max(1U, (a_count + BoundingBoxChunk - 1) / BoundingBoxChunk);
}

/**
 * @brief The functors behind boundingBox() and bitonicSort().
 * @details Internal; not part of the public API.
 */
namespace AlgorithmsDetail {

/**
 * @brief boundingBox()'s source for an array of points.
 * @tparam T Precision.
 */
template <class T>
struct FromPointer
{
  /// @brief The points.
  const Vec3T<T>* m_points;

  /**
   * @brief Point @p a_i.
   * @param[in] a_i Index.
   * @return The point.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  Vec3T<T>
  operator()(const uint32_t a_i) const noexcept
  {
    return m_points[a_i];
  }
};

/**
 * @brief boundingBox(), pass 1: the box of each chunk of points.
 * @tparam T      Precision.
 * @tparam Source Where the points come from: a trivially copyable functor returning point i.
 */
template <class T, class Source>
struct ChunkBox
{
  /// @brief The points.
  Source m_points;

  /// @brief Chunk corners: lower corner of chunk c at 2c, upper at 2c + 1.
  Vec3T<T>* m_corners;

  /// @brief Number of points.
  uint32_t m_count;

  /**
   * @brief Box of chunk @p a_c.
   * @param[in] a_c Chunk.
   */
  EBGEOMETRY_HOST_DEVICE
  void
  operator()(const std::size_t a_c) const noexcept
  {
    const uint32_t begin = static_cast<uint32_t>(a_c) * BoundingBoxChunk;
    const uint32_t end   = Math::min(m_count, begin + BoundingBoxChunk);

    Vec3T<T> lo = +Vec3T<T>::max();
    Vec3T<T> hi = -Vec3T<T>::max();

    bool finite = true;

    for (uint32_t i = begin; i < end; i++) {
      const Vec3T<T> p = m_points(i);

      finite = finite && std::isfinite(p[0]) && std::isfinite(p[1]) && std::isfinite(p[2]);

      lo = min(lo, p);
      hi = max(hi, p);
    }

    // A chunk with a non-finite point marks its box with a lower corner of -infinity, which the merge keeps.
    if (!finite) {
      lo[0] = -Math::Limits<T>::infinity();
    }

    m_corners[2 * a_c]     = lo;
    m_corners[2 * a_c + 1] = hi;
  }
};

/**
 * @brief boundingBox(), pass 2: a round of merges, each thread merging up to BoundingBoxChunk boxes into the first of
 * them, until one box is left in chunk 0's corners. Box t of a round is chunk t * stride's, and the thread merging
 * boxes [t * BoundingBoxChunk, ...) of the round is the only one reading or writing them, so a round needs no
 * other scratch; each round divides the box count by BoundingBoxChunk.
 * @tparam T Precision.
 */
template <class T>
struct MergeChunks
{
  /// @brief Chunk corners, as ChunkBox wrote them.
  Vec3T<T>* m_corners;

  /// @brief Number of boxes in this round.
  uint32_t m_boxes;

  /// @brief Chunks between two boxes of this round.
  uint32_t m_stride;

  /**
   * @brief Merge boxes [a_t * BoundingBoxChunk, ...) of this round into the first of them.
   * @param[in] a_t The thread.
   */
  EBGEOMETRY_HOST_DEVICE
  void
  operator()(const std::size_t a_t) const noexcept
  {
    const uint32_t begin = static_cast<uint32_t>(a_t) * BoundingBoxChunk;
    const uint32_t end   = Math::min(m_boxes, begin + BoundingBoxChunk);

    const std::size_t first = std::size_t(begin) * m_stride;

    Vec3T<T> lo = m_corners[2 * first];
    Vec3T<T> hi = m_corners[2 * first + 1];

    for (uint32_t b = begin + 1; b < end; b++) {
      const std::size_t c = std::size_t(b) * m_stride;

      lo = min(lo, m_corners[2 * c]);
      hi = max(hi, m_corners[2 * c + 1]);
    }

    m_corners[2 * first]     = lo;
    m_corners[2 * first + 1] = hi;
  }
};

/**
 * @brief bitonicSort(): one compare-exchange pass, one thread per pair.
 * @tparam Key  Key type.
 * @tparam Less Strict order on keys.
 */
template <class Key, class Less>
struct BitonicPass
{
  /// @brief The keys.
  Key* m_keys;

  /// @brief The order.
  Less m_less;

  /// @brief Size of the bitonic sequences being merged.
  uint32_t m_k;

  /// @brief Distance between the two keys of a pair.
  uint32_t m_j;

  /**
   * @brief Pair @p a_t.
   * @param[in] a_t Pair index, below half the key count.
   */
  EBGEOMETRY_HOST_DEVICE
  void
  operator()(const std::size_t a_t) const noexcept
  {
    const auto     t = static_cast<uint32_t>(a_t);
    const uint32_t i = (t / m_j) * 2 * m_j + t % m_j;
    const uint32_t l = i + m_j;

    Key& a = m_keys[i];
    Key& b = m_keys[l];

    const bool ascending = (i & m_k) == 0;

    if (ascending ? m_less(b, a) : m_less(a, b)) {
      const Key swap = a;

      a = b;
      b = swap;
    }
  }
};

/**
 * @brief exclusiveScan(), pass 1: the sum of each chunk of values.
 */
struct ChunkSums
{
  /// @brief The values.
  const uint32_t* m_values;

  /// @brief Chunk sums, one per chunk.
  uint32_t* m_sums;

  /// @brief Number of values.
  uint32_t m_count;

  /**
   * @brief Sum of chunk @p a_c.
   * @param[in] a_c Chunk.
   */
  EBGEOMETRY_HOST_DEVICE
  void
  operator()(const std::size_t a_c) const noexcept
  {
    const uint32_t begin = static_cast<uint32_t>(a_c) * ScanChunk;
    const uint32_t end   = Math::min(m_count, begin + ScanChunk);

    uint32_t sum = 0;

    for (uint32_t i = begin; i < end; i++) {
      sum += m_values[i];
    }

    m_sums[a_c] = sum;
  }
};

/**
 * @brief exclusiveScan(), pass 2: one thread turns the chunk sums into each chunk's offset, and the total after them.
 */
struct ScanSums
{
  /// @brief Chunk sums in, chunk offsets out; one more entry receives the total.
  uint32_t* m_sums;

  /// @brief Number of chunks.
  uint32_t m_chunks;

  /**
   * @brief Scan the chunk sums.
   */
  EBGEOMETRY_HOST_DEVICE
  void
  operator()(std::size_t /*a_thread*/) const noexcept
  {
    uint32_t running = 0;

    for (uint32_t c = 0; c < m_chunks; c++) {
      const uint32_t sum = m_sums[c];

      m_sums[c] = running;
      running += sum;
    }

    m_sums[m_chunks] = running;
  }
};

/**
 * @brief exclusiveScan(), pass 3: each chunk's values replaced by their exclusive prefix sums.
 */
struct ScanChunks
{
  /// @brief The values, in place.
  uint32_t* m_values;

  /// @brief Each chunk's offset.
  const uint32_t* m_offsets;

  /// @brief Number of values.
  uint32_t m_count;

  /**
   * @brief Scan chunk @p a_c.
   * @param[in] a_c Chunk.
   */
  EBGEOMETRY_HOST_DEVICE
  void
  operator()(const std::size_t a_c) const noexcept
  {
    const uint32_t begin = static_cast<uint32_t>(a_c) * ScanChunk;
    const uint32_t end   = Math::min(m_count, begin + ScanChunk);

    uint32_t running = m_offsets[a_c];

    for (uint32_t i = begin; i < end; i++) {
      const uint32_t value = m_values[i];

      m_values[i] = running;
      running += value;
    }
  }
};

} // namespace AlgorithmsDetail

/**
 * @brief The order operator< gives, as a trivially copyable functor callable on a device.
 */
struct Ascending
{
  /**
   * @brief Whether @p a_lhs sorts before @p a_rhs.
   * @tparam Key Key type, with operator<.
   * @param[in] a_lhs Left key.
   * @param[in] a_rhs Right key.
   * @return a_lhs < a_rhs.
   */
  template <class Key>
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  bool
  operator()(const Key& a_lhs, const Key& a_rhs) const noexcept
  {
    return a_lhs < a_rhs;
  }
};

/**
 * @brief The smallest box holding every point, from a source of points: one box per chunk of BoundingBoxChunk
 * points, then rounds of merges, each merging up to BoundingBoxChunk boxes per thread.
 * @details The minimum and maximum are exact, so the box is the one a host loop over the points finds. The source
 * is any trivially copyable functor whose const call operator returns point i, callable where the launches run.
 * The result is copied back from @p a_scratch to the host (from device memory in a CUDA or HIP build). If a point
 * has a non-finite coordinate, a corner of the box is not finite: check it, since the launches check nothing else.
 * @tparam T      Precision.
 * @tparam Source Source type.
 * @param[in]  a_points  The points.
 * @param[in]  a_count   Number of points.
 * @param[out] a_scratch boundingBoxScratchSize(a_count) elements of scratch, which the launches can write.
 * @return The box; the empty box for no points.
 */
template <class T, class Source>
[[nodiscard]] EBGEOMETRY_HOST
inline BoundingVolumes::AABBT<T>
boundingBoxOf(const Source& a_points, const uint32_t a_count, Vec3T<T>* a_scratch)
{
  static_assert(std::is_trivially_copyable_v<Source>, "GPU::boundingBoxOf: the source must be trivially copyable");

  if (a_count == 0) {
    return BoundingVolumes::AABBT<T>();
  }

  const uint32_t chunks = boundingBoxScratchSize(a_count) / 2;

  parallelFor(chunks, AlgorithmsDetail::ChunkBox<T, Source>{a_points, a_scratch, a_count});

  for (uint32_t boxes = chunks, stride = 1; boxes > 1; stride *= BoundingBoxChunk) {
    const uint32_t threads = (boxes + BoundingBoxChunk - 1) / BoundingBoxChunk;

    parallelFor(threads, AlgorithmsDetail::MergeChunks<T>{a_scratch, boxes, stride});

    boxes = threads;
  }

  Vec3T<T> corners[2];

#if defined(EBGEOMETRY_CUDA) || defined(EBGEOMETRY_HIP)
  EBGEOMETRY_GPU_CHECK(GPU::memcpy(corners, a_scratch, sizeof(corners), GPU::MemcpyDeviceToHost));
#else
  corners[0] = a_scratch[0];
  corners[1] = a_scratch[1];
#endif

  return BoundingVolumes::AABBT<T>(corners[0], corners[1]);
}

/**
 * @brief The smallest box holding an array of points; see boundingBoxOf().
 * @tparam T Precision.
 * @param[in]  a_points  The points, which the launches can read.
 * @param[in]  a_count   Number of points.
 * @param[out] a_scratch boundingBoxScratchSize(a_count) elements of scratch, which the launches can write.
 * @return The box; the empty box for no points.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
inline BoundingVolumes::AABBT<T>
boundingBox(const Vec3T<T>* a_points, const uint32_t a_count, Vec3T<T>* a_scratch)
{
  return boundingBoxOf(AlgorithmsDetail::FromPointer<T>{a_points}, a_count, a_scratch);
}

/**
 * @brief Sort @p a_count keys in place with a bitonic network: log2(n) (log2(n) + 1) / 2 passes of
 * n / 2 compare-exchanges each.
 * @details Not stable, so for a reproducible result @p a_less must order every pair of distinct keys.
 * Pad an arbitrary count up to a power of two with keys that sort last. Aborts, in every build, if
 * @p a_count is not a power of two.
 * @tparam Key  Trivially copyable key type.
 * @tparam Less Trivially copyable strict order with an EBGEOMETRY_HOST_DEVICE call operator.
 * @param[in,out] a_keys  The keys.
 * @param[in]     a_count Number of keys: a power of two, or zero.
 * @param[in]     a_less  The order.
 */
template <class Key, class Less = Ascending>
EBGEOMETRY_HOST
inline void
bitonicSort(Key* a_keys, const uint32_t a_count, const Less& a_less = Less())
{
  static_assert(std::is_trivially_copyable_v<Key>, "GPU::bitonicSort: the key type must be trivially copyable");

  EBGEOMETRY_REQUIRE(
    (a_count & (a_count - 1)) == 0, "GPU::bitonicSort: the key count must be a power of two (%u)", unsigned(a_count));

  for (uint32_t k = 2; k <= a_count && k != 0; k *= 2) {
    for (uint32_t j = k / 2; j > 0; j /= 2) {
      parallelFor(a_count / 2, AlgorithmsDetail::BitonicPass<Key, Less>{a_keys, a_less, k, j});
    }
  }
}

/**
 * @brief Replace @p a_count values by their exclusive prefix sums, in place, and return their total: one sum per
 * chunk of ScanChunk values, one thread scanning the sums, then each chunk scanned from its offset.
 * @details Integer sums in a fixed order, so the result does not depend on thread scheduling. The values and the
 * scratch must be memory the launches can reach; the total is copied back to the host (from device memory in a
 * CUDA or HIP build).
 * @param[in,out] a_values  The values.
 * @param[in]     a_count   Number of values.
 * @param[out]    a_scratch exclusiveScanScratchSize(a_count) elements of scratch, which the launches can write.
 * @return The sum of the values.
 */
[[nodiscard]] EBGEOMETRY_HOST
inline uint32_t
exclusiveScan(uint32_t* a_values, const uint32_t a_count, uint32_t* a_scratch)
{
  if (a_count == 0) {
    return 0;
  }

  const uint32_t chunks = exclusiveScanScratchSize(a_count) - 1U;

  parallelFor(chunks, AlgorithmsDetail::ChunkSums{a_values, a_scratch, a_count});
  parallelFor(1, AlgorithmsDetail::ScanSums{a_scratch, chunks});
  parallelFor(chunks, AlgorithmsDetail::ScanChunks{a_values, a_scratch, a_count});

  uint32_t total = 0;

#if defined(EBGEOMETRY_CUDA) || defined(EBGEOMETRY_HIP)
  EBGEOMETRY_GPU_CHECK(GPU::memcpy(&total, a_scratch + chunks, sizeof(total), GPU::MemcpyDeviceToHost));
#else
  total = a_scratch[chunks];
#endif

  return total;
}

namespace AlgorithmsDetail {

/**
 * @brief radixSort(): the bits sorted in each pass.
 */
inline constexpr uint32_t RadixBits = 5;

/**
 * @brief radixSort(): the digits a pass sorts by, 2^RadixBits of them.
 */
inline constexpr uint32_t RadixDigits = 1U << RadixBits;

/**
 * @brief radixSort(): keys per chunk, which one thread counts and moves.
 */
inline constexpr uint32_t RadixChunk = 256;

/**
 * @brief radixSort(): the sort value of a key that is itself an unsigned 64-bit integer.
 */
struct RadixOfValue
{
  /**
   * @brief The key's sort value.
   * @param[in] a_key The key.
   * @return The key.
   */
  EBGEOMETRY_HOST_DEVICE
  uint64_t
  operator()(const uint64_t a_key) const noexcept
  {
    return a_key;
  }
};

/**
 * @brief radixSort(): one pass's counts, one thread per chunk: how many of the chunk's keys have each digit, stored
 * digit-major (digit d of chunk c at d * chunks + c), so that their exclusive scan is where each chunk's keys of each
 * digit go.
 * @tparam Key   Key type.
 * @tparam Radix Sort value of a key.
 */
template <class Key, class Radix>
struct RadixCount
{
  /// @brief The keys.
  const Key* m_keys;

  /// @brief The sort value of a key.
  Radix m_radix;

  /// @brief Number of keys.
  uint32_t m_count;

  /// @brief Number of chunks.
  uint32_t m_chunks;

  /// @brief The pass's lowest bit.
  uint32_t m_shift;

  /// @brief The pass's digit mask: RadixDigits - 1, or fewer bits in a last pass that reaches the sorted range's top.
  uint32_t m_mask;

  /// @brief The counts, RadixDigits * m_chunks of them.
  uint32_t* m_counts;

  /**
   * @brief Chunk @p a_c.
   * @param[in] a_c Chunk index.
   */
  EBGEOMETRY_HOST_DEVICE
  void
  operator()(const std::size_t a_c) const noexcept
  {
    const auto     c     = static_cast<uint32_t>(a_c);
    const uint32_t begin = c * RadixChunk;
    const uint32_t end   = Math::min(begin + RadixChunk, m_count);

    uint32_t counts[RadixDigits];

    for (uint32_t d = 0; d < RadixDigits; d++) {
      counts[d] = 0;
    }

    for (uint32_t i = begin; i < end; i++) {
      counts[static_cast<uint32_t>(m_radix(m_keys[i]) >> m_shift) & m_mask]++;
    }

    for (uint32_t d = 0; d < RadixDigits; d++) {
      m_counts[d * m_chunks + c] = counts[d];
    }
  }
};

/**
 * @brief radixSort(): one pass's moves, one thread per chunk: each of the chunk's keys, in order, to the next place of
 * its digit, from the scanned counts. Keys with the same digit keep their order, so the pass is stable.
 * @tparam Key   Key type.
 * @tparam Radix Sort value of a key.
 */
template <class Key, class Radix>
struct RadixMove
{
  /// @brief The keys before the pass.
  const Key* m_from;

  /// @brief The keys after it.
  Key* m_to;

  /// @brief The sort value of a key.
  Radix m_radix;

  /// @brief Number of keys.
  uint32_t m_count;

  /// @brief Number of chunks.
  uint32_t m_chunks;

  /// @brief The pass's lowest bit.
  uint32_t m_shift;

  /// @brief The pass's digit mask: RadixDigits - 1, or fewer bits in a last pass that reaches the sorted range's top.
  uint32_t m_mask;

  /// @brief The scanned counts: where each chunk's keys of each digit start.
  const uint32_t* m_starts;

  /**
   * @brief Chunk @p a_c.
   * @param[in] a_c Chunk index.
   */
  EBGEOMETRY_HOST_DEVICE
  void
  operator()(const std::size_t a_c) const noexcept
  {
    const auto     c     = static_cast<uint32_t>(a_c);
    const uint32_t begin = c * RadixChunk;
    const uint32_t end   = Math::min(begin + RadixChunk, m_count);

    uint32_t next[RadixDigits];

    for (uint32_t d = 0; d < RadixDigits; d++) {
      next[d] = m_starts[d * m_chunks + c];
    }

    for (uint32_t i = begin; i < end; i++) {
      const Key key = m_from[i];

      m_to[next[static_cast<uint32_t>(m_radix(key) >> m_shift) & m_mask]++] = key;
    }
  }
};

/**
 * @brief radixSort(): a copy of the keys, one thread per key.
 * @tparam Key Key type.
 */
template <class Key>
struct CopyKeys
{
  /// @brief The keys.
  const Key* m_from;

  /// @brief Their copy.
  Key* m_to;

  /**
   * @brief Key @p a_i.
   * @param[in] a_i Key index.
   */
  EBGEOMETRY_HOST_DEVICE
  void
  operator()(const std::size_t a_i) const noexcept
  {
    m_to[a_i] = m_from[a_i];
  }
};

#if defined(EBGEOMETRY_CUDA) || defined(EBGEOMETRY_HIP)

/**
 * @brief radixSort() on a device: the bits sorted in each pass.
 */
inline constexpr uint32_t BlockRadixBits = 6;

/**
 * @brief radixSort() on a device: the digits a pass sorts by, 2^BlockRadixBits of them.
 */
inline constexpr uint32_t BlockRadixDigits = 1U << BlockRadixBits;

/**
 * @brief radixSort() on a device: threads per block.
 */
inline constexpr uint32_t BlockRadixThreads = 256;

/**
 * @brief radixSort() on a device: keys per thread.
 */
inline constexpr uint32_t BlockRadixItems = 8;

/**
 * @brief radixSort() on a device: keys per tile, the keys one block ranks.
 */
inline constexpr uint32_t BlockRadixTile = BlockRadixThreads * BlockRadixItems;

/**
 * @brief radixSort() on a device: the entries of a tile's table of counts, one per digit and thread.
 */
inline constexpr uint32_t BlockRadixCounts = BlockRadixDigits * BlockRadixThreads;

/**
 * @brief radixSort() on a device: the table's entries between two pads.
 */
inline constexpr uint32_t BlockRadixPadEvery = 64;

/**
 * @brief radixSort() on a device: the 16-bit entries of one pad, one 32-bit word.
 */
inline constexpr uint32_t BlockRadixPadEntries = 2;

/**
 * @brief radixSort() on a device: the padded table's size in 16-bit entries.
 */
inline constexpr uint32_t BlockRadixPaddedCounts =
  BlockRadixCounts + (BlockRadixCounts / BlockRadixPadEvery) * BlockRadixPadEntries;

static_assert(BlockRadixPadEvery == BlockRadixDigits,
              "GPU radix sort: a pad after every thread's run of BlockRadixDigits entries keeps a warp's runs apart");

/**
 * @brief radixSort() on a device: where entry @p a_i of a tile's table of counts is kept in shared memory.
 * @details The table is padded with two 16-bit entries (one 32-bit word) after every BlockRadixPadEvery entries, so
 * that the threads of a warp, each reading its own run of BlockRadixPadEvery consecutive entries, read different
 * shared-memory banks.
 * @param[in] a_i The entry's index, digit-major.
 * @return Its index in the padded table.
 */
__device__ inline uint32_t
blockRadixSlot(const uint32_t a_i) noexcept
{
  return a_i + (a_i / BlockRadixPadEvery) * BlockRadixPadEntries;
}

/**
 * @brief radixSort() on a device: one pass over one tile of BlockRadixTile keys per block, counting or moving. The
 * tile's keys are ranked stably by their digit; counting writes the number of the tile's keys with each digit
 * (digit-major, digit d of tile b at d * tiles + b), and moving writes each key to its digit's start in the scanned
 * counts plus its rank among the tile's keys of that digit, so that keys with the same digit keep their order and the
 * pass is stable.
 * @details Thread t holds keys t * BlockRadixItems to (t + 1) * BlockRadixItems - 1 of the tile, so that the tile's
 * order is the order of (thread, item). Each thread counts its keys' digits into its own column of a shared table,
 * digit-major, and the block scans the table: the entry for (digit, thread) becomes the number of the tile's keys
 * that come before that thread's keys of that digit when the tile is ordered by digit. In the scan each thread adds
 * its own run of BlockRadixDigits entries, the threads' sums are scanned, and each thread writes its run's prefix
 * sums back. No atomics, so the result does not depend on scheduling.
 * @tparam Key   Key type: trivially copyable and default-constructible (each thread holds its keys in an array).
 * @tparam Radix Sort value of a key.
 */
template <class Key, class Radix>
struct BlockRadixPass
{
  /// @brief The keys before the pass.
  const Key* m_from;

  /// @brief The keys after it; written only when moving.
  Key* m_to;

  /// @brief The sort value of a key.
  Radix m_radix;

  /// @brief Number of keys.
  uint32_t m_count;

  /// @brief Number of tiles.
  uint32_t m_tiles;

  /// @brief The pass's lowest bit.
  uint32_t m_shift;

  /// @brief The mask of the pass's digit: its bits up to the highest bit sorted by.
  uint32_t m_mask;

  /// @brief The counts, BlockRadixDigits * m_tiles of them: written when counting; read, scanned, when moving.
  uint32_t* m_counts;

  /// @brief Whether to move the keys (true) or count their digits (false).
  bool m_move;

  /**
   * @brief Thread @p a_thread of the block for tile @p a_tile.
   * @param[in] a_tile   Tile index.
   * @param[in] a_thread Thread index within the block.
   */
  __device__ void
  operator()(const uint32_t a_tile, const uint32_t a_thread) const noexcept
  {
    __shared__ uint16_t counts[BlockRadixPaddedCounts];
    __shared__ uint32_t sums[2][BlockRadixThreads];
    __shared__ uint32_t starts[BlockRadixDigits];

    const uint32_t tileBegin = a_tile * BlockRadixTile;
    const uint32_t tileSize  = Math::min(uint32_t(BlockRadixTile), m_count - tileBegin);
    const uint32_t first     = a_thread * BlockRadixItems;

    Key      keys[BlockRadixItems];
    uint32_t digits[BlockRadixItems];

    for (uint32_t k = 0; k < BlockRadixItems; k++) {
      digits[k] = 0;

      if (first + k < tileSize) {
        keys[k]   = m_from[tileBegin + first + k];
        digits[k] = static_cast<uint32_t>(m_radix(keys[k]) >> m_shift) & m_mask;
      }
    }

    for (uint32_t d = 0; d < BlockRadixDigits; d++) {
      counts[blockRadixSlot(d * BlockRadixThreads + a_thread)] = 0;
    }

    for (uint32_t k = 0; k < BlockRadixItems; k++) {
      if (first + k < tileSize) {
        counts[blockRadixSlot(digits[k] * BlockRadixThreads + a_thread)]++;
      }
    }

    __syncthreads();

    // The block's exclusive scan of the table: each thread's run of BlockRadixDigits entries, then the threads' sums.
    const uint32_t run = a_thread * BlockRadixDigits;

    uint32_t sum = 0;

    for (uint32_t i = 0; i < BlockRadixDigits; i++) {
      sum += counts[blockRadixSlot(run + i)];
    }

    sums[0][a_thread] = sum;

    __syncthreads();

    uint32_t in = 0;

    for (uint32_t offset = 1; offset < BlockRadixThreads; offset *= 2U) {
      const uint32_t value = sums[in][a_thread] + (a_thread >= offset ? sums[in][a_thread - offset] : 0U);

      sums[1U - in][a_thread] = value;
      in                      = 1U - in;

      __syncthreads();
    }

    uint32_t prefix = sums[in][a_thread] - sum;

    for (uint32_t i = 0; i < BlockRadixDigits; i++) {
      const uint32_t slot  = blockRadixSlot(run + i);
      const uint32_t count = counts[slot];

      counts[slot] = static_cast<uint16_t>(prefix);
      prefix += count;
    }

    __syncthreads();

    // Where the tile's keys of each digit start in the tile's order: counted, or moved to their digit's start.
    if (a_thread < BlockRadixDigits) {
      const uint32_t start = counts[blockRadixSlot(a_thread * BlockRadixThreads)];

      if (m_move) {
        starts[a_thread] = m_counts[a_thread * m_tiles + a_tile] - start;
      }
      else {
        const uint32_t end = (a_thread + 1U < BlockRadixDigits)
                               ? uint32_t(counts[blockRadixSlot((a_thread + 1U) * BlockRadixThreads)])
                               : tileSize;

        m_counts[a_thread * m_tiles + a_tile] = end - start;
      }
    }

    if (!m_move) {
      return;
    }

    __syncthreads();

    for (uint32_t k = 0; k < BlockRadixItems; k++) {
      if (first + k < tileSize) {
        uint32_t rank = counts[blockRadixSlot(digits[k] * BlockRadixThreads + a_thread)];

        for (uint32_t j = 0; j < k; j++) {
          rank += (digits[j] == digits[k]) ? 1U : 0U;
        }

        m_to[starts[digits[k]] + rank] = keys[k];
      }
    }
  }
};

#endif

/**
 * @brief The scratch radixSort() needs for @p a_count keys: a second copy of the keys, then the counts and their scan's
 * scratch, in units of the key.
 * @tparam Key Key type.
 * @param[in] a_count Number of keys.
 * @return The scratch size, in keys.
 */
template <class Key>
[[nodiscard]] EBGEOMETRY_HOST
inline std::size_t
radixSortScratchSize(const uint32_t a_count) noexcept
{
#if defined(EBGEOMETRY_CUDA) || defined(EBGEOMETRY_HIP)
  const std::size_t counts = std::size_t(BlockRadixDigits) * ((a_count + BlockRadixTile - 1U) / BlockRadixTile);
#else
  const std::size_t counts = std::size_t(RadixDigits) * ((a_count + RadixChunk - 1U) / RadixChunk);
#endif
  const std::size_t words = counts + exclusiveScanScratchSize(static_cast<uint32_t>(counts));

  return std::size_t(a_count) + (words * sizeof(uint32_t) + sizeof(Key) - 1U) / sizeof(Key);
}

/**
 * @brief Sort @p a_count keys in place by bits [a_loBit, a_hiBit) of their sort value, keeping keys whose bits there
 * are equal in the order they were in: a least-significant-digit radix sort.
 * @details Each pass counts the digits of each part of the keys, scans the counts into where each part's keys of each
 * digit go (exclusiveScan()), and moves the keys there, each part's in order, into the other copy. A pass is stable,
 * so after the last one the keys are ordered by all the bits, and keys equal in them keep their order. Keys created
 * in index order, with the index in the bits below a_loBit or in no bits at all, therefore come out as a sort by
 * value and then index would order them. On a device (a CUDA or HIP translation unit), a pass sorts BlockRadixBits
 * bits, and its parts are tiles of BlockRadixTile keys that one block ranks together in shared memory
 * (BlockRadixPass), so that each key is read and written once a pass with the reads and writes spread over the
 * block. As host loops, a pass sorts RadixBits bits and its parts are chunks of RadixChunk keys, one per thread
 * (RadixCount, RadixMove). Neither uses atomics, so the result does not depend on scheduling. An odd number of passes
 * ends with a copy back.
 * @tparam Key   Trivially copyable key type.
 * @tparam Radix Trivially copyable functor with an EBGEOMETRY_HOST_DEVICE call operator giving a key's sort value as
 *               an unsigned 64-bit integer.
 * @param[in,out] a_keys    The keys.
 * @param[in]     a_count   Number of keys.
 * @param[in]     a_radix   The sort value of a key.
 * @param[in]     a_loBit   The lowest bit sorted by.
 * @param[in]     a_hiBit   One past the highest bit sorted by; at most 64.
 * @param[out]    a_scratch radixSortScratchSize<Key>(a_count) keys of scratch, which the launches can write.
 */
template <class Key, class Radix>
EBGEOMETRY_HOST
inline void
radixSort(Key*           a_keys,
          const uint32_t a_count,
          const Radix&   a_radix,
          const uint32_t a_loBit,
          const uint32_t a_hiBit,
          Key*           a_scratch)
{
  static_assert(std::is_trivially_copyable_v<Key>,
                "GPU::AlgorithmsDetail::radixSort: the key type must be trivially copyable");

  EBGEOMETRY_EXPECT(a_loBit <= a_hiBit && a_hiBit <= 64U);

  if (a_count < 2) {
    return;
  }

  const Key* from = a_keys;
  Key*       to   = a_scratch;

  uint32_t* counts = reinterpret_cast<uint32_t*>(a_scratch + a_count);

#if defined(EBGEOMETRY_CUDA) || defined(EBGEOMETRY_HIP)
  const uint32_t tiles = (a_count + BlockRadixTile - 1U) / BlockRadixTile;

  uint32_t* scan = counts + std::size_t(BlockRadixDigits) * tiles;

  for (uint32_t shift = a_loBit; shift < a_hiBit; shift += BlockRadixBits) {
    const uint32_t bits = Math::min(BlockRadixBits, a_hiBit - shift);
    const uint32_t mask = (1U << bits) - 1U;

    TransformDetail::launchBlocks<BlockRadixThreads>(
      tiles, BlockRadixPass<Key, Radix>{from, to, a_radix, a_count, tiles, shift, mask, counts, false});

    (void)exclusiveScan(counts, BlockRadixDigits * tiles, scan);

    TransformDetail::launchBlocks<BlockRadixThreads>(
      tiles, BlockRadixPass<Key, Radix>{from, to, a_radix, a_count, tiles, shift, mask, counts, true});

    Key* const sorted = to;

    to   = const_cast<Key*>(from);
    from = sorted;
  }
#else
  const uint32_t chunks = (a_count + RadixChunk - 1U) / RadixChunk;

  uint32_t* scan = counts + std::size_t(RadixDigits) * chunks;

  for (uint32_t shift = a_loBit; shift < a_hiBit; shift += RadixBits) {
    const uint32_t bits = Math::min(RadixBits, a_hiBit - shift);
    const uint32_t mask = (1U << bits) - 1U;

    parallelFor(chunks, RadixCount<Key, Radix>{from, a_radix, a_count, chunks, shift, mask, counts});

    (void)exclusiveScan(counts, RadixDigits * chunks, scan);

    parallelFor(chunks, RadixMove<Key, Radix>{from, to, a_radix, a_count, chunks, shift, mask, counts});

    Key* const sorted = to;

    to   = const_cast<Key*>(from);
    from = sorted;
  }
#endif

  if (from != a_keys) {
    parallelFor(a_count, CopyKeys<Key>{from, a_keys});
  }
}

} // namespace AlgorithmsDetail

} // namespace GPU

} // namespace EBGeometry

#endif
