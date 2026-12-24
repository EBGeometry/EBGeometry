<!--
SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>

SPDX-License-Identifier: BSD-3-Clause
-->

<!-- Written by Scripts/run-performance.sh compare --record and checked by CI (Performance/CheckReceipt.cmake).
     Commit it with the pull request. Do not edit it, except to accept a yellow or red verdict: replace the
     "-" after "Accepted:" under that section's heading with the reason; git history records who did.
     See Docs/Sphinx/source/PerformanceTesting.rst. -->

# Performance receipt

<!-- BEGIN receipt host -->
<!--receipt
version: 3
side: host
verdict: yellow
base: dc796df5
base-fingerprint: 409c224f11af8ac50894aa074e281da3babf9b7c
head: 8122124d
head-fingerprint: 5e7d2058a0b8705fad20cedcfa39555934c992b1
cases: 324
rounds: 2
reps: 3
date: 2026-12-24
-->

## Host comparison: yellow

**Accepted:** The welded unions are accepted as noise from compiler code layout

`8122124d` against `dc796df5` (dc796df5a92c172811c842d1833555923fbe43ca), 2026-12-24.

**VERDICT: 2 minor regressions; look at them before accepting (see Flagged above)**

Performance comparison: 0 major, 2 minor, 5 faster, 0 differ, 0 lost, 324 cases

- base: dc796df5 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 8122124d (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `BVH/mesh-boxes/ray-nearest/float/host` | 261 ms | 261 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-any/float/host` | 139 ms | 140 ms | +0.5% | [+0.4%, +0.7%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/point-nearest/float/host` | 512 ms | 513 ms | +0.2% | [+0.2%, +0.3%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-nearest/double/host` | 284 ms | 269 ms | -5.3% | [-10.3%, +0.2%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-any/double/host` | 143 ms | 143 ms | +0.5% | [-0.0%, +1.0%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/point-nearest/double/host` | 560 ms | 560 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `BVHRefit/uniform/refit/float/host` | 40.7 ms | 40.9 ms | +0.5% | [-0.2%, +1.1%] | +0.0% | ~ |  |
| `BVHRefit/uniform/refit/double/host` | 75.0 ms | 74.9 ms | -0.2% | [-0.9%, +1.2%] | +0.0% | ~ |  |
| `BVHUnion/spheres/build/float/host` | 57.9 ms | 55.9 ms | -3.4% | [-7.2%, +0.8%] | +0.0% | ~ |  |
| `BVHUnion/spheres/query-random/float/host` | 51.2 ms | 51.2 ms | +0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `BVHUnion/spheres/build/double/host` | 64.3 ms | 64.7 ms | +0.6% | [+0.4%, +0.8%] | +0.0% | ~ |  |
| `BVHUnion/spheres/query-random/double/host` | 54.4 ms | 54.8 ms | +0.7% | [+0.1%, +1.4%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/build/float/host` | 60.1 ms | 60.6 ms | +0.7% | [+0.1%, +1.3%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/query-random/float/host` | 72.2 ms | 72.1 ms | -0.2% | [-0.4%, -0.0%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/build/double/host` | 72.4 ms | 72.5 ms | +0.1% | [-0.6%, +0.9%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/query-random/double/host` | 77.1 ms | 77.0 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/build/float/host` | 64.3 ms | 64.6 ms | +0.6% | [-0.2%, +1.4%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/query-random/float/host` | 101 ms | 99.1 ms | -1.6% | [-1.9%, -1.4%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/build/double/host` | 77.1 ms | 77.1 ms | +0.0% | [-1.1%, +1.2%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/query-random/double/host` | 107 ms | 107 ms | +0.1% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/build/float/host` | 63.6 ms | 64.0 ms | +0.6% | [+0.6%, +0.7%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/float/host` | 95.2 ms | 95.2 ms | +0.1% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/build/double/host` | 76.1 ms | 76.3 ms | +0.2% | [-0.3%, +0.8%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/double/host` | 111 ms | 100 ms | -9.5% | [-17.5%, +0.2%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/float/host` | 19.4 ms | 19.4 ms | +0.1% | [-0.3%, +2.0%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/float/host` | 39.7 ms | 40.3 ms | +1.4% | [-0.7%, +3.5%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/host` | 79.3 ms | 73.6 ms | -7.2% | [-15.4%, +2.6%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/double/host` | 19.7 ms | 19.8 ms | +0.8% | [+0.0%, +1.6%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/double/host` | 41.9 ms | 40.3 ms | -3.9% | [-4.7%, -3.0%] | +0.0% | faster |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/host` | 85.8 ms | 80.3 ms | -6.4% | [-12.3%, +0.3%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestSurface/float/host` | 140 ms | 138 ms | -0.9% | [-1.4%, -0.3%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/float/host` | 76.0 ms | 77.0 ms | +1.3% | [+0.3%, +2.4%] | +0.0% | ~ | surface/leaf 1.80x |
| `ClosestSurface/union/closestSurface/float/host` | 146 ms | 146 ms | +0.5% | [+0.2%, +0.8%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/float/host` | 76.5 ms | 76.8 ms | +0.4% | [+0.1%, +0.6%] | +0.0% | ~ | surface/leaf 1.91x |
| `ClosestSurface/cloud/closestSurface/double/host` | 158 ms | 158 ms | +0.2% | [+0.0%, +0.4%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/double/host` | 81.2 ms | 80.5 ms | -0.8% | [-2.4%, +0.8%] | +0.0% | ~ | surface/leaf 1.96x |
| `ClosestSurface/union/closestSurface/double/host` | 153 ms | 154 ms | +0.7% | [+0.1%, +1.2%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/double/host` | 81.3 ms | 81.0 ms | -0.4% | [-1.1%, +0.3%] | +0.0% | ~ | surface/leaf 1.90x |
| `ConnectedComponents/shells/build-coarse/float/host` | 145 ms | 144 ms | -0.7% | [-1.3%, +0.0%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/float/host` | 643 ms | 643 ms | +0.0% | [-0.4%, +0.5%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-coarse/double/host` | 148 ms | 148 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/double/host` | 667 ms | 658 ms | -1.2% | [-2.6%, +0.2%] | +0.0% | ~ |  |
| `Domain/particles/labels/float/host` | 13.5 ms | 13.5 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/float/host` | 6.65 ms | 6.66 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/float/host` | 1.31 ms | 1.34 ms | +1.7% | [+1.2%, +2.3%] | +0.0% | ~ |  |
| `Domain/particles/labels/double/host` | 13.9 ms | 13.9 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/double/host` | 7.17 ms | 7.19 ms | +0.3% | [-0.2%, +0.9%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/double/host` | 1.33 ms | 1.33 ms | +0.1% | [-1.9%, +2.1%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labels/float/host` | 38.4 ms | 38.7 ms | +0.9% | [-0.7%, +2.6%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/float/host` | 21.5 ms | 21.6 ms | +0.0% | [-0.8%, +0.9%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/float/host` | 559 µs | 553 µs | -1.1% | [-2.6%, +0.4%] | +0.0% | ~ | whole/own 70.01x |
| `DomainObject/partsOwn/labelAt/float/host` | 297 µs | 298 µs | +0.3% | [-2.4%, +3.0%] | +0.0% | ~ | whole/own 72.30x |
| `DomainObject/partsWhole/labels/double/host` | 39.6 ms | 39.6 ms | +0.0% | [-0.8%, +0.9%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/double/host` | 21.6 ms | 21.5 ms | -0.7% | [-1.4%, +0.0%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/double/host` | 576 µs | 581 µs | +0.9% | [+0.1%, +1.7%] | +0.0% | ~ | whole/own 68.18x |
| `DomainObject/partsOwn/labelAt/double/host` | 314 µs | 316 µs | +0.4% | [-0.6%, +1.5%] | +0.0% | ~ | whole/own 68.06x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/host` | 63.5 ms | 63.6 ms | +0.0% | [-0.6%, +0.7%] | +0.0% | ~ |  |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/host` | 59.3 ms | 59.3 ms | -0.1% | [-0.6%, +0.4%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/host` | 77.3 ms | 77.2 ms | -0.2% | [-1.3%, +0.8%] | +0.0% | ~ | grid/shuffled 0.82x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/host` | 68.1 ms | 68.6 ms | +0.7% | [-1.3%, +2.7%] | +0.0% | ~ |  |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/host` | 63.1 ms | 62.9 ms | -0.2% | [-0.3%, -0.2%] | +0.0% | ~ | grid/morton 1.09x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/host` | 87.8 ms | 87.4 ms | -0.5% | [-0.8%, -0.2%] | +0.0% | ~ | grid/shuffled 0.79x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/host` | 189 ms | 190 ms | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ |  |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/host` | 178 ms | 177 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/host` | 255 ms | 255 ms | -0.2% | [-0.7%, +0.3%] | +0.0% | ~ | grid/shuffled 0.74x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/host` | 199 ms | 201 ms | +0.9% | [+0.5%, +1.3%] | +0.0% | ~ |  |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/host` | 186 ms | 185 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ | grid/morton 1.08x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/host` | 283 ms | 286 ms | +0.8% | [+0.5%, +1.1%] | +0.0% | ~ | grid/shuffled 0.70x |
| `Fused/csg/signedDistance/float/host` | 4.49 ms | 4.48 ms | -0.3% | [-1.0%, +0.4%] | - | ~ | tape/fused 2.87x |
| `Fused/smooth/signedDistance/float/host` | 12.4 ms | 12.4 ms | -0.4% | [-1.2%, +0.3%] | - | ~ | tape/fused 2.03x |
| `Fused/chain16/signedDistance/float/host` | 972 µs | 971 µs | -0.1% | [-1.8%, +1.7%] | - | ~ | tape/fused 16.72x |
| `Fused/drilled-mesh/signedDistance/float/host` | 52.4 ms | 46.1 ms | -12.1% | [-21.7%, +0.3%] | +0.0% | ~ | tape/fused 1.00x (was 0.88x) |
| `Fused/drilled-mesh-tape/signedDistance/float/host` | 46.2 ms | 46.1 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `Fused/csg/signedDistance/double/host` | 4.57 ms | 4.54 ms | -0.7% | [-2.4%, +1.1%] | - | ~ | tape/fused 2.87x |
| `Fused/smooth/signedDistance/double/host` | 12.8 ms | 12.8 ms | +0.2% | [-0.4%, +0.8%] | - | ~ | tape/fused 2.03x |
| `Fused/chain16/signedDistance/double/host` | 3.90 ms | 3.87 ms | -0.7% | [-2.0%, +0.5%] | - | ~ | tape/fused 4.17x |
| `Fused/drilled-mesh/signedDistance/double/host` | 51.8 ms | 51.7 ms | -0.0% | [-0.1%, +0.1%] | +0.0% | ~ | tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/double/host` | 52.5 ms | 52.4 ms | -0.3% | [-1.4%, +0.8%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/build/float/host` | 83.6 ms | 82.9 ms | -0.9% | [-2.0%, +0.3%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/query-random/float/host` | 228 ms | 228 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/build/double/host` | 114 ms | 113 ms | -0.6% | [-0.8%, -0.5%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/query-random/double/host` | 258 ms | 260 ms | +0.6% | [-0.2%, +1.4%] | +0.0% | ~ |  |
| `TriMeshSDF/w8/build/float/host` | 71.1 ms | 71.2 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `TriMeshSDF/w8/query-random/float/host` | 212 ms | 213 ms | +0.3% | [-0.1%, +0.8%] | +0.0% | ~ |  |
| `MeshSDF/build/float/host` | 96.9 ms | 96.8 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `MeshSDF/refit/float/host` | 28.5 ms | 28.3 ms | -0.6% | [-1.1%, +0.0%] | - | ~ |  |
| `MeshSDF/query-random/float/host` | 752 ms | 750 ms | -0.2% | [-0.9%, +0.5%] | +0.0% | ~ |  |
| `MeshSDF/build/double/host` | 118 ms | 118 ms | +0.3% | [-0.0%, +0.6%] | +0.0% | ~ |  |
| `MeshSDF/refit/double/host` | 42.1 ms | 42.7 ms | +1.4% | [-0.2%, +3.0%] | - | ~ |  |
| `MeshSDF/query-random/double/host` | 839 ms | 837 ms | -0.2% | [-0.8%, +0.4%] | +0.0% | ~ |  |
| `MeshBuild/armadillo/build-morton/float/host` | - | - | - | - | - | new |  |
| `MeshBuild/armadillo/query-random-morton/float/host` | - | - | - | - | - | new |  |
| `MeshBuild/armadillo/build-morton/double/host` | - | - | - | - | - | new |  |
| `MeshBuild/armadillo/query-random-morton/double/host` | - | - | - | - | - | new |  |
| `MeshCSG/union-tape/firstHit/float/host` | 25.3 ms | 25.3 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.4 ms | 15.2 ms | -0.8% | [-1.4%, -0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 316 ms | 318 ms | +0.6% | [+0.5%, +0.8%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 229 ms | 230 ms | +0.3% | [+0.3%, +0.4%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.2 ms | 89.3 ms | +0.2% | [+0.0%, +0.3%] | +0.0% | ~ | tape/fused 3.56x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.9 ms | 80.7 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ | tape/fused 2.85x |
| `MeshCSG/union-tape/firstHit/double/host` | 27.5 ms | 32.4 ms | +17.7% | [-0.8%, +36.4%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 16.7 ms | 16.9 ms | +1.1% | [+0.2%, +1.9%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 355 ms | 352 ms | -0.7% | [-1.5%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 244 ms | 245 ms | +0.4% | [+0.2%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 96.2 ms | 95.6 ms | -0.6% | [-1.0%, -0.2%] | +0.0% | ~ | tape/fused 3.68x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.5 ms | 86.3 ms | -0.2% | [-0.2%, -0.1%] | +0.0% | ~ | tape/fused 2.84x |
| `MeshClosestPoint/tri/signedDistance/float/host` | 228 ms | 227 ms | -0.1% | [-0.2%, -0.1%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/closestPoint/float/host` | 230 ms | 232 ms | +0.5% | [+0.4%, +0.6%] | +0.0% | ~ | signedDistance/closestPoint 0.98x |
| `MeshClosestPoint/mesh/closestPoint/float/host` | 303 ms | 302 ms | -0.3% | [-0.4%, -0.2%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/gradient/float/host` | 231 ms | 232 ms | +0.2% | [-0.0%, +0.4%] | +0.0% | ~ | closestPoint/gradient 1.00x |
| `MeshClosestPoint/tri/signedDistance/double/host` | 258 ms | 259 ms | +0.5% | [-0.6%, +1.5%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/closestPoint/double/host` | 261 ms | 269 ms | +2.9% | [+0.4%, +5.4%] | +0.0% | ~ | signedDistance/closestPoint 0.96x |
| `MeshClosestPoint/mesh/closestPoint/double/host` | 336 ms | 334 ms | -0.6% | [-1.6%, +0.4%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/gradient/double/host` | 261 ms | 262 ms | +0.2% | [+0.0%, +0.4%] | +0.0% | ~ | closestPoint/gradient 1.03x |
| `MeshTape/mesh/firstHit/float/host` | 43.3 ms | 42.7 ms | -1.3% | [-1.4%, -1.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 43.3 ms | 42.8 ms | -1.2% | [-1.5%, -0.9%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 18.8 ms | 19.0 ms | +1.2% | [-0.5%, +2.9%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 74.9 ms | 74.3 ms | -0.7% | [-1.2%, -0.3%] | +0.0% | ~ | mesh/tape 0.57x |
| `MeshTape/tape/firstCrossing/float/host` | 46.0 ms | 45.5 ms | -1.1% | [-2.0%, -0.3%] | +0.0% | ~ | mesh/tape 0.94x |
| `MeshTape/tape/frame/float/host` | 24.2 ms | 24.2 ms | +0.1% | [-0.3%, +0.6%] | +0.0% | ~ | mesh/tape 0.78x |
| `MeshTape/view/firstHit/float/host` | 76.9 ms | 77.2 ms | +0.5% | [+0.3%, +0.7%] | +0.0% | ~ | mesh/view 0.55x |
| `MeshTape/view/frame/float/host` | 25.0 ms | 25.1 ms | +0.4% | [+0.2%, +0.7%] | +0.0% | ~ | mesh/view 0.76x |
| `MeshTape/mesh/firstHit/double/host` | 48.0 ms | 47.8 ms | -0.4% | [-1.3%, +0.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 47.5 ms | 47.7 ms | +0.4% | [+0.0%, +0.7%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 19.5 ms | 19.7 ms | +1.2% | [+0.4%, +1.9%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 80.5 ms | 80.1 ms | -0.6% | [-0.6%, -0.5%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/double/host` | 49.9 ms | 50.4 ms | +1.0% | [-0.4%, +2.3%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/double/host` | 26.1 ms | 26.0 ms | -0.5% | [-1.4%, +0.4%] | +0.0% | ~ | mesh/tape 0.76x |
| `MeshTape/view/firstHit/double/host` | 84.3 ms | 83.5 ms | -0.9% | [-1.1%, -0.7%] | +0.0% | ~ | mesh/view 0.57x |
| `MeshTape/view/frame/double/host` | 28.5 ms | 28.3 ms | -0.8% | [-1.9%, +0.3%] | +0.0% | ~ | mesh/view 0.70x |
| `PointCloudBVH/uniform/build/float/host` | 52.7 ms | 52.5 ms | -0.4% | [-1.5%, +0.6%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/float/host` | 142 ms | 142 ms | -0.1% | [-0.3%, +0.2%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/float/host` | 359 ms | 360 ms | +0.2% | [-0.3%, +0.7%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/float/host` | 80.1 ms | 80.2 ms | +0.1% | [-0.2%, +0.3%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/float/host` | 6.72 ms | 6.72 ms | +0.0% | [-0.1%, +0.2%] | - | ~ |  |
| `PointCloudBVH/uniform/build/double/host` | 61.7 ms | 55.4 ms | -10.3% | [-18.6%, -0.2%] | +0.0% | faster |  |
| `PointCloudBVH/uniform/all1nn/double/host` | 155 ms | 155 ms | -0.4% | [-0.6%, -0.2%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/double/host` | 392 ms | 391 ms | -0.3% | [-0.6%, +0.1%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/double/host` | 86.2 ms | 86.5 ms | +0.4% | [-0.6%, +1.4%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/double/host` | 7.02 ms | 6.93 ms | -1.3% | [-1.5%, -1.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/float/host` | 14.1 ms | 13.5 ms | -4.1% | [-7.9%, -0.1%] | +0.0% | faster |  |
| `PointCloudHashGrid/uniform/all1nn/float/host` | 118 ms | 117 ms | -0.6% | [-1.7%, +0.5%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/float/host` | 475 ms | 477 ms | +0.4% | [-0.2%, +0.9%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/float/host` | 142 ms | 142 ms | -0.3% | [-0.4%, -0.3%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/float/host` | 799 ms | 799 ms | -0.0% | [-0.1%, +0.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/double/host` | 15.1 ms | 15.1 ms | +0.4% | [-2.1%, +2.9%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/double/host` | 120 ms | 119 ms | -0.5% | [-0.7%, -0.4%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/double/host` | 489 ms | 489 ms | -0.0% | [-0.2%, +0.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/double/host` | 143 ms | 144 ms | +0.4% | [-0.4%, +1.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/double/host` | 794 ms | 795 ms | +0.2% | [+0.1%, +0.3%] | - | ~ |  |
| `PointCloudBVH/sphere/build/float/host` | 53.6 ms | 53.7 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/float/host` | 129 ms | 128 ms | -0.4% | [-0.7%, -0.1%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/float/host` | 265 ms | 266 ms | +0.2% | [-0.4%, +0.8%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/float/host` | 149 ms | 148 ms | -0.2% | [-0.5%, +0.0%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/float/host` | 134 ms | 134 ms | -0.0% | [-0.1%, +0.0%] | - | ~ |  |
| `PointCloudBVH/sphere/build/double/host` | 56.9 ms | 57.0 ms | +0.1% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/double/host` | 140 ms | 139 ms | -0.5% | [-1.4%, +0.4%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/double/host` | 298 ms | 297 ms | -0.3% | [-0.7%, +0.0%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/double/host` | 162 ms | 160 ms | -0.8% | [-2.2%, +0.6%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/double/host` | 148 ms | 147 ms | -0.4% | [-1.2%, +0.3%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/float/host` | 12.0 ms | 11.8 ms | -2.2% | [-5.2%, +0.8%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/float/host` | 119 ms | 114 ms | -4.5% | [-9.2%, +0.7%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/float/host` | 314 ms | 314 ms | -0.0% | [-0.4%, +0.3%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/float/host` | 154 ms | 153 ms | -0.1% | [-0.2%, +0.0%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/float/host` | 319 ms | 320 ms | +0.1% | [+0.1%, +0.2%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/double/host` | 13.5 ms | 13.7 ms | +1.5% | [-0.7%, +3.7%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/double/host` | 116 ms | 116 ms | -0.2% | [-0.5%, +0.1%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/double/host` | 346 ms | 348 ms | +0.5% | [+0.3%, +0.8%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/double/host` | 164 ms | 165 ms | +0.2% | [-0.0%, +0.4%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/double/host` | 310 ms | 309 ms | -0.2% | [-0.3%, -0.1%] | - | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/float/host` | 34.8 ms | 34.8 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/double/host` | 37.8 ms | 38.1 ms | +0.8% | [+0.0%, +1.5%] | +0.0% | ~ |  |
| `QueryOrder/random/mortonOrder/float/host` | 60.9 ms | 60.7 ms | -0.4% | [-0.7%, +0.0%] | - | ~ |  |
| `QueryOrder/armadillo/distance-arrived/float/host` | 222 ms | 222 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ |  |
| `QueryOrder/armadillo/distance-ordered/float/host` | 159 ms | 159 ms | -0.1% | [-0.2%, -0.0%] | +0.0% | ~ | arrived/ordered 1.40x |
| `QueryOrder/random/mortonOrder/double/host` | 62.2 ms | 73.7 ms | +18.6% | [-0.0%, +37.2%] | - | ~ |  |
| `QueryOrder/armadillo/distance-arrived/double/host` | 265 ms | 260 ms | -1.9% | [-4.1%, +0.3%] | +0.0% | ~ |  |
| `QueryOrder/armadillo/distance-ordered/double/host` | 170 ms | 169 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ | arrived/ordered 1.53x |
| `Ray/mesh/firstHit/float/host` | 43.3 ms | 43.0 ms | -0.6% | [-0.9%, -0.4%] | +0.0% | ~ | hand/api 1.02x (was 0.99x) |
| `Ray/mesh/firstHit-handrolled/float/host` | 43.0 ms | 44.0 ms | +2.4% | [-0.1%, +4.8%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 36.3 ms | 36.3 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 72.8 ms | 72.5 ms | -0.4% | [-1.3%, +0.4%] | +0.0% | ~ | triangles/polygons 0.59x |
| `Ray/mesh-polygons/intersects/float/host` | 60.0 ms | 59.4 ms | -1.1% | [-1.4%, -0.8%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 5.24 ms | 5.21 ms | -0.7% | [-1.1%, -0.3%] | - | ~ | tape/fused 1.45x |
| `Ray/csg-tape/firstHit/float/host` | 7.58 ms | 7.54 ms | -0.6% | [-0.9%, -0.3%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 47.7 ms | 47.6 ms | -0.2% | [-0.5%, +0.0%] | +0.0% | ~ | hand/api 1.00x |
| `Ray/mesh/firstHit-handrolled/double/host` | 46.9 ms | 47.4 ms | +1.2% | [+0.7%, +1.7%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 40.3 ms | 40.2 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 83.9 ms | 83.6 ms | -0.4% | [-6.5%, +6.1%] | +0.0% | ~ | triangles/polygons 0.57x |
| `Ray/mesh-polygons/intersects/double/host` | 66.7 ms | 66.9 ms | +0.3% | [-0.0%, +0.7%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.53 ms | 5.47 ms | -1.1% | [-1.9%, -0.4%] | - | ~ | tape/fused 1.45x |
| `Ray/csg-tape/firstHit/double/host` | 7.89 ms | 7.95 ms | +0.8% | [+0.4%, +1.2%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 17.6 ms | 17.3 ms | -1.6% | [-2.2%, -1.0%] | - | ~ | marched/traced 6.77x |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 116 ms | 117 ms | +1.2% | [+1.1%, +1.2%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 19.1 ms | 19.0 ms | -0.5% | [-1.0%, +0.1%] | +0.0% | ~ | marched/traced 7.78x |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 148 ms | 148 ms | -0.2% | [-0.2%, -0.2%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 32.4 ms | 32.3 ms | -0.4% | [-0.8%, +0.1%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 18.9 ms | 18.6 ms | -1.8% | [-2.7%, -1.0%] | - | ~ | marched/traced 6.74x |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 125 ms | 125 ms | -0.2% | [-0.2%, -0.2%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 19.9 ms | 20.1 ms | +1.2% | [+0.6%, +1.8%] | +0.0% | ~ | marched/traced 7.79x |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 155 ms | 157 ms | +1.1% | [+0.5%, +1.7%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 33.6 ms | 34.0 ms | +1.0% | [+0.9%, +1.1%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 42.9 ms | 43.0 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 43.3 ms | 43.0 ms | -0.6% | [-1.4%, +0.3%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.67 ms | 7.65 ms | -0.2% | [-0.7%, +0.3%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.18 ms | 6.15 ms | -0.5% | [-1.3%, +0.3%] | +0.0% | ~ | hit/crossing 1.24x |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 166 ms | 166 ms | +0.5% | [+0.2%, +0.8%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 145 ms | 146 ms | +1.0% | [+0.7%, +1.4%] | +0.0% | ~ | hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 74.3 ms | 68.5 ms | -7.9% | [-14.8%, +0.3%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 56.2 ms | 56.3 ms | +0.2% | [-0.1%, +0.4%] | +0.0% | ~ | hit/crossing 1.22x (was 1.32x) |
| `RayCrossing/mesh/firstHit/double/host` | 47.8 ms | 47.6 ms | -0.4% | [-0.5%, -0.2%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 47.6 ms | 47.7 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.88 ms | 7.94 ms | +0.7% | [+0.4%, +1.1%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.26 ms | 6.29 ms | +0.5% | [+0.2%, +0.7%] | +0.0% | ~ | hit/crossing 1.26x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 187 ms | 187 ms | -0.2% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 165 ms | 165 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 77.4 ms | 77.1 ms | -0.4% | [-1.6%, +0.8%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 64.1 ms | 63.9 ms | -0.4% | [-1.3%, +0.4%] | +0.0% | ~ | hit/crossing 1.21x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 9.66 ms | 9.63 ms | -0.3% | [-3.0%, +2.5%] | +0.0% | ~ | marched/traced 5.34x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 51.6 ms | 51.4 ms | -0.3% | [-0.4%, -0.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 6.43 ms | 6.44 ms | +0.2% | [-0.0%, +0.4%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 1.75 ms | 1.79 ms | +2.3% | [+0.6%, +4.0%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.75 ms | 6.80 ms | +0.8% | [-0.7%, +2.3%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 9.62 ms | 9.66 ms | +0.4% | [-0.1%, +0.9%] | +0.0% | ~ | marched/traced 6.24x |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 61.8 ms | 60.3 ms | -2.4% | [-5.4%, +0.8%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 6.59 ms | 6.60 ms | +0.1% | [-0.5%, +0.7%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 1.84 ms | 1.87 ms | +1.7% | [+1.5%, +2.0%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/double/host` | 6.97 ms | 7.01 ms | +0.6% | [-1.9%, +3.1%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 210 ms | 215 ms | +2.3% | [+1.6%, +3.0%] | +0.0% | ~ | marched/traced 1.52x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 328 ms | 327 ms | -0.3% | [-1.1%, +0.4%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 210 ms | 213 ms | +1.3% | [+0.7%, +1.9%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 222 ms | 221 ms | -0.4% | [-0.5%, -0.2%] | +0.0% | ~ | marched/traced 1.65x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 365 ms | 364 ms | -0.2% | [-0.7%, +0.3%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 220 ms | 219 ms | -0.1% | [-0.1%, -0.1%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.21 ms | 7.16 ms | -0.7% | [-1.5%, +0.0%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.9 ms | 11.9 ms | +0.1% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 272 ms | 272 ms | -0.2% | [-0.4%, -0.0%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/host` | 12.4 ms | 12.4 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 28.0 ms | 28.0 ms | +0.0% | [-0.4%, +0.4%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 19.9 ms | 20.0 ms | +1.0% | [+0.6%, +1.3%] | +0.0% | ~ | regions/hit 1.40x |
| `Regions/particles/region/double/host` | 7.75 ms | 7.74 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.5 ms | 12.2 ms | -2.2% | [-4.4%, +0.0%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 280 ms | 280 ms | -0.1% | [-1.2%, +1.0%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 12.9 ms | 13.0 ms | +1.0% | [-0.0%, +1.9%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 30.2 ms | 29.7 ms | -1.7% | [-3.5%, +0.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 21.0 ms | 21.0 ms | -0.4% | [-1.0%, +0.2%] | +0.0% | ~ | regions/hit 1.42x |
| `Render/csg/frame/float/host` | 12.9 ms | 13.3 ms | +2.8% | [+2.1%, +3.6%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.0 ms | 13.2 ms | +1.8% | [+1.5%, +2.0%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 19.1 ms | 19.3 ms | +1.2% | [-2.1%, +4.5%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.0 ms | 14.0 ms | +0.0% | [-0.9%, +0.9%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.8 ms | 13.8 ms | -0.3% | [-0.4%, -0.2%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.6 ms | 19.8 ms | +0.6% | [-0.4%, +1.6%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 68.0 ms | 68.2 ms | +0.2% | [+0.0%, +0.5%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 70.1 ms | 70.3 ms | +0.2% | [-0.2%, +0.7%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/build/float/host` | 55.8 ms | 56.0 ms | +0.3% | [-0.1%, +0.7%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/float/host` | 36.0 ms | 35.9 ms | -0.2% | [-1.2%, +0.7%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/float/host` | 91.7 ms | 91.6 ms | -0.2% | [-0.3%, +0.0%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/build/double/host` | 62.4 ms | 62.6 ms | +0.3% | [+0.2%, +0.3%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/double/host` | 41.0 ms | 41.0 ms | +0.2% | [-0.4%, +0.8%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/double/host` | 105 ms | 106 ms | +0.8% | [+0.5%, +1.1%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 78.6 ms | 73.0 ms | -7.1% | [-13.4%, +0.2%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 289 ms | 288 ms | -0.3% | [-0.6%, -0.1%] | +0.0% | ~ | tape/fused 1.00x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 291 ms | 290 ms | -0.3% | [-0.4%, -0.1%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 83.7 ms | 83.3 ms | -0.5% | [-1.4%, +0.3%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 338 ms | 337 ms | -0.2% | [-0.7%, +0.3%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 340 ms | 341 ms | +0.5% | [-0.4%, +1.3%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/float/host` | 165 ms | 165 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/double/host` | 190 ms | 189 ms | -0.4% | [-1.6%, +0.9%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 143 ms | 141 ms | -1.6% | [-2.0%, -1.1%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 89.6 ms | 89.7 ms | +0.2% | [-0.0%, +0.4%] | +0.0% | ~ | surface/leaf 1.57x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 130 ms | 130 ms | -0.2% | [-0.2%, -0.1%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 72.5 ms | 72.8 ms | +0.4% | [-0.1%, +0.8%] | +0.0% | ~ | surface/leaf 1.79x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 59.3 ms | 59.5 ms | +0.3% | [+0.1%, +0.6%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 31.9 ms | 32.2 ms | +1.1% | [+0.3%, +1.8%] | +0.0% | ~ | surface/hit 1.85x |
| `SurfaceParts/boxes/closestSurface/double/host` | 145 ms | 144 ms | -0.3% | [-0.3%, -0.3%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 97.4 ms | 90.6 ms | -6.9% | [-12.7%, -0.3%] | +0.0% | faster | surface/leaf 1.59x (was 1.48x) |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 143 ms | 143 ms | -0.3% | [-1.0%, +0.3%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 80.4 ms | 80.2 ms | -0.3% | [-0.9%, +0.3%] | +0.0% | ~ | surface/leaf 1.78x |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 65.5 ms | 65.7 ms | +0.4% | [+0.2%, +0.7%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 35.6 ms | 36.1 ms | +1.2% | [+0.2%, +2.2%] | +0.0% | ~ | surface/hit 1.82x |
| `Tape/csg/signedDistance/float/host` | 13.0 ms | 12.9 ms | -0.6% | [-1.0%, -0.3%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/float/host` | 4.58 ms | 4.57 ms | -0.2% | [-1.6%, +1.2%] | - | ~ |  |
| `Tape/smooth/signedDistance/float/host` | 24.8 ms | 25.0 ms | +1.1% | [-0.1%, +2.3%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/float/host` | 39.9 ms | 39.7 ms | -0.6% | [-0.8%, -0.4%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/float/host` | 1.75 ms | 1.74 ms | -0.9% | [-1.8%, +0.1%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/float/host` | 136 µs | 139 µs | +1.6% | [-0.6%, +3.9%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/float/host` | 29.8 ms | 29.8 ms | -0.2% | [-0.7%, +0.3%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/float/host` | 5.68 ms | 5.67 ms | -0.2% | [-0.4%, -0.1%] | - | ~ |  |
| `Tape/chain16/signedDistance/float/host` | 16.2 ms | 16.2 ms | +0.3% | [-0.3%, +1.0%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/float/host` | 4.66 ms | 4.64 ms | -0.4% | [-0.8%, +0.0%] | - | ~ |  |
| `Tape/csg/signedDistance/double/host` | 13.0 ms | 13.0 ms | +0.4% | [-1.0%, +1.7%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/double/host` | 4.60 ms | 4.62 ms | +0.3% | [-0.2%, +0.9%] | - | ~ |  |
| `Tape/smooth/signedDistance/double/host` | 26.2 ms | 26.0 ms | -0.5% | [-0.6%, -0.4%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/double/host` | 41.5 ms | 41.4 ms | -0.2% | [-0.4%, -0.0%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/double/host` | 1.78 ms | 1.76 ms | -1.0% | [-1.3%, -0.7%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/double/host` | 281 µs | 286 µs | +1.9% | [-3.3%, +7.4%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/double/host` | 29.7 ms | 29.7 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/double/host` | 7.75 ms | 7.73 ms | -0.3% | [-0.9%, +0.4%] | - | ~ |  |
| `Tape/chain16/signedDistance/double/host` | 16.1 ms | 16.1 ms | -0.2% | [-0.8%, +0.5%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/double/host` | 7.74 ms | 7.67 ms | -0.9% | [-2.3%, +0.5%] | - | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/host` | 41.8 ms | 41.7 ms | -0.2% | [-0.4%, -0.1%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/host` | 200 ms | 199 ms | -0.4% | [-0.5%, -0.2%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/host` | 42.2 ms | 42.3 ms | +0.2% | [+0.1%, +0.2%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/host` | 217 ms | 218 ms | +0.4% | [+0.1%, +0.7%] | +0.0% | ~ |  |
| `Weld/particles/region/float/host` | 7.78 ms | 7.68 ms | -1.2% | [-1.9%, -0.6%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.0 ms | 12.1 ms | +0.9% | [-0.2%, +2.0%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 435 µs | 411 µs | -5.6% | [-7.2%, -4.0%] | +0.0% | faster |  |
| `Weld/blocks/closestSurface/float/host` | 914 µs | 912 µs | -0.2% | [-2.3%, +1.9%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.84 ms | 3.83 ms | -0.1% | [-2.4%, +2.3%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.24 ms | 8.25 ms | +0.1% | [-2.1%, +2.3%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.0 ms | 13.0 ms | +0.2% | [-1.6%, +2.0%] | +0.0% | ~ |  |
| `Weld/blocks/region/double/host` | 421 µs | 419 µs | -0.5% | [-2.6%, +1.6%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 963 µs | 953 µs | -1.0% | [-1.3%, -0.7%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.14 ms | 4.16 ms | +0.4% | [-1.4%, +2.4%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/host` | 5.76 ms | 5.76 ms | +0.0% | [-2.0%, +2.1%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/host` | 2.04 ms | 2.04 ms | +0.2% | [-1.6%, +2.0%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/host` | 3.95 ms | 3.94 ms | -0.2% | [-1.5%, +1.1%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/host` | 1.28 ms | 1.32 ms | +3.5% | [+1.5%, +4.4%] | - | minor |  |
| `WeldedUnion/blocks-bvh/firstHit/float/host` | 7.71 ms | 7.65 ms | -0.8% | [-2.7%, +1.2%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/host` | 5.93 ms | 6.03 ms | +1.6% | [+1.5%, +1.7%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/host` | 2.19 ms | 2.26 ms | +3.1% | [+1.9%, +3.7%] | +0.0% | minor |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/host` | 4.04 ms | 4.10 ms | +1.4% | [+0.7%, +2.1%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/host` | 1.37 ms | 1.37 ms | -0.3% | [-0.8%, +0.3%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/double/host` | 8.87 ms | 8.79 ms | -0.9% | [-2.2%, +0.4%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1005.5 s → 987.1 s (-1.8%), the largest peak 1672 MB → 1672 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 10.1 s | 9.7 s | -3.8% | 640 MB | 642 MB | +0.3% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | -0.2% | 533 MB | 566 MB | +6.2% | ~ |
| `BVHUnion` | 20.1 s | 19.4 s | -3.5% | 975 MB | 977 MB | +0.2% | ~ |
| `BVHUnionMixed` | 8.0 s | 7.9 s | -1.7% | 597 MB | 599 MB | +0.4% | ~ |
| `ClosestPrimitive` | 39.9 s | 38.8 s | -2.8% | 1516 MB | 1519 MB | +0.1% | ~ |
| `ClosestSurface` | 33.2 s | 32.3 s | -2.7% | 1325 MB | 1328 MB | +0.2% | ~ |
| `ConnectedComponents` | 18.6 s | 17.9 s | -3.5% | 969 MB | 971 MB | +0.2% | ~ |
| `Domain` | 21.9 s | 20.7 s | -5.6% | 1109 MB | 1114 MB | +0.5% | ~ |
| `DomainObject` | 19.4 s | 18.6 s | -3.8% | 1003 MB | 1014 MB | +1.0% | ~ |
| `EBGrid` | 15.1 s | 14.7 s | -2.7% | 830 MB | 832 MB | +0.2% | ~ |
| `Fused` | 28.6 s | 27.7 s | -3.3% | 1340 MB | 1342 MB | +0.1% | ~ |
| `LaunchTuning` | 45.3 s | 43.4 s | -4.1% | 1333 MB | 1336 MB | +0.2% | ~ |
| `Mesh` | 16.5 s | 16.4 s | -0.4% | 834 MB | 835 MB | +0.1% | ~ |
| `MeshBuild` | - | 8.8 s | | - | 585 MB | | new |
| `MeshCSG` | 47.2 s | 46.1 s | -2.3% | 1393 MB | 1398 MB | +0.3% | ~ |
| `MeshClosestPoint` | 14.7 s | 14.5 s | -1.9% | 832 MB | 833 MB | +0.1% | ~ |
| `MeshIngest` | 7.4 s | 7.3 s | -1.4% | 587 MB | 587 MB | +0.1% | ~ |
| `MeshReconcile` | 7.3 s | 7.0 s | -4.1% | 589 MB | 590 MB | +0.1% | ~ |
| `MeshTape` | 48.6 s | 48.3 s | -0.5% | 1428 MB | 1429 MB | +0.1% | ~ |
| `PointCloud` | 7.8 s | 7.5 s | -3.9% | 586 MB | 586 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 4.0 s | 3.9 s | -1.7% | 496 MB | 497 MB | +0.2% | ~ |
| `PointCloudHashGridBuild` | 3.5 s | 3.4 s | -1.3% | 474 MB | 474 MB | +0.1% | ~ |
| `Profiles` | 4.9 s | 4.8 s | -2.5% | 525 MB | 558 MB | +6.2% | ~ |
| `QueryOrder` | 11.7 s | 11.5 s | -1.9% | 758 MB | 762 MB | +0.5% | ~ |
| `Ray` | 43.0 s | 42.5 s | -1.2% | 1362 MB | 1368 MB | +0.5% | ~ |
| `RayCSG` | 39.0 s | 38.2 s | -2.1% | 1262 MB | 1260 MB | -0.1% | ~ |
| `RayCrossing` | 54.7 s | 53.5 s | -2.3% | 1649 MB | 1650 MB | +0.1% | ~ |
| `RayParticles` | 57.7 s | 56.7 s | -1.9% | 1620 MB | 1624 MB | +0.3% | ~ |
| `RayShell` | 44.9 s | 43.9 s | -2.2% | 1319 MB | 1320 MB | +0.1% | ~ |
| `Regions` | 35.9 s | 36.0 s | +0.3% | 1285 MB | 1286 MB | +0.0% | ~ |
| `Render` | 42.9 s | 43.1 s | +0.6% | 1318 MB | 1320 MB | +0.1% | ~ |
| `RenderSection` | 35.5 s | 35.2 s | -0.8% | 1285 MB | 1285 MB | -0.0% | ~ |
| `ShapeFamilies` | 8.7 s | 8.6 s | -1.3% | 584 MB | 584 MB | +0.0% | ~ |
| `Shapes` | 8.8 s | 8.7 s | -1.9% | 585 MB | 586 MB | +0.1% | ~ |
| `SphereCloudBVH` | 5.1 s | 4.9 s | -3.0% | 581 MB | 582 MB | +0.1% | ~ |
| `SphereCloudRays` | 33.6 s | 33.6 s | -0.1% | 1293 MB | 1293 MB | -0.0% | ~ |
| `SphereContacts` | 4.5 s | 4.4 s | -1.9% | 515 MB | 515 MB | +0.1% | ~ |
| `SurfaceParts` | 49.4 s | 48.5 s | -1.9% | 1672 MB | 1672 MB | +0.0% | ~ |
| `Tape` | 20.4 s | 20.1 s | -1.6% | 1069 MB | 1076 MB | +0.6% | ~ |
| `TapeBVHUnion` | 18.2 s | 18.4 s | +0.9% | 938 MB | 945 MB | +0.7% | ~ |
| `Weld` | 33.2 s | 33.0 s | -0.8% | 1287 MB | 1288 MB | +0.0% | ~ |
| `WeldedUnion` | 31.5 s | 31.5 s | +0.1% | 1285 MB | 1292 MB | +0.5% | ~ |
| **all, in both** | 1005.5 s | 987.1 s | -1.8% | 1672 MB | 1672 MB | +0.0% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (4 cases): BVHRefit/uniform/refit/double/host, ClosestPrimitive/csg/closestPrimitive/float/host, WeldedUnion/blocks-fused-gaps/signedDistance/float/host, WeldedUnion/blocks-bvh-random/signedDistance/double/host

These probes compiled to the same code on both sides and were not run (66 cases): MeshIngest (8), MeshReconcile (4), PointCloudHashGridBuild (2), Profiles (8), ShapeFamilies (24), Shapes (20)

The probes differ between the sides (each side ran its own): Performance/MeshBuild/main.cpp

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: dc796df5
base-fingerprint: 409c224f11af8ac50894aa074e281da3babf9b7c
head: 8122124d
head-fingerprint: 5e7d2058a0b8705fad20cedcfa39555934c992b1
cases: 416
rounds: 2
reps: 3
date: 2026-12-24
-->

## Device comparison (CUDA): green

**Accepted:** -

`8122124d` against `dc796df5` (dc796df5a92c172811c842d1833555923fbe43ca), 2026-12-24.

**VERDICT: no regression (0 major, 0 minor across 416 cases)**

Performance comparison: 0 major, 0 minor, 7 faster, 0 differ, 0 lost, 416 cases

- base: dc796df5 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 8122124d (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `BVH/mesh-boxes/ray-nearest-morton/float/hostdevice` | 1.48 ms | 1.47 ms | -0.8% | [-1.5%, -0.1%] | - | ~ | device 12.2x faster than the host |
| `BVH/mesh-boxes/ray-nearest-random/float/hostdevice` | 3.27 ms | 3.26 ms | -0.1% | [-0.5%, +0.2%] | - | ~ | device 8.3x faster than the host |
| `BVH/mesh-boxes/ray-any-morton/float/hostdevice` | 924 µs | 916 µs | -0.8% | [-2.4%, +0.7%] | - | ~ | device 10.9x faster than the host |
| `BVH/mesh-boxes/ray-any-random/float/hostdevice` | 2.05 ms | 2.03 ms | -0.9% | [-1.6%, -0.2%] | - | ~ | device 6.7x faster than the host |
| `BVH/mesh-boxes/point-nearest-morton/float/hostdevice` | 6.24 ms | 6.18 ms | -1.1% | [-3.8%, +1.8%] | - | ~ | device 7.2x faster than the host |
| `BVH/mesh-boxes/point-nearest-random/float/hostdevice` | 11.9 ms | 11.9 ms | -0.6% | [-2.2%, +1.0%] | - | ~ | device 5.3x faster than the host |
| `BVH/mesh-boxes/ray-nearest-morton/double/hostdevice` | 26.7 ms | 26.6 ms | -0.3% | [-1.5%, +0.9%] | - | ~ | device 0.6x faster than the host |
| `BVH/mesh-boxes/ray-nearest-random/double/hostdevice` | 45.5 ms | 45.5 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 0.6x faster than the host |
| `BVH/mesh-boxes/ray-any-morton/double/hostdevice` | 16.1 ms | 16.2 ms | +0.7% | [+0.4%, +1.0%] | - | ~ | device 0.6x faster than the host |
| `BVH/mesh-boxes/ray-any-random/double/hostdevice` | 37.8 ms | 37.9 ms | +0.3% | [-0.1%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `BVH/mesh-boxes/point-nearest-morton/double/hostdevice` | 61.7 ms | 61.3 ms | -0.7% | [-1.7%, +0.3%] | - | ~ | device 0.7x faster than the host |
| `BVH/mesh-boxes/point-nearest-random/double/hostdevice` | 109 ms | 109 ms | -0.3% | [-3.5%, +3.1%] | - | ~ | device 0.6x faster than the host |
| `BVHRefit/uniform/refit/float/hostdevice` | 8.18 ms | 6.99 ms | -14.5% | [-15.6%, -13.4%] | +0.0% | faster | device 5.7x faster than the host (was 4.9x) |
| `BVHRefit/uniform/refit/double/hostdevice` | 9.82 ms | 8.70 ms | -11.4% | [-12.1%, -10.6%] | +0.0% | faster | device 9.2x faster than the host (was 8.1x) |
| `BVHUnion/spheres/query-morton/float/hostdevice` | 386 µs | 388 µs | +0.5% | [-0.0%, +1.0%] | - | ~ | device 15.1x faster than the host |
| `BVHUnion/spheres/query-random/float/hostdevice` | 844 µs | 844 µs | -0.1% | [-0.2%, +0.1%] | - | ~ | device 10.0x faster than the host |
| `BVHUnion/spheres/query-morton/double/hostdevice` | 4.51 ms | 4.52 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 1.3x faster than the host |
| `BVHUnion/spheres/query-random/double/hostdevice` | 4.67 ms | 4.67 ms | -0.2% | [-0.6%, +0.3%] | - | ~ | device 1.9x faster than the host |
| `BVHUnion/capsules-diagonal/query-morton/float/hostdevice` | 580 µs | 583 µs | +0.5% | [+0.0%, +0.9%] | - | ~ | device 13.0x faster than the host |
| `BVHUnion/capsules-diagonal/query-random/float/hostdevice` | 1.38 ms | 1.38 ms | +0.2% | [-0.2%, +0.7%] | - | ~ | device 8.2x faster than the host |
| `BVHUnion/capsules-diagonal/query-morton/double/hostdevice` | 6.77 ms | 6.77 ms | -0.1% | [-0.3%, +0.2%] | - | ~ | device 1.1x faster than the host |
| `BVHUnion/capsules-diagonal/query-random/double/hostdevice` | 7.01 ms | 7.01 ms | +0.0% | [-0.2%, +0.3%] | - | ~ | device 1.7x faster than the host |
| `BVHUnion/cylinders-random/query-morton/float/hostdevice` | 901 µs | 896 µs | -0.5% | [-0.7%, -0.4%] | - | ~ | device 14.4x faster than the host |
| `BVHUnion/cylinders-random/query-random/float/hostdevice` | 2.23 ms | 2.23 ms | -0.1% | [-0.2%, -0.1%] | - | ~ | device 8.0x faster than the host |
| `BVHUnion/cylinders-random/query-morton/double/hostdevice` | 9.45 ms | 9.48 ms | +0.3% | [-0.0%, +0.6%] | - | ~ | device 1.4x faster than the host |
| `BVHUnion/cylinders-random/query-random/double/hostdevice` | 10.1 ms | 10.1 ms | -0.2% | [-0.6%, +0.2%] | - | ~ | device 1.8x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-morton/float/hostdevice` | 844 µs | 843 µs | -0.2% | [-0.4%, +0.1%] | - | ~ | device 13.6x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/float/hostdevice` | 2.05 ms | 2.05 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 8.0x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-morton/double/hostdevice` | 9.09 ms | 9.07 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 1.3x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/double/hostdevice` | 9.80 ms | 9.82 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 1.7x faster than the host |
| `ClosestPrimitive/csg/closestPrimitive/float/hostdevice` | 360 µs | 361 µs | +0.4% | [-0.1%, +0.8%] | - | ~ | device 10.0x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/float/hostdevice` | 1.51 ms | 1.51 ms | -0.1% | [-0.2%, -0.1%] | - | ~ | device 5.4x faster than the host (was 5.2x) |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/hostdevice` | 59.0 ms | 59.0 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 3.5x faster than the host (was 3.3x) |
| `ClosestPrimitive/csg/closestPrimitive/double/hostdevice` | 1.31 ms | 1.31 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 2.9x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/double/hostdevice` | 5.44 ms | 5.44 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.5x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/hostdevice` | 518 ms | 515 ms | -0.6% | [-2.5%, +1.4%] | - | ~ | device 0.4x faster than the host |
| `ClosestSurface/cloud/closestSurface/float/hostdevice` | 19.9 ms | 19.9 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 3.5x faster than the host |
| `ClosestSurface/cloud/closestLeaf/float/hostdevice` | 8.36 ms | 8.36 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 5.4x faster than the host; surface/leaf 2.39x |
| `ClosestSurface/union/closestSurface/float/hostdevice` | 15.6 ms | 15.6 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 9.5x faster than the host (was 8.1x) |
| `ClosestSurface/union/closestLeaf/float/hostdevice` | 6.19 ms | 6.19 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 10.0x faster than the host; surface/leaf 2.53x |
| `ClosestSurface/cloud/closestSurface/double/hostdevice` | 147 ms | 145 ms | -1.6% | [-2.8%, -0.4%] | - | ~ | device 0.5x faster than the host (was 0.6x) |
| `ClosestSurface/cloud/closestLeaf/double/hostdevice` | 60.0 ms | 60.0 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 0.7x faster than the host; surface/leaf 2.41x |
| `ClosestSurface/union/closestSurface/double/hostdevice` | 72.0 ms | 71.7 ms | -0.4% | [-0.8%, +0.0%] | - | ~ | device 1.8x faster than the host |
| `ClosestSurface/union/closestLeaf/double/hostdevice` | 28.0 ms | 28.0 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 2.3x faster than the host; surface/leaf 2.56x |
| `Domain/particles/labels/float/hostdevice` | 4.01 ms | 4.02 ms | +0.2% | [-0.4%, +0.8%] | - | ~ | device 3.4x faster than the host |
| `Domain/particles/labelAt/float/hostdevice` | 2.76 ms | 2.76 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 2.5x faster than the host |
| `Domain/particles/surfaceGroups/float/hostdevice` | 116 µs | 113 µs | -2.5% | [-3.5%, -1.4%] | - | ~ | device 12.9x faster than the host |
| `Domain/particles/labels/double/hostdevice` | 7.17 ms | 7.29 ms | +1.8% | [+0.5%, +3.1%] | - | ~ | device 1.9x faster than the host |
| `Domain/particles/labelAt/double/hostdevice` | 3.22 ms | 3.22 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 2.2x faster than the host |
| `Domain/particles/surfaceGroups/double/hostdevice` | 121 µs | 116 µs | -3.8% | [-5.6%, -2.0%] | - | faster | device 12.8x faster than the host |
| `DomainObject/partsWhole/labels/float/hostdevice` | 12.3 ms | 12.3 ms | -0.2% | [-0.7%, +0.4%] | - | ~ | device 3.5x faster than the host (was 4.8x) |
| `DomainObject/partsWhole/labelAt/float/hostdevice` | 8.83 ms | 8.82 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 3.5x faster than the host (was 3.8x) |
| `DomainObject/partsOwn/labels/float/hostdevice` | 273 µs | 273 µs | -0.1% | [-0.9%, +0.6%] | - | ~ | device 3.5x faster than the host (was 3.3x); whole/own 45.03x |
| `DomainObject/partsOwn/labelAt/float/hostdevice` | 168 µs | 166 µs | -1.3% | [-1.9%, -0.7%] | - | ~ | device 2.2x faster than the host (was 2.1x); whole/own 53.13x |
| `DomainObject/partsWhole/labels/double/hostdevice` | 19.4 ms | 19.4 ms | -0.3% | [-0.6%, -0.1%] | - | ~ | device 2.3x faster than the host |
| `DomainObject/partsWhole/labelAt/double/hostdevice` | 10.5 ms | 10.5 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 2.2x faster than the host |
| `DomainObject/partsOwn/labels/double/hostdevice` | 404 µs | 407 µs | +0.6% | [-1.0%, +2.2%] | - | ~ | device 1.7x faster than the host (was 1.6x); whole/own 47.60x |
| `DomainObject/partsOwn/labelAt/double/hostdevice` | 225 µs | 225 µs | -0.1% | [-0.5%, +0.2%] | - | ~ | device 1.5x faster than the host (was 1.6x); whole/own 46.81x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/hostdevice` | 10.4 ms | 10.5 ms | +0.6% | [+0.1%, +1.1%] | +0.0% | ~ | device 9.9x faster than the host |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/hostdevice` | 10.3 ms | 10.3 ms | +0.6% | [-0.4%, +1.5%] | +0.0% | ~ | device 10.3x faster than the host (was 10.9x); grid/morton 1.02x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/hostdevice` | 17.3 ms | 17.6 ms | +1.7% | [+0.8%, +2.5%] | +0.0% | ~ | device 7.1x faster than the host; grid/shuffled 0.60x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/hostdevice` | 229 ms | 221 ms | -3.1% | [-3.9%, -2.3%] | +0.0% | faster | device 0.5x faster than the host |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/hostdevice` | 164 ms | 163 ms | -0.6% | [-2.3%, +1.6%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.35x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/hostdevice` | 291 ms | 290 ms | -0.5% | [-3.0%, +2.1%] | +0.0% | ~ | device 0.4x faster than the host; grid/shuffled 0.76x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/hostdevice` | 27.0 ms | 27.2 ms | +0.6% | [-0.5%, +1.7%] | +0.0% | ~ | device 4.0x faster than the host |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/hostdevice` | 29.2 ms | 29.2 ms | -0.0% | [-0.9%, +0.9%] | +0.0% | ~ | device 3.4x faster than the host; grid/morton 0.93x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/hostdevice` | 61.2 ms | 61.3 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ | device 2.4x faster than the host (was 2.9x); grid/shuffled 0.44x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/hostdevice` | 211 ms | 206 ms | -2.3% | [-3.5%, -1.1%] | +0.0% | ~ | device 0.5x faster than the host |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/hostdevice` | 158 ms | 159 ms | +1.0% | [-0.4%, +2.3%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.30x (was 1.34x) |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/hostdevice` | 250 ms | 248 ms | -0.7% | [-2.8%, +1.4%] | +0.0% | ~ | device 0.6x faster than the host; grid/shuffled 0.83x |
| `Fused/csg/signedDistance/float/hostdevice` | 48.1 µs | 48.0 µs | -0.1% | [-0.6%, +0.4%] | - | ~ | device 23.8x faster than the host (was 23.0x); tape/fused 4.78x |
| `Fused/smooth/signedDistance/float/hostdevice` | 49.7 µs | 49.9 µs | +0.5% | [+0.3%, +0.7%] | - | ~ | device 44.2x faster than the host; tape/fused 7.63x |
| `Fused/chain16/signedDistance/float/hostdevice` | 47.9 µs | 48.1 µs | +0.3% | [-0.3%, +0.9%] | - | ~ | device 9.0x faster than the host (was 9.3x); tape/fused 10.64x |
| `Fused/drilled-mesh/signedDistance/float/hostdevice` | 17.4 ms | 17.4 ms | +0.0% | [-0.4%, +0.4%] | - | ~ | device 6.7x faster than the host; tape/fused 1.79x |
| `Fused/drilled-mesh-tape/signedDistance/float/hostdevice` | 31.2 ms | 31.2 ms | -0.1% | [-0.3%, -0.0%] | - | ~ | device 3.8x faster than the host |
| `Fused/csg/signedDistance/double/hostdevice` | 810 µs | 810 µs | -0.0% | [-0.0%, -0.0%] | - | ~ | device 1.5x faster than the host; tape/fused 1.06x |
| `Fused/smooth/signedDistance/double/hostdevice` | 1.55 ms | 1.55 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.6x faster than the host; tape/fused 1.12x |
| `Fused/chain16/signedDistance/double/hostdevice` | 2.11 ms | 2.10 ms | -0.2% | [-0.4%, -0.0%] | - | ~ | device 0.6x faster than the host (was 0.6x); tape/fused 1.01x |
| `Fused/drilled-mesh/signedDistance/double/hostdevice` | 281 ms | 286 ms | +1.8% | [-0.9%, +4.7%] | - | ~ | device 0.4x faster than the host; tape/fused 0.99x |
| `Fused/drilled-mesh-tape/signedDistance/double/hostdevice` | 282 ms | 284 ms | +0.7% | [-1.5%, +2.9%] | - | ~ | device 0.4x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 8.21 ms | 8.28 ms | +0.8% | [+0.3%, +1.3%] | +0.0% | ~ | device 11.9x faster than the host (was 10.8x) |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 8.21 ms | 8.29 ms | +1.0% | [+0.0%, +1.9%] | +0.0% | ~ | device 10.6x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 8.25 ms | 8.24 ms | -0.1% | [-1.0%, +0.8%] | +0.0% | ~ | device 10.7x faster than the host (was 11.2x); default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 8.26 ms | 8.33 ms | +0.9% | [-0.2%, +1.9%] | +0.0% | ~ | device 10.6x faster than the host (was 11.6x); default/this 0.99x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 711 µs | 710 µs | -0.2% | [-0.4%, +0.1%] | +0.0% | ~ | device 3.6x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.84 ms | 1.84 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.39x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.08 ms | 1.08 ms | +0.1% | [-0.5%, +0.7%] | +0.0% | ~ | device 2.4x faster than the host; default/this 0.66x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 852 µs | 854 µs | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ | device 3.0x faster than the host; default/this 0.83x |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 726 µs | 731 µs | +0.7% | [+0.6%, +0.7%] | +0.0% | ~ | device 12.1x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 819 µs | 821 µs | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ | device 10.8x faster than the host; default/this 0.89x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 730 µs | 733 µs | +0.3% | [+0.2%, +0.5%] | +0.0% | ~ | device 12.1x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 722 µs | 719 µs | -0.5% | [-1.3%, +0.3%] | +0.0% | ~ | device 12.2x faster than the host; default/this 1.02x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 156 ms | 161 ms | +2.9% | [+0.6%, +5.3%] | +0.0% | ~ | device 0.6x faster than the host (was 0.6x) |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 159 ms | 163 ms | +2.5% | [+1.2%, +3.9%] | +0.0% | ~ | device 0.5x faster than the host; default/this 0.99x |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 162 ms | 162 ms | +0.3% | [-2.4%, +3.1%] | +0.0% | ~ | device 0.5x faster than the host; default/this 0.99x |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 159 ms | 162 ms | +1.3% | [-0.2%, +3.4%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.00x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.40 ms | 1.40 ms | +0.1% | [-0.3%, +0.6%] | +0.0% | ~ | device 1.9x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 2.81 ms | 2.81 ms | +0.1% | [-0.3%, +0.6%] | +0.0% | ~ | device 1.0x faster than the host; default/this 0.50x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.99 ms | 1.99 ms | -0.1% | [-0.6%, +0.5%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.70x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.60 ms | 1.60 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.88x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.23 ms | 7.24 ms | +0.1% | [-0.4%, +0.6%] | +0.0% | ~ | device 1.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.30 ms | 7.23 ms | -0.9% | [-1.4%, -0.4%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.25 ms | 7.23 ms | -0.2% | [-0.5%, +0.2%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.29 ms | 7.26 ms | -0.4% | [-0.8%, -0.1%] | +0.0% | ~ | device 1.2x faster than the host; default/this 1.00x |
| `TriMeshSDF/w4/query-morton/float/hostdevice` | 8.40 ms | 8.42 ms | +0.3% | [-0.8%, +1.3%] | - | ~ | device 11.2x faster than the host |
| `TriMeshSDF/w4/query-random/float/hostdevice` | 16.5 ms | 16.7 ms | +1.1% | [+1.0%, +1.3%] | - | ~ | device 7.1x faster than the host |
| `TriMeshSDF/w4/query-morton/double/hostdevice` | 169 ms | 165 ms | -2.3% | [-2.8%, -1.7%] | - | ~ | device 0.6x faster than the host |
| `TriMeshSDF/w4/query-random/double/hostdevice` | 289 ms | 286 ms | -0.9% | [-1.8%, -0.0%] | - | ~ | device 0.4x faster than the host |
| `MeshSDF/query-morton/float/hostdevice` | 24.5 ms | 24.3 ms | -0.7% | [-1.0%, -0.5%] | - | ~ | device 4.0x faster than the host |
| `MeshSDF/query-random/float/hostdevice` | 58.9 ms | 58.8 ms | -0.1% | [-0.4%, +0.1%] | - | ~ | device 2.5x faster than the host |
| `MeshSDF/query-morton/double/hostdevice` | 160 ms | 158 ms | -1.6% | [-3.1%, -0.2%] | - | ~ | device 0.6x faster than the host |
| `MeshSDF/query-random/double/hostdevice` | 242 ms | 243 ms | +0.3% | [-1.8%, +2.4%] | - | ~ | device 0.6x faster than the host |
| `MeshBuild/armadillo/build-morton/float/hostdevice` | - | - | - | - | - | new |  |
| `MeshBuild/armadillo/query-morton-morton/float/hostdevice` | - | - | - | - | - | new |  |
| `MeshBuild/armadillo/query-morton-random/float/hostdevice` | - | - | - | - | - | new |  |
| `MeshBuild/armadillo/build-morton/double/hostdevice` | - | - | - | - | - | new |  |
| `MeshBuild/armadillo/query-morton-morton/double/hostdevice` | - | - | - | - | - | new |  |
| `MeshBuild/armadillo/query-morton-random/double/hostdevice` | - | - | - | - | - | new |  |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.05 ms | 2.05 ms | -0.0% | [-0.6%, +0.6%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.44 ms | 3.43 ms | -0.5% | [-1.6%, +0.5%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.06 ms | 6.04 ms | -0.2% | [-0.7%, +0.2%] | - | ~ | device 3.9x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.4 ms | 64.0 ms | +0.9% | [+0.5%, +1.3%] | - | ~ | device 3.6x faster than the host (was 3.2x) |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 94.0 ms | 94.5 ms | +0.6% | [-1.0%, +2.3%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 235 ms | 240 ms | +2.1% | [+0.0%, +3.7%] | - | ~ | device 3.6x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 24.5 ms | 24.5 ms | +0.1% | [-0.5%, +0.8%] | - | ~ | device 2.0x faster than the host; tape/fused 2.61x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 26.9 ms | 26.4 ms | -1.8% | [-2.3%, -1.3%] | - | ~ | device 2.1x faster than the host; tape/fused 3.58x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 65.9 ms | 65.2 ms | -1.0% | [-1.3%, -0.8%] | - | ~ | device 3.8x faster than the host (was 4.2x); tape/fused 3.69x (was 3.57x) |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 20.7 ms | 20.0 ms | -3.7% | [-4.9%, -2.5%] | - | faster | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 38.6 ms | 38.3 ms | -0.8% | [-1.8%, +0.2%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 40.4 ms | 40.9 ms | +1.3% | [-2.3%, +5.0%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 529 ms | 523 ms | -1.2% | [-5.4%, +3.1%] | - | ~ | device 0.5x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 845 ms | 874 ms | +3.4% | [-0.0%, +6.9%] | - | ~ | device 0.3x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.98 s | 1.94 s | -2.0% | [-2.5%, -1.4%] | - | ~ | device 0.5x faster than the host (was 0.4x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 196 ms | 198 ms | +1.0% | [-0.6%, +2.7%] | - | ~ | device 0.2x faster than the host; tape/fused 2.64x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 308 ms | 305 ms | -1.1% | [-3.1%, +0.9%] | - | ~ | device 0.2x faster than the host; tape/fused 2.87x (was 2.74x) |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 540 ms | 548 ms | +1.5% | [-4.8%, +8.1%] | - | ~ | device 0.5x faster than the host; tape/fused 3.54x (was 3.66x) |
| `MeshClosestPoint/tri/closestPoint/float/hostdevice` | 12.2 ms | 11.9 ms | -1.9% | [-2.2%, -1.5%] | - | ~ | device 11.0x faster than the host (was 9.7x) |
| `MeshClosestPoint/mesh/closestPoint/float/hostdevice` | 59.3 ms | 59.2 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 2.5x faster than the host (was 2.9x) |
| `MeshClosestPoint/tri/closestPoint/double/hostdevice` | 258 ms | 263 ms | +1.7% | [+1.2%, +2.3%] | - | ~ | device 0.5x faster than the host |
| `MeshClosestPoint/mesh/closestPoint/double/hostdevice` | 239 ms | 242 ms | +1.1% | [+0.3%, +1.9%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.26 ms | 1.27 ms | +0.9% | [+0.7%, +1.0%] | - | ~ | device 8.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.27 ms | 1.27 ms | +0.0% | [-0.5%, +0.5%] | - | ~ | device 8.8x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.10 ms | 2.08 ms | -0.9% | [-1.9%, +0.1%] | - | ~ | device 5.5x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.50 ms | 3.49 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 5.6x faster than the host; mesh/tape 0.37x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.38 ms | 2.38 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.05 ms | 4.06 ms | +0.1% | [-0.4%, +0.7%] | - | ~ | device 3.7x faster than the host; mesh/tape 0.51x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.73 ms | 3.73 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 5.4x faster than the host; mesh/view 0.34x |
| `MeshTape/view/frame/float/hostdevice` | 5.33 ms | 5.33 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 3.1x faster than the host; mesh/view 0.39x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 27.9 ms | 28.0 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 28.0 ms | 28.0 ms | -0.1% | [-0.8%, +0.7%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.4 ms | 24.2 ms | -0.4% | [-0.9%, +0.0%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.3 ms | 40.2 ms | -0.1% | [-0.3%, +0.0%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.2 ms | 28.2 ms | +0.0% | [-0.2%, +0.3%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 31.0 ms | 30.9 ms | -0.2% | [-0.5%, +0.2%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.4 ms | 40.2 ms | -0.4% | [-0.7%, -0.1%] | - | ~ | device 0.5x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 33.6 ms | 33.9 ms | +0.9% | [-0.8%, +2.7%] | - | ~ | device 0.5x faster than the host; mesh/view 0.71x |
| `PointCloudBVH/uniform/closest-morton/float/hostdevice` | 676 µs | 677 µs | +0.2% | [-0.0%, +0.5%] | - | ~ | device 11.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/float/hostdevice` | 1.82 ms | 1.82 ms | -0.3% | [-1.0%, +0.5%] | - | ~ | device 5.7x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/float/hostdevice` | 992 µs | 996 µs | +0.4% | [+0.3%, +0.5%] | - | ~ | device 9.3x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/float/hostdevice` | 4.61 ms | 4.61 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 5.4x faster than the host (was 5.7x) |
| `PointCloudBVH/uniform/closest8-morton/float/hostdevice` | 2.96 ms | 2.97 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/uniform/closest-morton/double/hostdevice` | 7.07 ms | 7.08 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 1.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/double/hostdevice` | 7.81 ms | 7.78 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/double/hostdevice` | 13.3 ms | 13.3 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 0.8x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/double/hostdevice` | 20.9 ms | 20.9 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.3x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/double/hostdevice` | 11.9 ms | 11.9 ms | -0.2% | [-0.4%, -0.1%] | - | ~ | device 1.4x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/float/hostdevice` | 1.48 ms | 1.50 ms | +1.7% | [+0.1%, +3.3%] | - | ~ | device 6.3x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/float/hostdevice` | 3.86 ms | 3.89 ms | +0.7% | [-0.2%, +1.7%] | - | ~ | device 3.3x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/float/hostdevice` | 525 µs | 524 µs | -0.2% | [-0.4%, +0.1%] | - | ~ | device 15.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/float/hostdevice` | 4.54 ms | 4.52 ms | -0.3% | [-0.7%, +0.1%] | - | ~ | device 6.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/float/hostdevice` | 4.29 ms | 4.24 ms | -1.3% | [-3.9%, +1.3%] | - | ~ | device 5.3x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/double/hostdevice` | 8.01 ms | 8.12 ms | +1.4% | [+0.3%, +2.6%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/double/hostdevice` | 15.7 ms | 15.7 ms | +0.1% | [-0.8%, +1.1%] | - | ~ | device 0.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/double/hostdevice` | 4.01 ms | 4.03 ms | +0.5% | [+0.4%, +0.6%] | - | ~ | device 2.1x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/double/hostdevice` | 17.5 ms | 17.5 ms | -0.2% | [-0.7%, +0.2%] | - | ~ | device 1.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/double/hostdevice` | 14.7 ms | 14.8 ms | +0.9% | [-0.4%, +2.3%] | - | ~ | device 1.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/float/hostdevice` | 1.57 ms | 1.59 ms | +1.1% | [-0.1%, +2.4%] | - | ~ | device 10.4x faster than the host |
| `PointCloudBVH/sphere/closest-random/float/hostdevice` | 4.57 ms | 4.59 ms | +0.4% | [+0.2%, +0.5%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/float/hostdevice` | 833 µs | 832 µs | -0.1% | [-0.8%, +0.5%] | - | ~ | device 10.3x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/float/hostdevice` | 2.86 ms | 2.87 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 6.9x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/float/hostdevice` | 4.12 ms | 4.13 ms | +0.3% | [-0.3%, +0.9%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/double/hostdevice` | 16.5 ms | 16.5 ms | -0.2% | [-0.8%, +0.3%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/closest-random/double/hostdevice` | 21.0 ms | 21.0 ms | +0.2% | [-0.0%, +0.5%] | - | ~ | device 1.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/double/hostdevice` | 8.94 ms | 8.96 ms | +0.2% | [-0.0%, +0.4%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/double/hostdevice` | 14.6 ms | 14.6 ms | +0.0% | [-0.6%, +0.6%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/double/hostdevice` | 20.2 ms | 20.2 ms | +0.2% | [-1.0%, +1.5%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/float/hostdevice` | 2.74 ms | 2.75 ms | +0.3% | [-0.8%, +1.5%] | - | ~ | device 4.6x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/float/hostdevice` | 6.74 ms | 6.73 ms | -0.2% | [-0.3%, -0.0%] | - | ~ | device 2.3x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/float/hostdevice` | 1.38 ms | 1.38 ms | -0.4% | [-0.9%, +0.2%] | - | ~ | device 6.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/float/hostdevice` | 2.74 ms | 2.71 ms | -0.9% | [-1.2%, -0.6%] | - | ~ | device 7.9x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/float/hostdevice` | 6.38 ms | 6.35 ms | -0.4% | [-1.7%, +0.9%] | - | ~ | device 3.0x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/double/hostdevice` | 33.8 ms | 34.1 ms | +0.8% | [+0.1%, +1.5%] | - | ~ | device 0.4x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/double/hostdevice` | 68.5 ms | 68.5 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 0.2x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/double/hostdevice` | 18.4 ms | 18.5 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 0.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/double/hostdevice` | 20.8 ms | 20.8 ms | -0.0% | [-0.4%, +0.3%] | - | ~ | device 1.0x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/double/hostdevice` | 38.0 ms | 38.3 ms | +0.7% | [+0.2%, +1.2%] | - | ~ | device 0.5x faster than the host |
| `PointCloudBVHBuild/uniform/build/float/hostdevice` | 11.2 ms | 11.2 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ | device 4.1x faster than the host |
| `PointCloudBVHBuild/uniform/rebuild/float/hostdevice` | 7.85 ms | 7.85 ms | -0.0% | [-0.1%, +0.1%] | +0.0% | ~ | device 4.3x faster than the host |
| `PointCloudBVHBuild/uniform/build/double/hostdevice` | 11.3 ms | 11.3 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ | device 4.1x faster than the host |
| `PointCloudBVHBuild/uniform/rebuild/double/hostdevice` | 8.54 ms | 8.54 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ | device 4.4x faster than the host |
| `QueryOrder/random/mortonOrder/float/hostdevice` | 11.3 ms | 11.3 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 5.2x faster than the host |
| `QueryOrder/armadillo/distance-arrived/float/hostdevice` | 9.08 ms | 9.07 ms | -0.1% | [-0.1%, -0.0%] | +0.0% | ~ | device 5.0x faster than the host |
| `QueryOrder/armadillo/distance-ordered/float/hostdevice` | 7.29 ms | 7.33 ms | +0.5% | [-1.1%, +2.1%] | +0.0% | ~ | device 5.5x faster than the host; arrived/ordered 1.24x |
| `QueryOrder/random/mortonOrder/double/hostdevice` | 12.0 ms | 12.0 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 5.0x faster than the host |
| `QueryOrder/armadillo/distance-arrived/double/hostdevice` | 113 ms | 113 ms | +0.1% | [-0.9%, +1.1%] | +0.0% | ~ | device 0.4x faster than the host |
| `QueryOrder/armadillo/distance-ordered/double/hostdevice` | 79.7 ms | 79.0 ms | -0.9% | [-4.2%, +1.9%] | +0.0% | ~ | device 0.5x faster than the host; arrived/ordered 1.43x |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 669 µs | 666 µs | -0.5% | [-1.4%, +0.3%] | - | ~ | device 12.1x faster than the host; hand/api 0.92x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.27 ms | 1.27 ms | +0.4% | [-0.2%, +0.9%] | - | ~ | device 8.7x faster than the host; hand/api 0.93x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 610 µs | 614 µs | +0.7% | [+0.4%, +1.1%] | - | ~ | device 11.9x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.19 ms | 1.19 ms | -0.3% | [-0.7%, +0.1%] | - | ~ | device 8.4x faster than the host |
| `Ray/mesh/intersects-morton/float/hostdevice` | 576 µs | 569 µs | -1.1% | [-1.8%, -0.5%] | - | ~ | device 10.6x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.07 ms | 1.08 ms | +0.6% | [+0.4%, +0.8%] | - | ~ | device 7.7x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.17 ms | 1.17 ms | -0.1% | [-0.7%, +0.5%] | - | ~ | device 7.4x faster than the host; triangles/polygons 0.57x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.45 ms | 2.46 ms | +0.2% | [-0.3%, +0.7%] | - | ~ | device 5.4x faster than the host; triangles/polygons 0.52x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.04 ms | 1.04 ms | +0.5% | [-0.3%, +1.2%] | - | ~ | device 7.6x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.15 ms | 2.16 ms | +0.4% | [+0.1%, +0.8%] | - | ~ | device 5.7x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 613 µs | 612 µs | -0.1% | [-5.2%, +5.3%] | - | ~ | device 2.5x faster than the host; tape/fused 1.16x |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 695 µs | 663 µs | -4.6% | [-8.9%, +0.1%] | - | ~ | device 2.7x faster than the host (was 2.6x); tape/fused 1.33x (was 1.26x) |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 710 µs | 711 µs | +0.1% | [-0.2%, +0.4%] | - | ~ | device 3.5x faster than the host |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 879 µs | 880 µs | +0.1% | [-0.3%, +0.5%] | - | ~ | device 3.3x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 17.2 ms | 17.3 ms | +0.7% | [+0.4%, +0.9%] | - | ~ | device 0.5x faster than the host; hand/api 0.97x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 28.1 ms | 27.9 ms | -0.8% | [-1.2%, -0.5%] | - | ~ | device 0.4x faster than the host; hand/api 0.97x |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 16.7 ms | 16.8 ms | +0.3% | [-0.1%, +0.7%] | - | ~ | device 0.5x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 27.3 ms | 27.1 ms | -0.8% | [-1.2%, -0.5%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh/intersects-morton/double/hostdevice` | 14.6 ms | 14.6 ms | +0.1% | [-1.1%, +1.4%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 24.0 ms | 24.0 ms | +0.1% | [+0.1%, +0.1%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 15.2 ms | 15.2 ms | -0.5% | [-1.4%, +0.4%] | - | ~ | device 0.6x faster than the host; triangles/polygons 1.14x |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 22.5 ms | 22.5 ms | -0.1% | [-0.8%, +0.6%] | - | ~ | device 0.6x faster than the host; triangles/polygons 1.24x |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 13.2 ms | 13.2 ms | -0.2% | [-0.7%, +0.2%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 20.0 ms | 20.2 ms | +1.1% | [+0.8%, +1.3%] | - | ~ | device 0.6x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.25 ms | 1.24 ms | -0.9% | [-1.4%, -0.4%] | - | ~ | device 1.3x faster than the host; tape/fused 1.13x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.37 ms | 2.38 ms | +0.5% | [-0.3%, +1.2%] | - | ~ | device 0.8x faster than the host; tape/fused 1.06x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.41 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 1.9x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.51 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 1.2x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.54 ms | 2.54 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 2.9x faster than the host; marched/traced 3.54x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.99 ms | 2.99 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 2.7x faster than the host; marched/traced 4.64x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 9.01 ms | 9.01 ms | -0.1% | [-0.4%, +0.3%] | - | ~ | device 4.2x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.9 ms | 13.9 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 3.1x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.45 ms | 2.44 ms | -0.4% | [-0.5%, -0.3%] | - | ~ | device 2.6x faster than the host; marched/traced 12.19x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 6.02 ms | 6.01 ms | -0.1% | [-0.5%, +0.2%] | - | ~ | device 1.3x faster than the host; marched/traced 9.40x |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 29.8 ms | 29.7 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 2.3x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 56.6 ms | 56.5 ms | -0.2% | [-0.5%, +0.2%] | - | ~ | device 2.0x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.78 ms | 5.80 ms | +0.3% | [+0.1%, +0.6%] | - | ~ | device 1.5x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 9.79 ms | 9.79 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 6.17 ms | 6.17 ms | -0.0% | [-0.5%, +0.5%] | - | ~ | device 1.2x faster than the host (was 1.1x); marched/traced 25.91x |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.5 ms | 10.6 ms | +0.4% | [+0.1%, +0.8%] | - | ~ | device 0.7x faster than the host (was 0.7x); marched/traced 24.21x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 161 ms | 160 ms | -0.6% | [-4.6%, +3.6%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 256 ms | 256 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.79 ms | 4.77 ms | -0.4% | [-0.5%, -0.3%] | - | ~ | device 1.4x faster than the host (was 1.4x); marched/traced 23.04x |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.3 ms | 12.3 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 0.7x faster than the host; marched/traced 17.56x |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 111 ms | 110 ms | -1.2% | [-4.1%, +1.8%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 217 ms | 216 ms | -0.2% | [-1.5%, +1.1%] | - | ~ | device 0.5x faster than the host (was 0.6x) |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 16.9 ms | 16.8 ms | -0.6% | [-1.6%, +0.5%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 23.5 ms | 23.4 ms | -0.2% | [-0.9%, +0.5%] | - | ~ | device 0.6x faster than the host |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 660 µs | 665 µs | +0.7% | [+0.1%, +1.2%] | - | ~ | device 12.1x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.28 ms | 1.27 ms | -0.2% | [-0.9%, +0.4%] | - | ~ | device 8.7x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 662 µs | 657 µs | -0.8% | [-0.8%, -0.7%] | - | ~ | device 12.2x faster than the host; hit/crossing 1.01x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.27 ms | 1.26 ms | -0.5% | [-0.9%, -0.1%] | - | ~ | device 8.8x faster than the host; hit/crossing 1.01x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 738 µs | 736 µs | -0.3% | [-0.6%, -0.0%] | - | ~ | device 3.5x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 883 µs | 883 µs | +0.0% | [-0.4%, +0.4%] | - | ~ | device 3.4x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 598 µs | 597 µs | -0.2% | [-0.5%, +0.2%] | - | ~ | device 3.3x faster than the host; hit/crossing 1.23x |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 621 µs | 621 µs | +0.0% | [-0.4%, +0.5%] | - | ~ | device 3.8x faster than the host; hit/crossing 1.42x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.69 ms | 4.69 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 6.9x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.2 ms | 10.2 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 4.0x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.11 ms | 4.11 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 6.9x faster than the host; hit/crossing 1.14x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 8.95 ms | 8.96 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 4.0x faster than the host; hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 57.9 ms | 57.9 ms | +0.1% | [-0.8%, +1.0%] | - | ~ | device 3.0x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 84.1 ms | 83.5 ms | -0.7% | [-1.4%, -0.0%] | - | ~ | device 2.2x faster than the host (was 2.9x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 47.5 ms | 47.8 ms | +0.7% | [-0.3%, +1.6%] | - | ~ | device 3.0x faster than the host; hit/crossing 1.21x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 62.2 ms | 62.8 ms | +0.9% | [+0.0%, +1.7%] | - | ~ | device 2.5x faster than the host (was 2.7x); hit/crossing 1.33x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 17.3 ms | 17.5 ms | +1.0% | [+0.5%, +1.5%] | - | ~ | device 0.5x faster than the host |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 28.1 ms | 28.0 ms | -0.4% | [-0.6%, -0.2%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 17.2 ms | 17.4 ms | +1.3% | [-0.1%, +2.6%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.00x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 28.1 ms | 27.9 ms | -0.7% | [-1.7%, +0.2%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.41 ms | +0.3% | [+0.1%, +0.4%] | - | ~ | device 1.9x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.52 ms | 2.50 ms | -0.6% | [-0.8%, -0.3%] | - | ~ | device 1.3x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.11 ms | 1.11 ms | +0.1% | [-0.4%, +0.5%] | - | ~ | device 1.9x faster than the host; hit/crossing 1.27x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.16 ms | 1.16 ms | -0.1% | [-0.4%, +0.3%] | - | ~ | device 2.1x faster than the host; hit/crossing 2.15x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 64.0 ms | 63.9 ms | -0.3% | [-0.6%, +0.1%] | - | ~ | device 0.5x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 121 ms | 120 ms | -0.7% | [-0.8%, -0.6%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 57.8 ms | 57.7 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.11x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 109 ms | 110 ms | +0.6% | [-0.6%, +2.5%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.09x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 472 ms | 473 ms | +0.2% | [-3.9%, +2.5%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 716 ms | 711 ms | -0.8% | [-1.8%, +0.3%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 385 ms | 392 ms | +1.9% | [-3.0%, +4.2%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.21x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 527 ms | 538 ms | +2.1% | [+0.1%, +3.3%] | - | ~ | device 0.3x faster than the host; hit/crossing 1.32x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.66 ms | 3.57 ms | -2.5% | [-5.4%, +0.5%] | - | ~ | device 0.9x faster than the host; marched/traced 3.39x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.72 ms | 4.76 ms | +0.8% | [+0.4%, +1.2%] | - | ~ | device 0.7x faster than the host; marched/traced 5.61x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.1 ms | 12.1 ms | +0.4% | [+0.2%, +0.5%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.7 ms | 26.7 ms | +0.3% | [+0.1%, +0.4%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.23 ms | 1.24 ms | +0.8% | [+0.8%, +0.9%] | - | ~ | device 1.8x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.85 ms | 1.84 ms | -0.3% | [-0.6%, -0.0%] | - | ~ | device 1.3x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 92.8 µs | 94.7 µs | +2.0% | [+1.1%, +2.9%] | - | ~ | device 8.0x faster than the host |
| `RayParticles/armadillo/step-random/float/hostdevice` | 144 µs | 144 µs | -0.0% | [-0.9%, +0.8%] | - | ~ | device 5.9x faster than the host (was 6.3x) |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 821 µs | 822 µs | +0.1% | [-0.2%, +0.5%] | - | ~ | device 2.9x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 960 µs | 961 µs | +0.1% | [-0.1%, +0.2%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 34.8 ms | 34.3 ms | -1.4% | [-8.6%, +6.4%] | - | ~ | device 0.1x faster than the host; marched/traced 3.54x |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 36.1 ms | 36.1 ms | +0.1% | [-0.4%, +0.5%] | - | ~ | device 0.1x faster than the host; marched/traced 6.53x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 120 ms | 122 ms | +1.4% | [+0.3%, +2.5%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 238 ms | 236 ms | -1.0% | [-1.7%, -0.2%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 16.1 ms | 16.1 ms | +0.2% | [-3.4%, +3.9%] | - | ~ | device 0.1x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 21.2 ms | 21.1 ms | -0.3% | [-1.0%, +0.3%] | - | ~ | device 0.1x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.03 ms | 1.05 ms | +2.5% | [-1.3%, +6.4%] | - | ~ | device 0.8x faster than the host (was 0.8x) |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.22 ms | 2.18 ms | -1.6% | [-3.4%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 5.97 ms | 5.99 ms | +0.3% | [-0.1%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.69 ms | 6.70 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 23.0 ms | 22.9 ms | -0.6% | [-1.1%, -0.2%] | - | ~ | device 2.0x faster than the host; marched/traced 2.74x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.4 ms | 28.2 ms | -0.6% | [-2.1%, +0.9%] | - | ~ | device 1.8x faster than the host; marched/traced 3.79x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 63.1 ms | 62.7 ms | -0.6% | [-0.9%, -0.3%] | - | ~ | device 3.5x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 107 ms | 107 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 2.3x faster than the host (was 2.2x) |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 13.8 ms | 13.7 ms | -0.3% | [-0.9%, +0.3%] | - | ~ | device 3.4x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.4 ms | 17.5 ms | +0.4% | [+0.0%, +0.8%] | - | ~ | device 2.8x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 307 ms | 304 ms | -1.0% | [-2.1%, +0.0%] | - | ~ | device 0.2x faster than the host; marched/traced 1.80x (was 1.87x) |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 348 ms | 349 ms | +0.1% | [-4.2%, +4.8%] | - | ~ | device 0.2x faster than the host; marched/traced 2.88x |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 574 ms | 548 ms | -4.5% | [-6.6%, -2.3%] | - | faster | device 0.4x faster than the host (was 0.4x) |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 991 ms | 1.00 s | +1.1% | [+0.3%, +2.0%] | - | ~ | device 0.2x faster than the host |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 185 ms | 185 ms | +0.2% | [-0.5%, +0.9%] | - | ~ | device 0.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 237 ms | 235 ms | -0.8% | [-3.2%, +3.7%] | - | ~ | device 0.2x faster than the host |
| `Regions/particles/region/float/hostdevice` | 2.76 ms | 2.75 ms | -0.2% | [-0.6%, +0.2%] | - | ~ | device 2.7x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.66 ms | 3.66 ms | -0.1% | [-0.9%, +0.7%] | - | ~ | device 3.5x faster than the host |
| `Regions/particles/regionByRegion/float/hostdevice` | 94.4 ms | 94.5 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 3.4x faster than the host (was 3.3x); one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/hostdevice` | 3.75 ms | 3.74 ms | -0.2% | [-0.5%, +0.2%] | - | ~ | device 3.5x faster than the host |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 7.54 ms | 7.55 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 2.0x faster than the host |
| `Regions/assembly/firstHit/float/hostdevice` | 5.99 ms | 5.98 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 1.3x faster than the host; regions/hit 1.26x |
| `Regions/particles/region/double/hostdevice` | 3.70 ms | 3.68 ms | -0.4% | [-0.8%, -0.1%] | - | ~ | device 2.0x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.63 ms | 5.64 ms | +0.2% | [-0.6%, +1.0%] | - | ~ | device 2.3x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 127 ms | 127 ms | -0.1% | [-0.7%, +0.5%] | - | ~ | device 2.7x faster than the host (was 2.3x); one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/hostdevice` | 5.84 ms | 5.86 ms | +0.4% | [-0.0%, +0.8%] | - | ~ | device 2.3x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 14.8 ms | 14.9 ms | +0.6% | [+0.1%, +1.0%] | - | ~ | device 1.0x faster than the host |
| `Regions/assembly/firstHit/double/hostdevice` | 12.1 ms | 12.1 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 0.7x faster than the host; regions/hit 1.23x |
| `Render/csg/frame/float/hostdevice` | 2.60 ms | 2.59 ms | -0.1% | [-0.1%, -0.1%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.58 ms | 2.58 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.09 ms | 2.09 ms | -0.3% | [-0.8%, +0.3%] | - | ~ | device 5.5x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.73 ms | 5.74 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.72 ms | 5.74 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 24.3 ms | 24.3 ms | -0.2% | [-0.3%, -0.2%] | - | ~ | device 0.5x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.2 ms | -0.6% | [-1.4%, +0.3%] | - | ~ | device 2.2x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.4 ms | 34.4 ms | +0.0% | [-0.4%, +0.5%] | - | ~ | device 1.1x faster than the host |
| `SphereCloudBVH/polydisperse/closest-morton/float/hostdevice` | 888 µs | 882 µs | -0.7% | [-0.9%, -0.4%] | +0.0% | ~ | device 10.5x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/float/hostdevice` | 2.65 ms | 2.64 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ | device 4.8x faster than the host |
| `SphereCloudBVH/polydisperse/build/float/hostdevice` | 12.0 ms | 12.2 ms | +2.0% | [-0.2%, +4.2%] | +0.0% | ~ | device 4.0x faster than the host |
| `SphereCloudBVH/polydisperse/rebuild/float/hostdevice` | 8.45 ms | 8.47 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ | device 4.2x faster than the host |
| `SphereCloudBVH/polydisperse/closest-morton/double/hostdevice` | 13.1 ms | 13.1 ms | +0.4% | [+0.0%, +0.8%] | +0.0% | ~ | device 0.7x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/double/hostdevice` | 14.4 ms | 14.4 ms | +0.4% | [+0.1%, +0.7%] | +0.0% | ~ | device 1.0x faster than the host |
| `SphereCloudBVH/polydisperse/build/double/hostdevice` | 12.4 ms | 12.4 ms | -0.0% | [-0.1%, +0.1%] | +0.0% | ~ | device 4.2x faster than the host |
| `SphereCloudBVH/polydisperse/rebuild/double/hostdevice` | 9.46 ms | 9.48 ms | +0.3% | [+0.1%, +0.4%] | +0.0% | ~ | device 4.4x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 2.93 ms | 2.93 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ | device 4.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.73 ms | 4.74 ms | +0.2% | [+0.0%, +0.4%] | +0.0% | ~ | device 3.1x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.7 ms | 16.7 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ | device 3.4x faster than the host; tape/fused 1.38x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.0 ms | 23.9 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | device 2.6x faster than the host; tape/fused 1.27x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 22.9 ms | 22.9 ms | +0.2% | [+0.1%, +0.4%] | +0.0% | ~ | device 3.7x faster than the host (was 2.9x) |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.5 ms | 30.5 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ | device 2.0x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 41.4 ms | 41.5 ms | +0.0% | [-0.3%, +0.3%] | +0.0% | ~ | device 0.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 42.6 ms | 42.6 ms | -0.0% | [-0.5%, +0.5%] | +0.0% | ~ | device 0.4x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 118 ms | 117 ms | -0.3% | [-3.5%, +3.1%] | +0.0% | ~ | device 0.6x faster than the host (was 0.5x); tape/fused 1.01x (was 1.05x) |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 119 ms | 120 ms | +0.8% | [-2.1%, +3.6%] | +0.0% | ~ | device 0.6x faster than the host; tape/fused 1.04x |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 123 ms | 119 ms | -3.7% | [-5.2%, -2.3%] | +0.0% | faster | device 0.5x faster than the host (was 0.5x) |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 124 ms | 124 ms | +0.4% | [-0.9%, +1.6%] | +0.0% | ~ | device 0.6x faster than the host |
| `SphereContacts/polydisperse/force-morton/float/hostdevice` | 1.59 ms | 1.59 ms | -0.0% | [-0.4%, +0.4%] | +0.0% | ~ | device 10.7x faster than the host |
| `SphereContacts/polydisperse/force-morton/double/hostdevice` | 31.1 ms | 31.1 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ | device 0.6x faster than the host |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 9.29 ms | 9.30 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 11.5x faster than the host |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.89 ms | 5.90 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 10.1x faster than the host; surface/leaf 1.58x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 96.8 ms | 96.3 ms | -0.6% | [-2.9%, +1.8%] | - | ~ | device 3.7x faster than the host |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 63.4 ms | 63.5 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 3.2x faster than the host; surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 29.4 ms | 29.3 ms | -0.2% | [-0.2%, -0.2%] | - | ~ | device 4.0x faster than the host (was 4.5x) |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 9.90 ms | 9.91 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 4.1x faster than the host; surface/hit 2.96x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.0 ms | 59.1 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 1.8x faster than the host |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 38.9 ms | 38.9 ms | +0.1% | [+0.1%, +0.1%] | - | ~ | device 1.5x faster than the host; surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 788 ms | 785 ms | -0.4% | [-0.5%, -0.2%] | - | ~ | device 0.4x faster than the host (was 0.6x) |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 529 ms | 527 ms | -0.2% | [-0.9%, +0.4%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.49x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 313 ms | 311 ms | -0.6% | [-1.7%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 117 ms | 117 ms | -0.5% | [-0.8%, -0.1%] | - | ~ | device 0.4x faster than the host; surface/hit 2.66x |
| `Tape/csg/signedDistance/float/hostdevice` | 229 µs | 229 µs | +0.0% | [-0.0%, +0.1%] | - | ~ | device 10.9x faster than the host |
| `Tape/csg-handwritten/signedDistance/float/hostdevice` | 47.8 µs | 48.6 µs | +1.7% | [-0.0%, +3.3%] | - | ~ | device 22.5x faster than the host (was 24.0x) |
| `Tape/smooth/signedDistance/float/hostdevice` | 380 µs | 381 µs | +0.1% | [+0.1%, +0.2%] | - | ~ | device 12.1x faster than the host |
| `Tape/union64/signedDistance/float/hostdevice` | 1.63 ms | 1.63 ms | +0.3% | [-0.0%, +0.7%] | - | ~ | device 8.7x faster than the host |
| `Tape/sphere/signedDistance/float/hostdevice` | 75.7 µs | 75.7 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 7.0x faster than the host |
| `Tape/sphere-handwritten/signedDistance/float/hostdevice` | 47.5 µs | 47.4 µs | -0.2% | [-0.4%, -0.0%] | - | ~ | device 4.8x faster than the host (was 5.0x) |
| `Tape/sphere/signedDistance-x16/float/hostdevice` | 695 µs | 686 µs | -1.4% | [-2.7%, -0.0%] | - | ~ | device 9.9x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/float/hostdevice` | 133 µs | 133 µs | -0.0% | [-0.2%, +0.1%] | - | ~ | device 11.9x faster than the host |
| `Tape/chain16/signedDistance/float/hostdevice` | 512 µs | 511 µs | -0.1% | [-0.3%, +0.1%] | - | ~ | device 6.9x faster than the host |
| `Tape/chain16-handwritten/signedDistance/float/hostdevice` | 48.5 µs | 48.4 µs | -0.2% | [-0.7%, +0.4%] | - | ~ | device 26.8x faster than the host |
| `Tape/csg/signedDistance/double/hostdevice` | 859 µs | 859 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 3.0x faster than the host |
| `Tape/csg-handwritten/signedDistance/double/hostdevice` | 810 µs | 810 µs | +0.0% | [+0.0%, +0.1%] | - | ~ | device 1.5x faster than the host |
| `Tape/smooth/signedDistance/double/hostdevice` | 1.74 ms | 1.74 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 2.8x faster than the host |
| `Tape/union64/signedDistance/double/hostdevice` | 6.65 ms | 6.65 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 2.0x faster than the host |
| `Tape/sphere/signedDistance/double/hostdevice` | 193 µs | 193 µs | +0.1% | [-0.0%, +0.3%] | - | ~ | device 3.0x faster than the host (was 2.8x) |
| `Tape/sphere-handwritten/signedDistance/double/hostdevice` | 163 µs | 163 µs | -0.1% | [-0.3%, +0.1%] | - | ~ | device 2.1x faster than the host |
| `Tape/sphere/signedDistance-x16/double/hostdevice` | 2.78 ms | 2.77 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 2.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/double/hostdevice` | 2.50 ms | 2.50 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 0.8x faster than the host (was 0.8x) |
| `Tape/chain16/signedDistance/double/hostdevice` | 2.12 ms | 2.13 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.7x faster than the host |
| `Tape/chain16-handwritten/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 0.9x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/hostdevice` | 1.68 ms | 1.68 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 7.9x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/hostdevice` | 3.82 ms | 3.82 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 10.6x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/hostdevice` | 6.52 ms | 6.52 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 2.6x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/hostdevice` | 17.8 ms | 17.8 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Weld/particles/region/float/hostdevice` | 3.60 ms | 3.59 ms | -0.2% | [-0.8%, +0.4%] | - | ~ | device 2.2x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 4.44 ms | 4.45 ms | +0.3% | [-0.1%, +0.7%] | - | ~ | device 3.0x faster than the host |
| `Weld/blocks/region/float/hostdevice` | 211 µs | 210 µs | -0.2% | [-1.0%, +0.5%] | - | ~ | device 1.9x faster than the host (was 1.8x) |
| `Weld/blocks/closestSurface/float/hostdevice` | 861 µs | 862 µs | +0.1% | [-0.2%, +0.4%] | - | ~ | device 1.0x faster than the host |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.19 ms | 2.19 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 1.8x faster than the host |
| `Weld/particles/region/double/hostdevice` | 4.88 ms | 4.90 ms | +0.3% | [+0.0%, +0.6%] | - | ~ | device 1.7x faster than the host |
| `Weld/particles/regionDistances/double/hostdevice` | 7.24 ms | 7.26 ms | +0.3% | [-0.1%, +0.8%] | - | ~ | device 1.9x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 264 µs | 264 µs | +0.2% | [-0.6%, +0.9%] | - | ~ | device 1.5x faster than the host (was 1.4x) |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.21 ms | 1.21 ms | +0.2% | [-0.2%, +0.5%] | - | ~ | device 0.7x faster than the host |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.51 ms | 3.51 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 1.2x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/hostdevice` | 990 µs | 984 µs | -0.6% | [-1.0%, -0.1%] | - | ~ | device 7.3x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/hostdevice` | 518 µs | 517 µs | -0.2% | [-0.6%, +0.1%] | - | ~ | device 5.2x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/hostdevice` | 620 µs | 621 µs | +0.1% | [-0.4%, +0.6%] | - | ~ | device 6.2x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/hostdevice` | 258 µs | 259 µs | +0.2% | [-0.1%, +0.5%] | - | ~ | device 6.0x faster than the host |
| `WeldedUnion/blocks-bvh/firstHit/float/hostdevice` | 23.8 ms | 23.8 ms | -0.1% | [-0.8%, +0.7%] | - | ~ | device 0.5x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/hostdevice` | 3.62 ms | 3.60 ms | -0.6% | [-0.7%, -0.4%] | - | ~ | device 1.9x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/hostdevice` | 1.61 ms | 1.61 ms | -0.1% | [-0.8%, +0.6%] | - | ~ | device 1.6x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/hostdevice` | 2.18 ms | 2.18 ms | +0.2% | [-0.4%, +0.8%] | - | ~ | device 1.8x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/hostdevice` | 3.72 ms | 3.72 ms | -0.1% | [-0.7%, +0.5%] | - | ~ | device 0.4x faster than the host |
| `WeldedUnion/blocks-bvh/firstHit/double/hostdevice` | 70.5 ms | 70.7 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 0.2x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 7511.8 s → 7505.5 s (-0.1%), the largest peak 7150 MB → 7151 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.1 s | 14.2 s | +0.8% | 661 MB | 662 MB | +0.2% | ~ |
| `BVHRefit` | 7.5 s | 7.5 s | -0.4% | 568 MB | 569 MB | +0.1% | ~ |
| `BVHUnion` | 26.2 s | 26.1 s | -0.4% | 1084 MB | 1086 MB | +0.2% | ~ |
| `BVHUnionMixed` | 11.7 s | 11.7 s | +0.1% | 679 MB | 680 MB | +0.2% | ~ |
| `ClosestPrimitive` | 178.8 s | 179.3 s | +0.3% | 1642 MB | 1642 MB | +0.0% | ~ |
| `ClosestSurface` | 203.9 s | 201.0 s | -1.4% | 1758 MB | 1758 MB | +0.0% | ~ |
| `ConnectedComponents` | 24.6 s | 24.7 s | +0.3% | 1106 MB | 1107 MB | +0.0% | ~ |
| `Domain` | 68.9 s | 68.9 s | -0.1% | 1155 MB | 1160 MB | +0.4% | ~ |
| `DomainObject` | 67.6 s | 67.1 s | -0.7% | 1115 MB | 1120 MB | +0.4% | ~ |
| `EBGrid` | 21.1 s | 20.6 s | -2.4% | 809 MB | 810 MB | +0.2% | ~ |
| `Fused` | 62.9 s | 62.8 s | -0.1% | 1335 MB | 1336 MB | +0.1% | ~ |
| `LaunchTuning` | 607.5 s | 611.6 s | +0.7% | 4158 MB | 4158 MB | +0.0% | ~ |
| `Mesh` | 22.5 s | 22.6 s | +0.4% | 866 MB | 868 MB | +0.3% | ~ |
| `MeshBuild` | - | 13.7 s | | - | 620 MB | | new |
| `MeshCSG` | 460.5 s | 459.2 s | -0.3% | 6423 MB | 6425 MB | +0.0% | ~ |
| `MeshClosestPoint` | 19.5 s | 19.8 s | +1.7% | 818 MB | 820 MB | +0.3% | ~ |
| `MeshIngest` | 11.3 s | 11.1 s | -1.4% | 593 MB | 593 MB | +0.1% | ~ |
| `MeshReconcile` | 11.5 s | 11.2 s | -3.0% | 570 MB | 570 MB | +0.1% | ~ |
| `MeshTape` | 928.5 s | 924.0 s | -0.5% | 7150 MB | 7151 MB | +0.0% | ~ |
| `PointCloud` | 13.3 s | 13.6 s | +2.2% | 623 MB | 623 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 8.2 s | 8.0 s | -2.2% | 569 MB | 569 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 7.3 s | 7.2 s | -0.9% | 569 MB | 569 MB | +0.1% | ~ |
| `Profiles` | 11.5 s | 11.8 s | +3.1% | 569 MB | 569 MB | +0.1% | ~ |
| `QueryOrder` | 17.2 s | 16.5 s | -3.8% | 750 MB | 751 MB | +0.2% | ~ |
| `Ray` | 215.3 s | 216.2 s | +0.4% | 4061 MB | 4060 MB | -0.0% | ~ |
| `RayCSG` | 244.4 s | 243.1 s | -0.5% | 4343 MB | 4346 MB | +0.1% | ~ |
| `RayCrossing` | 511.4 s | 506.1 s | -1.0% | 4438 MB | 4438 MB | -0.0% | ~ |
| `RayParticles` | 838.4 s | 840.0 s | +0.2% | 6024 MB | 6024 MB | -0.0% | ~ |
| `RayShell` | 490.5 s | 490.9 s | +0.1% | 5854 MB | 5853 MB | -0.0% | ~ |
| `Regions` | 424.8 s | 427.0 s | +0.5% | 4604 MB | 4604 MB | +0.0% | ~ |
| `Render` | 297.9 s | 295.5 s | -0.8% | 6011 MB | 6013 MB | +0.0% | ~ |
| `RenderSection` | 343.7 s | 348.3 s | +1.4% | 6691 MB | 6690 MB | -0.0% | ~ |
| `ShapeFamilies` | 22.3 s | 23.5 s | +5.4% | 630 MB | 631 MB | +0.1% | ~ |
| `Shapes` | 23.5 s | 23.0 s | -2.0% | 644 MB | 644 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.3 s | 9.4 s | +1.0% | 569 MB | 570 MB | +0.1% | ~ |
| `SphereCloudRays` | 195.1 s | 194.2 s | -0.4% | 4213 MB | 4212 MB | -0.0% | ~ |
| `SphereContacts` | 8.5 s | 8.4 s | -1.1% | 568 MB | 569 MB | +0.1% | ~ |
| `SurfaceParts` | 464.8 s | 464.4 s | -0.1% | 4817 MB | 4818 MB | +0.0% | ~ |
| `Tape` | 72.7 s | 72.4 s | -0.5% | 1148 MB | 1152 MB | +0.4% | ~ |
| `TapeBVHUnion` | 52.2 s | 52.2 s | -0.0% | 1088 MB | 1093 MB | +0.5% | ~ |
| `Weld` | 282.9 s | 281.7 s | -0.4% | 4687 MB | 4686 MB | -0.0% | ~ |
| `WeldedUnion` | 208.4 s | 208.6 s | +0.1% | 4129 MB | 4128 MB | -0.0% | ~ |
| **all, in both** | 7511.8 s | 7505.5 s | -0.1% | 7150 MB | 7151 MB | +0.0% | ~ |

Device kernels: 274 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 4 new, 0 gone. Spills are bytes stored/loaded per thread.


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (9 cases): EBGrid/TriMeshSDF/armadillo/distance-morton/double/hostdevice, LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice, MeshCSG/smooth-tape/frame/float/hostdevice, QueryOrder/armadillo/distance-ordered/double/hostdevice, RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice, RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice, RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice, RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice, RayShell/armadillo-fused/firstHit-random/double/hostdevice

These probes compiled to the same code on both sides and were not run (58 cases): MeshReconcile (2), PointCloudHashGridBuild (4), Profiles (8), ShapeFamilies (24), Shapes (20)

The probes differ between the sides (each side ran its own): Performance/MeshBuild/main.cpp

<!-- END receipt cuda -->
