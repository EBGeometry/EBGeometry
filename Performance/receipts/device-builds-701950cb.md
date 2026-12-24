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
verdict: green
base: dc796df5
base-fingerprint: 409c224f11af8ac50894aa074e281da3babf9b7c
head: 5392ecb1
head-fingerprint: 701950cb10a3f921590f898f579719ff2dfc2d72
cases: 368
rounds: 2
reps: 3
date: 2026-12-23
-->

## Host comparison: green

**Accepted:** -

`5392ecb1` against `dc796df5` (dc796df5a92c172811c842d1833555923fbe43ca), 2026-12-23.

**VERDICT: no regression (0 major, 0 minor across 368 cases)**

Performance comparison: 0 major, 0 minor, 2 faster, 0 differ, 0 lost, 368 cases

- base: dc796df5 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 5392ecb1 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `BVH/mesh-boxes/ray-nearest/float/host` | 282 ms | 261 ms | -7.4% | [-14.0%, +0.3%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-any/float/host` | 139 ms | 140 ms | +0.2% | [-0.0%, +0.4%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/point-nearest/float/host` | 514 ms | 513 ms | -0.1% | [-0.5%, +0.2%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-nearest/double/host` | 270 ms | 270 ms | -0.1% | [-0.2%, -0.0%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-any/double/host` | 143 ms | 143 ms | +0.4% | [+0.2%, +0.6%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/point-nearest/double/host` | 561 ms | 560 ms | -0.1% | [-0.3%, +0.0%] | +0.0% | ~ |  |
| `BVHUnion/spheres/build/float/host` | 55.7 ms | 55.7 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `BVHUnion/spheres/query-random/float/host` | 51.2 ms | 51.4 ms | +0.3% | [-0.4%, +0.9%] | +0.0% | ~ |  |
| `BVHUnion/spheres/build/double/host` | 64.4 ms | 64.8 ms | +0.5% | [-0.5%, +1.6%] | +0.0% | ~ |  |
| `BVHUnion/spheres/query-random/double/host` | 54.7 ms | 54.7 ms | -0.2% | [-0.9%, +0.6%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/build/float/host` | 60.3 ms | 60.6 ms | +0.6% | [-0.4%, +1.6%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/query-random/float/host` | 72.3 ms | 72.1 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/build/double/host` | 72.8 ms | 73.3 ms | +0.8% | [-1.3%, +2.9%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/query-random/double/host` | 78.3 ms | 77.8 ms | -0.6% | [-2.3%, +1.2%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/build/float/host` | 65.2 ms | 64.5 ms | -1.0% | [-2.4%, +0.4%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/query-random/float/host` | 101 ms | 101 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/build/double/host` | 77.5 ms | 97.6 ms | +25.8% | [-0.0%, +51.7%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/query-random/double/host` | 108 ms | 108 ms | +0.6% | [-0.3%, +1.4%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/build/float/host` | 63.9 ms | 63.9 ms | +0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/float/host` | 95.6 ms | 95.4 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/build/double/host` | 76.3 ms | 76.2 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/double/host` | 100 ms | 100 ms | +0.0% | [-0.4%, +1.0%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/float/host` | 19.5 ms | 19.5 ms | +0.4% | [-0.3%, +1.1%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/float/host` | 39.6 ms | 39.6 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/host` | 72.8 ms | 72.7 ms | -0.2% | [-0.2%, -0.1%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/double/host` | 19.7 ms | 19.6 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/double/host` | 41.3 ms | 43.5 ms | +5.3% | [-0.2%, +10.9%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/host` | 81.3 ms | 80.4 ms | -1.1% | [-2.5%, +0.3%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestSurface/float/host` | 139 ms | 140 ms | +0.3% | [-0.2%, +0.7%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/float/host` | 78.4 ms | 76.0 ms | -3.0% | [-4.7%, -1.2%] | +0.0% | ~ | surface/leaf 1.84x (was 1.78x) |
| `ClosestSurface/union/closestSurface/float/host` | 146 ms | 146 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/float/host` | 76.4 ms | 76.6 ms | +0.2% | [-0.2%, +0.7%] | +0.0% | ~ | surface/leaf 1.90x |
| `ClosestSurface/cloud/closestSurface/double/host` | 158 ms | 156 ms | -1.2% | [-1.3%, -1.0%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/double/host` | 80.1 ms | 81.2 ms | +1.4% | [+0.1%, +2.7%] | +0.0% | ~ | surface/leaf 1.93x |
| `ClosestSurface/union/closestSurface/double/host` | 153 ms | 152 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/double/host` | 81.2 ms | 82.2 ms | +1.3% | [+0.7%, +2.0%] | +0.0% | ~ | surface/leaf 1.85x |
| `Domain/particles/labels/float/host` | 13.5 ms | 13.6 ms | +0.7% | [-0.3%, +1.7%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/float/host` | 6.65 ms | 6.64 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/float/host` | 1.31 ms | 1.30 ms | -0.5% | [-1.4%, +0.4%] | +0.0% | ~ |  |
| `Domain/particles/labels/double/host` | 13.9 ms | 13.9 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/double/host` | 7.17 ms | 7.18 ms | +0.2% | [-0.9%, +1.3%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/double/host` | 1.30 ms | 1.32 ms | +1.1% | [+0.3%, +1.9%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labels/float/host` | 38.6 ms | 39.5 ms | +2.3% | [-1.0%, +5.6%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/float/host` | 21.5 ms | 21.6 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/float/host` | 549 µs | 552 µs | +0.6% | [-1.3%, +2.4%] | +0.0% | ~ | whole/own 71.52x |
| `DomainObject/partsOwn/labelAt/float/host` | 293 µs | 295 µs | +0.5% | [+0.0%, +1.0%] | +0.0% | ~ | whole/own 73.13x |
| `DomainObject/partsWhole/labels/double/host` | 40.3 ms | 39.4 ms | -2.4% | [-3.4%, -1.3%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/double/host` | 21.6 ms | 21.5 ms | -0.4% | [-1.0%, +0.3%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/double/host` | 575 µs | 581 µs | +1.0% | [-0.2%, +2.1%] | +0.0% | ~ | whole/own 67.81x (was 70.13x) |
| `DomainObject/partsOwn/labelAt/double/host` | 312 µs | 314 µs | +0.5% | [+0.2%, +0.8%] | +0.0% | ~ | whole/own 68.56x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/host` | 63.3 ms | 63.4 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ |  |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/host` | 59.2 ms | 59.3 ms | +0.2% | [-0.1%, +0.4%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/host` | 77.1 ms | 77.2 ms | +0.1% | [-0.2%, +0.3%] | +0.0% | ~ | grid/shuffled 0.82x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/host` | 68.1 ms | 67.9 ms | -0.3% | [-0.5%, -0.2%] | +0.0% | ~ |  |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/host` | 63.2 ms | 63.1 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/host` | 87.8 ms | 88.1 ms | +0.4% | [+0.1%, +0.6%] | +0.0% | ~ | grid/shuffled 0.77x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/host` | 190 ms | 190 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ |  |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/host` | 178 ms | 177 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/host` | 255 ms | 255 ms | -0.1% | [-0.7%, +0.5%] | +0.0% | ~ | grid/shuffled 0.74x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/host` | 201 ms | 202 ms | +0.3% | [-0.2%, +0.8%] | +0.0% | ~ |  |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/host` | 186 ms | 186 ms | +0.2% | [-0.1%, +0.4%] | +0.0% | ~ | grid/morton 1.08x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/host` | 289 ms | 287 ms | -0.7% | [-1.5%, +0.1%] | +0.0% | ~ | grid/shuffled 0.70x |
| `Fused/csg/signedDistance/float/host` | 4.46 ms | 4.48 ms | +0.4% | [-0.3%, +1.2%] | - | ~ | tape/fused 2.87x |
| `Fused/smooth/signedDistance/float/host` | 12.3 ms | 12.3 ms | +0.3% | [+0.1%, +0.6%] | - | ~ | tape/fused 2.02x |
| `Fused/chain16/signedDistance/float/host` | 990 µs | 972 µs | -1.8% | [-3.6%, +0.0%] | - | ~ | tape/fused 16.79x |
| `Fused/drilled-mesh/signedDistance/float/host` | 46.0 ms | 45.8 ms | -0.4% | [-0.8%, -0.0%] | +0.0% | ~ | tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/float/host` | 46.2 ms | 46.4 ms | +0.4% | [-0.2%, +1.0%] | +0.0% | ~ |  |
| `Fused/csg/signedDistance/double/host` | 4.54 ms | 4.63 ms | +1.9% | [+0.8%, +3.0%] | - | ~ | tape/fused 2.83x |
| `Fused/smooth/signedDistance/double/host` | 12.7 ms | 12.7 ms | +0.2% | [-0.5%, +0.9%] | - | ~ | tape/fused 2.04x |
| `Fused/chain16/signedDistance/double/host` | 3.89 ms | 3.88 ms | -0.2% | [-1.4%, +1.1%] | - | ~ | tape/fused 4.15x |
| `Fused/drilled-mesh/signedDistance/double/host` | 52.5 ms | 52.4 ms | -0.2% | [-1.1%, +0.8%] | +0.0% | ~ | tape/fused 1.00x |
| `Fused/drilled-mesh-tape/signedDistance/double/host` | 52.6 ms | 52.6 ms | -0.1% | [-1.2%, +1.0%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/build/float/host` | 83.1 ms | 83.2 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/query-random/float/host` | 228 ms | 228 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/build/double/host` | 115 ms | 115 ms | -0.1% | [-0.4%, +0.3%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/query-random/double/host` | 261 ms | 259 ms | -0.8% | [-1.7%, +0.0%] | +0.0% | ~ |  |
| `TriMeshSDF/w8/build/float/host` | 71.1 ms | 71.5 ms | +0.5% | [-0.2%, +1.2%] | +0.0% | ~ |  |
| `TriMeshSDF/w8/query-random/float/host` | 213 ms | 213 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `MeshSDF/build/float/host` | 96.9 ms | 97.1 ms | +0.3% | [-0.2%, +0.7%] | +0.0% | ~ |  |
| `MeshSDF/refit/float/host` | 29.0 ms | 28.5 ms | -2.0% | [-4.4%, +0.5%] | - | ~ |  |
| `MeshSDF/query-random/float/host` | 755 ms | 754 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ |  |
| `MeshSDF/build/double/host` | 118 ms | 118 ms | +0.1% | [-0.4%, +0.6%] | +0.0% | ~ |  |
| `MeshSDF/refit/double/host` | 42.2 ms | 41.2 ms | -2.6% | [-5.7%, +0.7%] | - | ~ |  |
| `MeshSDF/query-random/double/host` | 846 ms | 852 ms | +0.8% | [+0.1%, +1.4%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/firstHit/float/host` | 31.1 ms | 25.3 ms | -18.5% | [-31.4%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.3 ms | 15.3 ms | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 318 ms | 317 ms | -0.5% | [-1.1%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 231 ms | 230 ms | -0.3% | [-0.4%, -0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.3 ms | 89.5 ms | +0.2% | [-0.0%, +0.5%] | +0.0% | ~ | tape/fused 3.54x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.8 ms | 80.7 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ | tape/fused 2.85x |
| `MeshCSG/union-tape/firstHit/double/host` | 27.7 ms | 27.8 ms | +0.3% | [-0.9%, +1.6%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 18.0 ms | 16.6 ms | -7.5% | [-13.6%, -0.5%] | +0.0% | faster |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 354 ms | 351 ms | -0.7% | [-1.4%, +0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 245 ms | 245 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 96.6 ms | 95.6 ms | -1.0% | [-1.4%, -0.7%] | +0.0% | ~ | tape/fused 3.67x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.4 ms | 86.9 ms | +0.6% | [+0.4%, +0.8%] | +0.0% | ~ | tape/fused 2.82x |
| `MeshClosestPoint/tri/signedDistance/float/host` | 228 ms | 229 ms | +0.4% | [+0.0%, +0.7%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/closestPoint/float/host` | 231 ms | 231 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ | signedDistance/closestPoint 0.99x |
| `MeshClosestPoint/mesh/closestPoint/float/host` | 311 ms | 304 ms | -2.1% | [-4.2%, +0.0%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/gradient/float/host` | 232 ms | 232 ms | +0.3% | [-0.4%, +1.0%] | +0.0% | ~ | closestPoint/gradient 0.99x |
| `MeshClosestPoint/tri/signedDistance/double/host` | 259 ms | 259 ms | -0.1% | [-0.8%, +0.6%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/closestPoint/double/host` | 262 ms | 262 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ | signedDistance/closestPoint 0.99x |
| `MeshClosestPoint/mesh/closestPoint/double/host` | 339 ms | 337 ms | -0.5% | [-1.0%, -0.0%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/gradient/double/host` | 262 ms | 263 ms | +0.2% | [-0.2%, +0.7%] | +0.0% | ~ | closestPoint/gradient 1.00x |
| `MeshTape/mesh/firstHit/float/host` | 43.1 ms | 43.1 ms | -0.1% | [-0.7%, +0.4%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 43.2 ms | 43.4 ms | +0.5% | [+0.1%, +1.0%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 18.7 ms | 18.6 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 74.9 ms | 74.7 ms | -0.2% | [-0.6%, +0.1%] | +0.0% | ~ | mesh/tape 0.58x |
| `MeshTape/tape/firstCrossing/float/host` | 45.7 ms | 45.6 ms | -0.3% | [-0.6%, -0.0%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/float/host` | 24.4 ms | 24.4 ms | +0.3% | [-2.3%, +2.9%] | +0.0% | ~ | mesh/tape 0.76x |
| `MeshTape/view/firstHit/float/host` | 77.2 ms | 77.2 ms | +0.0% | [-0.4%, +0.5%] | +0.0% | ~ | mesh/view 0.56x |
| `MeshTape/view/frame/float/host` | 25.1 ms | 25.2 ms | +0.1% | [-0.7%, +1.0%] | +0.0% | ~ | mesh/view 0.74x |
| `MeshTape/mesh/firstHit/double/host` | 47.9 ms | 48.2 ms | +0.7% | [-0.4%, +1.7%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 47.6 ms | 48.0 ms | +0.8% | [-0.1%, +1.7%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 19.7 ms | 19.5 ms | -1.1% | [-1.4%, -0.8%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 80.9 ms | 81.7 ms | +0.9% | [+0.1%, +1.7%] | +0.0% | ~ | mesh/tape 0.59x |
| `MeshTape/tape/firstCrossing/double/host` | 50.1 ms | 50.2 ms | +0.3% | [-0.3%, +0.9%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/double/host` | 25.9 ms | 25.9 ms | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ | mesh/tape 0.75x |
| `MeshTape/view/firstHit/double/host` | 84.7 ms | 85.1 ms | +0.5% | [+0.4%, +0.6%] | +0.0% | ~ | mesh/view 0.57x |
| `MeshTape/view/frame/double/host` | 28.6 ms | 28.5 ms | -0.4% | [-1.8%, +0.9%] | +0.0% | ~ | mesh/view 0.68x |
| `PointCloudBVH/uniform/build/float/host` | 52.9 ms | 53.1 ms | +0.4% | [-0.5%, +1.2%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/float/host` | 143 ms | 143 ms | +0.0% | [-0.4%, +0.5%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/float/host` | 362 ms | 362 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/float/host` | 80.1 ms | 80.4 ms | +0.3% | [+0.2%, +0.5%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/float/host` | 6.72 ms | 6.73 ms | +0.1% | [-0.5%, +0.8%] | - | ~ |  |
| `PointCloudBVH/uniform/build/double/host` | 56.5 ms | 55.6 ms | -1.6% | [-3.6%, +0.4%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/double/host` | 155 ms | 155 ms | -0.2% | [-0.7%, +0.4%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/double/host` | 392 ms | 392 ms | +0.1% | [-0.1%, +0.2%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/double/host` | 86.8 ms | 86.9 ms | +0.2% | [-0.3%, +0.7%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/double/host` | 7.01 ms | 6.98 ms | -0.4% | [-0.7%, -0.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/float/host` | 14.1 ms | 13.6 ms | -3.2% | [-7.3%, +1.3%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/float/host` | 117 ms | 118 ms | +0.7% | [-0.0%, +1.3%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/float/host` | 473 ms | 471 ms | -0.4% | [-0.5%, -0.4%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/float/host` | 142 ms | 142 ms | -0.5% | [-0.9%, -0.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/float/host` | 800 ms | 799 ms | -0.1% | [-0.3%, +0.0%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/double/host` | 14.8 ms | 15.0 ms | +1.4% | [-1.6%, +4.4%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/double/host` | 120 ms | 120 ms | +0.5% | [+0.1%, +0.8%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/double/host` | 490 ms | 494 ms | +0.8% | [+0.6%, +1.0%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/double/host` | 144 ms | 144 ms | -0.2% | [-0.8%, +0.3%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/double/host` | 795 ms | 780 ms | -1.9% | [-2.2%, -1.6%] | - | ~ |  |
| `PointCloudBVH/sphere/build/float/host` | 53.9 ms | 53.7 ms | -0.3% | [-0.7%, +0.1%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/float/host` | 129 ms | 129 ms | +0.4% | [-0.1%, +0.9%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/float/host` | 267 ms | 269 ms | +0.6% | [+0.5%, +0.7%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/float/host` | 149 ms | 149 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/float/host` | 134 ms | 134 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `PointCloudBVH/sphere/build/double/host` | 57.3 ms | 57.4 ms | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/double/host` | 139 ms | 139 ms | -0.1% | [-0.4%, +0.2%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/double/host` | 298 ms | 298 ms | +0.0% | [-0.2%, +0.3%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/double/host` | 162 ms | 162 ms | +0.2% | [+0.1%, +0.3%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/double/host` | 150 ms | 148 ms | -1.8% | [-3.2%, -0.3%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/float/host` | 12.1 ms | 11.8 ms | -2.3% | [-6.2%, +1.9%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/float/host` | 114 ms | 115 ms | +0.6% | [+0.1%, +1.1%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/float/host` | 314 ms | 316 ms | +0.4% | [+0.2%, +0.6%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/float/host` | 155 ms | 154 ms | -0.1% | [-0.9%, +0.6%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/float/host` | 319 ms | 319 ms | -0.1% | [-0.2%, +0.1%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/double/host` | 13.3 ms | 13.5 ms | +1.6% | [-0.6%, +3.9%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/double/host` | 116 ms | 116 ms | -0.7% | [-1.0%, -0.3%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/double/host` | 347 ms | 347 ms | +0.0% | [-0.3%, +0.4%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/double/host` | 164 ms | 164 ms | -0.1% | [-0.2%, +0.1%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/double/host` | 310 ms | 307 ms | -0.8% | [-1.1%, -0.4%] | - | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/float/host` | 35.0 ms | 34.9 ms | -0.3% | [-1.5%, +0.9%] | +0.0% | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/double/host` | 38.4 ms | 38.1 ms | -0.9% | [-2.6%, +0.9%] | +0.0% | ~ |  |
| `PointCloudHashGridBuild/uniform/rebuild/float/host` | 8.81 ms | 11.9 ms | +35.2% | [-4.6%, +79.3%] | +0.0% | ~ |  |
| `PointCloudHashGridBuild/uniform/rebuild/double/host` | 9.33 ms | 9.35 ms | +0.2% | [-0.6%, +0.9%] | +0.0% | ~ |  |
| `Profiles/nozzle-turned/signedDistance/float/host` | 53.4 ms | 53.4 ms | -0.1% | [-0.3%, +0.1%] | - | ~ |  |
| `Profiles/nozzle-turned/firstHit/float/host` | 18.4 ms | 18.4 ms | +0.0% | [-0.3%, +0.3%] | - | ~ |  |
| `Profiles/nozzle-extruded/signedDistance/float/host` | 54.2 ms | 54.2 ms | -0.0% | [-0.2%, +0.1%] | - | ~ |  |
| `Profiles/nozzle-extruded/firstHit/float/host` | 20.0 ms | 19.8 ms | -0.8% | [-2.1%, +0.4%] | - | ~ |  |
| `Profiles/nozzle-turned/signedDistance/double/host` | 59.0 ms | 58.9 ms | -0.1% | [-0.2%, -0.0%] | - | ~ |  |
| `Profiles/nozzle-turned/firstHit/double/host` | 24.8 ms | 25.0 ms | +0.6% | [+0.2%, +1.1%] | - | ~ |  |
| `Profiles/nozzle-extruded/signedDistance/double/host` | 59.9 ms | 59.9 ms | +0.0% | [-0.1%, +0.1%] | - | ~ |  |
| `Profiles/nozzle-extruded/firstHit/double/host` | 21.3 ms | 21.5 ms | +1.1% | [-0.5%, +2.6%] | - | ~ |  |
| `QueryOrder/random/mortonOrder/float/host` | 61.1 ms | 61.1 ms | +0.0% | [-0.1%, +0.2%] | - | ~ |  |
| `QueryOrder/armadillo/distance-arrived/float/host` | 223 ms | 224 ms | +0.3% | [+0.1%, +0.6%] | +0.0% | ~ |  |
| `QueryOrder/armadillo/distance-ordered/float/host` | 160 ms | 160 ms | -0.1% | [-0.5%, +0.4%] | +0.0% | ~ | arrived/ordered 1.40x |
| `QueryOrder/random/mortonOrder/double/host` | 62.3 ms | 62.3 ms | -0.1% | [-0.5%, +0.3%] | - | ~ |  |
| `QueryOrder/armadillo/distance-arrived/double/host` | 260 ms | 260 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `QueryOrder/armadillo/distance-ordered/double/host` | 171 ms | 170 ms | -0.5% | [-1.1%, +0.1%] | +0.0% | ~ | arrived/ordered 1.53x |
| `Ray/mesh/firstHit/float/host` | 43.0 ms | 43.0 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ | hand/api 1.00x |
| `Ray/mesh/firstHit-handrolled/float/host` | 43.1 ms | 43.0 ms | -0.1% | [-0.4%, +0.3%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 36.3 ms | 36.3 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 72.7 ms | 72.6 ms | -0.2% | [-0.6%, +0.4%] | +0.0% | ~ | triangles/polygons 0.59x |
| `Ray/mesh-polygons/intersects/float/host` | 60.3 ms | 60.1 ms | -0.3% | [-2.1%, +1.6%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 5.22 ms | 5.35 ms | +2.5% | [-1.6%, +6.7%] | - | ~ | tape/fused 1.42x (was 1.49x) |
| `Ray/csg-tape/firstHit/float/host` | 7.78 ms | 7.62 ms | -2.0% | [-4.0%, -0.0%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 47.9 ms | 48.3 ms | +0.9% | [+0.7%, +1.2%] | +0.0% | ~ | hand/api 0.97x |
| `Ray/mesh/firstHit-handrolled/double/host` | 47.0 ms | 47.0 ms | +0.0% | [-0.5%, +0.6%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 40.5 ms | 40.7 ms | +0.4% | [-0.5%, +1.4%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 81.4 ms | 81.8 ms | +0.5% | [-0.0%, +1.0%] | +0.0% | ~ | triangles/polygons 0.59x |
| `Ray/mesh-polygons/intersects/double/host` | 67.4 ms | 67.2 ms | -0.4% | [-2.2%, +1.4%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.57 ms | 5.55 ms | -0.4% | [-0.6%, -0.2%] | - | ~ | tape/fused 1.43x |
| `Ray/csg-tape/firstHit/double/host` | 7.90 ms | 7.93 ms | +0.4% | [+0.2%, +0.6%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 17.7 ms | 17.6 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | marched/traced 6.60x |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 116 ms | 116 ms | +0.3% | [-0.1%, +0.7%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 19.1 ms | 19.1 ms | -0.3% | [-0.3%, -0.2%] | +0.0% | ~ | marched/traced 7.78x |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 148 ms | 148 ms | +0.2% | [-0.1%, +2.2%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 32.5 ms | 32.4 ms | -0.2% | [-0.8%, +0.4%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 18.8 ms | 18.8 ms | -0.4% | [-2.6%, +1.9%] | - | ~ | marched/traced 6.67x |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 126 ms | 125 ms | -0.4% | [-0.6%, -0.1%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 19.9 ms | 19.9 ms | -0.0% | [-1.1%, +1.1%] | +0.0% | ~ | marched/traced 7.82x |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 155 ms | 155 ms | +0.4% | [-0.2%, +1.0%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 33.8 ms | 33.7 ms | -0.3% | [-0.7%, +0.1%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 43.0 ms | 43.0 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 43.1 ms | 43.8 ms | +1.6% | [-0.1%, +3.2%] | +0.0% | ~ | hit/crossing 0.98x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.66 ms | 7.86 ms | +2.6% | [-0.0%, +5.3%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.14 ms | 6.18 ms | +0.5% | [+0.3%, +0.7%] | +0.0% | ~ | hit/crossing 1.27x |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 165 ms | 165 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 145 ms | 145 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ | hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 68.6 ms | 68.6 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 56.3 ms | 56.2 ms | -0.2% | [-0.4%, +0.1%] | +0.0% | ~ | hit/crossing 1.22x |
| `RayCrossing/mesh/firstHit/double/host` | 47.9 ms | 47.7 ms | -0.3% | [-1.0%, +0.4%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 48.0 ms | 47.7 ms | -0.6% | [-1.7%, +0.5%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.91 ms | 7.82 ms | -1.1% | [-2.5%, +0.2%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.21 ms | 6.20 ms | -0.2% | [-1.8%, +1.5%] | +0.0% | ~ | hit/crossing 1.26x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 188 ms | 187 ms | -0.4% | [-0.9%, +0.2%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 165 ms | 165 ms | +0.1% | [-0.4%, +0.6%] | +0.0% | ~ | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 76.6 ms | 76.7 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 63.8 ms | 63.4 ms | -0.6% | [-1.0%, -0.2%] | +0.0% | ~ | hit/crossing 1.21x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 9.58 ms | 9.54 ms | -0.4% | [-0.9%, +0.1%] | +0.0% | ~ | marched/traced 5.40x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 51.6 ms | 51.5 ms | -0.2% | [-0.2%, -0.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 6.45 ms | 6.44 ms | -0.1% | [-0.1%, +0.0%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 1.74 ms | 1.76 ms | +0.8% | [+0.0%, +1.5%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.74 ms | 6.77 ms | +0.5% | [-1.0%, +1.9%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 9.69 ms | 10.1 ms | +3.9% | [-2.1%, +9.9%] | +0.0% | ~ | marched/traced 7.60x (was 6.37x) |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 61.8 ms | 76.5 ms | +23.8% | [-3.7%, +51.8%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 6.67 ms | 6.72 ms | +0.8% | [-0.5%, +2.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 1.86 ms | 1.85 ms | -0.4% | [-2.1%, +1.3%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/double/host` | 6.96 ms | 6.93 ms | -0.3% | [-2.2%, +1.6%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 211 ms | 212 ms | +0.3% | [-0.4%, +1.0%] | +0.0% | ~ | marched/traced 1.54x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 326 ms | 327 ms | +0.2% | [-0.0%, +0.3%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 210 ms | 210 ms | -0.3% | [-0.6%, +0.1%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 221 ms | 222 ms | +0.3% | [-0.0%, +0.6%] | +0.0% | ~ | marched/traced 1.65x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 366 ms | 367 ms | +0.3% | [-0.6%, +1.1%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 221 ms | 221 ms | +0.2% | [-0.0%, +0.4%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.25 ms | 7.19 ms | -0.8% | [-1.6%, +0.0%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.9 ms | 11.9 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 272 ms | 272 ms | -0.0% | [-0.1%, +0.0%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/host` | 12.4 ms | 12.4 ms | +0.1% | [-0.3%, +0.4%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 28.0 ms | 28.0 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 19.6 ms | 20.0 ms | +1.6% | [+1.1%, +2.0%] | +0.0% | ~ | regions/hit 1.40x |
| `Regions/particles/region/double/host` | 7.69 ms | 7.68 ms | -0.2% | [-1.9%, +1.5%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.1 ms | 12.2 ms | +0.5% | [-0.2%, +1.1%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 279 ms | 279 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 12.9 ms | 12.9 ms | +0.2% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 35.4 ms | 29.9 ms | -15.5% | [-26.9%, +0.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 21.5 ms | 21.0 ms | -2.0% | [-5.5%, +1.7%] | +0.0% | ~ | regions/hit 1.42x (was 1.65x) |
| `Render/csg/frame/float/host` | 13.0 ms | 12.9 ms | -0.9% | [-2.1%, +0.3%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.0 ms | 12.9 ms | -1.0% | [-1.8%, -0.1%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 18.8 ms | 18.8 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.0 ms | 14.2 ms | +0.9% | [+0.1%, +1.7%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.7 ms | 13.7 ms | -0.0% | [-2.1%, +2.1%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.8 ms | 19.7 ms | -0.2% | [-1.9%, +1.6%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 68.0 ms | 68.0 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 70.0 ms | 70.3 ms | +0.3% | [+0.2%, +0.5%] | +0.0% | ~ |  |
| `ShapeFamilies/icosahedron/signedDistance/float/host` | 16.5 ms | 16.5 ms | +0.0% | [-1.6%, +1.6%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/float/host` | 11.9 ms | 11.9 ms | +0.1% | [-1.9%, +2.1%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/float/host` | 3.22 ms | 3.24 ms | +0.7% | [-1.5%, +2.9%] | - | ~ |  |
| `ShapeFamilies/hyperboloid/signedDistance/float/host` | 17.0 ms | 16.9 ms | -0.2% | [-0.8%, +0.4%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/host` | 17.2 ms | 17.4 ms | +0.9% | [-0.1%, +1.9%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/float/host` | 10.3 ms | 10.2 ms | -1.0% | [-1.6%, -0.3%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/float/host` | 9.98 ms | 10.0 ms | +0.7% | [-0.3%, +1.7%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/float/host` | 985 µs | 966 µs | -1.9% | [-4.1%, +0.3%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/float/host` | 1.99 ms | 2.00 ms | +0.6% | [-1.4%, +2.5%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/float/host` | 26.9 ms | 27.0 ms | +0.1% | [-0.2%, +0.3%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/float/host` | 5.11 ms | 5.12 ms | +0.2% | [+0.0%, +0.3%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/float/host` | 36.6 ms | 36.2 ms | -1.0% | [-1.1%, -0.8%] | - | ~ |  |
| `ShapeFamilies/icosahedron/signedDistance/double/host` | 16.7 ms | 16.7 ms | -0.1% | [-1.3%, +1.1%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/double/host` | 12.2 ms | 12.2 ms | -0.0% | [-0.3%, +0.2%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/double/host` | 3.29 ms | 3.28 ms | -0.3% | [-0.9%, +0.3%] | - | ~ |  |
| `ShapeFamilies/hyperboloid/signedDistance/double/host` | 27.6 ms | 27.6 ms | -0.1% | [-0.4%, +0.3%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/host` | 28.9 ms | 28.9 ms | +0.0% | [-0.1%, +0.2%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/double/host` | 12.5 ms | 12.6 ms | +0.6% | [-1.4%, +2.6%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/double/host` | 16.3 ms | 16.3 ms | +0.0% | [-1.8%, +2.0%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/double/host` | 1.14 ms | 1.15 ms | +1.0% | [+0.4%, +1.7%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/double/host` | 2.47 ms | 2.47 ms | +0.2% | [-0.1%, +0.4%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/double/host` | 33.9 ms | 33.7 ms | -0.7% | [-1.2%, -0.2%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/double/host` | 10.9 ms | 10.9 ms | +0.6% | [-0.4%, +1.5%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/double/host` | 40.5 ms | 40.2 ms | -0.7% | [-0.8%, -0.6%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/float/host` | 33.0 ms | 32.9 ms | -0.3% | [-0.7%, +0.0%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/float/host` | 4.99 ms | 4.98 ms | -0.2% | [-0.3%, -0.1%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/float/host` | 4.23 ms | 4.18 ms | -1.1% | [-2.5%, +0.4%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/float/host` | 17.4 ms | 17.4 ms | +0.5% | [+0.2%, +0.7%] | - | ~ |  |
| `Shapes/tube/signedDistance/float/host` | 4.29 ms | 4.32 ms | +0.6% | [-0.5%, +1.8%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/float/host` | 4.15 ms | 4.10 ms | -1.1% | [-1.6%, -0.7%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/float/host` | 2.23 ms | 2.25 ms | +1.2% | [+0.1%, +2.3%] | - | ~ |  |
| `Shapes/cut-hollow-sphere/signedDistance/float/host` | 1.44 ms | 1.44 ms | -0.4% | [-1.5%, +0.7%] | - | ~ |  |
| `Shapes/wedge/signedDistance/float/host` | 2.08 ms | 2.07 ms | -0.5% | [-2.9%, +2.0%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/float/host` | 25.6 ms | 25.7 ms | +0.3% | [-0.6%, +1.3%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/double/host` | 46.1 ms | 46.1 ms | +0.0% | [-0.1%, +0.1%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/double/host` | 5.38 ms | 5.39 ms | +0.3% | [-1.0%, +1.7%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/double/host` | 4.46 ms | 4.47 ms | +0.1% | [-0.2%, +0.5%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/double/host` | 22.8 ms | 22.6 ms | -1.0% | [-1.9%, -0.1%] | - | ~ |  |
| `Shapes/tube/signedDistance/double/host` | 4.51 ms | 4.54 ms | +0.6% | [-0.7%, +2.0%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/double/host` | 5.20 ms | 5.28 ms | +1.5% | [+0.0%, +3.0%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/double/host` | 2.49 ms | 2.49 ms | +0.0% | [-1.3%, +1.4%] | - | ~ |  |
| `Shapes/cut-hollow-sphere/signedDistance/double/host` | 1.77 ms | 1.76 ms | -0.5% | [-1.3%, +0.3%] | - | ~ |  |
| `Shapes/wedge/signedDistance/double/host` | 2.03 ms | 2.08 ms | +2.0% | [-0.3%, +4.3%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/double/host` | 31.3 ms | 30.9 ms | -1.0% | [-1.8%, -0.2%] | - | ~ |  |
| `SphereCloudBVH/polydisperse/build/float/host` | 56.2 ms | 56.1 ms | -0.2% | [-1.0%, +0.6%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/float/host` | 36.1 ms | 36.2 ms | +0.1% | [-0.3%, +0.4%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/float/host` | 91.6 ms | 92.0 ms | +0.4% | [+0.2%, +0.5%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/build/double/host` | 62.8 ms | 62.7 ms | -0.3% | [-0.7%, +0.1%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/double/host` | 41.4 ms | 41.3 ms | -0.3% | [-0.9%, +0.3%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/double/host` | 106 ms | 106 ms | +0.3% | [-0.4%, +1.0%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 80.0 ms | 72.9 ms | -9.0% | [-16.7%, +0.2%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 292 ms | 289 ms | -0.8% | [-1.2%, -0.3%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 291 ms | 292 ms | +0.3% | [-0.1%, +0.7%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 84.0 ms | 84.0 ms | +0.0% | [-0.7%, +0.7%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 339 ms | 338 ms | -0.3% | [-0.4%, -0.1%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 344 ms | 341 ms | -0.7% | [-0.9%, -0.4%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/float/host` | 165 ms | 166 ms | +0.3% | [-0.0%, +0.6%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/double/host` | 190 ms | 191 ms | +0.4% | [+0.3%, +0.5%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 143 ms | 143 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 89.4 ms | 89.5 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ | surface/leaf 1.60x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 130 ms | 130 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 73.8 ms | 72.7 ms | -1.5% | [-2.9%, -0.1%] | +0.0% | ~ | surface/leaf 1.79x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 59.4 ms | 59.3 ms | -0.2% | [-0.5%, +0.2%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 31.8 ms | 31.9 ms | +0.3% | [-0.3%, +1.0%] | +0.0% | ~ | surface/hit 1.86x |
| `SurfaceParts/boxes/closestSurface/double/host` | 145 ms | 145 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 91.3 ms | 92.1 ms | +0.9% | [-0.5%, +2.3%] | +0.0% | ~ | surface/leaf 1.57x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 143 ms | 145 ms | +1.6% | [+0.0%, +3.2%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 81.0 ms | 81.3 ms | +0.4% | [-0.3%, +1.1%] | +0.0% | ~ | surface/leaf 1.79x |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 66.1 ms | 66.3 ms | +0.2% | [-1.3%, +1.8%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 35.8 ms | 35.9 ms | +0.5% | [+0.2%, +0.9%] | +0.0% | ~ | surface/hit 1.84x |
| `Tape/csg/signedDistance/float/host` | 13.0 ms | 12.9 ms | -0.7% | [-1.8%, +0.5%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/float/host` | 4.57 ms | 4.56 ms | -0.2% | [-1.2%, +0.8%] | - | ~ |  |
| `Tape/smooth/signedDistance/float/host` | 24.9 ms | 24.9 ms | -0.3% | [-1.0%, +0.5%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/float/host` | 39.8 ms | 39.8 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/float/host` | 1.73 ms | 1.74 ms | +1.0% | [-0.3%, +2.2%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/float/host` | 129 µs | 130 µs | +0.7% | [-3.2%, +4.8%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/float/host` | 30.0 ms | 29.9 ms | -0.3% | [-0.7%, +0.1%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/float/host` | 5.68 ms | 5.65 ms | -0.5% | [-1.3%, +0.2%] | - | ~ |  |
| `Tape/chain16/signedDistance/float/host` | 16.3 ms | 16.3 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/float/host` | 4.62 ms | 4.61 ms | -0.2% | [-2.3%, +2.1%] | - | ~ |  |
| `Tape/csg/signedDistance/double/host` | 13.1 ms | 13.1 ms | +0.2% | [+0.0%, +0.3%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/double/host` | 4.61 ms | 4.66 ms | +1.2% | [-1.4%, +3.8%] | - | ~ |  |
| `Tape/smooth/signedDistance/double/host` | 26.1 ms | 26.0 ms | -0.5% | [-1.2%, +0.1%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/double/host` | 41.6 ms | 41.5 ms | -0.1% | [-0.6%, +0.3%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/double/host` | 1.76 ms | 1.74 ms | -1.0% | [-4.2%, +2.2%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/double/host` | 269 µs | 270 µs | +0.3% | [-3.5%, +4.1%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/double/host` | 29.7 ms | 29.8 ms | +0.3% | [-0.3%, +1.0%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/double/host` | 7.65 ms | 7.76 ms | +1.4% | [+0.4%, +2.4%] | - | ~ |  |
| `Tape/chain16/signedDistance/double/host` | 16.3 ms | 16.1 ms | -1.1% | [-1.7%, -0.5%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/double/host` | 7.72 ms | 7.77 ms | +0.5% | [+0.4%, +0.7%] | - | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/host` | 41.9 ms | 41.8 ms | -0.4% | [-0.8%, +0.0%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/host` | 208 ms | 200 ms | -3.6% | [-7.0%, -0.0%] | +0.0% | faster |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/host` | 42.3 ms | 42.2 ms | -0.2% | [-0.4%, -0.0%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/host` | 218 ms | 217 ms | -0.4% | [-0.8%, -0.1%] | +0.0% | ~ |  |
| `Weld/particles/region/float/host` | 7.78 ms | 7.74 ms | -0.5% | [-1.5%, +0.4%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.2 ms | 12.1 ms | -0.4% | [-1.1%, +0.2%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 437 µs | 432 µs | -1.4% | [-4.0%, +1.4%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/float/host` | 907 µs | 906 µs | -0.2% | [-2.0%, +1.7%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.84 ms | 3.82 ms | -0.5% | [-2.0%, +1.1%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.24 ms | 8.25 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.1 ms | 13.1 ms | -0.3% | [-0.9%, +0.2%] | +0.0% | ~ |  |
| `Weld/blocks/region/double/host` | 424 µs | 427 µs | +0.7% | [-3.5%, +5.1%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 970 µs | 970 µs | -0.0% | [-0.9%, +0.9%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.07 ms | 4.06 ms | -0.2% | [-0.9%, +0.5%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/host` | 5.82 ms | 5.81 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/host` | 2.08 ms | 2.07 ms | -0.3% | [-0.8%, +0.3%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/host` | 3.96 ms | 3.92 ms | -0.9% | [-1.5%, -0.3%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/host` | 1.27 ms | 1.28 ms | +0.2% | [-0.1%, +0.5%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/float/host` | 7.62 ms | 7.62 ms | +0.0% | [-0.5%, +0.6%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/host` | 5.96 ms | 5.99 ms | +0.5% | [-0.7%, +1.8%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/host` | 2.18 ms | 2.19 ms | +0.6% | [-0.2%, +1.4%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/host` | 4.06 ms | 4.05 ms | -0.1% | [-0.5%, +0.2%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/host` | 1.38 ms | 1.37 ms | -0.0% | [-0.5%, +0.5%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/double/host` | 8.85 ms | 8.86 ms | +0.1% | [+0.0%, +0.3%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 992.6 s → 991.5 s (-0.1%), the largest peak 1672 MB → 1672 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.7 s | 9.8 s | +0.5% | 640 MB | 641 MB | +0.0% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | +0.3% | 533 MB | 533 MB | -0.0% | ~ |
| `BVHUnion` | 19.5 s | 19.5 s | +0.0% | 974 MB | 975 MB | +0.0% | ~ |
| `BVHUnionMixed` | 7.8 s | 8.2 s | +5.7% | 596 MB | 596 MB | +0.1% | ~ |
| `ClosestPrimitive` | 39.3 s | 39.0 s | -0.6% | 1516 MB | 1516 MB | +0.0% | ~ |
| `ClosestSurface` | 32.6 s | 32.6 s | +0.1% | 1326 MB | 1325 MB | -0.0% | ~ |
| `ConnectedComponents` | 18.3 s | 18.1 s | -0.9% | 968 MB | 969 MB | +0.0% | ~ |
| `Domain` | 21.3 s | 21.1 s | -1.3% | 1109 MB | 1109 MB | -0.0% | ~ |
| `DomainObject` | 18.9 s | 18.6 s | -1.7% | 1003 MB | 1003 MB | -0.0% | ~ |
| `EBGrid` | 14.9 s | 14.8 s | -0.3% | 830 MB | 830 MB | -0.1% | ~ |
| `Fused` | 28.2 s | 27.8 s | -1.5% | 1340 MB | 1340 MB | +0.0% | ~ |
| `LaunchTuning` | 44.7 s | 44.6 s | -0.3% | 1333 MB | 1335 MB | +0.1% | ~ |
| `Mesh` | 16.2 s | 16.4 s | +1.2% | 834 MB | 834 MB | -0.0% | ~ |
| `MeshCSG` | 46.1 s | 45.7 s | -1.0% | 1393 MB | 1394 MB | +0.0% | ~ |
| `MeshClosestPoint` | 14.6 s | 14.4 s | -1.5% | 832 MB | 833 MB | +0.1% | ~ |
| `MeshIngest` | 7.4 s | 7.3 s | -0.8% | 586 MB | 587 MB | +0.1% | ~ |
| `MeshReconcile` | 7.2 s | 7.0 s | -1.4% | 589 MB | 589 MB | +0.0% | ~ |
| `MeshTape` | 48.0 s | 48.3 s | +0.7% | 1428 MB | 1427 MB | -0.0% | ~ |
| `PointCloud` | 7.7 s | 7.7 s | -0.5% | 586 MB | 586 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 3.9 s | -1.4% | 496 MB | 496 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 3.5 s | 3.4 s | -1.6% | 474 MB | 474 MB | +0.0% | ~ |
| `Profiles` | 4.8 s | 4.7 s | -2.0% | 525 MB | 525 MB | +0.0% | ~ |
| `QueryOrder` | 11.5 s | 11.4 s | -1.2% | 758 MB | 758 MB | -0.0% | ~ |
| `Ray` | 42.7 s | 43.0 s | +0.7% | 1364 MB | 1362 MB | -0.1% | ~ |
| `RayCSG` | 38.5 s | 38.3 s | -0.4% | 1261 MB | 1262 MB | +0.1% | ~ |
| `RayCrossing` | 53.9 s | 53.9 s | +0.1% | 1648 MB | 1649 MB | +0.0% | ~ |
| `RayParticles` | 57.4 s | 57.1 s | -0.4% | 1623 MB | 1623 MB | +0.0% | ~ |
| `RayShell` | 44.0 s | 44.0 s | +0.0% | 1319 MB | 1318 MB | -0.0% | ~ |
| `Regions` | 35.2 s | 35.6 s | +0.9% | 1285 MB | 1285 MB | +0.0% | ~ |
| `Render` | 43.3 s | 42.8 s | -1.3% | 1318 MB | 1318 MB | -0.0% | ~ |
| `RenderSection` | 35.4 s | 35.2 s | -0.6% | 1285 MB | 1285 MB | -0.0% | ~ |
| `ShapeFamilies` | 8.7 s | 8.7 s | -0.0% | 584 MB | 584 MB | +0.0% | ~ |
| `Shapes` | 8.7 s | 8.6 s | -1.4% | 585 MB | 585 MB | +0.0% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.0 s | -0.7% | 581 MB | 581 MB | -0.1% | ~ |
| `SphereCloudRays` | 33.4 s | 33.4 s | +0.0% | 1293 MB | 1293 MB | +0.0% | ~ |
| `SphereContacts` | 4.5 s | 4.4 s | -2.3% | 514 MB | 515 MB | +0.1% | ~ |
| `SurfaceParts` | 49.3 s | 49.4 s | +0.2% | 1672 MB | 1672 MB | +0.0% | ~ |
| `Tape` | 20.0 s | 20.4 s | +1.8% | 1069 MB | 1070 MB | +0.1% | ~ |
| `TapeBVHUnion` | 17.8 s | 18.0 s | +1.6% | 938 MB | 938 MB | -0.0% | ~ |
| `Weld` | 32.9 s | 33.2 s | +0.9% | 1288 MB | 1288 MB | +0.0% | ~ |
| `WeldedUnion` | 31.5 s | 31.8 s | +1.0% | 1285 MB | 1285 MB | +0.0% | ~ |
| **all, in both** | 992.6 s | 991.5 s | -0.1% | 1672 MB | 1672 MB | +0.0% | ~ |


Flagged after 2 rounds, and judged on 10 (4 cases): BVHUnionMixed/spheres-capsules-cylinders/query-random/double/host, Ray/mesh/firstHit-handrolled/float/host, Ray/mesh-polygons/firstHit/float/host, RayCSG/scene-tape/firstHit-marched/float/host

These probes compiled to the same code on both sides and were not run (18 cases): BVHRefit (2), ConnectedComponents (4), MeshIngest (8), MeshReconcile (4)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: dc796df5
base-fingerprint: 409c224f11af8ac50894aa074e281da3babf9b7c
head: 5392ecb1
head-fingerprint: 701950cb10a3f921590f898f579719ff2dfc2d72
cases: 468
rounds: 2
reps: 3
date: 2026-12-24
-->

## Device comparison (CUDA): green

**Accepted:** -

`5392ecb1` against `dc796df5` (dc796df5a92c172811c842d1833555923fbe43ca), 2026-12-24.

**VERDICT: no regression (0 major, 0 minor across 468 cases)**

Performance comparison: 0 major, 0 minor, 15 faster, 0 differ, 0 lost, 468 cases

- base: dc796df5 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 5392ecb1 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `BVH/mesh-boxes/ray-nearest-morton/float/hostdevice` | 1.47 ms | 1.47 ms | -0.4% | [-0.8%, +0.0%] | - | ~ | device 12.3x faster than the host |
| `BVH/mesh-boxes/ray-nearest-random/float/hostdevice` | 3.29 ms | 3.27 ms | -0.7% | [-1.0%, -0.3%] | - | ~ | device 8.3x faster than the host |
| `BVH/mesh-boxes/ray-any-morton/float/hostdevice` | 919 µs | 909 µs | -1.0% | [-2.0%, +0.0%] | - | ~ | device 10.9x faster than the host |
| `BVH/mesh-boxes/ray-any-random/float/hostdevice` | 2.04 ms | 2.04 ms | -0.0% | [-0.5%, +0.4%] | - | ~ | device 6.7x faster than the host |
| `BVH/mesh-boxes/point-nearest-morton/float/hostdevice` | 6.25 ms | 6.20 ms | -0.7% | [-1.5%, +0.1%] | - | ~ | device 7.2x faster than the host |
| `BVH/mesh-boxes/point-nearest-random/float/hostdevice` | 11.9 ms | 11.8 ms | -0.3% | [-1.6%, +1.0%] | - | ~ | device 5.3x faster than the host |
| `BVH/mesh-boxes/ray-nearest-morton/double/hostdevice` | 26.4 ms | 26.5 ms | +0.2% | [-0.0%, +0.5%] | - | ~ | device 0.6x faster than the host |
| `BVH/mesh-boxes/ray-nearest-random/double/hostdevice` | 45.3 ms | 45.3 ms | +0.1% | [-0.3%, +0.4%] | - | ~ | device 0.6x faster than the host |
| `BVH/mesh-boxes/ray-any-morton/double/hostdevice` | 16.3 ms | 16.3 ms | +0.3% | [-0.3%, +0.8%] | - | ~ | device 0.6x faster than the host |
| `BVH/mesh-boxes/ray-any-random/double/hostdevice` | 37.9 ms | 37.8 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 0.4x faster than the host |
| `BVH/mesh-boxes/point-nearest-morton/double/hostdevice` | 62.1 ms | 61.8 ms | -0.4% | [-1.9%, +1.2%] | - | ~ | device 0.7x faster than the host |
| `BVH/mesh-boxes/point-nearest-random/double/hostdevice` | 109 ms | 109 ms | -0.1% | [-2.6%, +2.4%] | - | ~ | device 0.6x faster than the host |
| `BVHRefit/uniform/refit/float/hostdevice` | 8.30 ms | 8.24 ms | -0.8% | [-3.3%, +1.7%] | +0.0% | ~ | device 4.9x faster than the host |
| `BVHRefit/uniform/refit/double/hostdevice` | 9.67 ms | 9.73 ms | +0.7% | [+0.0%, +1.3%] | +0.0% | ~ | device 8.3x faster than the host |
| `BVHUnion/spheres/query-morton/float/hostdevice` | 388 µs | 387 µs | -0.1% | [-0.6%, +0.4%] | - | ~ | device 15.2x faster than the host |
| `BVHUnion/spheres/query-random/float/hostdevice` | 845 µs | 846 µs | +0.2% | [+0.0%, +0.3%] | - | ~ | device 9.9x faster than the host |
| `BVHUnion/spheres/query-morton/double/hostdevice` | 4.53 ms | 4.53 ms | +0.1% | [-0.4%, +0.7%] | - | ~ | device 1.3x faster than the host |
| `BVHUnion/spheres/query-random/double/hostdevice` | 4.65 ms | 4.64 ms | -0.2% | [-0.8%, +0.4%] | - | ~ | device 1.9x faster than the host |
| `BVHUnion/capsules-diagonal/query-morton/float/hostdevice` | 583 µs | 583 µs | -0.0% | [-0.6%, +0.5%] | - | ~ | device 13.0x faster than the host |
| `BVHUnion/capsules-diagonal/query-random/float/hostdevice` | 1.38 ms | 1.38 ms | -0.2% | [-0.4%, +0.0%] | - | ~ | device 8.2x faster than the host |
| `BVHUnion/capsules-diagonal/query-morton/double/hostdevice` | 6.76 ms | 6.78 ms | +0.3% | [-0.0%, +0.7%] | - | ~ | device 1.1x faster than the host |
| `BVHUnion/capsules-diagonal/query-random/double/hostdevice` | 7.03 ms | 7.02 ms | -0.2% | [-0.6%, +0.3%] | - | ~ | device 1.7x faster than the host |
| `BVHUnion/cylinders-random/query-morton/float/hostdevice` | 901 µs | 901 µs | +0.0% | [-0.6%, +0.7%] | - | ~ | device 14.3x faster than the host |
| `BVHUnion/cylinders-random/query-random/float/hostdevice` | 2.23 ms | 2.23 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 7.9x faster than the host |
| `BVHUnion/cylinders-random/query-morton/double/hostdevice` | 9.49 ms | 9.47 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 1.4x faster than the host |
| `BVHUnion/cylinders-random/query-random/double/hostdevice` | 10.1 ms | 10.1 ms | -0.3% | [-0.8%, +0.1%] | - | ~ | device 1.8x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-morton/float/hostdevice` | 841 µs | 844 µs | +0.3% | [-0.2%, +0.9%] | - | ~ | device 13.6x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/float/hostdevice` | 2.05 ms | 2.05 ms | +0.1% | [-0.4%, +0.5%] | - | ~ | device 8.0x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-morton/double/hostdevice` | 9.09 ms | 9.07 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 1.3x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/double/hostdevice` | 9.82 ms | 9.84 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 1.7x faster than the host |
| `ClosestPrimitive/csg/closestPrimitive/float/hostdevice` | 359 µs | 360 µs | +0.2% | [-0.0%, +0.4%] | - | ~ | device 10.0x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/float/hostdevice` | 1.51 ms | 1.51 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 5.2x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/hostdevice` | 59.0 ms | 59.0 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 4.6x faster than the host (was 3.3x) |
| `ClosestPrimitive/csg/closestPrimitive/double/hostdevice` | 1.31 ms | 1.31 ms | -0.1% | [-0.2%, -0.1%] | - | ~ | device 2.9x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/double/hostdevice` | 5.45 ms | 5.45 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.6x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/hostdevice` | 522 ms | 521 ms | -0.3% | [-1.0%, +0.4%] | - | ~ | device 0.4x faster than the host (was 0.6x) |
| `ClosestSurface/cloud/closestSurface/float/hostdevice` | 19.9 ms | 19.9 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 3.4x faster than the host |
| `ClosestSurface/cloud/closestLeaf/float/hostdevice` | 8.35 ms | 8.36 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 4.8x faster than the host; surface/leaf 2.39x |
| `ClosestSurface/union/closestSurface/float/hostdevice` | 15.6 ms | 15.6 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 8.0x faster than the host |
| `ClosestSurface/union/closestLeaf/float/hostdevice` | 6.19 ms | 6.19 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 10.0x faster than the host; surface/leaf 2.53x |
| `ClosestSurface/cloud/closestSurface/double/hostdevice` | 146 ms | 146 ms | +0.4% | [-1.2%, +2.2%] | - | ~ | device 0.5x faster than the host |
| `ClosestSurface/cloud/closestLeaf/double/hostdevice` | 60.0 ms | 60.0 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 0.7x faster than the host; surface/leaf 2.44x |
| `ClosestSurface/union/closestSurface/double/hostdevice` | 71.9 ms | 71.9 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.8x faster than the host |
| `ClosestSurface/union/closestLeaf/double/hostdevice` | 28.0 ms | 28.0 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 2.4x faster than the host (was 2.3x); surface/leaf 2.57x |
| `Domain/particles/labels/float/hostdevice` | 4.02 ms | 4.00 ms | -0.3% | [-0.4%, -0.3%] | - | ~ | device 3.5x faster than the host |
| `Domain/particles/labelAt/float/hostdevice` | 2.76 ms | 2.77 ms | +0.4% | [+0.1%, +0.8%] | - | ~ | device 2.5x faster than the host |
| `Domain/particles/surfaceGroups/float/hostdevice` | 114 µs | 116 µs | +1.6% | [+0.4%, +3.0%] | - | ~ | device 12.8x faster than the host |
| `Domain/particles/labels/double/hostdevice` | 7.28 ms | 7.15 ms | -1.8% | [-4.0%, +0.5%] | - | ~ | device 2.0x faster than the host |
| `Domain/particles/labelAt/double/hostdevice` | 3.22 ms | 3.21 ms | -0.3% | [-0.3%, -0.2%] | - | ~ | device 2.2x faster than the host |
| `Domain/particles/surfaceGroups/double/hostdevice` | 117 µs | 118 µs | +0.3% | [-0.8%, +1.3%] | - | ~ | device 12.4x faster than the host |
| `DomainObject/partsWhole/labels/float/hostdevice` | 12.3 ms | 12.3 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 3.5x faster than the host |
| `DomainObject/partsWhole/labelAt/float/hostdevice` | 8.83 ms | 8.82 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 2.6x faster than the host |
| `DomainObject/partsOwn/labels/float/hostdevice` | 271 µs | 272 µs | +0.3% | [-0.2%, +0.9%] | - | ~ | device 2.5x faster than the host; whole/own 45.22x |
| `DomainObject/partsOwn/labelAt/float/hostdevice` | 167 µs | 168 µs | +0.5% | [-0.9%, +1.9%] | - | ~ | device 2.0x faster than the host; whole/own 52.50x |
| `DomainObject/partsWhole/labels/double/hostdevice` | 19.3 ms | 19.4 ms | +0.3% | [+0.1%, +0.4%] | - | ~ | device 2.3x faster than the host |
| `DomainObject/partsWhole/labelAt/double/hostdevice` | 10.5 ms | 10.5 ms | +0.5% | [+0.2%, +0.7%] | - | ~ | device 2.2x faster than the host |
| `DomainObject/partsOwn/labels/double/hostdevice` | 407 µs | 406 µs | -0.4% | [-1.1%, +0.3%] | - | ~ | device 1.7x faster than the host; whole/own 47.83x |
| `DomainObject/partsOwn/labelAt/double/hostdevice` | 224 µs | 225 µs | +0.1% | [-0.6%, +0.8%] | - | ~ | device 1.6x faster than the host (was 1.8x); whole/own 46.96x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/hostdevice` | 10.5 ms | 10.4 ms | -1.0% | [-1.7%, -0.3%] | +0.0% | ~ | device 10.1x faster than the host |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/hostdevice` | 10.4 ms | 10.4 ms | +0.0% | [-0.4%, +0.4%] | +0.0% | ~ | device 9.2x faster than the host; grid/morton 1.00x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/hostdevice` | 17.4 ms | 17.4 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ | device 8.4x faster than the host (was 8.8x); grid/shuffled 0.60x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/hostdevice` | 224 ms | 224 ms | -0.0% | [-1.5%, +3.4%] | +0.0% | ~ | device 0.5x faster than the host |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/hostdevice` | 165 ms | 166 ms | +0.1% | [-2.8%, +2.5%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.36x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/hostdevice` | 283 ms | 284 ms | +0.3% | [-2.4%, +3.0%] | +0.0% | ~ | device 0.4x faster than the host; grid/shuffled 0.79x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/hostdevice` | 27.0 ms | 27.0 ms | -0.3% | [-0.8%, +0.3%] | +0.0% | ~ | device 4.0x faster than the host (was 4.1x) |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/hostdevice` | 29.1 ms | 28.9 ms | -0.7% | [-1.1%, -0.2%] | +0.0% | ~ | device 3.8x faster than the host (was 3.4x); grid/morton 0.93x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/hostdevice` | 61.4 ms | 61.2 ms | -0.3% | [-0.8%, +0.2%] | +0.0% | ~ | device 2.4x faster than the host (was 2.6x); grid/shuffled 0.44x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/hostdevice` | 204 ms | 205 ms | +0.2% | [-0.7%, +1.1%] | +0.0% | ~ | device 0.5x faster than the host |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/hostdevice` | 161 ms | 158 ms | -1.4% | [-3.4%, +0.6%] | +0.0% | ~ | device 0.6x faster than the host (was 0.7x); grid/morton 1.29x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/hostdevice` | 251 ms | 249 ms | -0.7% | [-1.7%, +0.3%] | +0.0% | ~ | device 0.6x faster than the host; grid/shuffled 0.82x |
| `Fused/csg/signedDistance/float/hostdevice` | 48.1 µs | 48.0 µs | -0.2% | [-0.5%, +0.0%] | - | ~ | device 23.3x faster than the host; tape/fused 4.78x |
| `Fused/smooth/signedDistance/float/hostdevice` | 49.8 µs | 49.8 µs | -0.0% | [-0.3%, +0.2%] | - | ~ | device 43.8x faster than the host; tape/fused 7.64x |
| `Fused/chain16/signedDistance/float/hostdevice` | 47.8 µs | 47.8 µs | -0.1% | [-0.2%, +0.1%] | - | ~ | device 9.4x faster than the host; tape/fused 10.69x |
| `Fused/drilled-mesh/signedDistance/float/hostdevice` | 17.3 ms | 17.4 ms | +0.6% | [-0.2%, +1.4%] | - | ~ | device 6.7x faster than the host; tape/fused 1.79x |
| `Fused/drilled-mesh-tape/signedDistance/float/hostdevice` | 31.2 ms | 31.2 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 3.8x faster than the host |
| `Fused/csg/signedDistance/double/hostdevice` | 811 µs | 810 µs | -0.2% | [-0.4%, +0.0%] | - | ~ | device 1.5x faster than the host; tape/fused 1.06x |
| `Fused/smooth/signedDistance/double/hostdevice` | 1.56 ms | 1.55 ms | -0.2% | [-0.4%, -0.0%] | - | ~ | device 1.5x faster than the host; tape/fused 1.12x |
| `Fused/chain16/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 0.6x faster than the host (was 0.6x); tape/fused 1.01x |
| `Fused/drilled-mesh/signedDistance/double/hostdevice` | 284 ms | 285 ms | +0.1% | [-1.1%, +1.2%] | - | ~ | device 0.4x faster than the host; tape/fused 1.00x |
| `Fused/drilled-mesh-tape/signedDistance/double/hostdevice` | 282 ms | 284 ms | +0.4% | [+0.2%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 8.19 ms | 8.19 ms | +0.0% | [-1.1%, +1.1%] | +0.0% | ~ | device 12.1x faster than the host (was 10.8x) |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 8.29 ms | 8.25 ms | -0.5% | [-1.0%, +0.1%] | +0.0% | ~ | device 10.7x faster than the host; default/this 0.99x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 8.29 ms | 8.22 ms | -0.9% | [-1.7%, +0.0%] | +0.0% | ~ | device 11.5x faster than the host (was 10.7x); default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 8.30 ms | 8.37 ms | +0.8% | [+0.1%, +1.6%] | +0.0% | ~ | device 10.9x faster than the host; default/this 0.98x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 712 µs | 709 µs | -0.4% | [-1.0%, +0.1%] | +0.0% | ~ | device 3.7x faster than the host (was 3.6x) |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.84 ms | 1.84 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.38x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.08 ms | 1.08 ms | -0.4% | [-0.9%, +0.2%] | +0.0% | ~ | device 2.4x faster than the host; default/this 0.66x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 853 µs | 855 µs | +0.2% | [-0.5%, +0.9%] | +0.0% | ~ | device 3.0x faster than the host; default/this 0.83x |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 726 µs | 728 µs | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ | device 12.4x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 818 µs | 826 µs | +1.0% | [+0.7%, +1.2%] | +0.0% | ~ | device 10.8x faster than the host; default/this 0.88x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 725 µs | 731 µs | +0.7% | [+0.4%, +1.1%] | +0.0% | ~ | device 12.1x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 721 µs | 722 µs | +0.2% | [-0.3%, +0.7%] | +0.0% | ~ | device 12.1x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 158 ms | 155 ms | -1.4% | [-3.8%, +1.0%] | +0.0% | ~ | device 0.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 161 ms | 160 ms | -0.5% | [-2.6%, +1.6%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.97x |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 161 ms | 161 ms | +0.4% | [-3.2%, +4.2%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.96x |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 161 ms | 159 ms | -1.2% | [-3.5%, +1.2%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.98x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.41 ms | 1.40 ms | -0.1% | [-0.4%, +0.3%] | +0.0% | ~ | device 1.9x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 2.81 ms | 2.81 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | device 0.9x faster than the host; default/this 0.50x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.99 ms | 1.99 ms | +0.1% | [-0.3%, +0.4%] | +0.0% | ~ | device 1.3x faster than the host; default/this 0.71x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.60 ms | 1.61 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.87x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.26 ms | 7.25 ms | -0.1% | [-0.3%, +0.0%] | +0.0% | ~ | device 1.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.30 ms | 7.28 ms | -0.2% | [-0.5%, +0.2%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.25 ms | 7.27 ms | +0.2% | [-0.3%, +0.8%] | +0.0% | ~ | device 1.2x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.30 ms | 7.34 ms | +0.6% | [+0.1%, +1.0%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `TriMeshSDF/w4/query-morton/float/hostdevice` | 8.46 ms | 8.37 ms | -1.1% | [-2.2%, +0.0%] | - | ~ | device 11.2x faster than the host |
| `TriMeshSDF/w4/query-random/float/hostdevice` | 16.6 ms | 16.7 ms | +0.7% | [+0.1%, +1.3%] | - | ~ | device 7.4x faster than the host (was 9.4x) |
| `TriMeshSDF/w4/query-morton/double/hostdevice` | 168 ms | 169 ms | +0.2% | [-3.0%, +3.5%] | - | ~ | device 0.6x faster than the host |
| `TriMeshSDF/w4/query-random/double/hostdevice` | 285 ms | 287 ms | +0.4% | [-0.2%, +1.1%] | - | ~ | device 0.4x faster than the host |
| `MeshSDF/query-morton/float/hostdevice` | 24.6 ms | 24.6 ms | +0.4% | [-0.1%, +0.8%] | - | ~ | device 4.0x faster than the host (was 4.5x) |
| `MeshSDF/query-random/float/hostdevice` | 58.7 ms | 58.7 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 2.5x faster than the host |
| `MeshSDF/query-morton/double/hostdevice` | 159 ms | 156 ms | -1.7% | [-3.5%, +0.0%] | - | ~ | device 0.6x faster than the host |
| `MeshSDF/query-random/double/hostdevice` | 240 ms | 240 ms | +0.1% | [-0.7%, +0.9%] | - | ~ | device 0.7x faster than the host |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.04 ms | 2.05 ms | +0.3% | [-0.4%, +1.0%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.45 ms | 3.44 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 3.0x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.05 ms | 6.05 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 3.9x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 64.1 ms | 63.4 ms | -1.1% | [-1.9%, -0.2%] | - | ~ | device 3.6x faster than the host (was 3.1x) |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 92.6 ms | 94.5 ms | +2.1% | [+1.4%, +2.9%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 234 ms | 234 ms | +0.1% | [-1.4%, +1.6%] | - | ~ | device 3.4x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 24.6 ms | 24.6 ms | +0.0% | [-0.7%, +0.7%] | - | ~ | device 2.0x faster than the host; tape/fused 2.57x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 26.6 ms | 26.7 ms | +0.4% | [-0.7%, +1.6%] | - | ~ | device 2.1x faster than the host; tape/fused 3.54x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 65.4 ms | 65.3 ms | -0.1% | [-1.9%, +1.8%] | - | ~ | device 3.8x faster than the host (was 4.0x); tape/fused 3.59x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 20.7 ms | 21.1 ms | +1.7% | [-3.4%, +5.2%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 38.0 ms | 38.0 ms | +0.1% | [-2.0%, +2.2%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 40.8 ms | 40.9 ms | +0.2% | [-4.5%, +5.1%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 527 ms | 528 ms | +0.2% | [-4.9%, +3.4%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 850 ms | 857 ms | +0.8% | [-0.9%, +2.5%] | - | ~ | device 0.3x faster than the host (was 0.3x) |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.95 s | 1.96 s | +0.7% | [-0.7%, +2.7%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 201 ms | 198 ms | -1.4% | [-7.5%, +5.4%] | - | ~ | device 0.2x faster than the host; tape/fused 2.67x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 301 ms | 305 ms | +1.3% | [-0.6%, +3.1%] | - | ~ | device 0.2x faster than the host; tape/fused 2.81x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 533 ms | 539 ms | +1.1% | [-1.5%, +3.7%] | - | ~ | device 0.5x faster than the host (was 0.5x); tape/fused 3.64x |
| `MeshClosestPoint/tri/closestPoint/float/hostdevice` | 12.1 ms | 11.9 ms | -1.3% | [-2.7%, +0.1%] | - | ~ | device 11.1x faster than the host (was 10.0x) |
| `MeshClosestPoint/mesh/closestPoint/float/hostdevice` | 59.4 ms | 59.4 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 2.5x faster than the host (was 3.0x) |
| `MeshClosestPoint/tri/closestPoint/double/hostdevice` | 260 ms | 255 ms | -1.9% | [-2.4%, -1.4%] | - | ~ | device 0.5x faster than the host (was 0.5x) |
| `MeshClosestPoint/mesh/closestPoint/double/hostdevice` | 243 ms | 243 ms | +0.2% | [-1.1%, +1.5%] | - | ~ | device 0.7x faster than the host |
| `MeshReconcile/armadillo/reconcile-scheduled/float/hostdevice` | 2.66 ms | 2.66 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ | device 15.5x faster than the host |
| `MeshReconcile/armadillo/reconcile-scheduled/double/hostdevice` | 5.31 ms | 5.31 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ | device 10.2x faster than the host |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.27 ms | 1.27 ms | +0.2% | [-0.2%, +0.5%] | - | ~ | device 8.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.27 ms | 1.26 ms | -0.8% | [-1.1%, -0.4%] | - | ~ | device 8.8x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.08 ms | 2.10 ms | +0.7% | [-0.7%, +2.1%] | - | ~ | device 5.4x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.49 ms | 3.49 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 5.6x faster than the host; mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.38 ms | 2.38 ms | -0.1% | [-0.2%, -0.1%] | - | ~ | device 5.0x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.07 ms | 4.07 ms | -0.1% | [-0.5%, +0.2%] | - | ~ | device 3.7x faster than the host; mesh/tape 0.52x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.73 ms | 3.73 ms | -0.1% | [-0.4%, +0.3%] | - | ~ | device 5.4x faster than the host; mesh/view 0.34x |
| `MeshTape/view/frame/float/hostdevice` | 5.34 ms | 5.32 ms | -0.4% | [-1.1%, +0.3%] | - | ~ | device 3.1x faster than the host; mesh/view 0.39x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 27.9 ms | 27.9 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 27.9 ms | 27.9 ms | -0.0% | [-0.6%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.4 ms | 24.3 ms | -0.1% | [-0.9%, +0.8%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.2 ms | 40.4 ms | +0.4% | [+0.1%, +0.8%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.69x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.3 ms | 28.2 ms | -0.3% | [-1.1%, +0.4%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 31.2 ms | 30.9 ms | -0.8% | [-1.3%, -0.4%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.79x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.2 ms | 40.3 ms | +0.2% | [-0.4%, +0.8%] | - | ~ | device 0.5x faster than the host; mesh/view 0.69x |
| `MeshTape/view/frame/double/hostdevice` | 33.5 ms | 33.6 ms | +0.2% | [-0.6%, +1.1%] | - | ~ | device 0.5x faster than the host; mesh/view 0.72x |
| `PointCloudBVH/uniform/closest-morton/float/hostdevice` | 679 µs | 677 µs | -0.2% | [-0.5%, +0.1%] | - | ~ | device 11.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/float/hostdevice` | 1.82 ms | 1.82 ms | +0.2% | [+0.1%, +0.4%] | - | ~ | device 5.7x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/float/hostdevice` | 994 µs | 995 µs | +0.1% | [-0.0%, +0.2%] | - | ~ | device 9.4x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/float/hostdevice` | 4.61 ms | 4.61 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/float/hostdevice` | 2.97 ms | 2.96 ms | -0.4% | [-0.8%, -0.1%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/uniform/closest-morton/double/hostdevice` | 7.09 ms | 7.05 ms | -0.5% | [-0.9%, -0.1%] | - | ~ | device 1.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/double/hostdevice` | 7.78 ms | 7.79 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/double/hostdevice` | 13.3 ms | 13.3 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 0.7x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/double/hostdevice` | 20.9 ms | 20.9 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 1.3x faster than the host (was 1.4x) |
| `PointCloudBVH/uniform/closest8-morton/double/hostdevice` | 11.9 ms | 11.9 ms | -0.1% | [-0.7%, +0.5%] | - | ~ | device 1.4x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/float/hostdevice` | 1.45 ms | 1.45 ms | -0.1% | [-1.4%, +1.2%] | - | ~ | device 6.6x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/float/hostdevice` | 3.88 ms | 3.88 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 3.3x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/float/hostdevice` | 522 µs | 524 µs | +0.4% | [-0.2%, +0.9%] | - | ~ | device 15.7x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/float/hostdevice` | 4.58 ms | 4.54 ms | -0.9% | [-2.1%, +0.3%] | - | ~ | device 6.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/float/hostdevice` | 4.22 ms | 4.23 ms | +0.3% | [-0.5%, +1.1%] | - | ~ | device 5.3x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/double/hostdevice` | 8.07 ms | 8.15 ms | +1.1% | [+0.3%, +1.9%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/double/hostdevice` | 15.7 ms | 15.7 ms | -0.2% | [-0.8%, +0.4%] | - | ~ | device 0.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/double/hostdevice` | 4.01 ms | 4.01 ms | +0.1% | [-0.2%, +0.5%] | - | ~ | device 2.1x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/double/hostdevice` | 17.4 ms | 17.5 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 1.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/double/hostdevice` | 14.7 ms | 14.9 ms | +1.2% | [-0.3%, +2.7%] | - | ~ | device 1.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/float/hostdevice` | 1.59 ms | 1.58 ms | -0.7% | [-1.9%, +0.5%] | - | ~ | device 10.4x faster than the host |
| `PointCloudBVH/sphere/closest-random/float/hostdevice` | 4.59 ms | 4.59 ms | -0.1% | [-0.3%, +0.0%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/float/hostdevice` | 825 µs | 833 µs | +1.0% | [+0.4%, +1.6%] | - | ~ | device 10.3x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/float/hostdevice` | 2.86 ms | 2.86 ms | +0.2% | [-0.2%, +0.7%] | - | ~ | device 6.9x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/float/hostdevice` | 4.13 ms | 4.14 ms | +0.3% | [+0.2%, +0.4%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/double/hostdevice` | 16.5 ms | 16.5 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/closest-random/double/hostdevice` | 21.0 ms | 21.0 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 1.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/double/hostdevice` | 8.94 ms | 8.93 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/double/hostdevice` | 14.5 ms | 14.6 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/double/hostdevice` | 20.4 ms | 20.4 ms | +0.0% | [-0.5%, +0.6%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/float/hostdevice` | 2.75 ms | 2.74 ms | -0.4% | [-0.6%, -0.2%] | - | ~ | device 4.6x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/float/hostdevice` | 6.72 ms | 6.73 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 2.3x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/float/hostdevice` | 1.38 ms | 1.38 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 6.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/float/hostdevice` | 2.72 ms | 2.73 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 7.8x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/float/hostdevice` | 6.39 ms | 6.33 ms | -1.0% | [-1.5%, -0.5%] | - | ~ | device 3.1x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/double/hostdevice` | 33.8 ms | 34.0 ms | +0.5% | [-0.1%, +1.1%] | - | ~ | device 0.4x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/double/hostdevice` | 68.6 ms | 68.4 ms | -0.3% | [-1.0%, +0.4%] | - | ~ | device 0.2x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/double/hostdevice` | 18.5 ms | 18.5 ms | +0.2% | [-0.5%, +0.9%] | - | ~ | device 0.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/double/hostdevice` | 20.8 ms | 20.7 ms | -0.4% | [-0.5%, -0.2%] | - | ~ | device 1.0x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/double/hostdevice` | 38.0 ms | 38.1 ms | +0.2% | [-0.5%, +1.0%] | - | ~ | device 0.5x faster than the host |
| `PointCloudBVHBuild/uniform/build/float/hostdevice` | 11.2 ms | 7.87 ms | -29.9% | [-30.4%, -29.5%] | +0.0% | faster | device 5.8x faster than the host (was 4.1x) |
| `PointCloudBVHBuild/uniform/rebuild/float/hostdevice` | 7.84 ms | 4.75 ms | -39.4% | [-39.5%, -39.3%] | -0.3% | faster | device 7.1x faster than the host (was 4.3x) |
| `PointCloudBVHBuild/uniform/build/double/hostdevice` | 11.3 ms | 7.95 ms | -29.6% | [-29.7%, -29.5%] | +0.0% | faster | device 5.8x faster than the host (was 4.1x) |
| `PointCloudBVHBuild/uniform/rebuild/double/hostdevice` | 8.56 ms | 5.35 ms | -37.5% | [-37.8%, -37.2%] | -0.2% | faster | device 7.0x faster than the host (was 4.4x) |
| `PointCloudHashGridBuild/uniform/build/float/hostdevice` | 4.13 ms | 2.71 ms | -34.4% | [-34.8%, -34.0%] | -0.9% | faster | device 4.4x faster than the host (was 2.9x) |
| `PointCloudHashGridBuild/uniform/rebuild/float/hostdevice` | 2.93 ms | 1.51 ms | -48.5% | [-48.6%, -48.5%] | -0.9% | faster | device 6.0x faster than the host (was 3.1x) |
| `PointCloudHashGridBuild/uniform/build/double/hostdevice` | 4.52 ms | 3.13 ms | -30.7% | [-31.1%, -30.2%] | -0.7% | faster | device 4.2x faster than the host (was 2.6x) |
| `PointCloudHashGridBuild/uniform/rebuild/double/hostdevice` | 3.35 ms | 1.97 ms | -41.2% | [-41.2%, -41.2%] | -0.7% | faster | device 5.2x faster than the host (was 3.1x) |
| `Profiles/nozzle-turned/signedDistance/float/hostdevice` | 361 µs | 361 µs | +0.0% | [-0.0%, +0.1%] | - | ~ | device 51.2x faster than the host |
| `Profiles/nozzle-turned/firstHit/float/hostdevice` | 1.64 ms | 1.64 ms | +0.1% | [-0.3%, +0.4%] | - | ~ | device 1.9x faster than the host |
| `Profiles/nozzle-extruded/signedDistance/float/hostdevice` | 418 µs | 418 µs | +0.0% | [-0.2%, +0.2%] | - | ~ | device 45.8x faster than the host |
| `Profiles/nozzle-extruded/firstHit/float/hostdevice` | 646 µs | 647 µs | +0.2% | [-0.1%, +0.5%] | - | ~ | device 5.7x faster than the host |
| `Profiles/nozzle-turned/signedDistance/double/hostdevice` | 11.7 ms | 11.7 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 1.7x faster than the host |
| `Profiles/nozzle-turned/firstHit/double/hostdevice` | 37.8 ms | 37.8 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 0.1x faster than the host |
| `Profiles/nozzle-extruded/signedDistance/double/hostdevice` | 13.8 ms | 13.8 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 1.5x faster than the host |
| `Profiles/nozzle-extruded/firstHit/double/hostdevice` | 14.6 ms | 14.7 ms | +0.6% | [+0.3%, +0.8%] | - | ~ | device 0.3x faster than the host |
| `QueryOrder/random/mortonOrder/float/hostdevice` | 11.3 ms | 7.23 ms | -35.7% | [-35.8%, -35.7%] | - | faster | device 8.1x faster than the host (was 5.2x) |
| `QueryOrder/armadillo/distance-arrived/float/hostdevice` | 9.16 ms | 9.21 ms | +0.6% | [+0.3%, +0.9%] | +0.0% | ~ | device 4.9x faster than the host |
| `QueryOrder/armadillo/distance-ordered/float/hostdevice` | 7.33 ms | 7.30 ms | -0.3% | [-2.8%, +2.2%] | +0.0% | ~ | device 5.5x faster than the host; arrived/ordered 1.26x |
| `QueryOrder/random/mortonOrder/double/hostdevice` | 11.9 ms | 7.92 ms | -33.6% | [-33.7%, -33.6%] | - | faster | device 7.5x faster than the host (was 5.0x) |
| `QueryOrder/armadillo/distance-arrived/double/hostdevice` | 114 ms | 114 ms | +0.7% | [-1.5%, +2.8%] | +0.0% | ~ | device 0.4x faster than the host |
| `QueryOrder/armadillo/distance-ordered/double/hostdevice` | 80.6 ms | 80.4 ms | -0.2% | [-1.2%, +0.9%] | +0.0% | ~ | device 0.5x faster than the host; arrived/ordered 1.42x |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 660 µs | 659 µs | -0.2% | [-0.9%, +0.6%] | - | ~ | device 12.3x faster than the host; hand/api 0.93x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.27 ms | 1.27 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 8.8x faster than the host; hand/api 0.94x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 616 µs | 616 µs | +0.0% | [-2.0%, +2.1%] | - | ~ | device 11.9x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.19 ms | 1.19 ms | -0.2% | [-0.7%, +0.4%] | - | ~ | device 8.3x faster than the host |
| `Ray/mesh/intersects-morton/float/hostdevice` | 573 µs | 569 µs | -0.6% | [-1.9%, +0.7%] | - | ~ | device 10.6x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.08 ms | 1.08 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 7.7x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.17 ms | 1.16 ms | -0.5% | [-1.0%, +0.0%] | - | ~ | device 7.5x faster than the host; triangles/polygons 0.57x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.46 ms | 2.46 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 5.4x faster than the host; triangles/polygons 0.51x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.04 ms | 1.04 ms | -0.2% | [-0.6%, +0.1%] | - | ~ | device 7.7x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.15 ms | 2.15 ms | -0.2% | [-0.7%, +0.4%] | - | ~ | device 5.7x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 612 µs | 613 µs | +0.2% | [-5.4%, +6.2%] | - | ~ | device 2.5x faster than the host; tape/fused 1.16x |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 699 µs | 663 µs | -5.2% | [-9.9%, +0.0%] | - | ~ | device 2.7x faster than the host (was 2.6x); tape/fused 1.32x (was 1.26x) |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 710 µs | 709 µs | -0.2% | [-0.6%, +0.3%] | - | ~ | device 3.5x faster than the host |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 879 µs | 876 µs | -0.3% | [-0.8%, +0.2%] | - | ~ | device 3.4x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 17.4 ms | 17.3 ms | -0.5% | [-2.4%, +1.3%] | - | ~ | device 0.5x faster than the host; hand/api 0.98x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 28.0 ms | 28.0 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 0.4x faster than the host; hand/api 0.97x |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 16.8 ms | 16.9 ms | +0.5% | [-0.1%, +1.0%] | - | ~ | device 0.5x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 27.0 ms | 27.1 ms | +0.2% | [+0.1%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh/intersects-morton/double/hostdevice` | 14.7 ms | 14.6 ms | -0.4% | [-0.5%, -0.3%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 24.0 ms | 24.0 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 15.3 ms | 15.3 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 0.6x faster than the host; triangles/polygons 1.13x |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 22.5 ms | 22.5 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 0.7x faster than the host (was 0.6x); triangles/polygons 1.24x |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 13.1 ms | 13.2 ms | +0.5% | [-1.1%, +2.2%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 20.1 ms | 20.1 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 0.6x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.24 ms | 1.25 ms | +0.4% | [+0.1%, +0.6%] | - | ~ | device 1.3x faster than the host; tape/fused 1.13x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.37 ms | 2.37 ms | -0.2% | [-0.5%, +0.2%] | - | ~ | device 0.8x faster than the host; tape/fused 1.06x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.40 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 1.9x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.51 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 1.2x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.54 ms | 2.54 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 2.9x faster than the host; marched/traced 3.55x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.99 ms | 2.99 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 2.6x faster than the host; marched/traced 4.63x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 9.02 ms | 9.02 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 4.1x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.9 ms | 13.8 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 3.1x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.44 ms | 2.44 ms | -0.1% | [-0.4%, +0.1%] | - | ~ | device 2.6x faster than the host; marched/traced 12.23x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 6.01 ms | 6.01 ms | +0.1% | [-0.4%, +0.5%] | - | ~ | device 1.3x faster than the host; marched/traced 9.40x |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 29.8 ms | 29.8 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 2.4x faster than the host (was 2.7x) |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 56.7 ms | 56.5 ms | -0.3% | [-0.5%, -0.2%] | - | ~ | device 2.7x faster than the host (was 2.3x) |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.79 ms | 5.79 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 1.6x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 9.81 ms | 9.79 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 6.17 ms | 6.17 ms | -0.0% | [-1.1%, +1.1%] | - | ~ | device 1.1x faster than the host; marched/traced 26.15x |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.6 ms | 10.6 ms | -0.2% | [-0.4%, -0.1%] | - | ~ | device 0.7x faster than the host; marched/traced 24.12x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 162 ms | 161 ms | -0.2% | [-1.0%, +0.6%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 253 ms | 255 ms | +0.9% | [-0.9%, +2.7%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.79 ms | 4.78 ms | -0.2% | [-0.4%, -0.0%] | - | ~ | device 1.4x faster than the host; marched/traced 23.46x |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.3 ms | 12.3 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 0.7x faster than the host; marched/traced 17.54x |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 109 ms | 112 ms | +2.4% | [+1.5%, +3.3%] | - | ~ | device 0.8x faster than the host (was 0.6x) |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 219 ms | 216 ms | -1.6% | [-2.0%, -1.1%] | - | ~ | device 0.5x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 16.7 ms | 16.8 ms | +0.7% | [+0.2%, +1.2%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 23.4 ms | 23.5 ms | +0.1% | [-0.4%, +0.7%] | - | ~ | device 0.6x faster than the host |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 659 µs | 654 µs | -0.6% | [-1.4%, +0.1%] | - | ~ | device 12.4x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.27 ms | 1.26 ms | -0.7% | [-1.0%, -0.4%] | - | ~ | device 8.8x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 659 µs | 663 µs | +0.5% | [-0.8%, +1.9%] | - | ~ | device 12.2x faster than the host; hit/crossing 0.99x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.27 ms | 1.27 ms | +0.3% | [-0.1%, +0.8%] | - | ~ | device 8.8x faster than the host; hit/crossing 0.99x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 739 µs | 737 µs | -0.3% | [-0.4%, -0.2%] | - | ~ | device 3.5x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 886 µs | 883 µs | -0.3% | [-0.7%, +0.2%] | - | ~ | device 3.4x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 598 µs | 599 µs | +0.1% | [-0.1%, +0.3%] | - | ~ | device 3.3x faster than the host; hit/crossing 1.23x |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 621 µs | 623 µs | +0.3% | [-0.1%, +0.7%] | - | ~ | device 3.8x faster than the host; hit/crossing 1.42x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.69 ms | 4.69 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 6.9x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.2 ms | 10.2 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 4.0x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.10 ms | 4.11 ms | +0.3% | [+0.1%, +0.6%] | - | ~ | device 6.9x faster than the host; hit/crossing 1.14x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 8.96 ms | 8.96 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 4.6x faster than the host (was 4.0x); hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 58.1 ms | 58.6 ms | +0.8% | [-1.7%, +3.3%] | - | ~ | device 3.0x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 82.9 ms | 83.1 ms | +0.3% | [-1.2%, +1.8%] | - | ~ | device 2.5x faster than the host (was 2.3x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 47.3 ms | 47.5 ms | +0.4% | [+0.1%, +0.6%] | - | ~ | device 3.0x faster than the host; hit/crossing 1.23x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 62.2 ms | 62.8 ms | +0.9% | [+0.3%, +1.6%] | - | ~ | device 2.8x faster than the host (was 3.2x); hit/crossing 1.32x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 17.3 ms | 17.3 ms | -0.2% | [-2.1%, +1.8%] | - | ~ | device 0.5x faster than the host |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 27.9 ms | 27.9 ms | +0.2% | [-0.2%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 17.3 ms | 17.2 ms | -0.4% | [-1.0%, +0.2%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.01x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 27.9 ms | 28.1 ms | +0.6% | [-0.2%, +1.3%] | - | ~ | device 0.4x faster than the host; hit/crossing 0.99x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.41 ms | -0.1% | [-0.3%, +0.2%] | - | ~ | device 1.9x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.52 ms | +0.2% | [-0.2%, +0.7%] | - | ~ | device 1.2x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.11 ms | 1.11 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 1.9x faster than the host; hit/crossing 1.27x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.16 ms | 1.16 ms | -0.0% | [-0.7%, +0.6%] | - | ~ | device 2.1x faster than the host; hit/crossing 2.17x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 64.0 ms | 63.9 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 0.5x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 121 ms | 121 ms | -0.0% | [-0.7%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 57.5 ms | 58.0 ms | +0.9% | [+0.2%, +1.5%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.10x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 109 ms | 111 ms | +1.8% | [+0.9%, +2.8%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.08x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 476 ms | 478 ms | +0.5% | [-1.9%, +6.9%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 711 ms | 716 ms | +0.7% | [-0.5%, +1.8%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 404 ms | 384 ms | -4.8% | [-11.0%, +1.5%] | - | ~ | device 0.4x faster than the host (was 0.4x); hit/crossing 1.24x (was 1.18x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 519 ms | 529 ms | +1.9% | [+0.1%, +3.6%] | - | ~ | device 0.3x faster than the host; hit/crossing 1.35x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.54 ms | 3.58 ms | +1.1% | [-0.3%, +2.6%] | - | ~ | device 0.9x faster than the host; marched/traced 3.40x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.75 ms | 4.75 ms | +0.1% | [-0.3%, +0.6%] | - | ~ | device 0.7x faster than the host; marched/traced 5.61x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.1 ms | 12.2 ms | +0.2% | [-0.6%, +0.9%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.7 ms | 26.7 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.23 ms | 1.24 ms | +0.5% | [-0.3%, +1.2%] | - | ~ | device 1.8x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.83 ms | 1.83 ms | +0.2% | [-0.4%, +0.8%] | - | ~ | device 1.2x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 95.5 µs | 93.0 µs | -2.6% | [-3.8%, -1.4%] | - | ~ | device 8.0x faster than the host |
| `RayParticles/armadillo/step-random/float/hostdevice` | 145 µs | 144 µs | -0.2% | [-0.6%, +0.2%] | - | ~ | device 6.0x faster than the host |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 822 µs | 823 µs | +0.1% | [-0.2%, +0.4%] | - | ~ | device 2.9x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 961 µs | 961 µs | +0.0% | [-0.3%, +0.3%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 35.1 ms | 34.2 ms | -2.5% | [-6.2%, +1.3%] | - | ~ | device 0.1x faster than the host (was 0.1x); marched/traced 3.52x (was 3.40x) |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 35.7 ms | 36.2 ms | +1.3% | [+0.7%, +1.8%] | - | ~ | device 0.1x faster than the host (was 0.1x); marched/traced 6.44x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 119 ms | 120 ms | +0.9% | [-0.2%, +2.0%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 236 ms | 233 ms | -1.1% | [-3.0%, +0.9%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 16.5 ms | 15.8 ms | -4.5% | [-11.4%, +3.0%] | - | ~ | device 0.1x faster than the host (was 0.1x) |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 21.2 ms | 21.0 ms | -0.9% | [-1.2%, -0.6%] | - | ~ | device 0.1x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.01 ms | 1.05 ms | +3.6% | [-3.1%, +10.7%] | - | ~ | device 0.8x faster than the host (was 0.8x) |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.21 ms | 2.21 ms | -0.3% | [-1.0%, +0.5%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 5.97 ms | 5.97 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.74 ms | 6.72 ms | -0.4% | [-0.9%, +0.1%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 22.9 ms | 23.5 ms | +2.5% | [+0.4%, +4.7%] | - | ~ | device 2.0x faster than the host; marched/traced 2.68x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.4 ms | 28.4 ms | +0.1% | [-0.4%, +0.5%] | - | ~ | device 1.7x faster than the host; marched/traced 3.72x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 62.8 ms | 63.0 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 3.5x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 105 ms | 106 ms | +1.0% | [-2.3%, +4.3%] | - | ~ | device 2.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 13.8 ms | 13.9 ms | +0.5% | [-1.0%, +1.9%] | - | ~ | device 3.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.4 ms | 17.6 ms | +1.1% | [+0.1%, +2.1%] | - | ~ | device 2.8x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 304 ms | 297 ms | -2.4% | [-8.0%, +3.4%] | - | ~ | device 0.2x faster than the host; marched/traced 1.89x (was 1.83x) |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 349 ms | 346 ms | -0.9% | [-1.5%, -0.3%] | - | ~ | device 0.2x faster than the host; marched/traced 2.86x |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 557 ms | 561 ms | +0.6% | [+0.1%, +1.1%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 989 ms | 990 ms | +0.2% | [-1.0%, +1.3%] | - | ~ | device 0.3x faster than the host (was 0.3x) |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 187 ms | 183 ms | -2.4% | [-5.1%, +0.2%] | - | ~ | device 0.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 244 ms | 229 ms | -6.4% | [-14.3%, +2.4%] | - | ~ | device 0.2x faster than the host (was 0.2x) |
| `Regions/particles/region/float/hostdevice` | 2.76 ms | 2.75 ms | -0.3% | [-0.8%, +0.3%] | - | ~ | device 2.7x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.65 ms | 3.66 ms | +0.1% | [-0.6%, +0.8%] | - | ~ | device 3.5x faster than the host |
| `Regions/particles/regionByRegion/float/hostdevice` | 94.4 ms | 95.4 ms | +1.1% | [+1.0%, +1.2%] | - | ~ | device 3.2x faster than the host (was 3.1x); one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/hostdevice` | 3.74 ms | 3.74 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 3.6x faster than the host |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 7.55 ms | 7.54 ms | -0.2% | [-0.3%, -0.0%] | - | ~ | device 2.0x faster than the host |
| `Regions/assembly/firstHit/float/hostdevice` | 5.99 ms | 5.98 ms | -0.2% | [-0.4%, -0.0%] | - | ~ | device 1.3x faster than the host; regions/hit 1.26x |
| `Regions/particles/region/double/hostdevice` | 3.68 ms | 3.69 ms | +0.4% | [-0.1%, +0.8%] | - | ~ | device 2.0x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.64 ms | 5.63 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 2.3x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 128 ms | 126 ms | -1.0% | [-1.6%, -0.3%] | - | ~ | device 2.8x faster than the host; one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/hostdevice` | 5.83 ms | 5.84 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 2.3x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 14.9 ms | 14.9 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 1.0x faster than the host |
| `Regions/assembly/firstHit/double/hostdevice` | 12.1 ms | 12.1 ms | +0.1% | [-0.3%, +0.4%] | - | ~ | device 0.7x faster than the host; regions/hit 1.23x |
| `Render/csg/frame/float/hostdevice` | 2.60 ms | 2.59 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.59 ms | 2.59 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.09 ms | 2.09 ms | -0.1% | [-0.9%, +0.7%] | - | ~ | device 5.5x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.73 ms | 5.73 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.73 ms | 5.74 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 24.4 ms | 24.3 ms | -0.6% | [-1.4%, +0.3%] | - | ~ | device 0.5x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.2 ms | -0.1% | [-0.5%, +0.2%] | - | ~ | device 2.2x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.5 ms | 34.4 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 1.1x faster than the host |
| `ShapeFamilies/icosahedron/signedDistance/float/hostdevice` | 393 µs | 393 µs | +0.1% | [+0.0%, +0.1%] | - | ~ | device 17.1x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/float/hostdevice` | 207 µs | 207 µs | +0.0% | [-0.1%, +0.2%] | - | ~ | device 22.9x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/float/hostdevice` | 48.2 µs | 48.3 µs | +0.3% | [-0.2%, +0.8%] | - | ~ | device 26.4x faster than the host |
| `ShapeFamilies/hyperboloid/signedDistance/float/hostdevice` | 270 µs | 270 µs | -0.1% | [-0.2%, +0.1%] | - | ~ | device 18.7x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/hostdevice` | 277 µs | 277 µs | +0.2% | [-0.0%, +0.5%] | - | ~ | device 17.7x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/float/hostdevice` | 48.4 µs | 48.3 µs | -0.1% | [-0.3%, +0.1%] | - | ~ | device 66.2x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/float/hostdevice` | 90.8 µs | 90.8 µs | -0.0% | [-0.1%, +0.1%] | - | ~ | device 40.8x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/float/hostdevice` | 47.9 µs | 47.8 µs | -0.1% | [-0.4%, +0.2%] | - | ~ | device 9.8x faster than the host |
| `ShapeFamilies/vesica/signedDistance/float/hostdevice` | 48.2 µs | 48.1 µs | -0.3% | [-0.8%, +0.1%] | - | ~ | device 17.3x faster than the host |
| `ShapeFamilies/helix/signedDistance/float/hostdevice` | 297 µs | 297 µs | +0.0% | [-0.0%, +0.1%] | - | ~ | device 31.8x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/float/hostdevice` | 48.0 µs | 48.0 µs | -0.0% | [-0.2%, +0.2%] | - | ~ | device 37.6x faster than the host |
| `ShapeFamilies/ray-forms/firstHit/float/hostdevice` | 2.27 ms | 2.26 ms | -0.7% | [-1.2%, -0.3%] | - | ~ | device 3.7x faster than the host |
| `ShapeFamilies/icosahedron/signedDistance/double/hostdevice` | 8.51 ms | 8.51 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/double/hostdevice` | 4.46 ms | 4.46 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.1x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/double/hostdevice` | 909 µs | 908 µs | -0.1% | [-0.2%, -0.1%] | - | ~ | device 1.4x faster than the host |
| `ShapeFamilies/hyperboloid/signedDistance/double/hostdevice` | 25.0 ms | 25.0 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 0.4x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/hostdevice` | 25.2 ms | 25.2 ms | +0.1% | [+0.1%, +0.2%] | - | ~ | device 0.3x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/double/hostdevice` | 1.77 ms | 1.77 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.2x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/double/hostdevice` | 5.00 ms | 5.00 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.2x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/double/hostdevice` | 381 µs | 380 µs | -0.2% | [-0.5%, +0.1%] | - | ~ | device 1.6x faster than the host (was 1.5x) |
| `ShapeFamilies/vesica/signedDistance/double/hostdevice` | 885 µs | 885 µs | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.2x faster than the host |
| `ShapeFamilies/helix/signedDistance/double/hostdevice` | 14.6 ms | 14.6 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 0.9x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/double/hostdevice` | 1.13 ms | 1.13 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 3.5x faster than the host |
| `ShapeFamilies/ray-forms/firstHit/double/hostdevice` | 10.5 ms | 10.4 ms | -0.3% | [-0.8%, +0.2%] | - | ~ | device 0.8x faster than the host |
| `Shapes/ellipsoid/signedDistance/float/hostdevice` | 155 µs | 155 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 33.2x faster than the host |
| `Shapes/capped-cone/signedDistance/float/hostdevice` | 47.6 µs | 47.7 µs | +0.1% | [-0.3%, +0.5%] | - | ~ | device 18.2x faster than the host (was 19.1x) |
| `Shapes/round-cone/signedDistance/float/hostdevice` | 47.8 µs | 47.9 µs | +0.2% | [-0.1%, +0.5%] | - | ~ | device 15.2x faster than the host |
| `Shapes/polygon-prism/signedDistance/float/hostdevice` | 51.7 µs | 48.2 µs | -6.8% | [-12.5%, -0.2%] | - | faster | device 64.3x faster than the host (was 61.3x) |
| `Shapes/tube/signedDistance/float/hostdevice` | 47.8 µs | 47.8 µs | -0.0% | [-0.6%, +0.5%] | - | ~ | device 15.6x faster than the host |
| `Shapes/capped-torus/signedDistance/float/hostdevice` | 48.1 µs | 48.0 µs | -0.2% | [-0.7%, +0.4%] | - | ~ | device 17.2x faster than the host |
| `Shapes/cut-sphere/signedDistance/float/hostdevice` | 48.0 µs | 47.8 µs | -0.4% | [-0.9%, +0.1%] | - | ~ | device 9.8x faster than the host |
| `Shapes/cut-hollow-sphere/signedDistance/float/hostdevice` | 47.7 µs | 47.6 µs | -0.1% | [-0.3%, +0.1%] | - | ~ | device 7.4x faster than the host |
| `Shapes/wedge/signedDistance/float/hostdevice` | 48.0 µs | 47.7 µs | -0.7% | [-1.5%, +0.2%] | - | ~ | device 8.6x faster than the host |
| `Shapes/ray-forms/firstHit/float/hostdevice` | 558 µs | 558 µs | +0.1% | [-0.1%, +0.3%] | - | ~ | device 8.2x faster than the host |
| `Shapes/ellipsoid/signedDistance/double/hostdevice` | 7.23 ms | 7.24 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 1.0x faster than the host |
| `Shapes/capped-cone/signedDistance/double/hostdevice` | 492 µs | 492 µs | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.0x faster than the host |
| `Shapes/round-cone/signedDistance/double/hostdevice` | 421 µs | 421 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.8x faster than the host |
| `Shapes/polygon-prism/signedDistance/double/hostdevice` | 1.69 ms | 1.69 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Shapes/tube/signedDistance/double/hostdevice` | 358 µs | 358 µs | +0.0% | [-0.0%, +0.1%] | - | ~ | device 2.3x faster than the host |
| `Shapes/capped-torus/signedDistance/double/hostdevice` | 670 µs | 669 µs | -0.1% | [-0.1%, +0.0%] | - | ~ | device 1.6x faster than the host |
| `Shapes/cut-sphere/signedDistance/double/hostdevice` | 414 µs | 413 µs | -0.0% | [-0.1%, -0.0%] | - | ~ | device 1.4x faster than the host (was 1.3x) |
| `Shapes/cut-hollow-sphere/signedDistance/double/hostdevice` | 339 µs | 338 µs | -0.1% | [-0.2%, +0.1%] | - | ~ | device 1.4x faster than the host (was 1.3x) |
| `Shapes/wedge/signedDistance/double/hostdevice` | 154 µs | 154 µs | -0.1% | [-0.2%, +0.0%] | - | ~ | device 2.9x faster than the host (was 2.7x) |
| `Shapes/ray-forms/firstHit/double/hostdevice` | 8.05 ms | 8.02 ms | -0.3% | [-0.7%, +0.0%] | - | ~ | device 0.7x faster than the host |
| `SphereCloudBVH/polydisperse/closest-morton/float/hostdevice` | 886 µs | 888 µs | +0.2% | [-0.7%, +1.0%] | +0.0% | ~ | device 10.5x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/float/hostdevice` | 2.65 ms | 2.65 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ | device 4.8x faster than the host |
| `SphereCloudBVH/polydisperse/build/float/hostdevice` | 12.0 ms | 8.62 ms | -28.0% | [-28.1%, -27.9%] | +0.0% | faster | device 5.7x faster than the host (was 4.1x) |
| `SphereCloudBVH/polydisperse/rebuild/float/hostdevice` | 8.49 ms | 5.18 ms | -39.0% | [-39.6%, -38.4%] | -0.3% | faster | device 6.9x faster than the host (was 4.2x) |
| `SphereCloudBVH/polydisperse/closest-morton/double/hostdevice` | 13.0 ms | 13.0 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | device 0.8x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/double/hostdevice` | 14.4 ms | 14.4 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ | device 1.0x faster than the host |
| `SphereCloudBVH/polydisperse/build/double/hostdevice` | 12.4 ms | 9.08 ms | -27.0% | [-27.0%, -26.9%] | +0.0% | faster | device 5.6x faster than the host (was 4.2x) |
| `SphereCloudBVH/polydisperse/rebuild/double/hostdevice` | 9.49 ms | 6.20 ms | -34.6% | [-34.9%, -34.3%] | -0.2% | faster | device 6.7x faster than the host (was 4.4x) |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 2.93 ms | 2.93 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ | device 4.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.72 ms | 4.73 ms | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ | device 3.1x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.6 ms | 16.7 ms | +0.2% | [+0.2%, +0.3%] | +0.0% | ~ | device 3.4x faster than the host; tape/fused 1.38x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.0 ms | 24.0 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ | device 2.5x faster than the host; tape/fused 1.27x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 22.9 ms | 22.9 ms | -0.0% | [-0.1%, +0.1%] | +0.0% | ~ | device 2.5x faster than the host (was 2.8x) |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.4 ms | 30.5 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ | device 2.1x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 41.6 ms | 41.3 ms | -0.7% | [-1.4%, +0.1%] | +0.0% | ~ | device 0.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 43.0 ms | 42.6 ms | -1.1% | [-2.0%, -0.1%] | +0.0% | ~ | device 0.4x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 116 ms | 116 ms | +0.2% | [-3.1%, +3.6%] | +0.0% | ~ | device 0.5x faster than the host; tape/fused 1.04x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 117 ms | 118 ms | +0.9% | [+0.1%, +1.7%] | +0.0% | ~ | device 0.6x faster than the host; tape/fused 1.06x |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 120 ms | 120 ms | -0.1% | [-2.1%, +2.0%] | +0.0% | ~ | device 0.5x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 127 ms | 125 ms | -1.0% | [-5.4%, +3.6%] | +0.0% | ~ | device 0.6x faster than the host |
| `SphereContacts/polydisperse/force-morton/float/hostdevice` | 1.59 ms | 1.59 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ | device 10.7x faster than the host |
| `SphereContacts/polydisperse/force-morton/double/hostdevice` | 31.1 ms | 31.1 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | device 0.6x faster than the host |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 9.29 ms | 9.30 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 11.4x faster than the host |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.90 ms | 5.89 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 10.1x faster than the host; surface/leaf 1.58x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 96.9 ms | 97.4 ms | +0.5% | [-0.6%, +1.6%] | - | ~ | device 3.8x faster than the host (was 4.0x) |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 63.4 ms | 63.4 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 3.3x faster than the host; surface/leaf 1.54x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 29.4 ms | 29.4 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 4.3x faster than the host (was 5.0x) |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 9.87 ms | 9.90 ms | +0.2% | [+0.2%, +0.3%] | - | ~ | device 4.0x faster than the host; surface/hit 2.97x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.1 ms | 59.0 ms | -0.1% | [-0.1%, -0.1%] | - | ~ | device 1.8x faster than the host |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 38.9 ms | 38.9 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.5x faster than the host (was 1.7x); surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 788 ms | 782 ms | -0.7% | [-1.0%, -0.5%] | - | ~ | device 0.5x faster than the host (was 0.5x) |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 527 ms | 530 ms | +0.6% | [-0.3%, +1.5%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.48x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 309 ms | 310 ms | +0.3% | [-2.2%, +2.8%] | - | ~ | device 0.4x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 117 ms | 120 ms | +2.3% | [+0.8%, +3.7%] | - | ~ | device 0.4x faster than the host; surface/hit 2.59x |
| `Tape/csg/signedDistance/float/hostdevice` | 229 µs | 229 µs | +0.1% | [-0.3%, +0.5%] | - | ~ | device 10.9x faster than the host |
| `Tape/csg-handwritten/signedDistance/float/hostdevice` | 47.9 µs | 47.9 µs | +0.0% | [-0.2%, +0.2%] | - | ~ | device 24.1x faster than the host |
| `Tape/smooth/signedDistance/float/hostdevice` | 381 µs | 380 µs | -0.1% | [-0.5%, +0.2%] | - | ~ | device 12.0x faster than the host |
| `Tape/union64/signedDistance/float/hostdevice` | 1.61 ms | 1.62 ms | +0.7% | [+0.5%, +0.9%] | - | ~ | device 8.7x faster than the host |
| `Tape/sphere/signedDistance/float/hostdevice` | 75.6 µs | 75.8 µs | +0.3% | [+0.0%, +0.6%] | - | ~ | device 6.9x faster than the host (was 7.2x) |
| `Tape/sphere-handwritten/signedDistance/float/hostdevice` | 47.5 µs | 47.3 µs | -0.6% | [-0.7%, -0.4%] | - | ~ | device 4.8x faster than the host |
| `Tape/sphere/signedDistance-x16/float/hostdevice` | 692 µs | 698 µs | +0.8% | [-0.8%, +2.6%] | - | ~ | device 9.8x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/float/hostdevice` | 133 µs | 133 µs | -0.2% | [-0.2%, -0.1%] | - | ~ | device 11.6x faster than the host (was 12.0x) |
| `Tape/chain16/signedDistance/float/hostdevice` | 512 µs | 511 µs | -0.1% | [-0.2%, +0.0%] | - | ~ | device 7.0x faster than the host |
| `Tape/chain16-handwritten/signedDistance/float/hostdevice` | 48.4 µs | 48.4 µs | +0.0% | [-0.6%, +0.7%] | - | ~ | device 26.7x faster than the host |
| `Tape/csg/signedDistance/double/hostdevice` | 858 µs | 860 µs | +0.2% | [+0.1%, +0.2%] | - | ~ | device 3.0x faster than the host |
| `Tape/csg-handwritten/signedDistance/double/hostdevice` | 810 µs | 810 µs | -0.0% | [-0.0%, -0.0%] | - | ~ | device 1.5x faster than the host (was 1.5x) |
| `Tape/smooth/signedDistance/double/hostdevice` | 1.73 ms | 1.74 ms | +0.1% | [+0.1%, +0.2%] | - | ~ | device 2.8x faster than the host |
| `Tape/union64/signedDistance/double/hostdevice` | 6.65 ms | 6.64 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `Tape/sphere/signedDistance/double/hostdevice` | 192 µs | 192 µs | -0.0% | [-0.3%, +0.3%] | - | ~ | device 3.0x faster than the host |
| `Tape/sphere-handwritten/signedDistance/double/hostdevice` | 163 µs | 163 µs | +0.0% | [-0.3%, +0.3%] | - | ~ | device 2.0x faster than the host (was 2.2x) |
| `Tape/sphere/signedDistance-x16/double/hostdevice` | 2.77 ms | 2.78 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 2.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/double/hostdevice` | 2.50 ms | 2.50 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `Tape/chain16/signedDistance/double/hostdevice` | 2.13 ms | 2.13 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 1.7x faster than the host |
| `Tape/chain16-handwritten/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.0x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/hostdevice` | 1.67 ms | 1.68 ms | +0.7% | [+0.3%, +1.2%] | - | ~ | device 7.8x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/hostdevice` | 3.82 ms | 3.82 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 10.7x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/hostdevice` | 6.51 ms | 6.51 ms | -0.0% | [-0.0%, -0.0%] | - | ~ | device 2.6x faster than the host (was 2.5x) |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/hostdevice` | 17.8 ms | 17.8 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 2.7x faster than the host (was 3.1x) |
| `Weld/particles/region/float/hostdevice` | 3.58 ms | 3.59 ms | +0.2% | [-0.7%, +1.0%] | - | ~ | device 2.2x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 4.44 ms | 4.45 ms | +0.3% | [-0.1%, +0.6%] | - | ~ | device 3.0x faster than the host |
| `Weld/blocks/region/float/hostdevice` | 211 µs | 211 µs | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.9x faster than the host |
| `Weld/blocks/closestSurface/float/hostdevice` | 860 µs | 861 µs | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.0x faster than the host |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.19 ms | 2.19 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 1.8x faster than the host |
| `Weld/particles/region/double/hostdevice` | 4.91 ms | 4.89 ms | -0.4% | [-0.6%, -0.1%] | - | ~ | device 1.7x faster than the host |
| `Weld/particles/regionDistances/double/hostdevice` | 7.30 ms | 7.20 ms | -1.4% | [-2.7%, -0.1%] | - | ~ | device 1.9x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 263 µs | 265 µs | +0.5% | [+0.1%, +1.0%] | - | ~ | device 1.4x faster than the host (was 1.5x) |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.21 ms | 1.21 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 0.8x faster than the host (was 0.7x) |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.51 ms | 3.51 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.2x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/hostdevice` | 988 µs | 987 µs | -0.1% | [-0.1%, -0.1%] | - | ~ | device 7.3x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/hostdevice` | 517 µs | 517 µs | -0.0% | [-0.4%, +0.3%] | - | ~ | device 5.2x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/hostdevice` | 621 µs | 618 µs | -0.5% | [-0.8%, -0.1%] | - | ~ | device 6.2x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/hostdevice` | 259 µs | 259 µs | +0.1% | [-0.3%, +0.4%] | - | ~ | device 6.0x faster than the host |
| `WeldedUnion/blocks-bvh/firstHit/float/hostdevice` | 23.9 ms | 23.8 ms | -0.5% | [-1.2%, +0.2%] | - | ~ | device 0.5x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/hostdevice` | 3.60 ms | 3.60 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 1.9x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/hostdevice` | 1.60 ms | 1.61 ms | +0.5% | [+0.2%, +0.7%] | - | ~ | device 1.7x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/hostdevice` | 2.18 ms | 2.18 ms | -0.2% | [-1.2%, +0.9%] | - | ~ | device 1.8x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/hostdevice` | 3.72 ms | 3.71 ms | -0.3% | [-0.7%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `WeldedUnion/blocks-bvh/firstHit/double/hostdevice` | 72.0 ms | 72.1 ms | +0.1% | [-3.9%, +4.2%] | - | ~ | device 0.2x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 7528.7 s → 7504.3 s (-0.3%), the largest peak 7151 MB → 7151 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.7 s | 14.2 s | -3.2% | 661 MB | 661 MB | +0.1% | ~ |
| `BVHRefit` | 7.5 s | 7.6 s | +0.1% | 568 MB | 569 MB | +0.1% | ~ |
| `BVHUnion` | 26.6 s | 26.1 s | -1.9% | 1084 MB | 1085 MB | +0.0% | ~ |
| `BVHUnionMixed` | 12.2 s | 11.7 s | -3.8% | 679 MB | 679 MB | +0.1% | ~ |
| `ClosestPrimitive` | 182.8 s | 180.1 s | -1.5% | 1642 MB | 1642 MB | +0.0% | ~ |
| `ClosestSurface` | 203.5 s | 201.8 s | -0.8% | 1758 MB | 1758 MB | +0.0% | ~ |
| `ConnectedComponents` | 25.2 s | 24.6 s | -2.1% | 1106 MB | 1106 MB | -0.0% | ~ |
| `Domain` | 69.7 s | 68.6 s | -1.5% | 1155 MB | 1156 MB | +0.0% | ~ |
| `DomainObject` | 68.2 s | 67.3 s | -1.3% | 1115 MB | 1116 MB | +0.0% | ~ |
| `EBGrid` | 21.3 s | 20.6 s | -3.0% | 809 MB | 809 MB | -0.0% | ~ |
| `Fused` | 62.7 s | 63.4 s | +1.1% | 1335 MB | 1335 MB | +0.0% | ~ |
| `LaunchTuning` | 609.9 s | 610.2 s | +0.1% | 4158 MB | 4158 MB | +0.0% | ~ |
| `Mesh` | 23.1 s | 22.9 s | -1.1% | 866 MB | 866 MB | +0.1% | ~ |
| `MeshCSG` | 465.3 s | 459.5 s | -1.2% | 6423 MB | 6423 MB | -0.0% | ~ |
| `MeshClosestPoint` | 19.7 s | 19.9 s | +1.1% | 818 MB | 818 MB | +0.0% | ~ |
| `MeshIngest` | 11.7 s | 11.5 s | -1.9% | 593 MB | 593 MB | +0.1% | ~ |
| `MeshReconcile` | 11.4 s | 11.3 s | -0.5% | 570 MB | 570 MB | +0.1% | ~ |
| `MeshTape` | 923.7 s | 923.4 s | -0.0% | 7151 MB | 7151 MB | +0.0% | ~ |
| `PointCloud` | 13.4 s | 13.6 s | +1.9% | 623 MB | 623 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 8.1 s | 8.1 s | +0.4% | 568 MB | 569 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 7.4 s | 7.4 s | -0.9% | 569 MB | 569 MB | +0.1% | ~ |
| `Profiles` | 11.7 s | 11.8 s | +0.8% | 568 MB | 569 MB | +0.1% | ~ |
| `QueryOrder` | 17.0 s | 16.7 s | -1.7% | 749 MB | 750 MB | +0.1% | ~ |
| `Ray` | 213.6 s | 213.7 s | +0.1% | 4060 MB | 4061 MB | +0.0% | ~ |
| `RayCSG` | 245.0 s | 244.2 s | -0.3% | 4342 MB | 4342 MB | +0.0% | ~ |
| `RayCrossing` | 507.8 s | 509.6 s | +0.4% | 4438 MB | 4439 MB | +0.0% | ~ |
| `RayParticles` | 836.9 s | 836.8 s | -0.0% | 6023 MB | 6024 MB | +0.0% | ~ |
| `RayShell` | 490.8 s | 491.3 s | +0.1% | 5853 MB | 5853 MB | +0.0% | ~ |
| `Regions` | 425.9 s | 424.5 s | -0.3% | 4603 MB | 4603 MB | -0.0% | ~ |
| `Render` | 300.5 s | 299.0 s | -0.5% | 6011 MB | 6011 MB | +0.0% | ~ |
| `RenderSection` | 347.5 s | 343.9 s | -1.0% | 6690 MB | 6692 MB | +0.0% | ~ |
| `ShapeFamilies` | 22.9 s | 22.7 s | -1.1% | 630 MB | 630 MB | +0.0% | ~ |
| `Shapes` | 22.7 s | 22.9 s | +0.7% | 644 MB | 644 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.2 s | 9.4 s | +2.3% | 569 MB | 569 MB | +0.1% | ~ |
| `SphereCloudRays` | 196.5 s | 197.2 s | +0.4% | 4213 MB | 4218 MB | +0.1% | ~ |
| `SphereContacts` | 8.3 s | 8.6 s | +3.0% | 568 MB | 569 MB | +0.1% | ~ |
| `SurfaceParts` | 465.4 s | 463.5 s | -0.4% | 4817 MB | 4817 MB | +0.0% | ~ |
| `Tape` | 72.4 s | 72.0 s | -0.5% | 1148 MB | 1148 MB | +0.0% | ~ |
| `TapeBVHUnion` | 52.7 s | 52.3 s | -0.7% | 1088 MB | 1089 MB | +0.0% | ~ |
| `Weld` | 283.3 s | 281.8 s | -0.5% | 4687 MB | 4687 MB | +0.0% | ~ |
| `WeldedUnion` | 210.7 s | 208.3 s | -1.1% | 4129 MB | 4129 MB | +0.0% | ~ |
| **all, in both** | 7528.7 s | 7504.3 s | -0.3% | 7151 MB | 7151 MB | +0.0% | ~ |

Device kernels: 252 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 22 gone. Spills are bytes stored/loaded per thread.


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (7 cases): ClosestSurface/cloud/closestSurface/double/hostdevice, EBGrid/TriMeshSDF/armadillo/distance-grid/double/hostdevice, EBGrid/TriMeshSDF/armadillo/distance-morton/double/hostdevice, MeshCSG/union-tape/firstHit-morton/double/hostdevice, MeshCSG/smooth-tape/firstHit-morton/double/hostdevice, MeshCSG/smooth-tape/frame/double/hostdevice, RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice

<!-- END receipt cuda -->
