// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// Every particle's neighbors within a cutoff, with PointCloudHashGrid::forEachWithin(): first a density summed over
// them with no list at all, then the neighbors gathered into lists, in two passes. The particles crowd into a corner
// of their box, so some have many neighbors and some none. See README.md.

#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <vector>

#include <EBGeometry.hpp>

// Floating-point precision. Overridable from CMake (-DEBGEOMETRY_PRECISION=float).
#ifndef EBGEOMETRY_PRECISION
#define EBGEOMETRY_PRECISION double
#endif

using T    = EBGEOMETRY_PRECISION;
using Vec3 = EBGeometry::Vec3T<T>;
using Grid = EBGeometry::PointCloudHashGrid<T>;
using Hit  = EBGeometry::PointCloud::Hit<T>;

constexpr uint32_t numParticles = 50000;
constexpr T        cutoff       = T(0.012);

namespace {

// ── The queries ──────────────────────────────────────────────────────────────────────────────────────
//
// forEachWithin(i, cutoff, visit) calls visit once for every other particle within the cutoff of particle i, with
// its index and squared distance, and stores nothing itself. Trivially copyable structs with an
// EBGEOMETRY_HOST_DEVICE call operator run on either side (lambdas reach kernels only with nvcc's --extended-lambda).

// A smoothed density: each neighbor adds a weight that falls to zero at the cutoff, and the particle itself adds 1.
// The sum lives in the thread's own variable, so this needs no list and no atomics.
struct Density
{
  Grid grid;

  EBGEOMETRY_HOST_DEVICE
  T
  operator()(const uint32_t& i) const noexcept
  {
    T rho = T(1);

    grid.forEachWithin(i, cutoff, [&rho](const Hit& a_hit) {
      const T w = T(1) - a_hit.distanceSquared / (cutoff * cutoff);

      rho += w * w * w;
    });

    return rho;
  }
};

// Lists, for a code that uses the neighbors several times. Their lengths are known only after counting, so they are
// built in two passes over the same query: CountWithin writes each particle's count, an exclusive scan of the counts
// gives where each particle's list starts, and FillWithin writes the lists there.
struct CountWithin
{
  Grid      grid;
  uint32_t* count;

  EBGEOMETRY_HOST_DEVICE
  void
  operator()(const std::size_t i) const noexcept
  {
    uint32_t c = 0;

    grid.forEachWithin(uint32_t(i), cutoff, [&c](const Hit&) { c++; });

    count[i] = c;
  }
};

struct FillWithin
{
  Grid            grid;
  const uint32_t* start;
  uint32_t*       neighbors;

  EBGEOMETRY_HOST_DEVICE
  void
  operator()(const std::size_t i) const noexcept
  {
    uint32_t next = start[i];

    grid.forEachWithin(uint32_t(i), cutoff, [this, &next](const Hit& a_hit) { neighbors[next++] = a_hit.index; });
  }
};

// A number in [0, 1) from an index and a salt (splitmix64), for the positions.
T
uniform(const uint64_t i, const uint64_t salt) noexcept
{
  uint64_t h = i * 0x9E3779B97F4A7C15ULL + salt;

  h = (h ^ (h >> 30)) * 0xBF58476D1CE4E5B9ULL;
  h = (h ^ (h >> 27)) * 0x94D049BB133111EBULL;
  h = h ^ (h >> 31);

  return T(h >> 11) * T(1.0 / 9007199254740992.0);
}

} // namespace

int
main()
{
  if (EBGeometry::GPU::enabled && !EBGeometry::GPU::deviceAvailable()) {
    std::cout << "No GPU is visible, so the example does not run.\n";

    return 0;
  }

  // ── The particles and the grid ─────────────────────────────────────────────────────────────────────────
  //
  // Four in five particles crowd into a small corner of the unit cube, the rest spread over all of it. build() runs
  // where the pool's memory is (on the device in a CUDA or HIP build, the pool in GPU::memoryResource()). Cells of
  // the cutoff (a CellSize; larger only past the cell budget for this many points in this box) keep the search local
  // where the particles crowd; the default cells, sized by the box's average density, would each hold many of them.
  std::vector<Vec3> positions(numParticles);

  for (uint32_t i = 0; i < numParticles; i++) {
    const T side = (i % 5 == 0) ? T(1) : T(0.2);

    positions[i] = side * Vec3(uniform(i, 1), uniform(i, 2), uniform(i, 3));
  }

  EBGeometry::Pool gridPool(EBGeometry::GPU::memoryResource());

  const Grid grid = Grid::build(gridPool, positions, Grid::CellSize{cutoff});

  gridPool.freeze(); // a view of the grid is passed to kernels only from a pool that can no longer move

  const Grid view = grid.rebasedView(gridPool);

  std::cout << std::fixed << std::setprecision(4) << numParticles
            << " particles (backend: " << EBGeometry::GPU::backendName << "), cutoff " << cutoff << ", cells of "
            << grid.cellSize() << ".\n";

  // ── A density, with no list ───────────────────────────────────────────────────────────────────────────
  std::vector<uint32_t> indices(numParticles);

  for (uint32_t i = 0; i < numParticles; i++) {
    indices[i] = i;
  }

  std::vector<T> density(numParticles);

  EBGeometry::GPU::transform(Density{view}, indices, density);

  T lo  = density[0];
  T hi  = density[0];
  T sum = T(0);

  for (const T rho : density) {
    lo = (rho < lo) ? rho : lo;
    hi = (rho > hi) ? rho : hi;
    sum += rho;
  }

  std::cout << "Density: mean " << sum / T(numParticles) << ", from " << lo << " to " << hi << ".\n";

  // ── The neighbors as lists ────────────────────────────────────────────────────────────────────────────
  //
  // The counts and the scan's scratch go in one pool; the lists, whose length is known only after the scan, in a
  // pool of their own (a reservation can move a pool's block, and with it the counts).
  EBGeometry::Pool                listPool(EBGeometry::GPU::memoryResource());
  EBGeometry::PODVector<uint32_t> start;
  EBGeometry::PODVector<uint32_t> scratch;

  start.reserveSizedFrom(listPool, numParticles);
  scratch.reserveSizedFrom(listPool, EBGeometry::GPU::exclusiveScanScratchSize(numParticles));

  uint32_t* const startData = start.data(listPool.base());

  EBGeometry::GPU::parallelFor(numParticles, CountWithin{view, startData});

  const uint32_t total = EBGeometry::GPU::exclusiveScan(startData, numParticles, scratch.data(listPool.base()));

  EBGeometry::Pool                neighborPool(EBGeometry::GPU::memoryResource());
  EBGeometry::PODVector<uint32_t> neighbors;

  neighbors.reserveSizedFrom(neighborPool, total);

  EBGeometry::GPU::parallelFor(numParticles, FillWithin{view, startData, neighbors.data(neighborPool.base())});

  // Particle i's neighbors are now neighbors[start[i]] up to neighbors[start[i + 1]] (up to total for the last).
  std::cout << "Lists: " << T(total) / T(numParticles) << " neighbors per particle on average, " << total
            << " in all.\n";

  return 0;
}
