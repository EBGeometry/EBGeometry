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
base: 841bb549
base-fingerprint: 4c734cce88e8677911e72ec8bf0864fed080caa3
head: b2f00db2
head-fingerprint: b80ead587d0bfcca9acac85d00b512b47cc29c26
cases: 390
rounds: 2
reps: 3
date: 2026-12-25
-->

## Host comparison: yellow

**Accepted:** Accept as compilation noise.

`b2f00db2` against `841bb549` (841bb549bef85c0f20e64468fecdfa5d1a876cb6), 2026-12-25.

**VERDICT: 1 minor regression; look at it before accepting (see Flagged above)**

Performance comparison: 0 major, 1 minor, 2 faster, 0 differ, 0 lost, 390 cases

- base: 841bb549 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: b2f00db2 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `BVH/mesh-boxes/ray-nearest/float/host` | 261 ms | 261 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-any/float/host` | 139 ms | 140 ms | +1.0% | [+0.8%, +1.3%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/point-nearest/float/host` | 513 ms | 513 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-nearest/double/host` | 269 ms | 269 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-any/double/host` | 143 ms | 143 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/point-nearest/double/host` | 560 ms | 559 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ |  |
| `BVHRefit/uniform/refit/float/host` | 41.5 ms | 41.3 ms | -0.6% | [-1.9%, +0.7%] | +0.0% | ~ |  |
| `BVHRefit/uniform/refit/double/host` | 74.8 ms | 74.7 ms | -0.2% | [-1.0%, +0.6%] | +0.0% | ~ |  |
| `BVHUnion/spheres/build/float/host` | 56.2 ms | 56.2 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `BVHUnion/spheres/query-random/float/host` | 51.3 ms | 51.2 ms | -0.1% | [-0.4%, +0.3%] | +0.0% | ~ |  |
| `BVHUnion/spheres/build/double/host` | 64.7 ms | 64.4 ms | -0.5% | [-0.7%, -0.2%] | +0.0% | ~ |  |
| `BVHUnion/spheres/query-random/double/host` | 54.4 ms | 54.8 ms | +0.6% | [-0.0%, +1.2%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/build/float/host` | 60.7 ms | 60.6 ms | -0.2% | [-0.2%, -0.2%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/query-random/float/host` | 72.0 ms | 72.2 ms | +0.3% | [+0.0%, +0.5%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/build/double/host` | 72.6 ms | 72.3 ms | -0.4% | [-0.7%, -0.1%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/query-random/double/host` | 77.3 ms | 77.1 ms | -0.2% | [-0.9%, +0.4%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/build/float/host` | 64.6 ms | 64.8 ms | +0.3% | [+0.0%, +0.6%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/query-random/float/host` | 101 ms | 99.5 ms | -1.0% | [-1.4%, -0.7%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/build/double/host` | 77.5 ms | 91.1 ms | +17.4% | [-0.7%, +35.7%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/query-random/double/host` | 108 ms | 108 ms | -0.2% | [-0.4%, +0.0%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/build/float/host` | 63.9 ms | 64.0 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/float/host` | 95.1 ms | 95.3 ms | +0.2% | [-0.0%, +0.4%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/build/double/host` | 76.2 ms | 76.4 ms | +0.3% | [+0.1%, +0.4%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/double/host` | 100 ms | 100 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/float/host` | 19.4 ms | 18.7 ms | -3.9% | [-4.9%, -2.8%] | +0.0% | faster |  |
| `ClosestPrimitive/parts/closestPrimitive/float/host` | 39.8 ms | 39.3 ms | -1.5% | [-2.0%, -0.9%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/host` | 72.8 ms | 72.7 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/double/host` | 19.8 ms | 20.0 ms | +0.9% | [-0.4%, +2.2%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/double/host` | 42.7 ms | 42.2 ms | -1.2% | [-6.7%, +5.1%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/host` | 80.1 ms | 80.4 ms | +0.4% | [+0.0%, +0.7%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestSurface/float/host` | 140 ms | 139 ms | -0.7% | [-1.2%, -0.1%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/float/host` | 76.8 ms | 75.5 ms | -1.7% | [-1.9%, -1.5%] | +0.0% | ~ | surface/leaf 1.84x |
| `ClosestSurface/union/closestSurface/float/host` | 146 ms | 146 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/float/host` | 76.6 ms | 76.6 ms | +0.1% | [-0.4%, +0.6%] | +0.0% | ~ | surface/leaf 1.90x |
| `ClosestSurface/cloud/closestSurface/double/host` | 157 ms | 158 ms | +0.6% | [+0.5%, +0.8%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/double/host` | 80.2 ms | 81.1 ms | +1.1% | [-0.5%, +2.8%] | +0.0% | ~ | surface/leaf 1.95x |
| `ClosestSurface/union/closestSurface/double/host` | 157 ms | 152 ms | -2.9% | [-4.7%, -1.1%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/double/host` | 81.0 ms | 81.0 ms | +0.0% | [-1.2%, +1.3%] | +0.0% | ~ | surface/leaf 1.88x |
| `ConnectedComponents/shells/build-coarse/float/host` | 144 ms | 144 ms | +0.2% | [-0.5%, +0.8%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/float/host` | 642 ms | 642 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-coarse/double/host` | 150 ms | 148 ms | -1.2% | [-2.9%, +0.6%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/double/host` | 660 ms | 659 ms | -0.1% | [-0.7%, +0.5%] | +0.0% | ~ |  |
| `Domain/particles/labels/float/host` | 13.5 ms | 13.5 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/float/host` | 6.65 ms | 6.64 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/float/host` | 1.33 ms | 1.31 ms | -1.0% | [-1.1%, -0.9%] | +0.0% | ~ |  |
| `Domain/particles/labels/double/host` | 13.9 ms | 14.1 ms | +1.2% | [-0.3%, +2.8%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/double/host` | 7.15 ms | 7.19 ms | +0.4% | [-0.2%, +1.0%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/double/host` | 1.31 ms | 1.32 ms | +0.8% | [+0.1%, +1.6%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labels/float/host` | 38.2 ms | 38.2 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/float/host` | 21.4 ms | 21.7 ms | +1.2% | [+0.2%, +2.2%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/float/host` | 549 µs | 553 µs | +0.9% | [-1.5%, +3.3%] | +0.0% | ~ | whole/own 69.06x |
| `DomainObject/partsOwn/labelAt/float/host` | 293 µs | 291 µs | -1.0% | [-1.6%, -0.3%] | +0.0% | ~ | whole/own 74.54x |
| `DomainObject/partsWhole/labels/double/host` | 39.3 ms | 39.6 ms | +0.6% | [+0.2%, +1.0%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/double/host` | 21.6 ms | 21.5 ms | -0.4% | [-1.2%, +0.5%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/double/host` | 581 µs | 575 µs | -1.0% | [-2.3%, +0.3%] | +0.0% | ~ | whole/own 68.77x |
| `DomainObject/partsOwn/labelAt/double/host` | 317 µs | 314 µs | -0.9% | [-2.4%, +0.6%] | +0.0% | ~ | whole/own 68.46x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/host` | 63.4 ms | 63.4 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/host` | 59.0 ms | 59.2 ms | +0.2% | [-0.1%, +0.6%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/host` | 77.4 ms | 76.9 ms | -0.5% | [-1.1%, +0.0%] | +0.0% | ~ | grid/shuffled 0.82x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/host` | 67.7 ms | 67.4 ms | -0.4% | [-0.5%, -0.3%] | +0.0% | ~ |  |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/host` | 64.6 ms | 63.0 ms | -2.5% | [-5.4%, +0.6%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/host` | 87.9 ms | 88.0 ms | +0.1% | [-1.2%, +1.4%] | +0.0% | ~ | grid/shuffled 0.77x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/host` | 191 ms | 191 ms | +0.1% | [-1.2%, +1.4%] | +0.0% | ~ |  |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/host` | 178 ms | 179 ms | +0.4% | [-0.7%, +1.6%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/host` | 263 ms | 256 ms | -2.6% | [-5.8%, +0.7%] | +0.0% | ~ | grid/shuffled 0.75x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/host` | 202 ms | 202 ms | -0.3% | [-2.1%, +1.6%] | +0.0% | ~ |  |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/host` | 188 ms | 188 ms | -0.1% | [-1.9%, +1.7%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/host` | 289 ms | 288 ms | -0.1% | [-2.2%, +2.1%] | +0.0% | ~ | grid/shuffled 0.70x |
| `Fused/csg/signedDistance/float/host` | 4.42 ms | 4.43 ms | +0.3% | [-0.6%, +1.3%] | - | ~ | tape/fused 3.00x |
| `Fused/smooth/signedDistance/float/host` | 12.2 ms | 12.3 ms | +0.7% | [-0.1%, +1.6%] | - | ~ | tape/fused 2.03x |
| `Fused/chain16/signedDistance/float/host` | 968 µs | 981 µs | +1.3% | [-0.1%, +2.7%] | - | ~ | tape/fused 16.59x |
| `Fused/drilled-mesh/signedDistance/float/host` | 46.0 ms | 46.0 ms | -0.1% | [-0.6%, +0.4%] | +0.0% | ~ | tape/fused 1.00x |
| `Fused/drilled-mesh-tape/signedDistance/float/host` | 46.3 ms | 46.2 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ |  |
| `Fused/csg/signedDistance/double/host` | 4.54 ms | 4.62 ms | +1.8% | [+1.6%, +2.1%] | - | ~ | tape/fused 2.86x |
| `Fused/smooth/signedDistance/double/host` | 12.8 ms | 12.8 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | tape/fused 2.07x |
| `Fused/chain16/signedDistance/double/host` | 3.86 ms | 3.88 ms | +0.5% | [-0.3%, +1.4%] | - | ~ | tape/fused 4.20x |
| `Fused/drilled-mesh/signedDistance/double/host` | 52.5 ms | 52.4 ms | -0.2% | [-0.7%, +0.3%] | +0.0% | ~ | tape/fused 1.00x |
| `Fused/drilled-mesh-tape/signedDistance/double/host` | 52.9 ms | 52.5 ms | -0.8% | [-1.2%, -0.3%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/build/float/host` | 83.2 ms | 83.2 ms | -0.0% | [-0.6%, +0.5%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/query-random/float/host` | 229 ms | 228 ms | -0.5% | [-0.8%, -0.3%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/build/double/host` | 114 ms | 114 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/query-random/double/host` | 260 ms | 259 ms | -0.3% | [-1.4%, +0.7%] | +0.0% | ~ |  |
| `TriMeshSDF/w8/build/float/host` | 71.2 ms | 71.3 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ |  |
| `TriMeshSDF/w8/query-random/float/host` | 214 ms | 213 ms | -0.5% | [-1.1%, +0.1%] | +0.0% | ~ |  |
| `MeshSDF/build/float/host` | 96.8 ms | 98.1 ms | +1.4% | [+0.0%, +2.8%] | +0.0% | ~ |  |
| `MeshSDF/refit/float/host` | 28.3 ms | 28.4 ms | +0.5% | [-0.2%, +1.1%] | - | ~ |  |
| `MeshSDF/query-random/float/host` | 753 ms | 754 ms | +0.2% | [-0.4%, +0.7%] | +0.0% | ~ |  |
| `MeshSDF/build/double/host` | 118 ms | 118 ms | -0.4% | [-0.6%, -0.3%] | +0.0% | ~ |  |
| `MeshSDF/refit/double/host` | 41.1 ms | 42.2 ms | +2.5% | [+2.1%, +3.0%] | - | ~ |  |
| `MeshSDF/query-random/double/host` | 843 ms | 843 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `MeshBuild/armadillo/build-morton/float/host` | 18.0 ms | 17.8 ms | -0.9% | [-1.5%, -0.2%] | +0.0% | ~ |  |
| `MeshBuild/armadillo/query-random-morton/float/host` | 319 ms | 318 ms | -0.1% | [-0.5%, +0.2%] | +0.0% | ~ |  |
| `MeshBuild/armadillo/build-morton/double/host` | 32.4 ms | 32.5 ms | +0.3% | [-0.4%, +1.1%] | +0.0% | ~ |  |
| `MeshBuild/armadillo/query-random-morton/double/host` | 358 ms | 359 ms | +0.3% | [+0.1%, +0.4%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/firstHit/float/host` | 28.4 ms | 25.3 ms | -10.8% | [-20.1%, +0.7%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.6 ms | 15.3 ms | -1.7% | [-4.0%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 318 ms | 318 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 231 ms | 231 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.6 ms | 90.2 ms | +0.7% | [+0.6%, +0.8%] | +0.0% | ~ | tape/fused 3.52x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.9 ms | 80.8 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ | tape/fused 2.86x |
| `MeshCSG/union-tape/firstHit/double/host` | 27.9 ms | 27.8 ms | -0.5% | [-1.3%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.1 ms | 16.8 ms | -1.9% | [-3.7%, +0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 357 ms | 354 ms | -0.6% | [-1.7%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 246 ms | 246 ms | +0.3% | [-0.3%, +0.8%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 96.5 ms | 96.3 ms | -0.1% | [-1.1%, +0.9%] | +0.0% | ~ | tape/fused 3.68x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.9 ms | 87.0 ms | +0.2% | [+0.0%, +0.3%] | +0.0% | ~ | tape/fused 2.83x |
| `MeshClosestPoint/tri/signedDistance/float/host` | 228 ms | 229 ms | +0.2% | [-0.5%, +0.9%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/closestPoint/float/host` | 232 ms | 232 ms | +0.1% | [-1.2%, +1.4%] | +0.0% | ~ | signedDistance/closestPoint 0.99x |
| `MeshClosestPoint/mesh/closestPoint/float/host` | 329 ms | 307 ms | -6.9% | [-14.4%, +1.9%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/gradient/float/host` | 232 ms | 231 ms | -0.4% | [-0.9%, +0.1%] | +0.0% | ~ | closestPoint/gradient 1.01x |
| `MeshClosestPoint/tri/signedDistance/double/host` | 259 ms | 259 ms | -0.2% | [-1.3%, +0.9%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/closestPoint/double/host` | 262 ms | 263 ms | +0.2% | [-0.9%, +1.4%] | +0.0% | ~ | signedDistance/closestPoint 0.98x |
| `MeshClosestPoint/mesh/closestPoint/double/host` | 337 ms | 338 ms | +0.4% | [-1.6%, +2.4%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/gradient/double/host` | 262 ms | 263 ms | +0.2% | [-1.0%, +1.4%] | +0.0% | ~ | closestPoint/gradient 1.00x |
| `MeshIngest/armadillo/read-soup/float/host` | 52.5 ms | 53.3 ms | +1.6% | [+1.3%, +2.0%] | - | ~ |  |
| `MeshIngest/armadillo/clean/float/host` | 13.2 ms | 12.8 ms | -2.8% | [-7.7%, +2.4%] | - | ~ |  |
| `MeshIngest/armadillo/read-dcel/float/host` | 96.1 ms | 94.6 ms | -1.5% | [-3.3%, +0.3%] | +0.0% | ~ |  |
| `MeshIngest/armadillo/read-triangles/float/host` | 102 ms | 102 ms | +0.0% | [-1.2%, +1.3%] | - | ~ |  |
| `MeshIngest/armadillo/read-soup/double/host` | 54.6 ms | 54.7 ms | +0.2% | [-1.0%, +1.5%] | - | ~ |  |
| `MeshIngest/armadillo/clean/double/host` | 13.5 ms | 13.8 ms | +1.8% | [+1.3%, +2.4%] | - | ~ |  |
| `MeshIngest/armadillo/read-dcel/double/host` | 106 ms | 106 ms | -0.4% | [-1.6%, +0.8%] | +0.0% | ~ |  |
| `MeshIngest/armadillo/read-triangles/double/host` | 116 ms | 115 ms | -1.1% | [-2.5%, +0.2%] | - | ~ |  |
| `MeshReconcile/armadillo/reconcile/float/host` | 73.0 ms | 73.1 ms | +0.2% | [-0.9%, +1.3%] | +0.0% | ~ |  |
| `MeshReconcile/armadillo/reconcile-scheduled/float/host` | 41.9 ms | 40.9 ms | -2.3% | [-4.7%, +0.3%] | +0.0% | ~ | reconcile/scheduled 1.79x |
| `MeshReconcile/armadillo/reconcile/double/host` | 92.8 ms | 92.3 ms | -0.5% | [-1.9%, +0.9%] | +0.0% | ~ |  |
| `MeshReconcile/armadillo/reconcile-scheduled/double/host` | 55.6 ms | 61.5 ms | +10.7% | [-0.4%, +21.8%] | +0.0% | ~ | reconcile/scheduled 1.50x (was 1.67x) |
| `MeshTape/mesh/firstHit/float/host` | 43.2 ms | 43.6 ms | +0.8% | [-0.9%, +2.6%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 43.2 ms | 43.5 ms | +0.6% | [-1.2%, +2.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 18.9 ms | 18.8 ms | -0.1% | [-1.3%, +1.1%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 74.9 ms | 74.8 ms | -0.1% | [-0.6%, +0.5%] | +0.0% | ~ | mesh/tape 0.58x |
| `MeshTape/tape/firstCrossing/float/host` | 45.6 ms | 45.5 ms | -0.3% | [-1.0%, +0.4%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/float/host` | 24.1 ms | 24.1 ms | +0.2% | [-0.7%, +1.1%] | +0.0% | ~ | mesh/tape 0.78x |
| `MeshTape/view/firstHit/float/host` | 77.6 ms | 77.0 ms | -0.8% | [-1.0%, -0.5%] | +0.0% | ~ | mesh/view 0.57x |
| `MeshTape/view/frame/float/host` | 25.1 ms | 25.0 ms | -0.4% | [-0.6%, -0.3%] | +0.0% | ~ | mesh/view 0.75x |
| `MeshTape/mesh/firstHit/double/host` | 48.1 ms | 48.4 ms | +0.6% | [-0.2%, +1.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 47.6 ms | 48.4 ms | +1.7% | [+1.2%, +2.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 19.6 ms | 19.8 ms | +1.0% | [+0.6%, +1.4%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 81.2 ms | 81.2 ms | -0.0% | [-1.1%, +1.1%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/double/host` | 51.2 ms | 51.1 ms | -0.3% | [-1.8%, +1.3%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/double/host` | 26.2 ms | 26.2 ms | +0.2% | [-0.8%, +1.1%] | +0.0% | ~ | mesh/tape 0.75x |
| `MeshTape/view/firstHit/double/host` | 84.4 ms | 84.0 ms | -0.5% | [-1.7%, +0.8%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/double/host` | 28.4 ms | 28.4 ms | +0.2% | [-0.4%, +0.7%] | +0.0% | ~ | mesh/view 0.70x |
| `PointCloudBVH/uniform/build/float/host` | 52.8 ms | 52.8 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/float/host` | 143 ms | 143 ms | +0.1% | [-1.0%, +1.2%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/float/host` | 361 ms | 362 ms | +0.2% | [-0.7%, +1.1%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/float/host` | 80.2 ms | 80.2 ms | -0.1% | [-0.4%, +0.3%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/float/host` | 6.75 ms | 6.80 ms | +0.7% | [-0.4%, +1.8%] | - | ~ |  |
| `PointCloudBVH/uniform/build/double/host` | 56.0 ms | 55.9 ms | -0.2% | [-1.1%, +0.6%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/double/host` | 157 ms | 158 ms | +0.4% | [-1.7%, +2.6%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/double/host` | 391 ms | 393 ms | +0.7% | [+0.4%, +1.0%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/double/host` | 86.5 ms | 86.3 ms | -0.2% | [-0.9%, +0.5%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/double/host` | 6.95 ms | 6.96 ms | +0.1% | [-0.2%, +0.4%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/float/host` | 13.7 ms | 13.7 ms | -0.0% | [-2.7%, +3.7%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/float/host` | 118 ms | 117 ms | -0.2% | [-0.2%, -0.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/float/host` | 470 ms | 474 ms | +0.8% | [+0.7%, +0.9%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/float/host` | 142 ms | 141 ms | -0.9% | [-1.5%, -0.3%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/float/host` | 798 ms | 798 ms | -0.0% | [-0.2%, +0.2%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/double/host` | 14.9 ms | 14.9 ms | -0.1% | [-1.0%, +0.8%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/double/host` | 120 ms | 119 ms | -0.9% | [-1.4%, -0.4%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/double/host` | 492 ms | 491 ms | -0.3% | [-0.6%, +0.0%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/double/host` | 144 ms | 143 ms | -0.4% | [-0.8%, -0.0%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/double/host` | 779 ms | 787 ms | +1.0% | [+0.7%, +1.3%] | - | ~ |  |
| `PointCloudBVH/sphere/build/float/host` | 53.8 ms | 54.0 ms | +0.4% | [-0.2%, +1.1%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/float/host` | 128 ms | 128 ms | -0.1% | [-0.6%, +0.4%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/float/host` | 266 ms | 266 ms | -0.0% | [-0.2%, +0.2%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/float/host` | 148 ms | 150 ms | +0.9% | [+0.3%, +1.5%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/float/host` | 134 ms | 135 ms | +0.9% | [+0.1%, +1.8%] | - | ~ |  |
| `PointCloudBVH/sphere/build/double/host` | 56.9 ms | 57.1 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/double/host` | 138 ms | 140 ms | +0.9% | [-0.2%, +2.4%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/double/host` | 297 ms | 298 ms | +0.4% | [+0.2%, +0.5%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/double/host` | 160 ms | 160 ms | -0.3% | [-0.7%, +0.2%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/double/host` | 147 ms | 187 ms | +27.3% | [-0.4%, +55.1%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/float/host` | 11.8 ms | 11.9 ms | +1.2% | [-1.9%, +4.4%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/float/host` | 114 ms | 114 ms | -0.3% | [-0.6%, +0.1%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/float/host` | 314 ms | 314 ms | -0.1% | [-0.4%, +0.1%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/float/host` | 154 ms | 154 ms | -0.2% | [-0.4%, -0.0%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/float/host` | 319 ms | 319 ms | +0.1% | [-0.1%, +0.2%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/double/host` | 13.5 ms | 13.9 ms | +2.4% | [+1.3%, +3.5%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/double/host` | 115 ms | 115 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/double/host` | 345 ms | 346 ms | +0.2% | [+0.1%, +0.4%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/double/host` | 163 ms | 164 ms | +0.5% | [+0.3%, +0.7%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/double/host` | 307 ms | 306 ms | -0.2% | [-0.3%, -0.0%] | - | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/float/host` | 34.7 ms | 34.7 ms | -0.1% | [-0.2%, -0.0%] | +0.0% | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/double/host` | 37.9 ms | 37.8 ms | -0.2% | [-0.7%, +0.2%] | +0.0% | ~ |  |
| `PointCloudHashGridBuild/uniform/rebuild/float/host` | 8.81 ms | 8.37 ms | -5.0% | [-7.6%, -2.4%] | +0.0% | faster |  |
| `PointCloudHashGridBuild/uniform/rebuild/double/host` | 9.39 ms | 9.44 ms | +0.5% | [-2.1%, +1.6%] | +0.0% | ~ |  |
| `Profiles/nozzle-turned/signedDistance/float/host` | 53.5 ms | 53.4 ms | -0.1% | [-0.3%, +0.1%] | - | ~ |  |
| `Profiles/nozzle-turned/firstHit/float/host` | 18.4 ms | 18.3 ms | -0.6% | [-0.7%, -0.5%] | - | ~ |  |
| `Profiles/nozzle-extruded/signedDistance/float/host` | 54.3 ms | 54.2 ms | -0.1% | [-0.3%, +0.2%] | - | ~ |  |
| `Profiles/nozzle-extruded/firstHit/float/host` | 19.7 ms | 19.9 ms | +0.9% | [-0.7%, +2.4%] | - | ~ |  |
| `Profiles/nozzle-turned/signedDistance/double/host` | 58.9 ms | 58.9 ms | -0.0% | [-0.1%, +0.0%] | - | ~ |  |
| `Profiles/nozzle-turned/firstHit/double/host` | 24.9 ms | 25.0 ms | +0.5% | [+0.3%, +0.8%] | - | ~ |  |
| `Profiles/nozzle-extruded/signedDistance/double/host` | 59.8 ms | 59.9 ms | +0.0% | [-0.0%, +0.1%] | - | ~ |  |
| `Profiles/nozzle-extruded/firstHit/double/host` | 21.5 ms | 21.2 ms | -1.3% | [-1.5%, -1.1%] | - | ~ |  |
| `QueryOrder/random/mortonOrder/float/host` | 60.7 ms | 60.7 ms | +0.1% | [-0.0%, +0.1%] | - | ~ |  |
| `QueryOrder/armadillo/distance-arrived/float/host` | 228 ms | 222 ms | -2.7% | [-5.3%, +0.1%] | +0.0% | ~ |  |
| `QueryOrder/armadillo/distance-ordered/float/host` | 159 ms | 159 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ | arrived/ordered 1.39x |
| `QueryOrder/random/mortonOrder/double/host` | 62.2 ms | 62.1 ms | -0.0% | [-0.3%, +0.2%] | - | ~ |  |
| `QueryOrder/armadillo/distance-arrived/double/host` | 260 ms | 259 ms | -0.1% | [-0.5%, +0.2%] | +0.0% | ~ |  |
| `QueryOrder/armadillo/distance-ordered/double/host` | 169 ms | 169 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ | arrived/ordered 1.53x |
| `Ray/mesh/firstHit/float/host` | 43.0 ms | 42.9 ms | -0.1% | [-0.6%, +0.4%] | +0.0% | ~ | hand/api 1.01x |
| `Ray/mesh/firstHit-handrolled/float/host` | 42.9 ms | 43.2 ms | +0.6% | [+0.2%, +0.9%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 36.5 ms | 36.6 ms | +0.4% | [-0.6%, +1.3%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 72.6 ms | 72.3 ms | -0.5% | [-0.8%, -0.2%] | +0.0% | ~ | triangles/polygons 0.59x |
| `Ray/mesh-polygons/intersects/float/host` | 59.4 ms | 59.5 ms | +0.1% | [-0.3%, +0.6%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 5.21 ms | 5.19 ms | -0.5% | [-1.1%, +0.2%] | - | ~ | tape/fused 1.45x |
| `Ray/csg-tape/firstHit/float/host` | 7.51 ms | 7.52 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 47.6 ms | 47.4 ms | -0.4% | [-0.7%, -0.0%] | +0.0% | ~ | hand/api 0.98x |
| `Ray/mesh/firstHit-handrolled/double/host` | 47.1 ms | 46.6 ms | -1.2% | [-1.3%, -1.0%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 40.3 ms | 40.4 ms | +0.1% | [-0.4%, +0.6%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 82.9 ms | 80.9 ms | -2.5% | [-4.7%, -0.2%] | +0.0% | ~ | triangles/polygons 0.59x |
| `Ray/mesh-polygons/intersects/double/host` | 66.6 ms | 66.3 ms | -0.4% | [-0.5%, -0.4%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.52 ms | 5.45 ms | -1.3% | [-2.4%, -0.2%] | - | ~ | tape/fused 1.45x |
| `Ray/csg-tape/firstHit/double/host` | 7.97 ms | 7.88 ms | -1.1% | [-1.7%, -0.5%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 17.4 ms | 17.7 ms | +1.7% | [+1.2%, +2.2%] | - | ~ | marched/traced 6.65x |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 117 ms | 117 ms | +0.3% | [+0.2%, +0.3%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 19.3 ms | 19.3 ms | +0.1% | [-1.1%, +1.3%] | +0.0% | ~ | marched/traced 7.65x |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 148 ms | 147 ms | -0.2% | [-0.2%, -0.1%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 32.3 ms | 32.5 ms | +0.8% | [+0.6%, +1.1%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 18.8 ms | 19.0 ms | +1.2% | [+0.1%, +2.0%] | - | ~ | marched/traced 6.50x |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 124 ms | 124 ms | -0.4% | [-0.6%, -0.2%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 20.4 ms | 19.8 ms | -2.8% | [-4.8%, -0.7%] | +0.0% | ~ | marched/traced 7.86x |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 155 ms | 155 ms | -0.0% | [-0.4%, +0.4%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 34.0 ms | 34.2 ms | +0.6% | [-0.2%, +1.3%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 42.8 ms | 43.1 ms | +0.6% | [+0.5%, +0.7%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 43.0 ms | 43.1 ms | +0.2% | [-0.0%, +0.7%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.70 ms | 7.80 ms | +1.3% | [+0.1%, +5.1%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.25 ms | 8.01 ms | +28.2% | [-2.3%, +59.7%] | +0.0% | ~ | hit/crossing 0.97x (was 1.23x) |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 167 ms | 165 ms | -1.3% | [-1.7%, -0.9%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 146 ms | 145 ms | -1.0% | [-1.4%, -0.6%] | +0.0% | ~ | hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 68.4 ms | 68.4 ms | -0.1% | [-0.1%, +0.0%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 56.2 ms | 56.2 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ | hit/crossing 1.22x |
| `RayCrossing/mesh/firstHit/double/host` | 47.4 ms | 47.4 ms | -0.1% | [-0.6%, +0.3%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 48.1 ms | 47.9 ms | -0.3% | [-0.5%, -0.0%] | +0.0% | ~ | hit/crossing 0.99x |
| `RayCrossing/csg-tape/firstHit/double/host` | 8.01 ms | 7.95 ms | -0.7% | [-1.6%, +0.1%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.97 ms | 6.30 ms | -9.6% | [-17.7%, +0.2%] | +0.0% | ~ | hit/crossing 1.26x (was 1.15x) |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 187 ms | 187 ms | +0.3% | [-0.1%, +0.6%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 165 ms | 166 ms | +0.5% | [-0.1%, +1.0%] | +0.0% | ~ | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 76.5 ms | 76.9 ms | +0.5% | [+0.1%, +1.0%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 63.8 ms | 64.3 ms | +0.8% | [+0.5%, +1.2%] | +0.0% | ~ | hit/crossing 1.20x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 9.65 ms | 9.52 ms | -1.4% | [-2.3%, -0.4%] | +0.0% | ~ | marched/traced 5.42x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 51.6 ms | 51.6 ms | -0.1% | [-1.0%, +0.9%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 6.43 ms | 6.56 ms | +2.0% | [-0.1%, +4.0%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 1.75 ms | 1.75 ms | -0.0% | [-0.8%, +0.8%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.77 ms | 6.74 ms | -0.5% | [-1.0%, +0.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 9.62 ms | 9.66 ms | +0.5% | [-0.1%, +1.0%] | +0.0% | ~ | marched/traced 6.27x |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 60.1 ms | 60.6 ms | +0.8% | [-0.1%, +1.7%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 6.61 ms | 6.65 ms | +0.5% | [-0.1%, +1.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 1.83 ms | 1.85 ms | +1.2% | [+1.1%, +1.3%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/double/host` | 7.05 ms | 7.08 ms | +0.4% | [-1.5%, +2.4%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 214 ms | 213 ms | -0.6% | [-0.9%, -0.3%] | +0.0% | ~ | marched/traced 1.53x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 326 ms | 327 ms | +0.2% | [-0.1%, +0.6%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 213 ms | 213 ms | -0.4% | [-0.9%, +0.1%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 222 ms | 220 ms | -1.1% | [-2.0%, -0.1%] | +0.0% | ~ | marched/traced 1.65x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 364 ms | 362 ms | -0.5% | [-0.9%, -0.0%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 219 ms | 220 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.24 ms | 7.20 ms | -0.5% | [-1.0%, +0.0%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.9 ms | 11.9 ms | -0.0% | [-0.3%, +0.2%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 272 ms | 271 ms | -0.2% | [-0.2%, -0.1%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/host` | 12.4 ms | 12.4 ms | -0.3% | [-0.4%, -0.2%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 28.1 ms | 28.3 ms | +0.7% | [-1.1%, +2.6%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 20.0 ms | 19.7 ms | -1.8% | [-2.7%, -0.9%] | +0.0% | ~ | regions/hit 1.44x |
| `Regions/particles/region/double/host` | 7.72 ms | 7.75 ms | +0.5% | [+0.2%, +0.8%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.2 ms | 12.2 ms | -0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 279 ms | 280 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 12.9 ms | 13.1 ms | +1.7% | [+0.0%, +3.4%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 29.7 ms | 30.0 ms | +1.0% | [+0.1%, +1.9%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 20.9 ms | 21.1 ms | +1.1% | [+0.1%, +2.1%] | +0.0% | ~ | regions/hit 1.42x |
| `Render/csg/frame/float/host` | 13.1 ms | 13.2 ms | +0.5% | [-0.6%, +1.6%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.3 ms | 13.1 ms | -0.9% | [-1.1%, -0.8%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 18.8 ms | 18.9 ms | +0.3% | [-0.9%, +1.5%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.0 ms | 14.0 ms | -0.2% | [-0.4%, -0.1%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.8 ms | 13.8 ms | +0.4% | [+0.1%, +0.8%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.6 ms | 19.5 ms | -0.6% | [-0.9%, -0.4%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 67.9 ms | 66.7 ms | -1.8% | [-1.9%, -1.6%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 70.0 ms | 68.8 ms | -1.7% | [-1.9%, -1.5%] | +0.0% | ~ |  |
| `ShapeFamilies/icosahedron/signedDistance/float/host` | 16.6 ms | 16.6 ms | -0.2% | [-0.6%, +0.2%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/float/host` | 12.0 ms | 12.0 ms | -0.0% | [-0.3%, +0.3%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/float/host` | 3.27 ms | 3.40 ms | +4.1% | [+3.4%, +6.4%] | - | minor |  |
| `ShapeFamilies/hyperboloid/signedDistance/float/host` | 17.0 ms | 17.0 ms | -0.1% | [-0.2%, -0.0%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/host` | 17.3 ms | 17.4 ms | +0.4% | [+0.2%, +0.5%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/float/host` | 10.4 ms | 10.4 ms | -0.4% | [-0.7%, -0.1%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/float/host` | 10.1 ms | 10.1 ms | -0.1% | [-0.1%, +0.0%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/float/host` | 979 µs | 974 µs | -0.6% | [-1.5%, +0.4%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/float/host` | 2.02 ms | 2.01 ms | -0.6% | [-1.4%, +0.1%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/float/host` | 27.0 ms | 27.0 ms | -0.0% | [-0.3%, +0.2%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/float/host` | 5.07 ms | 5.10 ms | +0.4% | [-0.6%, +1.5%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/float/host` | 37.5 ms | 36.4 ms | -2.8% | [-6.3%, +0.9%] | - | ~ |  |
| `ShapeFamilies/icosahedron/signedDistance/double/host` | 16.7 ms | 16.9 ms | +1.3% | [+0.7%, +1.8%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/double/host` | 15.0 ms | 12.2 ms | -18.3% | [-31.7%, +1.3%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/double/host` | 4.14 ms | 3.71 ms | -10.3% | [-34.5%, +26.4%] | - | ~ |  |
| `ShapeFamilies/hyperboloid/signedDistance/double/host` | 27.6 ms | 27.6 ms | -0.3% | [-0.6%, +0.1%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/host` | 28.9 ms | 29.2 ms | +1.0% | [+0.0%, +2.0%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/double/host` | 14.9 ms | 16.3 ms | +8.9% | [-25.3%, +54.3%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/double/host` | 16.4 ms | 16.4 ms | +0.5% | [+0.2%, +0.9%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/double/host` | 1.16 ms | 1.16 ms | -0.2% | [-1.3%, +0.9%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/double/host` | 2.48 ms | 2.47 ms | -0.3% | [-0.6%, -0.0%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/double/host` | 33.8 ms | 33.6 ms | -0.7% | [-1.2%, -0.2%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/double/host` | 10.9 ms | 10.9 ms | +0.0% | [-0.2%, +0.3%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/double/host` | 40.5 ms | 40.3 ms | -0.5% | [-0.9%, -0.2%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/float/host` | 32.9 ms | 33.0 ms | +0.1% | [-0.0%, +0.1%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/float/host` | 4.96 ms | 4.94 ms | -0.3% | [-1.3%, +0.7%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/float/host` | 4.18 ms | 4.18 ms | +0.2% | [+0.1%, +0.2%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/float/host` | 17.3 ms | 17.2 ms | -0.4% | [-1.6%, +0.9%] | - | ~ |  |
| `Shapes/tube/signedDistance/float/host` | 4.30 ms | 4.34 ms | +0.8% | [+0.5%, +1.1%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/float/host` | 4.16 ms | 4.14 ms | -0.4% | [-3.2%, +2.5%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/float/host` | 2.24 ms | 2.24 ms | +0.2% | [-1.1%, +1.5%] | - | ~ |  |
| `Shapes/cut-hollow-sphere/signedDistance/float/host` | 1.45 ms | 1.45 ms | +0.1% | [-0.2%, +0.3%] | - | ~ |  |
| `Shapes/wedge/signedDistance/float/host` | 2.09 ms | 2.06 ms | -1.3% | [-2.1%, -0.4%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/float/host` | 25.6 ms | 26.1 ms | +1.8% | [+1.0%, +2.7%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/double/host` | 46.1 ms | 46.1 ms | +0.0% | [-0.1%, +0.1%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/double/host` | 5.42 ms | 5.39 ms | -0.6% | [-1.4%, +0.3%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/double/host` | 4.45 ms | 4.47 ms | +0.4% | [-0.1%, +0.8%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/double/host` | 22.4 ms | 22.5 ms | +0.5% | [-1.0%, +1.9%] | - | ~ |  |
| `Shapes/tube/signedDistance/double/host` | 4.56 ms | 4.53 ms | -0.6% | [-0.8%, -0.4%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/double/host` | 5.26 ms | 5.24 ms | -0.4% | [-1.6%, +0.9%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/double/host` | 2.48 ms | 2.55 ms | +2.8% | [-0.3%, +6.0%] | - | ~ |  |
| `Shapes/cut-hollow-sphere/signedDistance/double/host` | 1.80 ms | 1.79 ms | -0.4% | [-2.2%, +1.4%] | - | ~ |  |
| `Shapes/wedge/signedDistance/double/host` | 2.09 ms | 2.10 ms | +0.7% | [-2.3%, +3.7%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/double/host` | 30.8 ms | 30.6 ms | -0.7% | [-1.0%, -0.3%] | - | ~ |  |
| `SphereCloudBVH/polydisperse/build/float/host` | 56.0 ms | 55.9 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/float/host` | 35.9 ms | 36.0 ms | +0.2% | [-0.1%, +0.6%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/float/host` | 91.5 ms | 91.8 ms | +0.3% | [-0.0%, +0.6%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/build/double/host` | 62.8 ms | 62.8 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/double/host` | 41.1 ms | 41.0 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/double/host` | 105 ms | 105 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 72.6 ms | 73.0 ms | +0.6% | [-0.0%, +1.2%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 288 ms | 289 ms | +0.5% | [+0.3%, +0.7%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 289 ms | 292 ms | +1.1% | [+0.8%, +1.4%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 82.9 ms | 83.8 ms | +1.2% | [+0.8%, +1.6%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 336 ms | 338 ms | +0.8% | [+0.3%, +1.3%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 339 ms | 341 ms | +0.5% | [+0.1%, +1.0%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/float/host` | 165 ms | 165 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/double/host` | 189 ms | 189 ms | -0.2% | [-0.8%, +1.0%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 141 ms | 143 ms | +1.4% | [+1.3%, +1.6%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 89.7 ms | 89.5 ms | -0.2% | [-0.3%, -0.2%] | +0.0% | ~ | surface/leaf 1.60x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 130 ms | 130 ms | -0.3% | [-0.6%, +0.0%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 72.9 ms | 72.7 ms | -0.3% | [-0.5%, -0.0%] | +0.0% | ~ | surface/leaf 1.79x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 59.6 ms | 59.4 ms | -0.4% | [-0.8%, +0.1%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 32.0 ms | 31.9 ms | -0.2% | [-0.8%, +0.4%] | +0.0% | ~ | surface/hit 1.86x |
| `SurfaceParts/boxes/closestSurface/double/host` | 145 ms | 144 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 90.7 ms | 90.8 ms | +0.2% | [+0.0%, +0.4%] | +0.0% | ~ | surface/leaf 1.59x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 146 ms | 143 ms | -1.6% | [-4.4%, +1.3%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 80.7 ms | 80.9 ms | +0.2% | [-1.7%, +2.2%] | +0.0% | ~ | surface/leaf 1.77x |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 66.7 ms | 66.3 ms | -0.6% | [-1.7%, +0.5%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 36.3 ms | 36.1 ms | -0.4% | [-2.6%, +1.9%] | +0.0% | ~ | surface/hit 1.84x |
| `Tape/csg/signedDistance/float/host` | 13.0 ms | 13.3 ms | +2.1% | [+1.6%, +2.7%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/float/host` | 4.59 ms | 4.58 ms | -0.2% | [-1.4%, +1.0%] | - | ~ |  |
| `Tape/smooth/signedDistance/float/host` | 24.9 ms | 25.0 ms | +0.5% | [-0.0%, +1.1%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/float/host` | 39.9 ms | 39.8 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/float/host` | 1.75 ms | 1.73 ms | -1.1% | [-1.9%, -0.3%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/float/host` | 138 µs | 136 µs | -1.3% | [-2.6%, +0.0%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/float/host` | 29.9 ms | 30.0 ms | +0.3% | [-0.2%, +0.8%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/float/host` | 5.70 ms | 5.69 ms | -0.1% | [-0.8%, +0.6%] | - | ~ |  |
| `Tape/chain16/signedDistance/float/host` | 16.3 ms | 16.3 ms | +0.1% | [-0.7%, +0.9%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/float/host` | 4.66 ms | 4.65 ms | -0.2% | [-1.4%, +1.0%] | - | ~ |  |
| `Tape/csg/signedDistance/double/host` | 13.1 ms | 13.2 ms | +0.7% | [-0.1%, +1.4%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/double/host` | 4.61 ms | 4.48 ms | -2.8% | [-4.1%, -1.5%] | - | ~ |  |
| `Tape/smooth/signedDistance/double/host` | 26.2 ms | 26.4 ms | +0.8% | [-0.1%, +1.7%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/double/host` | 41.5 ms | 41.4 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/double/host` | 1.77 ms | 1.73 ms | -2.3% | [-2.6%, -1.9%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/double/host` | 271 µs | 274 µs | +1.2% | [-9.3%, +13.0%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/double/host` | 29.9 ms | 29.7 ms | -0.5% | [-1.3%, +0.2%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/double/host` | 7.76 ms | 7.75 ms | -0.1% | [-0.5%, +0.3%] | - | ~ |  |
| `Tape/chain16/signedDistance/double/host` | 16.3 ms | 16.3 ms | -0.1% | [-1.4%, +1.3%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/double/host` | 7.73 ms | 7.75 ms | +0.2% | [-0.2%, +0.7%] | - | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/host` | 41.9 ms | 42.0 ms | +0.3% | [-0.2%, +0.9%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/host` | 200 ms | 200 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/host` | 42.3 ms | 42.4 ms | +0.1% | [-0.4%, +0.6%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/host` | 218 ms | 214 ms | -1.5% | [-1.8%, -1.2%] | +0.0% | ~ |  |
| `Weld/particles/region/float/host` | 7.74 ms | 7.76 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.2 ms | 12.1 ms | -0.3% | [-0.4%, -0.2%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 414 µs | 416 µs | +0.4% | [-0.4%, +1.2%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/float/host` | 924 µs | 925 µs | +0.1% | [-0.6%, +0.9%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.89 ms | 3.87 ms | -0.6% | [-1.7%, +0.5%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.24 ms | 8.32 ms | +1.0% | [+0.1%, +1.9%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.1 ms | 13.1 ms | -0.1% | [-0.2%, -0.1%] | +0.0% | ~ |  |
| `Weld/blocks/region/double/host` | 421 µs | 422 µs | +0.2% | [-0.9%, +1.2%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 955 µs | 968 µs | +1.3% | [+0.3%, +2.3%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.09 ms | 4.09 ms | +0.2% | [-1.5%, +1.8%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/host` | 5.84 ms | 5.81 ms | -0.5% | [-0.9%, -0.1%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/host` | 2.07 ms | 2.07 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/host` | 3.96 ms | 3.96 ms | -0.0% | [-1.1%, +1.1%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/host` | 1.35 ms | 1.33 ms | -1.8% | [-3.1%, -0.5%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/float/host` | 7.58 ms | 7.59 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/host` | 6.04 ms | 5.97 ms | -1.1% | [-1.3%, -0.9%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/host` | 2.24 ms | 2.21 ms | -1.4% | [-2.1%, -0.7%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/host` | 4.15 ms | 4.15 ms | -0.0% | [-0.6%, +0.6%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/host` | 1.40 ms | 1.36 ms | -2.6% | [-3.3%, -1.8%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/double/host` | 8.87 ms | 8.95 ms | +0.9% | [-0.1%, +1.9%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 989.9 s → 996.1 s (+0.6%), the largest peak 1672 MB → 1672 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.7 s | 9.8 s | +0.8% | 642 MB | 643 MB | +0.2% | ~ |
| `BVHRefit` | 4.5 s | 4.5 s | +1.2% | 566 MB | 567 MB | +0.1% | ~ |
| `BVHUnion` | 19.3 s | 19.5 s | +0.6% | 977 MB | 978 MB | +0.0% | ~ |
| `BVHUnionMixed` | 7.9 s | 8.0 s | +1.0% | 599 MB | 600 MB | +0.1% | ~ |
| `ClosestPrimitive` | 38.7 s | 38.7 s | +0.1% | 1518 MB | 1519 MB | +0.0% | ~ |
| `ClosestSurface` | 32.1 s | 32.3 s | +0.5% | 1329 MB | 1328 MB | -0.1% | ~ |
| `ConnectedComponents` | 17.9 s | 17.8 s | -0.6% | 972 MB | 965 MB | -0.6% | ~ |
| `Domain` | 20.7 s | 21.1 s | +2.1% | 1115 MB | 1116 MB | +0.1% | ~ |
| `DomainObject` | 18.7 s | 18.6 s | -0.8% | 1014 MB | 1011 MB | -0.3% | ~ |
| `EBGrid` | 14.5 s | 14.5 s | +0.4% | 831 MB | 832 MB | +0.1% | ~ |
| `Fused` | 27.3 s | 27.4 s | +0.6% | 1340 MB | 1341 MB | +0.1% | ~ |
| `LaunchTuning` | 43.0 s | 43.0 s | -0.2% | 1335 MB | 1335 MB | -0.0% | ~ |
| `Mesh` | 15.9 s | 16.0 s | +0.7% | 835 MB | 835 MB | -0.0% | ~ |
| `MeshBuild` | 8.6 s | 8.7 s | +1.9% | 586 MB | 586 MB | -0.0% | ~ |
| `MeshCSG` | 44.9 s | 45.2 s | +0.5% | 1397 MB | 1398 MB | +0.0% | ~ |
| `MeshClosestPoint` | 14.4 s | 14.3 s | -0.8% | 833 MB | 833 MB | -0.0% | ~ |
| `MeshIngest` | 7.1 s | 7.3 s | +2.3% | 587 MB | 587 MB | +0.1% | ~ |
| `MeshReconcile` | 7.1 s | 7.2 s | +0.9% | 590 MB | 590 MB | +0.0% | ~ |
| `MeshTape` | 47.8 s | 48.8 s | +2.1% | 1428 MB | 1429 MB | +0.0% | ~ |
| `PointCloud` | 7.4 s | 7.5 s | +0.3% | 587 MB | 586 MB | -0.1% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 3.9 s | +0.9% | 497 MB | 497 MB | -0.0% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.4 s | -0.4% | 474 MB | 474 MB | +0.0% | ~ |
| `Profiles` | 4.7 s | 4.8 s | +2.0% | 558 MB | 558 MB | +0.1% | ~ |
| `QueryOrder` | 11.7 s | 11.4 s | -2.4% | 762 MB | 762 MB | +0.1% | ~ |
| `Ray` | 42.2 s | 42.3 s | +0.2% | 1368 MB | 1369 MB | +0.1% | ~ |
| `RayCSG` | 38.5 s | 39.3 s | +2.0% | 1261 MB | 1268 MB | +0.6% | ~ |
| `RayCrossing` | 53.2 s | 53.8 s | +1.1% | 1650 MB | 1650 MB | +0.0% | ~ |
| `RayParticles` | 55.8 s | 56.1 s | +0.4% | 1624 MB | 1625 MB | +0.0% | ~ |
| `RayShell` | 44.4 s | 44.4 s | -0.0% | 1320 MB | 1320 MB | -0.0% | ~ |
| `Regions` | 35.5 s | 35.6 s | +0.3% | 1286 MB | 1286 MB | +0.0% | ~ |
| `Render` | 42.5 s | 42.5 s | -0.1% | 1320 MB | 1320 MB | +0.0% | ~ |
| `RenderSection` | 35.1 s | 35.4 s | +0.9% | 1286 MB | 1286 MB | +0.0% | ~ |
| `ShapeFamilies` | 8.7 s | 9.0 s | +2.7% | 585 MB | 585 MB | -0.0% | ~ |
| `Shapes` | 8.7 s | 9.6 s | +10.9% | 586 MB | 601 MB | +2.5% | ~ |
| `SphereCloudBVH` | 5.1 s | 5.0 s | -0.3% | 582 MB | 582 MB | +0.1% | ~ |
| `SphereCloudRays` | 33.4 s | 33.6 s | +0.6% | 1293 MB | 1293 MB | -0.0% | ~ |
| `SphereContacts` | 4.5 s | 4.4 s | -1.7% | 515 MB | 516 MB | +0.0% | ~ |
| `SurfaceParts` | 48.8 s | 48.8 s | +0.2% | 1672 MB | 1672 MB | +0.0% | ~ |
| `Tape` | 19.9 s | 20.0 s | +0.4% | 1076 MB | 1074 MB | -0.1% | ~ |
| `TapeBVHUnion` | 18.0 s | 18.3 s | +1.3% | 945 MB | 947 MB | +0.2% | ~ |
| `Weld` | 32.6 s | 33.0 s | +1.2% | 1289 MB | 1288 MB | -0.1% | ~ |
| `WeldedUnion` | 31.6 s | 31.4 s | -0.8% | 1292 MB | 1292 MB | -0.0% | ~ |
| **all, in both** | 989.9 s | 996.1 s | +0.6% | 1672 MB | 1672 MB | +0.0% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (8 cases): PointCloudHashGrid/uniform/build/float/host, PointCloudBVH/sphere/all1nn/double/host, PointCloudHashGridBuild/uniform/rebuild/double/host, RayCSG/scene-fused/firstHit/double/host, RayCrossing/mesh/firstCrossing/float/host, RayCrossing/csg-tape/firstHit/float/host, ShapeFamilies/box-frame/signedDistance/float/host, SphereContacts/polydisperse/force-morton/double/host

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 841bb549
base-fingerprint: 4c734cce88e8677911e72ec8bf0864fed080caa3
head: b2f00db2
head-fingerprint: b80ead587d0bfcca9acac85d00b512b47cc29c26
cases: 474
rounds: 2
reps: 3
date: 2026-12-25
-->

## Device comparison (CUDA): green

**Accepted:** -

`b2f00db2` against `841bb549` (841bb549bef85c0f20e64468fecdfa5d1a876cb6), 2026-12-25.

**VERDICT: no regression (0 major, 0 minor across 474 cases)**

Performance comparison: 0 major, 0 minor, 5 faster, 0 differ, 0 lost, 474 cases

- base: 841bb549 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: b2f00db2 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `BVH/mesh-boxes/ray-nearest-morton/float/hostdevice` | 1.46 ms | 1.48 ms | +1.0% | [+0.5%, +1.5%] | - | ~ | device 12.2x faster than the host |
| `BVH/mesh-boxes/ray-nearest-random/float/hostdevice` | 3.27 ms | 3.26 ms | -0.3% | [-0.7%, +0.1%] | - | ~ | device 8.4x faster than the host |
| `BVH/mesh-boxes/ray-any-morton/float/hostdevice` | 900 µs | 920 µs | +2.3% | [+1.2%, +3.3%] | - | ~ | device 10.8x faster than the host |
| `BVH/mesh-boxes/ray-any-random/float/hostdevice` | 2.03 ms | 2.04 ms | +0.5% | [-0.1%, +1.2%] | - | ~ | device 6.7x faster than the host |
| `BVH/mesh-boxes/point-nearest-morton/float/hostdevice` | 6.29 ms | 6.21 ms | -1.3% | [-3.0%, +0.5%] | - | ~ | device 7.2x faster than the host |
| `BVH/mesh-boxes/point-nearest-random/float/hostdevice` | 12.0 ms | 11.8 ms | -1.7% | [-3.6%, +0.2%] | - | ~ | device 5.5x faster than the host (was 5.3x) |
| `BVH/mesh-boxes/ray-nearest-morton/double/hostdevice` | 26.5 ms | 26.5 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 0.6x faster than the host |
| `BVH/mesh-boxes/ray-nearest-random/double/hostdevice` | 45.4 ms | 45.4 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 0.6x faster than the host |
| `BVH/mesh-boxes/ray-any-morton/double/hostdevice` | 16.1 ms | 16.4 ms | +1.4% | [-0.4%, +3.3%] | - | ~ | device 0.6x faster than the host |
| `BVH/mesh-boxes/ray-any-random/double/hostdevice` | 38.0 ms | 37.9 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 0.4x faster than the host |
| `BVH/mesh-boxes/point-nearest-morton/double/hostdevice` | 62.9 ms | 61.7 ms | -2.0% | [-3.1%, -0.9%] | - | ~ | device 0.7x faster than the host |
| `BVH/mesh-boxes/point-nearest-random/double/hostdevice` | 109 ms | 109 ms | -0.7% | [-3.5%, +2.1%] | - | ~ | device 0.6x faster than the host |
| `BVHRefit/uniform/refit/float/hostdevice` | 7.10 ms | 7.02 ms | -1.1% | [-2.4%, +0.3%] | +0.0% | ~ | device 5.7x faster than the host |
| `BVHRefit/uniform/refit/double/hostdevice` | 8.82 ms | 8.65 ms | -1.9% | [-2.8%, -0.9%] | +0.0% | ~ | device 9.2x faster than the host |
| `BVHUnion/spheres/query-morton/float/hostdevice` | 386 µs | 389 µs | +0.7% | [+0.4%, +1.0%] | - | ~ | device 15.1x faster than the host |
| `BVHUnion/spheres/query-random/float/hostdevice` | 846 µs | 846 µs | -0.1% | [-0.5%, +0.4%] | - | ~ | device 9.9x faster than the host |
| `BVHUnion/spheres/query-morton/double/hostdevice` | 4.52 ms | 4.52 ms | +0.1% | [-0.5%, +0.6%] | - | ~ | device 1.3x faster than the host |
| `BVHUnion/spheres/query-random/double/hostdevice` | 4.66 ms | 4.66 ms | -0.1% | [-0.3%, +0.0%] | - | ~ | device 1.9x faster than the host |
| `BVHUnion/capsules-diagonal/query-morton/float/hostdevice` | 584 µs | 581 µs | -0.4% | [-0.7%, -0.2%] | - | ~ | device 13.0x faster than the host |
| `BVHUnion/capsules-diagonal/query-random/float/hostdevice` | 1.38 ms | 1.38 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 8.2x faster than the host |
| `BVHUnion/capsules-diagonal/query-morton/double/hostdevice` | 6.76 ms | 6.78 ms | +0.3% | [+0.2%, +0.3%] | - | ~ | device 1.1x faster than the host |
| `BVHUnion/capsules-diagonal/query-random/double/hostdevice` | 7.03 ms | 7.02 ms | -0.2% | [-0.2%, -0.1%] | - | ~ | device 1.7x faster than the host |
| `BVHUnion/cylinders-random/query-morton/float/hostdevice` | 900 µs | 902 µs | +0.2% | [-0.6%, +0.9%] | - | ~ | device 14.4x faster than the host |
| `BVHUnion/cylinders-random/query-random/float/hostdevice` | 2.23 ms | 2.23 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 7.9x faster than the host |
| `BVHUnion/cylinders-random/query-morton/double/hostdevice` | 9.47 ms | 9.48 ms | +0.0% | [-0.2%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `BVHUnion/cylinders-random/query-random/double/hostdevice` | 10.1 ms | 10.1 ms | +0.3% | [+0.1%, +0.4%] | - | ~ | device 1.8x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-morton/float/hostdevice` | 844 µs | 843 µs | -0.2% | [-0.6%, +0.2%] | - | ~ | device 13.6x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/float/hostdevice` | 2.06 ms | 2.05 ms | -0.4% | [-0.6%, -0.1%] | - | ~ | device 8.0x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-morton/double/hostdevice` | 9.09 ms | 9.09 ms | -0.1% | [-0.3%, +0.2%] | - | ~ | device 1.3x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/double/hostdevice` | 9.83 ms | 9.83 ms | -0.0% | [-0.4%, +0.3%] | - | ~ | device 1.7x faster than the host |
| `ClosestPrimitive/csg/closestPrimitive/float/hostdevice` | 344 µs | 345 µs | +0.5% | [+0.1%, +0.8%] | - | ~ | device 10.4x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/float/hostdevice` | 1.51 ms | 1.51 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 5.3x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/hostdevice` | 51.3 ms | 51.2 ms | -0.1% | [-0.3%, +0.2%] | - | ~ | device 3.8x faster than the host |
| `ClosestPrimitive/csg/closestPrimitive/double/hostdevice` | 1.31 ms | 1.31 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 2.8x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/double/hostdevice` | 5.45 ms | 5.44 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 1.5x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/hostdevice` | 495 ms | 493 ms | -0.3% | [-1.4%, +0.8%] | - | ~ | device 0.4x faster than the host |
| `ClosestSurface/cloud/closestSurface/float/hostdevice` | 19.9 ms | 19.9 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 3.4x faster than the host |
| `ClosestSurface/cloud/closestLeaf/float/hostdevice` | 8.33 ms | 8.35 ms | +0.2% | [+0.2%, +0.2%] | - | ~ | device 4.8x faster than the host; surface/leaf 2.39x |
| `ClosestSurface/union/closestSurface/float/hostdevice` | 15.6 ms | 15.6 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 8.1x faster than the host |
| `ClosestSurface/union/closestLeaf/float/hostdevice` | 6.19 ms | 6.19 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 10.3x faster than the host (was 10.0x); surface/leaf 2.52x |
| `ClosestSurface/cloud/closestSurface/double/hostdevice` | 146 ms | 146 ms | -0.5% | [-3.2%, +2.4%] | - | ~ | device 0.5x faster than the host |
| `ClosestSurface/cloud/closestLeaf/double/hostdevice` | 60.0 ms | 60.1 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 0.7x faster than the host; surface/leaf 2.42x |
| `ClosestSurface/union/closestSurface/double/hostdevice` | 71.9 ms | 71.9 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.8x faster than the host |
| `ClosestSurface/union/closestLeaf/double/hostdevice` | 28.0 ms | 28.0 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 2.3x faster than the host; surface/leaf 2.57x |
| `Domain/particles/labels/float/hostdevice` | 4.04 ms | 4.07 ms | +0.5% | [+0.1%, +1.0%] | - | ~ | device 3.4x faster than the host |
| `Domain/particles/labelAt/float/hostdevice` | 2.75 ms | 2.76 ms | +0.2% | [-0.3%, +0.7%] | - | ~ | device 2.5x faster than the host |
| `Domain/particles/surfaceGroups/float/hostdevice` | 116 µs | 114 µs | -1.2% | [-2.1%, -0.4%] | - | ~ | device 13.0x faster than the host |
| `Domain/particles/labels/double/hostdevice` | 7.00 ms | 6.95 ms | -0.7% | [-1.5%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `Domain/particles/labelAt/double/hostdevice` | 3.41 ms | 3.40 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 2.1x faster than the host |
| `Domain/particles/surfaceGroups/double/hostdevice` | 118 µs | 114 µs | -3.1% | [-3.6%, -2.5%] | - | faster | device 13.0x faster than the host (was 12.6x) |
| `DomainObject/partsWhole/labels/float/hostdevice` | 12.3 ms | 12.4 ms | +0.4% | [-0.2%, +1.1%] | - | ~ | device 3.8x faster than the host (was 3.5x) |
| `DomainObject/partsWhole/labelAt/float/hostdevice` | 8.88 ms | 8.90 ms | +0.1% | [+0.0%, +0.3%] | - | ~ | device 3.3x faster than the host |
| `DomainObject/partsOwn/labels/float/hostdevice` | 273 µs | 272 µs | -0.2% | [-0.5%, +0.1%] | - | ~ | device 2.3x faster than the host (was 2.4x); whole/own 45.46x |
| `DomainObject/partsOwn/labelAt/float/hostdevice` | 169 µs | 169 µs | -0.0% | [-0.2%, +0.2%] | - | ~ | device 2.1x faster than the host; whole/own 52.76x |
| `DomainObject/partsWhole/labels/double/hostdevice` | 19.0 ms | 19.1 ms | +0.5% | [-0.2%, +1.1%] | - | ~ | device 2.4x faster than the host |
| `DomainObject/partsWhole/labelAt/double/hostdevice` | 11.0 ms | 11.0 ms | -0.0% | [-0.5%, +0.5%] | - | ~ | device 2.1x faster than the host |
| `DomainObject/partsOwn/labels/double/hostdevice` | 386 µs | 386 µs | +0.0% | [-0.7%, +0.8%] | - | ~ | device 1.7x faster than the host; whole/own 49.54x |
| `DomainObject/partsOwn/labelAt/double/hostdevice` | 229 µs | 229 µs | -0.3% | [-0.5%, -0.1%] | - | ~ | device 1.5x faster than the host (was 1.6x); whole/own 48.18x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/hostdevice` | 7.97 ms | 7.99 ms | +0.2% | [-0.7%, +1.2%] | +0.0% | ~ | device 12.9x faster than the host |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/hostdevice` | 7.61 ms | 7.54 ms | -1.0% | [-1.6%, -0.3%] | +0.0% | ~ | device 14.1x faster than the host; grid/morton 1.06x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/hostdevice` | 12.4 ms | 12.3 ms | -0.6% | [-1.1%, -0.1%] | +0.0% | ~ | device 10.3x faster than the host (was 10.0x); grid/shuffled 0.65x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/hostdevice` | 208 ms | 208 ms | -0.2% | [-2.2%, +1.9%] | +0.0% | ~ | device 0.5x faster than the host |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/hostdevice` | 154 ms | 150 ms | -2.4% | [-3.1%, -1.8%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.38x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/hostdevice` | 267 ms | 271 ms | +1.4% | [+0.6%, +2.2%] | +0.0% | ~ | device 0.5x faster than the host; grid/shuffled 0.77x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/hostdevice` | 27.2 ms | 27.1 ms | -0.5% | [-1.0%, +0.0%] | +0.0% | ~ | device 4.8x faster than the host |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/hostdevice` | 29.2 ms | 29.0 ms | -0.5% | [-1.1%, +0.2%] | +0.0% | ~ | device 3.4x faster than the host; grid/morton 0.93x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/hostdevice` | 61.3 ms | 61.2 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ | device 2.4x faster than the host (was 2.6x); grid/shuffled 0.44x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/hostdevice` | 204 ms | 204 ms | -0.3% | [-1.5%, +0.9%] | +0.0% | ~ | device 0.5x faster than the host |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/hostdevice` | 158 ms | 160 ms | +1.2% | [+0.2%, +2.1%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.28x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/hostdevice` | 250 ms | 249 ms | -0.4% | [-1.3%, +0.4%] | +0.0% | ~ | device 0.6x faster than the host; grid/shuffled 0.82x |
| `Fused/csg/signedDistance/float/hostdevice` | 47.9 µs | 48.0 µs | +0.2% | [-0.1%, +0.6%] | - | ~ | device 23.8x faster than the host; tape/fused 4.78x |
| `Fused/smooth/signedDistance/float/hostdevice` | 49.8 µs | 49.8 µs | +0.1% | [+0.1%, +0.2%] | - | ~ | device 44.2x faster than the host; tape/fused 7.64x |
| `Fused/chain16/signedDistance/float/hostdevice` | 48.0 µs | 47.9 µs | -0.2% | [-0.7%, +0.2%] | - | ~ | device 9.1x faster than the host (was 9.4x); tape/fused 10.66x |
| `Fused/drilled-mesh/signedDistance/float/hostdevice` | 12.3 ms | 12.3 ms | -0.4% | [-0.7%, -0.1%] | - | ~ | device 9.5x faster than the host; tape/fused 2.55x |
| `Fused/drilled-mesh-tape/signedDistance/float/hostdevice` | 31.2 ms | 31.2 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 3.8x faster than the host (was 4.1x) |
| `Fused/csg/signedDistance/double/hostdevice` | 810 µs | 810 µs | -0.0% | [-0.1%, -0.0%] | - | ~ | device 1.5x faster than the host; tape/fused 1.06x |
| `Fused/smooth/signedDistance/double/hostdevice` | 1.55 ms | 1.55 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.6x faster than the host; tape/fused 1.12x |
| `Fused/chain16/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 0.6x faster than the host (was 0.6x); tape/fused 1.01x |
| `Fused/drilled-mesh/signedDistance/double/hostdevice` | 265 ms | 262 ms | -0.9% | [-1.3%, -0.4%] | - | ~ | device 0.6x faster than the host (was 0.5x); tape/fused 1.07x |
| `Fused/drilled-mesh-tape/signedDistance/double/hostdevice` | 280 ms | 281 ms | +0.5% | [-0.8%, +1.7%] | - | ~ | device 0.4x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 6.00 ms | 6.04 ms | +0.6% | [-0.9%, +2.2%] | +0.0% | ~ | device 16.5x faster than the host (was 14.7x) |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 5.97 ms | 6.05 ms | +1.3% | [+0.1%, +2.6%] | +0.0% | ~ | device 14.6x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 6.07 ms | 6.01 ms | -1.0% | [-1.3%, -0.8%] | +0.0% | ~ | device 14.8x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 6.10 ms | 5.97 ms | -2.0% | [-3.7%, -0.3%] | +0.0% | ~ | device 16.1x faster than the host (was 14.6x); default/this 1.01x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 735 µs | 734 µs | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ | device 3.5x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.83 ms | 1.83 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.40x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.08 ms | 1.08 ms | +0.1% | [-0.5%, +0.6%] | +0.0% | ~ | device 2.4x faster than the host; default/this 0.68x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 854 µs | 855 µs | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ | device 3.0x faster than the host; default/this 0.86x |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 726 µs | 733 µs | +1.0% | [+0.3%, +1.7%] | +0.0% | ~ | device 12.1x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 820 µs | 818 µs | -0.2% | [-0.9%, +0.4%] | +0.0% | ~ | device 10.8x faster than the host; default/this 0.90x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 735 µs | 731 µs | -0.5% | [-0.6%, -0.4%] | +0.0% | ~ | device 12.1x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 726 µs | 725 µs | -0.1% | [-0.9%, +0.7%] | +0.0% | ~ | device 12.0x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 143 ms | 147 ms | +2.5% | [+0.9%, +4.2%] | +0.0% | ~ | device 0.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 144 ms | 144 ms | +0.3% | [-1.2%, +1.8%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.02x |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 149 ms | 148 ms | -0.3% | [-1.8%, +1.3%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.99x |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 148 ms | 147 ms | -0.4% | [-2.5%, +1.8%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.00x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.40 ms | 1.40 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ | device 1.9x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 2.83 ms | 2.82 ms | -0.4% | [-0.7%, -0.0%] | +0.0% | ~ | device 1.0x faster than the host; default/this 0.50x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.95 ms | 1.96 ms | +0.6% | [+0.4%, +0.7%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.71x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.60 ms | 1.59 ms | -0.3% | [-0.6%, -0.0%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.88x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.21 ms | 7.26 ms | +0.6% | [+0.3%, +0.9%] | +0.0% | ~ | device 1.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.27 ms | 7.30 ms | +0.4% | [-0.2%, +1.1%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.26 ms | 7.23 ms | -0.4% | [-0.9%, +0.1%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.30 ms | 7.28 ms | -0.3% | [-0.8%, +0.2%] | +0.0% | ~ | device 1.2x faster than the host; default/this 1.00x |
| `TriMeshSDF/w4/query-morton/float/hostdevice` | 6.19 ms | 6.22 ms | +0.5% | [+0.2%, +0.9%] | - | ~ | device 15.2x faster than the host |
| `TriMeshSDF/w4/query-random/float/hostdevice` | 11.9 ms | 11.9 ms | -0.6% | [-0.8%, -0.4%] | - | ~ | device 11.8x faster than the host (was 10.5x) |
| `TriMeshSDF/w4/query-morton/double/hostdevice` | 151 ms | 156 ms | +2.8% | [+2.3%, +3.3%] | - | ~ | device 0.6x faster than the host |
| `TriMeshSDF/w4/query-random/double/hostdevice` | 264 ms | 261 ms | -1.4% | [-1.8%, -1.1%] | - | ~ | device 0.5x faster than the host |
| `MeshSDF/query-morton/float/hostdevice` | 24.6 ms | 24.4 ms | -0.7% | [-1.5%, +0.0%] | - | ~ | device 4.4x faster than the host (was 4.5x) |
| `MeshSDF/query-random/float/hostdevice` | 58.8 ms | 58.8 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 2.5x faster than the host |
| `MeshSDF/query-morton/double/hostdevice` | 154 ms | 155 ms | +0.5% | [-0.3%, +1.2%] | - | ~ | device 0.6x faster than the host |
| `MeshSDF/query-random/double/hostdevice` | 244 ms | 244 ms | -0.1% | [-1.3%, +1.2%] | - | ~ | device 0.6x faster than the host |
| `MeshBuild/armadillo/build-morton/float/hostdevice` | 4.97 ms | 5.04 ms | +1.4% | [+0.2%, +2.7%] | +0.0% | ~ | device 2.5x faster than the host |
| `MeshBuild/armadillo/query-morton-morton/float/hostdevice` | 8.62 ms | 8.68 ms | +0.7% | [-0.1%, +1.5%] | - | ~ | device 14.4x faster than the host |
| `MeshBuild/armadillo/query-morton-random/float/hostdevice` | 17.1 ms | 17.1 ms | -0.1% | [-0.8%, +0.6%] | - | ~ | device 9.2x faster than the host (was 10.1x) |
| `MeshBuild/armadillo/build-morton/double/hostdevice` | 7.22 ms | 7.22 ms | +0.1% | [+0.0%, +0.1%] | +0.0% | ~ | device 3.2x faster than the host |
| `MeshBuild/armadillo/query-morton-morton/double/hostdevice` | 204 ms | 206 ms | +1.2% | [-1.3%, +3.8%] | - | ~ | device 0.6x faster than the host (was 0.7x) |
| `MeshBuild/armadillo/query-morton-random/double/hostdevice` | 332 ms | 325 ms | -2.1% | [-2.6%, -1.6%] | - | ~ | device 0.5x faster than the host |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.07 ms | 2.05 ms | -1.1% | [-1.2%, -1.0%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.44 ms | 3.44 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.06 ms | 6.04 ms | -0.4% | [-0.4%, -0.3%] | - | ~ | device 3.9x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.1 ms | 63.8 ms | +1.1% | [+0.0%, +2.1%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 92.3 ms | 94.8 ms | +2.7% | [+2.1%, +3.4%] | - | ~ | device 2.3x faster than the host (was 2.3x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 236 ms | 237 ms | +0.5% | [-1.6%, +2.6%] | - | ~ | device 3.4x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 18.4 ms | 18.4 ms | -0.0% | [-1.4%, +1.4%] | - | ~ | device 2.6x faster than the host; tape/fused 3.48x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 20.3 ms | 20.4 ms | +0.5% | [-1.1%, +2.1%] | - | ~ | device 2.8x faster than the host; tape/fused 4.64x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 49.8 ms | 49.2 ms | -1.2% | [-1.8%, -0.6%] | - | ~ | device 5.3x faster than the host (was 5.6x); tape/fused 4.81x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 21.1 ms | 20.2 ms | -4.5% | [-5.7%, -3.3%] | - | faster | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 37.5 ms | 38.3 ms | +2.1% | [+0.9%, +3.4%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 40.3 ms | 40.3 ms | +0.1% | [-1.7%, +1.9%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 532 ms | 538 ms | +1.1% | [-3.7%, +6.0%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 858 ms | 853 ms | -0.6% | [-2.2%, +1.1%] | - | ~ | device 0.3x faster than the host (was 0.3x) |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 2.01 s | 1.95 s | -3.2% | [-4.8%, -1.5%] | - | faster | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 183 ms | 185 ms | +1.0% | [-2.6%, +3.2%] | - | ~ | device 0.3x faster than the host; tape/fused 2.91x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 279 ms | 286 ms | +2.6% | [-4.1%, +9.6%] | - | ~ | device 0.2x faster than the host; tape/fused 2.98x (was 3.08x) |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 499 ms | 481 ms | -3.6% | [-7.0%, -0.2%] | - | faster | device 0.5x faster than the host (was 0.5x); tape/fused 4.06x |
| `MeshClosestPoint/tri/closestPoint/float/hostdevice` | 12.0 ms | 11.9 ms | -0.8% | [-1.1%, -0.5%] | - | ~ | device 9.9x faster than the host |
| `MeshClosestPoint/mesh/closestPoint/float/hostdevice` | 59.2 ms | 59.3 ms | +0.2% | [-0.2%, +0.6%] | - | ~ | device 2.5x faster than the host (was 3.0x) |
| `MeshClosestPoint/tri/closestPoint/double/hostdevice` | 259 ms | 261 ms | +0.8% | [-1.5%, +3.2%] | - | ~ | device 0.5x faster than the host (was 0.5x) |
| `MeshClosestPoint/mesh/closestPoint/double/hostdevice` | 244 ms | 245 ms | +0.6% | [-2.7%, +3.9%] | - | ~ | device 0.6x faster than the host |
| `MeshReconcile/armadillo/reconcile-scheduled/float/hostdevice` | 2.66 ms | 2.66 ms | -0.0% | [-0.4%, +0.4%] | +0.0% | ~ | device 15.6x faster than the host |
| `MeshReconcile/armadillo/reconcile-scheduled/double/hostdevice` | 5.32 ms | 5.31 ms | -0.1% | [-0.2%, -0.1%] | +0.0% | ~ | device 10.3x faster than the host |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.27 ms | 1.27 ms | +0.3% | [-0.2%, +0.8%] | - | ~ | device 8.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.27 ms | 1.27 ms | -0.0% | [-0.7%, +0.7%] | - | ~ | device 8.7x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.13 ms | 2.11 ms | -0.9% | [-1.9%, +0.2%] | - | ~ | device 5.4x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.49 ms | 3.49 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 5.6x faster than the host; mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.38 ms | 2.38 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.08 ms | 4.06 ms | -0.5% | [-0.9%, -0.1%] | - | ~ | device 3.7x faster than the host; mesh/tape 0.52x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.74 ms | 3.73 ms | -0.2% | [-0.4%, -0.1%] | - | ~ | device 5.4x faster than the host; mesh/view 0.34x |
| `MeshTape/view/frame/float/hostdevice` | 5.34 ms | 5.33 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 3.1x faster than the host; mesh/view 0.40x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 27.9 ms | 27.9 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 27.9 ms | 27.9 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.2 ms | 24.2 ms | -0.1% | [-1.0%, +1.0%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.4 ms | 40.3 ms | -0.3% | [-0.4%, -0.3%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.69x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.2 ms | 28.2 ms | -0.2% | [-0.3%, -0.0%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 30.9 ms | 31.0 ms | +0.3% | [-1.0%, +1.7%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.4 ms | 40.3 ms | -0.3% | [-0.7%, +0.1%] | - | ~ | device 0.5x faster than the host; mesh/view 0.69x |
| `MeshTape/view/frame/double/hostdevice` | 33.6 ms | 33.7 ms | +0.4% | [-0.1%, +0.9%] | - | ~ | device 0.5x faster than the host; mesh/view 0.72x |
| `PointCloudBVH/uniform/closest-morton/float/hostdevice` | 680 µs | 679 µs | -0.1% | [-0.7%, +0.5%] | - | ~ | device 11.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/float/hostdevice` | 1.82 ms | 1.83 ms | +0.3% | [+0.0%, +0.5%] | - | ~ | device 5.7x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/float/hostdevice` | 995 µs | 998 µs | +0.3% | [+0.2%, +0.5%] | - | ~ | device 9.3x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/float/hostdevice` | 4.60 ms | 4.60 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/float/hostdevice` | 2.97 ms | 2.97 ms | +0.0% | [-0.4%, +0.5%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/uniform/closest-morton/double/hostdevice` | 7.09 ms | 7.09 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 1.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/double/hostdevice` | 7.79 ms | 7.80 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/double/hostdevice` | 13.3 ms | 13.3 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 0.8x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/double/hostdevice` | 20.9 ms | 20.9 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 1.3x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/double/hostdevice` | 11.9 ms | 11.9 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/float/hostdevice` | 1.44 ms | 1.46 ms | +1.0% | [+0.2%, +1.9%] | - | ~ | device 6.5x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/float/hostdevice` | 3.87 ms | 3.87 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 3.3x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/float/hostdevice` | 525 µs | 522 µs | -0.6% | [-1.0%, -0.1%] | - | ~ | device 15.9x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/float/hostdevice` | 4.53 ms | 4.51 ms | -0.6% | [-1.2%, +0.0%] | - | ~ | device 6.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/float/hostdevice` | 4.22 ms | 4.29 ms | +1.8% | [+1.3%, +2.4%] | - | ~ | device 5.2x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/double/hostdevice` | 8.04 ms | 8.08 ms | +0.5% | [-1.2%, +2.3%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/double/hostdevice` | 15.8 ms | 15.7 ms | -0.6% | [-1.7%, +0.6%] | - | ~ | device 0.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/double/hostdevice` | 4.01 ms | 4.00 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 2.1x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/double/hostdevice` | 17.4 ms | 17.5 ms | +0.4% | [+0.1%, +0.7%] | - | ~ | device 1.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/double/hostdevice` | 15.0 ms | 14.9 ms | -1.1% | [-2.9%, +0.9%] | - | ~ | device 1.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/float/hostdevice` | 1.57 ms | 1.58 ms | +0.7% | [-0.2%, +1.7%] | - | ~ | device 10.3x faster than the host |
| `PointCloudBVH/sphere/closest-random/float/hostdevice` | 4.59 ms | 4.58 ms | -0.3% | [-0.6%, +0.0%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/float/hostdevice` | 828 µs | 829 µs | +0.1% | [-0.6%, +0.8%] | - | ~ | device 10.3x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/float/hostdevice` | 2.86 ms | 2.86 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 7.0x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/float/hostdevice` | 4.13 ms | 4.13 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/double/hostdevice` | 16.5 ms | 16.5 ms | +0.4% | [-0.4%, +1.3%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/closest-random/double/hostdevice` | 21.0 ms | 21.1 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 1.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/double/hostdevice` | 8.93 ms | 8.95 ms | +0.3% | [+0.1%, +0.4%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/double/hostdevice` | 14.5 ms | 14.6 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/double/hostdevice` | 20.4 ms | 20.2 ms | -1.0% | [-1.9%, -0.0%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/float/hostdevice` | 2.74 ms | 2.77 ms | +1.1% | [+0.8%, +1.3%] | - | ~ | device 4.5x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/float/hostdevice` | 6.72 ms | 6.72 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 2.3x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/float/hostdevice` | 1.38 ms | 1.39 ms | +0.2% | [-0.8%, +1.2%] | - | ~ | device 6.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/float/hostdevice` | 2.73 ms | 2.72 ms | -0.4% | [-0.9%, +0.1%] | - | ~ | device 7.9x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/float/hostdevice` | 6.36 ms | 6.42 ms | +1.0% | [-0.4%, +2.3%] | - | ~ | device 3.0x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/double/hostdevice` | 33.8 ms | 33.8 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 0.4x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/double/hostdevice` | 68.4 ms | 68.3 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 0.2x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/double/hostdevice` | 18.4 ms | 18.4 ms | +0.0% | [-0.7%, +0.7%] | - | ~ | device 0.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/double/hostdevice` | 20.8 ms | 20.8 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 1.0x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/double/hostdevice` | 38.4 ms | 38.3 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 0.5x faster than the host |
| `PointCloudBVHBuild/uniform/build/float/hostdevice` | 7.87 ms | 7.86 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | device 5.8x faster than the host |
| `PointCloudBVHBuild/uniform/rebuild/float/hostdevice` | 4.75 ms | 4.77 ms | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ | device 7.0x faster than the host |
| `PointCloudBVHBuild/uniform/build/double/hostdevice` | 7.93 ms | 7.93 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ | device 5.8x faster than the host |
| `PointCloudBVHBuild/uniform/rebuild/double/hostdevice` | 5.33 ms | 5.33 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ | device 7.0x faster than the host |
| `PointCloudHashGridBuild/uniform/build/float/hostdevice` | 2.70 ms | 2.70 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | device 4.5x faster than the host (was 4.6x) |
| `PointCloudHashGridBuild/uniform/rebuild/float/hostdevice` | 1.51 ms | 1.51 ms | +0.5% | [+0.0%, +1.0%] | +0.0% | ~ | device 6.0x faster than the host |
| `PointCloudHashGridBuild/uniform/build/double/hostdevice` | 3.13 ms | 3.12 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ | device 3.8x faster than the host |
| `PointCloudHashGridBuild/uniform/rebuild/double/hostdevice` | 1.98 ms | 1.97 ms | -0.5% | [-1.2%, +0.1%] | +0.0% | ~ | device 5.2x faster than the host |
| `Profiles/nozzle-turned/signedDistance/float/hostdevice` | 360 µs | 360 µs | +0.0% | [-0.2%, +0.2%] | - | ~ | device 51.4x faster than the host |
| `Profiles/nozzle-turned/firstHit/float/hostdevice` | 1.64 ms | 1.63 ms | -0.5% | [-1.1%, +0.1%] | - | ~ | device 1.9x faster than the host |
| `Profiles/nozzle-extruded/signedDistance/float/hostdevice` | 418 µs | 418 µs | +0.1% | [+0.1%, +0.2%] | - | ~ | device 45.9x faster than the host |
| `Profiles/nozzle-extruded/firstHit/float/hostdevice` | 647 µs | 646 µs | -0.2% | [-0.2%, -0.1%] | - | ~ | device 5.7x faster than the host |
| `Profiles/nozzle-turned/signedDistance/double/hostdevice` | 11.7 ms | 11.7 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 1.7x faster than the host |
| `Profiles/nozzle-turned/firstHit/double/hostdevice` | 37.7 ms | 37.7 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 0.1x faster than the host |
| `Profiles/nozzle-extruded/signedDistance/double/hostdevice` | 13.8 ms | 13.8 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 1.5x faster than the host |
| `Profiles/nozzle-extruded/firstHit/double/hostdevice` | 14.5 ms | 14.6 ms | +0.6% | [+0.4%, +0.8%] | - | ~ | device 0.3x faster than the host |
| `QueryOrder/random/mortonOrder/float/hostdevice` | 7.24 ms | 7.23 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 8.1x faster than the host |
| `QueryOrder/armadillo/distance-arrived/float/hostdevice` | 5.75 ms | 5.76 ms | +0.3% | [-0.3%, +0.9%] | +0.0% | ~ | device 7.9x faster than the host |
| `QueryOrder/armadillo/distance-ordered/float/hostdevice` | 5.09 ms | 5.09 ms | -0.1% | [-0.8%, +0.6%] | +0.0% | ~ | device 7.8x faster than the host; arrived/ordered 1.13x |
| `QueryOrder/random/mortonOrder/double/hostdevice` | 7.92 ms | 7.92 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 7.5x faster than the host |
| `QueryOrder/armadillo/distance-arrived/double/hostdevice` | 102 ms | 103 ms | +1.2% | [-0.1%, +2.5%] | +0.0% | ~ | device 0.5x faster than the host |
| `QueryOrder/armadillo/distance-ordered/double/hostdevice` | 70.8 ms | 72.8 ms | +2.8% | [-0.5%, +6.0%] | +0.0% | ~ | device 0.6x faster than the host; arrived/ordered 1.42x |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 665 µs | 663 µs | -0.3% | [-0.9%, +0.4%] | - | ~ | device 12.2x faster than the host; hand/api 0.92x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.27 ms | 1.26 ms | -0.0% | [-0.9%, +0.9%] | - | ~ | device 8.7x faster than the host; hand/api 0.93x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 613 µs | 607 µs | -1.0% | [-1.7%, -0.3%] | - | ~ | device 12.1x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.19 ms | 1.18 ms | -0.7% | [-1.0%, -0.4%] | - | ~ | device 8.4x faster than the host |
| `Ray/mesh/intersects-morton/float/hostdevice` | 577 µs | 573 µs | -0.6% | [-1.2%, -0.0%] | - | ~ | device 10.5x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.08 ms | 1.08 ms | +0.7% | [+0.4%, +1.0%] | - | ~ | device 7.6x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.16 ms | 1.16 ms | +0.5% | [+0.4%, +0.7%] | - | ~ | device 7.4x faster than the host; triangles/polygons 0.57x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.45 ms | 2.46 ms | +0.1% | [-0.2%, +0.5%] | - | ~ | device 5.4x faster than the host; triangles/polygons 0.51x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.04 ms | 1.05 ms | +1.1% | [+0.6%, +1.5%] | - | ~ | device 7.6x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.15 ms | 2.15 ms | -0.0% | [-0.4%, +0.4%] | - | ~ | device 5.7x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 628 µs | 612 µs | -2.5% | [-5.2%, +0.2%] | - | ~ | device 2.5x faster than the host (was 2.4x); tape/fused 1.19x |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 725 µs | 730 µs | +0.7% | [+0.2%, +1.1%] | - | ~ | device 2.4x faster than the host; tape/fused 1.21x |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 731 µs | 729 µs | -0.3% | [-0.4%, -0.2%] | - | ~ | device 3.4x faster than the host |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 885 µs | 883 µs | -0.3% | [-0.7%, +0.2%] | - | ~ | device 3.3x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 17.3 ms | 17.3 ms | +0.0% | [-0.7%, +0.8%] | - | ~ | device 0.5x faster than the host; hand/api 0.97x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 28.0 ms | 27.9 ms | -0.1% | [-0.9%, +0.7%] | - | ~ | device 0.4x faster than the host; hand/api 0.98x |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 16.7 ms | 16.8 ms | +0.4% | [-0.1%, +1.0%] | - | ~ | device 0.5x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 27.3 ms | 27.3 ms | -0.1% | [-1.0%, +0.9%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh/intersects-morton/double/hostdevice` | 14.6 ms | 14.6 ms | -0.1% | [-1.1%, +0.9%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 24.1 ms | 24.1 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 15.2 ms | 15.1 ms | -0.3% | [-1.0%, +0.3%] | - | ~ | device 0.6x faster than the host; triangles/polygons 1.14x |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 22.5 ms | 22.5 ms | -0.2% | [-0.8%, +0.3%] | - | ~ | device 0.6x faster than the host; triangles/polygons 1.24x |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 13.1 ms | 13.2 ms | +0.4% | [-0.7%, +1.5%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 20.1 ms | 20.1 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 0.6x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.24 ms | 1.25 ms | +0.7% | [+0.1%, +1.3%] | - | ~ | device 1.3x faster than the host (was 1.2x); tape/fused 1.12x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.37 ms | 2.36 ms | -0.6% | [-0.8%, -0.3%] | - | ~ | device 0.8x faster than the host; tape/fused 1.06x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.40 ms | 1.40 ms | +0.4% | [+0.1%, +0.6%] | - | ~ | device 1.9x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.51 ms | -0.1% | [-0.7%, +0.5%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.55 ms | 2.55 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 2.8x faster than the host (was 2.9x); marched/traced 3.53x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.99 ms | 2.99 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 2.6x faster than the host (was 2.7x); marched/traced 4.64x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 9.01 ms | 9.00 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 4.2x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.9 ms | 13.9 ms | +0.1% | [-0.2%, +0.3%] | - | ~ | device 3.1x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.43 ms | 2.43 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 2.6x faster than the host; marched/traced 12.24x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 6.14 ms | 6.14 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 1.3x faster than the host; marched/traced 9.21x |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 29.8 ms | 29.8 ms | -0.2% | [-0.4%, -0.1%] | - | ~ | device 2.3x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 56.3 ms | 56.5 ms | +0.5% | [+0.2%, +0.7%] | - | ~ | device 2.0x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.77 ms | 5.78 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 1.6x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 9.76 ms | 9.77 ms | +0.1% | [-0.2%, +0.5%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 6.19 ms | 6.19 ms | -0.1% | [-1.2%, +1.0%] | - | ~ | device 1.2x faster than the host (was 1.2x); marched/traced 25.85x |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.6 ms | 10.6 ms | +0.3% | [-0.0%, +0.6%] | - | ~ | device 0.8x faster than the host; marched/traced 24.10x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 162 ms | 160 ms | -1.0% | [-1.7%, -0.3%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 257 ms | 255 ms | -0.5% | [-1.5%, +0.5%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.77 ms | 4.79 ms | +0.3% | [+0.0%, +0.6%] | - | ~ | device 1.4x faster than the host; marched/traced 23.58x |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.3 ms | 12.3 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 0.7x faster than the host; marched/traced 17.38x |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 110 ms | 113 ms | +2.9% | [+0.7%, +5.2%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 219 ms | 214 ms | -2.3% | [-2.8%, -1.8%] | - | ~ | device 0.5x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 16.7 ms | 16.7 ms | -0.3% | [-0.8%, +0.1%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 23.4 ms | 23.4 ms | +0.3% | [+0.2%, +0.5%] | - | ~ | device 0.6x faster than the host |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 662 µs | 662 µs | -0.1% | [-1.0%, +0.9%] | - | ~ | device 12.2x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.27 ms | 1.28 ms | +0.2% | [-0.3%, +0.8%] | - | ~ | device 8.8x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 663 µs | 661 µs | -0.4% | [-1.0%, +0.3%] | - | ~ | device 12.3x faster than the host; hit/crossing 1.00x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.26 ms | 1.27 ms | +0.1% | [-0.3%, +0.6%] | - | ~ | device 8.8x faster than the host; hit/crossing 1.01x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 696 µs | 695 µs | -0.1% | [-0.6%, +0.3%] | - | ~ | device 3.7x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 882 µs | 878 µs | -0.4% | [-0.6%, -0.2%] | - | ~ | device 3.5x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 591 µs | 591 µs | -0.0% | [-0.4%, +0.3%] | - | ~ | device 3.4x faster than the host; hit/crossing 1.18x |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 617 µs | 619 µs | +0.3% | [+0.1%, +0.5%] | - | ~ | device 3.8x faster than the host; hit/crossing 1.42x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.69 ms | 4.68 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 6.9x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.2 ms | 10.2 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 4.0x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.10 ms | 4.08 ms | -0.3% | [-0.5%, -0.2%] | - | ~ | device 6.9x faster than the host; hit/crossing 1.15x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 8.91 ms | 8.92 ms | +0.2% | [+0.1%, +0.2%] | - | ~ | device 4.1x faster than the host; hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 58.2 ms | 57.2 ms | -1.7% | [-2.4%, -1.1%] | - | ~ | device 3.1x faster than the host (was 3.3x) |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 83.3 ms | 83.8 ms | +0.6% | [-1.3%, +2.6%] | - | ~ | device 2.2x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 47.2 ms | 47.8 ms | +1.1% | [-0.0%, +2.3%] | - | ~ | device 3.0x faster than the host (was 3.4x); hit/crossing 1.20x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 62.2 ms | 62.8 ms | +0.9% | [+0.1%, +1.7%] | - | ~ | device 2.7x faster than the host (was 2.5x); hit/crossing 1.34x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 17.2 ms | 17.3 ms | +0.3% | [+0.0%, +0.5%] | - | ~ | device 0.5x faster than the host |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 28.0 ms | 28.0 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 17.4 ms | 17.4 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 0.5x faster than the host; hit/crossing 0.99x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 28.0 ms | 28.1 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.40 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 1.9x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.52 ms | 2.51 ms | -0.3% | [-0.6%, +0.0%] | - | ~ | device 1.2x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.12 ms | 1.12 ms | +0.2% | [-0.2%, +0.6%] | - | ~ | device 1.8x faster than the host; hit/crossing 1.26x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.17 ms | 1.17 ms | -0.1% | [-0.9%, +0.7%] | - | ~ | device 2.1x faster than the host; hit/crossing 2.15x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 63.8 ms | 64.0 ms | +0.3% | [-0.3%, +0.9%] | - | ~ | device 0.5x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 121 ms | 121 ms | +0.4% | [-0.7%, +1.6%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 57.9 ms | 57.8 ms | -0.2% | [-0.7%, +0.3%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.11x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 109 ms | 110 ms | +0.4% | [-0.6%, +1.4%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.11x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 460 ms | 454 ms | -1.3% | [-4.1%, +1.4%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 707 ms | 701 ms | -0.8% | [-1.7%, +0.2%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 379 ms | 375 ms | -1.2% | [-3.9%, +1.7%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.21x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 533 ms | 536 ms | +0.6% | [-1.0%, +2.2%] | - | ~ | device 0.3x faster than the host; hit/crossing 1.31x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.64 ms | 3.60 ms | -1.3% | [-2.3%, -0.4%] | - | ~ | device 0.9x faster than the host; marched/traced 3.37x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.78 ms | 4.78 ms | +0.1% | [-0.7%, +0.9%] | - | ~ | device 0.7x faster than the host; marched/traced 5.59x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.1 ms | 12.1 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.7 ms | 26.7 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.22 ms | 1.23 ms | +0.3% | [-0.5%, +1.1%] | - | ~ | device 1.8x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.83 ms | 1.83 ms | +0.2% | [-1.0%, +1.3%] | - | ~ | device 1.2x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 94.5 µs | 93.7 µs | -0.8% | [-2.0%, +0.4%] | - | ~ | device 8.0x faster than the host |
| `RayParticles/armadillo/step-random/float/hostdevice` | 147 µs | 146 µs | -0.6% | [-1.6%, +0.5%] | - | ~ | device 6.3x faster than the host |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 822 µs | 822 µs | +0.0% | [+0.0%, +0.1%] | - | ~ | device 2.9x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 961 µs | 961 µs | -0.0% | [-0.4%, +0.4%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 35.9 ms | 35.8 ms | -0.3% | [-4.6%, +4.2%] | - | ~ | device 0.1x faster than the host; marched/traced 3.37x |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 36.4 ms | 36.0 ms | -1.1% | [-1.8%, -0.4%] | - | ~ | device 0.1x faster than the host; marched/traced 6.48x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 120 ms | 120 ms | +0.3% | [-1.6%, +2.1%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 234 ms | 233 ms | -0.5% | [-2.2%, +1.4%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 16.0 ms | 16.3 ms | +2.4% | [-0.6%, +5.4%] | - | ~ | device 0.1x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 21.1 ms | 21.1 ms | -0.1% | [-1.4%, +1.2%] | - | ~ | device 0.1x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.04 ms | 1.06 ms | +1.0% | [-5.1%, +7.4%] | - | ~ | device 0.8x faster than the host (was 0.7x) |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.19 ms | 2.20 ms | +0.2% | [-1.8%, +2.1%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 5.97 ms | 5.99 ms | +0.4% | [-0.1%, +0.9%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.84 ms | 6.72 ms | -1.7% | [-3.3%, -0.0%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 23.1 ms | 22.9 ms | -0.9% | [-1.2%, -0.5%] | - | ~ | device 2.0x faster than the host; marched/traced 2.75x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.5 ms | 28.6 ms | +0.2% | [-0.8%, +1.2%] | - | ~ | device 1.7x faster than the host; marched/traced 3.67x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 62.9 ms | 62.9 ms | -0.0% | [-0.4%, +0.4%] | - | ~ | device 3.5x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 105 ms | 105 ms | +0.1% | [-1.5%, +1.8%] | - | ~ | device 2.3x faster than the host (was 2.7x) |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 13.9 ms | 13.9 ms | +0.3% | [-0.7%, +1.3%] | - | ~ | device 3.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.4 ms | 17.4 ms | +0.1% | [-0.7%, +0.9%] | - | ~ | device 2.8x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 315 ms | 303 ms | -3.8% | [-7.5%, -0.1%] | - | faster | device 0.2x faster than the host (was 0.2x); marched/traced 1.83x |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 357 ms | 349 ms | -2.1% | [-4.7%, +0.6%] | - | ~ | device 0.2x faster than the host (was 0.1x); marched/traced 2.82x |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 562 ms | 553 ms | -1.5% | [-3.1%, +0.2%] | - | ~ | device 0.5x faster than the host (was 0.4x) |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 984 ms | 985 ms | +0.1% | [-0.6%, +0.9%] | - | ~ | device 0.2x faster than the host |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 189 ms | 185 ms | -2.1% | [-6.5%, +2.6%] | - | ~ | device 0.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 241 ms | 238 ms | -1.3% | [-7.5%, +5.4%] | - | ~ | device 0.2x faster than the host |
| `Regions/particles/region/float/hostdevice` | 2.76 ms | 2.77 ms | +0.3% | [+0.2%, +0.5%] | - | ~ | device 2.7x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.68 ms | 3.68 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 3.5x faster than the host |
| `Regions/particles/regionByRegion/float/hostdevice` | 91.8 ms | 92.2 ms | +0.5% | [+0.0%, +0.9%] | - | ~ | device 3.5x faster than the host (was 3.2x); one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/hostdevice` | 3.77 ms | 3.76 ms | -0.2% | [-0.5%, +0.2%] | - | ~ | device 3.5x faster than the host |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 7.56 ms | 7.55 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `Regions/assembly/firstHit/float/hostdevice` | 5.99 ms | 5.99 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 1.3x faster than the host; regions/hit 1.26x |
| `Regions/particles/region/double/hostdevice` | 3.97 ms | 3.98 ms | +0.3% | [-0.2%, +0.9%] | - | ~ | device 1.9x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.78 ms | 5.76 ms | -0.2% | [-0.6%, +0.1%] | - | ~ | device 2.2x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 120 ms | 121 ms | +0.3% | [+0.0%, +0.7%] | - | ~ | device 2.6x faster than the host; one-pass/each 0.05x |
| `Regions/particles/domainLabels/double/hostdevice` | 5.85 ms | 5.83 ms | -0.3% | [-0.9%, +0.2%] | - | ~ | device 2.3x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 14.9 ms | 14.9 ms | -0.3% | [-0.7%, +0.2%] | - | ~ | device 1.0x faster than the host |
| `Regions/assembly/firstHit/double/hostdevice` | 12.1 ms | 12.1 ms | +0.2% | [-0.0%, +0.5%] | - | ~ | device 0.7x faster than the host; regions/hit 1.23x |
| `Render/csg/frame/float/hostdevice` | 2.59 ms | 2.59 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.58 ms | 2.59 ms | +0.4% | [+0.1%, +0.8%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.12 ms | 2.12 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 5.4x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.73 ms | 5.74 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.73 ms | 5.74 ms | +0.1% | [-0.3%, +0.4%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 24.2 ms | 24.1 ms | -0.2% | [-0.9%, +0.5%] | - | ~ | device 0.5x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.2 ms | -0.6% | [-0.8%, -0.4%] | - | ~ | device 2.7x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.5 ms | 34.4 ms | -0.3% | [-0.6%, +0.0%] | - | ~ | device 1.4x faster than the host |
| `ShapeFamilies/icosahedron/signedDistance/float/hostdevice` | 392 µs | 393 µs | +0.3% | [+0.1%, +0.5%] | - | ~ | device 17.0x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/float/hostdevice` | 207 µs | 207 µs | +0.1% | [-0.1%, +0.2%] | - | ~ | device 22.8x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/float/hostdevice` | 48.2 µs | 48.0 µs | -0.4% | [-0.9%, +0.1%] | - | ~ | device 25.6x faster than the host |
| `ShapeFamilies/hyperboloid/signedDistance/float/hostdevice` | 270 µs | 270 µs | -0.1% | [-0.3%, +0.0%] | - | ~ | device 18.7x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/hostdevice` | 277 µs | 277 µs | +0.1% | [-0.1%, +0.4%] | - | ~ | device 17.7x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/float/hostdevice` | 48.3 µs | 48.3 µs | -0.1% | [-0.4%, +0.2%] | - | ~ | device 66.4x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/float/hostdevice` | 90.8 µs | 90.7 µs | -0.1% | [-0.4%, +0.2%] | - | ~ | device 40.6x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/float/hostdevice` | 47.7 µs | 47.8 µs | +0.2% | [-0.2%, +0.7%] | - | ~ | device 10.0x faster than the host (was 10.3x) |
| `ShapeFamilies/vesica/signedDistance/float/hostdevice` | 48.2 µs | 48.2 µs | +0.1% | [-0.2%, +0.4%] | - | ~ | device 17.6x faster than the host |
| `ShapeFamilies/helix/signedDistance/float/hostdevice` | 297 µs | 297 µs | +0.1% | [-0.1%, +0.2%] | - | ~ | device 31.8x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/float/hostdevice` | 48.1 µs | 48.0 µs | -0.2% | [-0.5%, +0.1%] | - | ~ | device 38.0x faster than the host |
| `ShapeFamilies/ray-forms/firstHit/float/hostdevice` | 2.26 ms | 2.26 ms | +0.3% | [+0.0%, +0.6%] | - | ~ | device 3.6x faster than the host |
| `ShapeFamilies/icosahedron/signedDistance/double/hostdevice` | 8.51 ms | 8.51 ms | +0.0% | [+0.0%, +0.1%] | - | ~ | device 0.8x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/double/hostdevice` | 4.46 ms | 4.46 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 1.1x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/double/hostdevice` | 907 µs | 910 µs | +0.3% | [+0.1%, +0.4%] | - | ~ | device 1.4x faster than the host |
| `ShapeFamilies/hyperboloid/signedDistance/double/hostdevice` | 25.0 ms | 25.0 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 0.3x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/hostdevice` | 25.2 ms | 25.2 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 0.3x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/double/hostdevice` | 1.77 ms | 1.77 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 2.2x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/double/hostdevice` | 5.00 ms | 5.00 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.2x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/double/hostdevice` | 380 µs | 380 µs | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.6x faster than the host (was 1.5x) |
| `ShapeFamilies/vesica/signedDistance/double/hostdevice` | 886 µs | 885 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.2x faster than the host (was 1.1x) |
| `ShapeFamilies/helix/signedDistance/double/hostdevice` | 14.6 ms | 14.6 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/double/hostdevice` | 1.13 ms | 1.13 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 3.5x faster than the host |
| `ShapeFamilies/ray-forms/firstHit/double/hostdevice` | 10.5 ms | 10.5 ms | +0.1% | [-0.7%, +0.8%] | - | ~ | device 0.8x faster than the host |
| `Shapes/ellipsoid/signedDistance/float/hostdevice` | 155 µs | 156 µs | +0.2% | [-0.1%, +0.5%] | - | ~ | device 33.0x faster than the host |
| `Shapes/capped-cone/signedDistance/float/hostdevice` | 47.6 µs | 47.7 µs | +0.2% | [+0.1%, +0.2%] | - | ~ | device 18.6x faster than the host (was 17.8x) |
| `Shapes/round-cone/signedDistance/float/hostdevice` | 47.9 µs | 47.8 µs | -0.2% | [-0.4%, +0.0%] | - | ~ | device 15.3x faster than the host (was 14.6x) |
| `Shapes/polygon-prism/signedDistance/float/hostdevice` | 48.2 µs | 48.3 µs | +0.2% | [+0.1%, +0.3%] | - | ~ | device 65.0x faster than the host |
| `Shapes/tube/signedDistance/float/hostdevice` | 47.7 µs | 47.7 µs | -0.1% | [-0.3%, +0.2%] | - | ~ | device 16.6x faster than the host |
| `Shapes/capped-torus/signedDistance/float/hostdevice` | 47.9 µs | 48.0 µs | +0.2% | [+0.1%, +0.3%] | - | ~ | device 17.9x faster than the host |
| `Shapes/cut-sphere/signedDistance/float/hostdevice` | 47.7 µs | 48.0 µs | +0.6% | [+0.5%, +0.6%] | - | ~ | device 10.2x faster than the host (was 9.8x) |
| `Shapes/cut-hollow-sphere/signedDistance/float/hostdevice` | 47.7 µs | 47.9 µs | +0.4% | [-0.4%, +1.2%] | - | ~ | device 7.5x faster than the host |
| `Shapes/wedge/signedDistance/float/hostdevice` | 47.5 µs | 47.5 µs | +0.1% | [-0.1%, +0.2%] | - | ~ | device 8.6x faster than the host (was 8.0x) |
| `Shapes/ray-forms/firstHit/float/hostdevice` | 559 µs | 559 µs | +0.0% | [-0.6%, +0.6%] | - | ~ | device 8.1x faster than the host |
| `Shapes/ellipsoid/signedDistance/double/hostdevice` | 7.23 ms | 7.23 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.0x faster than the host |
| `Shapes/capped-cone/signedDistance/double/hostdevice` | 492 µs | 492 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 2.0x faster than the host (was 2.1x) |
| `Shapes/round-cone/signedDistance/double/hostdevice` | 421 µs | 421 µs | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.8x faster than the host |
| `Shapes/polygon-prism/signedDistance/double/hostdevice` | 1.69 ms | 1.69 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Shapes/tube/signedDistance/double/hostdevice` | 358 µs | 358 µs | -0.0% | [-0.1%, +0.1%] | - | ~ | device 2.2x faster than the host |
| `Shapes/capped-torus/signedDistance/double/hostdevice` | 669 µs | 669 µs | -0.0% | [-0.0%, -0.0%] | - | ~ | device 1.7x faster than the host |
| `Shapes/cut-sphere/signedDistance/double/hostdevice` | 414 µs | 413 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.4x faster than the host |
| `Shapes/cut-hollow-sphere/signedDistance/double/hostdevice` | 339 µs | 339 µs | +0.0% | [+0.0%, +0.1%] | - | ~ | device 1.3x faster than the host (was 1.4x) |
| `Shapes/wedge/signedDistance/double/hostdevice` | 154 µs | 154 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 2.9x faster than the host |
| `Shapes/ray-forms/firstHit/double/hostdevice` | 8.02 ms | 8.04 ms | +0.3% | [-0.1%, +0.8%] | - | ~ | device 0.7x faster than the host |
| `SphereCloudBVH/polydisperse/closest-morton/float/hostdevice` | 884 µs | 885 µs | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ | device 10.5x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/float/hostdevice` | 2.65 ms | 2.65 ms | -0.0% | [-0.5%, +0.4%] | +0.0% | ~ | device 4.8x faster than the host |
| `SphereCloudBVH/polydisperse/build/float/hostdevice` | 8.65 ms | 8.64 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ | device 5.6x faster than the host |
| `SphereCloudBVH/polydisperse/rebuild/float/hostdevice` | 5.18 ms | 5.19 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ | device 6.8x faster than the host |
| `SphereCloudBVH/polydisperse/closest-morton/double/hostdevice` | 13.1 ms | 13.1 ms | +0.3% | [+0.3%, +0.4%] | +0.0% | ~ | device 0.7x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/double/hostdevice` | 14.4 ms | 14.4 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ | device 1.0x faster than the host |
| `SphereCloudBVH/polydisperse/build/double/hostdevice` | 9.07 ms | 9.05 ms | -0.2% | [-0.3%, -0.0%] | +0.0% | ~ | device 5.6x faster than the host |
| `SphereCloudBVH/polydisperse/rebuild/double/hostdevice` | 6.18 ms | 6.17 ms | -0.2% | [-0.4%, +0.0%] | +0.0% | ~ | device 6.6x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 2.93 ms | 2.94 ms | +0.5% | [+0.0%, +1.0%] | +0.0% | ~ | device 4.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.75 ms | 4.73 ms | -0.5% | [-1.0%, +0.0%] | +0.0% | ~ | device 3.1x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.7 ms | 16.7 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ | device 3.4x faster than the host; tape/fused 1.37x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.1 ms | 24.2 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ | device 2.5x faster than the host; tape/fused 1.26x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 22.9 ms | 22.9 ms | -0.0% | [-0.3%, +0.2%] | +0.0% | ~ | device 2.8x faster than the host (was 2.5x) |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.4 ms | 30.4 ms | +0.1% | [+0.1%, +0.2%] | +0.0% | ~ | device 2.0x faster than the host (was 2.1x) |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 41.5 ms | 41.6 ms | +0.2% | [-0.0%, +0.3%] | +0.0% | ~ | device 0.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 42.8 ms | 42.7 ms | -0.3% | [-0.5%, -0.0%] | +0.0% | ~ | device 0.4x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 116 ms | 116 ms | -0.1% | [-3.8%, +3.6%] | +0.0% | ~ | device 0.5x faster than the host; tape/fused 1.04x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 117 ms | 117 ms | -0.4% | [-0.9%, +0.1%] | +0.0% | ~ | device 0.6x faster than the host; tape/fused 1.06x |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 120 ms | 120 ms | +0.3% | [-2.0%, +2.7%] | +0.0% | ~ | device 0.5x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 124 ms | 124 ms | -0.3% | [-1.1%, +0.5%] | +0.0% | ~ | device 0.6x faster than the host |
| `SphereContacts/polydisperse/force-morton/float/hostdevice` | 1.59 ms | 1.59 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ | device 10.6x faster than the host |
| `SphereContacts/polydisperse/force-morton/double/hostdevice` | 31.1 ms | 31.2 ms | +0.2% | [+0.2%, +0.3%] | +0.0% | ~ | device 0.6x faster than the host |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 9.30 ms | 9.30 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 14.3x faster than the host (was 12.9x) |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.90 ms | 5.90 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 10.4x faster than the host; surface/leaf 1.58x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 96.4 ms | 96.5 ms | +0.0% | [-1.0%, +1.1%] | - | ~ | device 3.9x faster than the host (was 3.8x) |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 63.5 ms | 63.4 ms | -0.2% | [-0.4%, -0.0%] | - | ~ | device 3.3x faster than the host; surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 29.5 ms | 29.4 ms | -0.1% | [-0.3%, +0.0%] | - | ~ | device 4.7x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 9.88 ms | 9.91 ms | +0.2% | [+0.1%, +0.4%] | - | ~ | device 4.0x faster than the host (was 4.8x); surface/hit 2.97x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.0 ms | 59.1 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 1.8x faster than the host |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 38.9 ms | 38.9 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 1.5x faster than the host; surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 785 ms | 785 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 527 ms | 525 ms | -0.3% | [-1.1%, +0.6%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.49x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 313 ms | 312 ms | -0.1% | [-1.2%, +1.1%] | - | ~ | device 0.4x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 117 ms | 118 ms | +0.5% | [-0.7%, +1.6%] | - | ~ | device 0.4x faster than the host; surface/hit 2.65x |
| `Tape/csg/signedDistance/float/hostdevice` | 230 µs | 229 µs | -0.1% | [-0.3%, +0.1%] | - | ~ | device 10.5x faster than the host |
| `Tape/csg-handwritten/signedDistance/float/hostdevice` | 48.6 µs | 48.0 µs | -1.3% | [-2.8%, +0.2%] | - | ~ | device 24.0x faster than the host |
| `Tape/smooth/signedDistance/float/hostdevice` | 382 µs | 381 µs | -0.2% | [-0.3%, -0.2%] | - | ~ | device 12.1x faster than the host |
| `Tape/union64/signedDistance/float/hostdevice` | 1.62 ms | 1.62 ms | -0.0% | [-0.4%, +0.3%] | - | ~ | device 8.8x faster than the host |
| `Tape/sphere/signedDistance/float/hostdevice` | 75.6 µs | 75.6 µs | +0.1% | [-0.2%, +0.3%] | - | ~ | device 6.6x faster than the host (was 7.0x) |
| `Tape/sphere-handwritten/signedDistance/float/hostdevice` | 47.6 µs | 47.4 µs | -0.4% | [-0.8%, -0.0%] | - | ~ | device 5.1x faster than the host (was 4.7x) |
| `Tape/sphere/signedDistance-x16/float/hostdevice` | 654 µs | 655 µs | +0.2% | [+0.0%, +0.4%] | - | ~ | device 10.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/float/hostdevice` | 133 µs | 133 µs | -0.2% | [-0.3%, -0.1%] | - | ~ | device 11.7x faster than the host (was 12.1x) |
| `Tape/chain16/signedDistance/float/hostdevice` | 510 µs | 511 µs | +0.2% | [+0.1%, +0.2%] | - | ~ | device 7.0x faster than the host |
| `Tape/chain16-handwritten/signedDistance/float/hostdevice` | 48.3 µs | 48.3 µs | +0.2% | [-0.3%, +0.7%] | - | ~ | device 26.8x faster than the host |
| `Tape/csg/signedDistance/double/hostdevice` | 858 µs | 859 µs | +0.1% | [+0.1%, +0.1%] | - | ~ | device 3.0x faster than the host |
| `Tape/csg-handwritten/signedDistance/double/hostdevice` | 810 µs | 810 µs | -0.0% | [-0.1%, -0.0%] | - | ~ | device 1.5x faster than the host |
| `Tape/smooth/signedDistance/double/hostdevice` | 1.73 ms | 1.74 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 2.8x faster than the host |
| `Tape/union64/signedDistance/double/hostdevice` | 6.65 ms | 6.65 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 2.0x faster than the host |
| `Tape/sphere/signedDistance/double/hostdevice` | 194 µs | 192 µs | -0.8% | [-1.5%, -0.0%] | - | ~ | device 2.8x faster than the host |
| `Tape/sphere-handwritten/signedDistance/double/hostdevice` | 163 µs | 163 µs | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.8x faster than the host (was 1.8x) |
| `Tape/sphere/signedDistance-x16/double/hostdevice` | 2.78 ms | 2.78 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/double/hostdevice` | 2.50 ms | 2.50 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `Tape/chain16/signedDistance/double/hostdevice` | 2.12 ms | 2.13 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.7x faster than the host |
| `Tape/chain16-handwritten/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | -0.0% | [-0.1%, -0.0%] | - | ~ | device 0.9x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/hostdevice` | 1.67 ms | 1.68 ms | +0.8% | [+0.2%, +1.4%] | - | ~ | device 7.8x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/hostdevice` | 3.82 ms | 3.82 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 10.5x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/hostdevice` | 6.52 ms | 6.52 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/hostdevice` | 17.8 ms | 17.8 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 2.5x faster than the host (was 2.4x) |
| `Weld/particles/region/float/hostdevice` | 3.47 ms | 3.49 ms | +0.4% | [+0.1%, +0.7%] | - | ~ | device 2.3x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 4.28 ms | 4.29 ms | +0.3% | [-0.4%, +1.0%] | - | ~ | device 3.2x faster than the host |
| `Weld/blocks/region/float/hostdevice` | 204 µs | 205 µs | +0.5% | [-0.2%, +1.2%] | - | ~ | device 2.0x faster than the host |
| `Weld/blocks/closestSurface/float/hostdevice` | 842 µs | 841 µs | -0.2% | [-0.7%, +0.3%] | - | ~ | device 1.0x faster than the host |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.19 ms | 2.20 ms | +0.1% | [+0.1%, +0.2%] | - | ~ | device 1.8x faster than the host |
| `Weld/particles/region/double/hostdevice` | 5.14 ms | 5.13 ms | -0.2% | [-0.7%, +0.3%] | - | ~ | device 1.6x faster than the host |
| `Weld/particles/regionDistances/double/hostdevice` | 6.94 ms | 6.97 ms | +0.4% | [-0.4%, +1.3%] | - | ~ | device 2.0x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 265 µs | 265 µs | -0.1% | [-0.6%, +0.3%] | - | ~ | device 1.5x faster than the host |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.21 ms | 1.20 ms | -0.1% | [-0.3%, +0.0%] | - | ~ | device 0.7x faster than the host (was 0.7x) |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.51 ms | 3.51 ms | +0.1% | [+0.1%, +0.2%] | - | ~ | device 1.2x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/hostdevice` | 991 µs | 990 µs | -0.1% | [-0.2%, +0.0%] | - | ~ | device 7.2x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/hostdevice` | 518 µs | 519 µs | +0.2% | [-0.3%, +0.7%] | - | ~ | device 5.1x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/hostdevice` | 620 µs | 618 µs | -0.3% | [-0.5%, -0.1%] | - | ~ | device 6.2x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/hostdevice` | 259 µs | 258 µs | -0.1% | [-0.2%, -0.1%] | - | ~ | device 6.0x faster than the host |
| `WeldedUnion/blocks-bvh/firstHit/float/hostdevice` | 23.8 ms | 23.6 ms | -0.9% | [-1.5%, -0.3%] | - | ~ | device 0.5x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/hostdevice` | 3.61 ms | 3.60 ms | -0.1% | [-0.4%, +0.1%] | - | ~ | device 1.9x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/hostdevice` | 1.62 ms | 1.61 ms | -0.4% | [-0.5%, -0.4%] | - | ~ | device 1.6x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/hostdevice` | 2.17 ms | 2.18 ms | +0.2% | [-0.2%, +0.5%] | - | ~ | device 1.8x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/hostdevice` | 3.72 ms | 3.71 ms | -0.1% | [-0.5%, +0.2%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `WeldedUnion/blocks-bvh/firstHit/double/hostdevice` | 70.3 ms | 70.7 ms | +0.5% | [+0.0%, +1.1%] | - | ~ | device 0.2x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 7530.7 s → 7529.8 s (-0.0%), the largest peak 7162 MB → 7161 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.1 s | 14.2 s | +1.0% | 662 MB | 662 MB | +0.0% | ~ |
| `BVHRefit` | 7.6 s | 7.6 s | -0.4% | 570 MB | 569 MB | -0.0% | ~ |
| `BVHUnion` | 26.5 s | 26.5 s | -0.2% | 1086 MB | 1086 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.8 s | 11.8 s | +0.3% | 680 MB | 680 MB | +0.0% | ~ |
| `ClosestPrimitive` | 180.3 s | 180.4 s | +0.1% | 1648 MB | 1648 MB | +0.0% | ~ |
| `ClosestSurface` | 202.9 s | 204.4 s | +0.7% | 1758 MB | 1759 MB | +0.0% | ~ |
| `ConnectedComponents` | 24.4 s | 24.4 s | -0.0% | 1107 MB | 1107 MB | +0.0% | ~ |
| `Domain` | 68.8 s | 69.1 s | +0.5% | 1160 MB | 1160 MB | -0.0% | ~ |
| `DomainObject` | 67.6 s | 67.4 s | -0.2% | 1120 MB | 1120 MB | -0.0% | ~ |
| `EBGrid` | 20.8 s | 21.2 s | +1.5% | 811 MB | 811 MB | +0.0% | ~ |
| `Fused` | 63.5 s | 63.9 s | +0.6% | 1339 MB | 1339 MB | +0.0% | ~ |
| `LaunchTuning` | 609.5 s | 606.6 s | -0.5% | 4161 MB | 4161 MB | -0.0% | ~ |
| `Mesh` | 22.5 s | 23.1 s | +2.8% | 869 MB | 869 MB | +0.0% | ~ |
| `MeshBuild` | 14.0 s | 14.1 s | +0.9% | 621 MB | 622 MB | +0.1% | ~ |
| `MeshCSG` | 460.8 s | 462.5 s | +0.4% | 6438 MB | 6438 MB | +0.0% | ~ |
| `MeshClosestPoint` | 19.8 s | 20.1 s | +1.7% | 820 MB | 820 MB | -0.0% | ~ |
| `MeshIngest` | 11.7 s | 11.4 s | -2.8% | 594 MB | 594 MB | +0.0% | ~ |
| `MeshReconcile` | 11.2 s | 11.1 s | -0.7% | 571 MB | 571 MB | +0.0% | ~ |
| `MeshTape` | 930.4 s | 927.9 s | -0.3% | 7162 MB | 7161 MB | -0.0% | ~ |
| `PointCloud` | 13.9 s | 13.7 s | -1.2% | 624 MB | 624 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 8.0 s | 8.2 s | +2.0% | 570 MB | 570 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 7.5 s | 7.3 s | -2.9% | 570 MB | 570 MB | +0.0% | ~ |
| `Profiles` | 11.6 s | 11.8 s | +1.5% | 570 MB | 570 MB | +0.0% | ~ |
| `QueryOrder` | 16.9 s | 16.9 s | -0.1% | 752 MB | 752 MB | +0.0% | ~ |
| `Ray` | 216.1 s | 213.9 s | -1.0% | 4060 MB | 4060 MB | +0.0% | ~ |
| `RayCSG` | 243.4 s | 244.2 s | +0.3% | 4345 MB | 4345 MB | -0.0% | ~ |
| `RayCrossing` | 509.8 s | 503.2 s | -1.3% | 4437 MB | 4438 MB | +0.0% | ~ |
| `RayParticles` | 839.6 s | 838.4 s | -0.1% | 6024 MB | 6024 MB | +0.0% | ~ |
| `RayShell` | 490.6 s | 490.6 s | -0.0% | 5855 MB | 5855 MB | -0.0% | ~ |
| `Regions` | 425.9 s | 424.2 s | -0.4% | 4604 MB | 4626 MB | +0.5% | ~ |
| `Render` | 296.4 s | 297.8 s | +0.5% | 6013 MB | 6014 MB | +0.0% | ~ |
| `RenderSection` | 345.6 s | 346.9 s | +0.4% | 6690 MB | 6690 MB | -0.0% | ~ |
| `ShapeFamilies` | 22.6 s | 24.3 s | +7.5% | 631 MB | 631 MB | -0.1% | ~ |
| `Shapes` | 22.8 s | 23.3 s | +2.0% | 645 MB | 644 MB | -0.0% | ~ |
| `SphereCloudBVH` | 9.5 s | 9.5 s | +0.4% | 569 MB | 570 MB | +0.1% | ~ |
| `SphereCloudRays` | 195.3 s | 196.0 s | +0.3% | 4218 MB | 4218 MB | -0.0% | ~ |
| `SphereContacts` | 8.3 s | 8.7 s | +5.0% | 570 MB | 570 MB | +0.0% | ~ |
| `SurfaceParts` | 463.6 s | 465.5 s | +0.4% | 4817 MB | 4817 MB | +0.0% | ~ |
| `Tape` | 72.1 s | 72.3 s | +0.2% | 1153 MB | 1153 MB | +0.0% | ~ |
| `TapeBVHUnion` | 52.3 s | 52.4 s | +0.2% | 1094 MB | 1094 MB | +0.0% | ~ |
| `Weld` | 281.8 s | 282.7 s | +0.3% | 4687 MB | 4687 MB | -0.0% | ~ |
| `WeldedUnion` | 208.8 s | 210.3 s | +0.7% | 4129 MB | 4129 MB | +0.0% | ~ |
| **all, in both** | 7530.7 s | 7529.8 s | -0.0% | 7162 MB | 7161 MB | -0.0% | ~ |

Device kernels: 254 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.


Flagged after 2 rounds, and judged on 10 (1 cases): MeshCSG/smooth-fused/firstHit-morton/double/hostdevice

<!-- END receipt cuda -->
