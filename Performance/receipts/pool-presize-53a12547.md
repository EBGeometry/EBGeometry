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
base: 8fb15df5
base-fingerprint: b80ead587d0bfcca9acac85d00b512b47cc29c26
head: cdd4433a
head-fingerprint: 53a12547d4486d6bbf6e4e05e299ca1f89457555
cases: 390
rounds: 2
reps: 3
date: 2026-12-25
-->

## Host comparison: yellow

**Accepted:** Accept as compiler noise/sude effect

`cdd4433a` against `8fb15df5` (8fb15df5), 2026-12-25.

**VERDICT: 3 minor regressions; look at them before accepting (see Flagged above)**

Performance comparison: 0 major, 3 minor, 24 faster, 0 differ, 0 lost, 390 cases

- base: 8fb15df5 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: cdd4433a (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `BVH/mesh-boxes/ray-nearest/float/host` | 261 ms | 261 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-any/float/host` | 140 ms | 140 ms | +0.2% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/point-nearest/float/host` | 514 ms | 513 ms | -0.2% | [-0.4%, -0.0%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-nearest/double/host` | 269 ms | 268 ms | -0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-any/double/host` | 143 ms | 142 ms | -0.5% | [-0.9%, -0.2%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/point-nearest/double/host` | 560 ms | 561 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `BVHRefit/uniform/refit/float/host` | 41.0 ms | 40.8 ms | -0.6% | [-0.9%, -0.3%] | +0.0% | ~ |  |
| `BVHRefit/uniform/refit/double/host` | 75.2 ms | 74.8 ms | -0.4% | [-0.8%, -0.0%] | +0.0% | ~ |  |
| `BVHUnion/spheres/build/float/host` | 56.3 ms | 56.1 ms | -0.3% | [-0.7%, +0.1%] | +0.0% | ~ |  |
| `BVHUnion/spheres/query-random/float/host` | 51.2 ms | 51.3 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ |  |
| `BVHUnion/spheres/build/double/host` | 64.6 ms | 64.3 ms | -0.4% | [-0.6%, -0.3%] | +0.0% | ~ |  |
| `BVHUnion/spheres/query-random/double/host` | 54.9 ms | 54.6 ms | -0.7% | [-1.6%, +0.3%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/build/float/host` | 60.7 ms | 61.4 ms | +1.1% | [+1.0%, +1.3%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/query-random/float/host` | 72.2 ms | 72.1 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/build/double/host` | 72.4 ms | 72.4 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/query-random/double/host` | 76.9 ms | 77.3 ms | +0.6% | [+0.3%, +0.9%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/build/float/host` | 64.7 ms | 65.4 ms | +1.1% | [+1.0%, +1.3%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/query-random/float/host` | 99.0 ms | 99.8 ms | +0.8% | [+0.5%, +1.1%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/build/double/host` | 77.5 ms | 79.2 ms | +2.1% | [+2.0%, +2.3%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/query-random/double/host` | 108 ms | 108 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/build/float/host` | 64.2 ms | 61.4 ms | -4.4% | [-4.5%, -4.3%] | +0.0% | faster |  |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/float/host` | 95.4 ms | 95.3 ms | -0.1% | [-0.2%, -0.0%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/build/double/host` | 76.5 ms | 73.8 ms | -3.5% | [-3.7%, -3.4%] | +0.0% | faster |  |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/double/host` | 100 ms | 100 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/float/host` | 18.8 ms | 18.7 ms | -0.5% | [-2.2%, +1.4%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/float/host` | 39.3 ms | 39.1 ms | -0.5% | [-0.5%, -0.4%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/host` | 86.9 ms | 72.7 ms | -16.4% | [-28.3%, -0.0%] | +0.0% | faster |  |
| `ClosestPrimitive/csg/closestPrimitive/double/host` | 20.0 ms | 19.7 ms | -1.6% | [-4.3%, +1.2%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/double/host` | 42.5 ms | 42.3 ms | -0.4% | [-1.3%, +0.5%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/host` | 80.4 ms | 80.6 ms | +0.2% | [-1.0%, +1.4%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestSurface/float/host` | 140 ms | 139 ms | -0.3% | [-1.2%, +0.7%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/float/host` | 76.3 ms | 75.5 ms | -1.1% | [-2.5%, +0.3%] | +0.0% | ~ | surface/leaf 1.85x |
| `ClosestSurface/union/closestSurface/float/host` | 146 ms | 146 ms | -0.3% | [-0.9%, +0.3%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/float/host` | 76.5 ms | 76.3 ms | -0.3% | [-0.5%, -0.0%] | +0.0% | ~ | surface/leaf 1.91x |
| `ClosestSurface/cloud/closestSurface/double/host` | 159 ms | 157 ms | -0.8% | [-1.5%, -0.1%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/double/host` | 80.2 ms | 80.8 ms | +0.8% | [+0.1%, +1.5%] | +0.0% | ~ | surface/leaf 1.94x |
| `ClosestSurface/union/closestSurface/double/host` | 153 ms | 153 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/double/host` | 80.9 ms | 81.3 ms | +0.6% | [-0.5%, +1.6%] | +0.0% | ~ | surface/leaf 1.88x |
| `ConnectedComponents/shells/build-coarse/float/host` | 143 ms | 144 ms | +0.3% | [+0.2%, +0.5%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/float/host` | 639 ms | 641 ms | +0.4% | [+0.1%, +0.6%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-coarse/double/host` | 148 ms | 149 ms | +0.3% | [+0.1%, +0.6%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/double/host` | 661 ms | 659 ms | -0.3% | [-0.5%, +0.0%] | +0.0% | ~ |  |
| `Domain/particles/labels/float/host` | 13.6 ms | 14.5 ms | +6.8% | [-1.3%, +14.9%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/float/host` | 6.63 ms | 6.65 ms | +0.3% | [+0.0%, +0.6%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/float/host` | 1.31 ms | 1.33 ms | +1.4% | [+0.3%, +2.4%] | +0.0% | ~ |  |
| `Domain/particles/labels/double/host` | 13.9 ms | 13.9 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/double/host` | 7.14 ms | 7.17 ms | +0.4% | [-0.6%, +1.5%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/double/host` | 1.34 ms | 1.30 ms | -2.7% | [-5.2%, -0.1%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labels/float/host` | 38.1 ms | 38.2 ms | +0.4% | [-0.5%, +1.3%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/float/host` | 21.7 ms | 21.4 ms | -1.7% | [-2.5%, -0.8%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/float/host` | 557 µs | 558 µs | +0.1% | [-0.3%, +0.6%] | +0.0% | ~ | whole/own 68.53x |
| `DomainObject/partsOwn/labelAt/float/host` | 295 µs | 297 µs | +0.7% | [-1.2%, +2.5%] | +0.0% | ~ | whole/own 71.98x |
| `DomainObject/partsWhole/labels/double/host` | 39.6 ms | 39.8 ms | +0.5% | [+0.2%, +0.9%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/double/host` | 21.6 ms | 21.7 ms | +0.4% | [+0.1%, +0.6%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/double/host` | 574 µs | 578 µs | +0.8% | [+0.2%, +1.5%] | +0.0% | ~ | whole/own 68.80x |
| `DomainObject/partsOwn/labelAt/double/host` | 314 µs | 312 µs | -0.6% | [-1.1%, -0.1%] | +0.0% | ~ | whole/own 69.51x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/host` | 63.3 ms | 63.3 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/host` | 59.3 ms | 59.0 ms | -0.5% | [-0.8%, -0.1%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/host` | 77.1 ms | 76.9 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ | grid/shuffled 0.82x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/host` | 67.8 ms | 68.1 ms | +0.5% | [+0.1%, +0.9%] | +0.0% | ~ |  |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/host` | 63.1 ms | 63.2 ms | +0.1% | [-0.5%, +0.8%] | +0.0% | ~ | grid/morton 1.08x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/host` | 87.6 ms | 88.0 ms | +0.4% | [+0.1%, +0.7%] | +0.0% | ~ | grid/shuffled 0.77x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/host` | 189 ms | 189 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/host` | 177 ms | 177 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/host` | 255 ms | 254 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | grid/shuffled 0.74x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/host` | 200 ms | 200 ms | +0.2% | [+0.1%, +0.2%] | +0.0% | ~ |  |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/host` | 186 ms | 186 ms | -0.2% | [-0.3%, -0.0%] | +0.0% | ~ | grid/morton 1.08x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/host` | 287 ms | 286 ms | -0.4% | [-1.0%, +0.2%] | +0.0% | ~ | grid/shuffled 0.70x |
| `Fused/csg/signedDistance/float/host` | 4.47 ms | 4.47 ms | +0.2% | [-0.4%, +0.8%] | - | ~ | tape/fused 2.92x |
| `Fused/smooth/signedDistance/float/host` | 12.3 ms | 12.3 ms | +0.4% | [+0.1%, +0.6%] | - | ~ | tape/fused 2.02x |
| `Fused/chain16/signedDistance/float/host` | 959 µs | 970 µs | +1.1% | [+0.1%, +2.1%] | - | ~ | tape/fused 16.86x |
| `Fused/drilled-mesh/signedDistance/float/host` | 45.8 ms | 45.9 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ | tape/fused 1.00x |
| `Fused/drilled-mesh-tape/signedDistance/float/host` | 46.1 ms | 46.1 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `Fused/csg/signedDistance/double/host` | 4.60 ms | 4.57 ms | -0.7% | [-1.5%, +0.1%] | - | ~ | tape/fused 2.85x |
| `Fused/smooth/signedDistance/double/host` | 12.8 ms | 12.7 ms | -0.2% | [-0.7%, +0.3%] | - | ~ | tape/fused 2.05x |
| `Fused/chain16/signedDistance/double/host` | 3.91 ms | 3.89 ms | -0.6% | [-2.3%, +1.3%] | - | ~ | tape/fused 4.20x |
| `Fused/drilled-mesh/signedDistance/double/host` | 52.0 ms | 52.1 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/double/host` | 52.4 ms | 52.5 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/build/float/host` | 83.5 ms | 78.4 ms | -6.1% | [-6.3%, -5.9%] | +0.0% | faster |  |
| `TriMeshSDF/w4/query-random/float/host` | 228 ms | 228 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/build/double/host` | 115 ms | 106 ms | -7.9% | [-8.4%, -7.5%] | +0.0% | faster |  |
| `TriMeshSDF/w4/query-random/double/host` | 259 ms | 258 ms | -0.6% | [-0.8%, -0.4%] | +0.0% | ~ |  |
| `TriMeshSDF/w8/build/float/host` | 71.5 ms | 66.3 ms | -7.2% | [-7.4%, -7.1%] | +0.0% | faster |  |
| `TriMeshSDF/w8/query-random/float/host` | 213 ms | 213 ms | +0.3% | [+0.0%, +0.6%] | +0.0% | ~ |  |
| `MeshSDF/build/float/host` | 96.9 ms | 102 ms | +5.8% | [+5.6%, +5.9%] | +0.0% | minor |  |
| `MeshSDF/refit/float/host` | 28.4 ms | 28.3 ms | -0.4% | [-1.4%, +0.7%] | - | ~ |  |
| `MeshSDF/query-random/float/host` | 752 ms | 753 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ |  |
| `MeshSDF/build/double/host` | 119 ms | 118 ms | -0.3% | [-0.4%, -0.3%] | +0.0% | ~ |  |
| `MeshSDF/refit/double/host` | 41.6 ms | 42.5 ms | +2.1% | [+0.9%, +3.3%] | - | ~ |  |
| `MeshSDF/query-random/double/host` | 840 ms | 839 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ |  |
| `MeshBuild/armadillo/build-morton/float/host` | 18.1 ms | 12.4 ms | -31.6% | [-31.9%, -31.3%] | +0.0% | faster |  |
| `MeshBuild/armadillo/query-random-morton/float/host` | 318 ms | 321 ms | +1.1% | [-0.1%, +2.2%] | +0.0% | ~ |  |
| `MeshBuild/armadillo/build-morton/double/host` | 32.8 ms | 19.9 ms | -39.3% | [-40.1%, -38.4%] | +0.0% | faster |  |
| `MeshBuild/armadillo/query-random-morton/double/host` | 360 ms | 362 ms | +0.4% | [-0.3%, +1.1%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/firstHit/float/host` | 25.3 ms | 25.3 ms | +0.1% | [-0.3%, +0.4%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.3 ms | 15.3 ms | -0.1% | [-0.6%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 317 ms | 317 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 230 ms | 230 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.1 ms | 89.6 ms | +0.6% | [+0.3%, +1.2%] | +0.0% | ~ | tape/fused 3.54x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.6 ms | 80.6 ms | -0.0% | [-0.3%, +0.2%] | +0.0% | ~ | tape/fused 2.86x |
| `MeshCSG/union-tape/firstHit/double/host` | 27.7 ms | 27.9 ms | +0.6% | [-0.7%, +2.0%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 16.7 ms | 16.9 ms | +1.5% | [+0.6%, +2.4%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 355 ms | 354 ms | -0.2% | [-0.7%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 245 ms | 246 ms | +0.4% | [+0.2%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 95.7 ms | 96.2 ms | +0.5% | [+0.2%, +0.8%] | +0.0% | ~ | tape/fused 3.68x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.6 ms | 86.7 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ | tape/fused 2.83x |
| `MeshClosestPoint/tri/signedDistance/float/host` | 229 ms | 228 ms | -0.4% | [-0.8%, -0.0%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/closestPoint/float/host` | 231 ms | 231 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | signedDistance/closestPoint 0.99x |
| `MeshClosestPoint/mesh/closestPoint/float/host` | 304 ms | 303 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/gradient/float/host` | 231 ms | 231 ms | -0.2% | [-0.3%, -0.0%] | +0.0% | ~ | closestPoint/gradient 1.00x |
| `MeshClosestPoint/tri/signedDistance/double/host` | 271 ms | 261 ms | -3.8% | [-8.2%, +1.0%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/closestPoint/double/host` | 261 ms | 262 ms | +0.4% | [+0.3%, +0.6%] | +0.0% | ~ | signedDistance/closestPoint 1.00x (was 1.04x) |
| `MeshClosestPoint/mesh/closestPoint/double/host` | 336 ms | 337 ms | +0.2% | [-0.4%, +0.8%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/gradient/double/host` | 262 ms | 263 ms | +0.3% | [-0.0%, +0.6%] | +0.0% | ~ | closestPoint/gradient 1.00x |
| `MeshIngest/armadillo/read-soup/float/host` | 53.1 ms | 53.5 ms | +0.8% | [+0.3%, +1.3%] | - | ~ |  |
| `MeshIngest/armadillo/clean/float/host` | 12.6 ms | 12.7 ms | +0.8% | [-0.3%, +2.1%] | - | ~ |  |
| `MeshIngest/armadillo/read-dcel/float/host` | 94.9 ms | 96.4 ms | +1.6% | [+1.2%, +1.9%] | +0.0% | ~ |  |
| `MeshIngest/armadillo/read-triangles/float/host` | 102 ms | 100 ms | -2.0% | [-2.5%, -1.4%] | - | ~ |  |
| `MeshIngest/armadillo/read-soup/double/host` | 54.1 ms | 54.4 ms | +0.5% | [-0.7%, +1.8%] | - | ~ |  |
| `MeshIngest/armadillo/clean/double/host` | 13.6 ms | 13.6 ms | -0.2% | [-1.8%, +1.6%] | - | ~ |  |
| `MeshIngest/armadillo/read-dcel/double/host` | 106 ms | 103 ms | -3.2% | [-4.3%, -2.1%] | +0.0% | faster |  |
| `MeshIngest/armadillo/read-triangles/double/host` | 115 ms | 111 ms | -3.4% | [-3.8%, -3.0%] | - | faster |  |
| `MeshReconcile/armadillo/reconcile/float/host` | 72.7 ms | 72.9 ms | +0.2% | [-0.6%, +1.0%] | +0.0% | ~ |  |
| `MeshReconcile/armadillo/reconcile-scheduled/float/host` | 41.3 ms | 41.3 ms | -0.1% | [-1.8%, +1.5%] | +0.0% | ~ | reconcile/scheduled 1.77x |
| `MeshReconcile/armadillo/reconcile/double/host` | 93.1 ms | 93.1 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ |  |
| `MeshReconcile/armadillo/reconcile-scheduled/double/host` | 55.8 ms | 55.6 ms | -0.4% | [-1.0%, +0.3%] | +0.0% | ~ | reconcile/scheduled 1.67x |
| `MeshTape/mesh/firstHit/float/host` | 43.0 ms | 42.9 ms | -0.3% | [-0.7%, +0.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 43.2 ms | 43.0 ms | -0.4% | [-0.7%, +0.0%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 18.7 ms | 18.6 ms | -0.5% | [-0.7%, -0.2%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 74.9 ms | 74.2 ms | -0.9% | [-2.0%, +0.1%] | +0.0% | ~ | mesh/tape 0.58x |
| `MeshTape/tape/firstCrossing/float/host` | 45.4 ms | 45.4 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/float/host` | 23.9 ms | 24.2 ms | +1.1% | [+0.5%, +1.6%] | +0.0% | ~ | mesh/tape 0.77x |
| `MeshTape/view/firstHit/float/host` | 76.8 ms | 76.9 ms | +0.2% | [-0.1%, +0.7%] | +0.0% | ~ | mesh/view 0.56x |
| `MeshTape/view/frame/float/host` | 25.0 ms | 24.9 ms | -0.5% | [-0.9%, -0.1%] | +0.0% | ~ | mesh/view 0.75x |
| `MeshTape/mesh/firstHit/double/host` | 47.8 ms | 47.8 ms | -0.0% | [-0.4%, +0.6%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 47.6 ms | 48.1 ms | +1.0% | [-0.3%, +2.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 19.5 ms | 19.5 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 80.2 ms | 80.3 ms | +0.1% | [-0.2%, +0.3%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/double/host` | 49.9 ms | 49.9 ms | -0.0% | [-0.3%, +0.2%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/double/host` | 25.9 ms | 25.9 ms | +0.3% | [-0.1%, +0.7%] | +0.0% | ~ | mesh/tape 0.75x |
| `MeshTape/view/firstHit/double/host` | 83.6 ms | 83.4 ms | -0.2% | [-0.6%, +0.3%] | +0.0% | ~ | mesh/view 0.57x |
| `MeshTape/view/frame/double/host` | 28.4 ms | 28.0 ms | -1.1% | [-1.9%, -0.3%] | +0.0% | ~ | mesh/view 0.69x |
| `PointCloudBVH/uniform/build/float/host` | 52.9 ms | 41.2 ms | -22.1% | [-22.1%, -22.0%] | +0.0% | faster |  |
| `PointCloudBVH/uniform/all1nn/float/host` | 143 ms | 143 ms | -0.1% | [-0.5%, +0.2%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/float/host` | 359 ms | 360 ms | +0.4% | [+0.2%, +0.7%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/float/host` | 80.2 ms | 80.1 ms | -0.1% | [-0.2%, -0.1%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/float/host` | 6.72 ms | 6.74 ms | +0.2% | [+0.0%, +0.4%] | - | ~ |  |
| `PointCloudBVH/uniform/build/double/host` | 56.1 ms | 48.5 ms | -13.6% | [-13.9%, -13.2%] | +0.0% | faster |  |
| `PointCloudBVH/uniform/all1nn/double/host` | 156 ms | 155 ms | -0.5% | [-0.7%, -0.3%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/double/host` | 392 ms | 391 ms | -0.2% | [-0.4%, -0.1%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/double/host` | 86.6 ms | 86.5 ms | -0.1% | [-0.5%, +0.3%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/double/host` | 6.99 ms | 6.97 ms | -0.3% | [-1.5%, +1.0%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/float/host` | 14.5 ms | 10.9 ms | -24.9% | [-28.4%, -21.4%] | +0.0% | faster |  |
| `PointCloudHashGrid/uniform/all1nn/float/host` | 117 ms | 117 ms | -0.6% | [-0.6%, -0.6%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/float/host` | 474 ms | 472 ms | -0.3% | [-0.5%, -0.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/float/host` | 141 ms | 141 ms | -0.4% | [-0.6%, -0.3%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/float/host` | 798 ms | 798 ms | +0.1% | [+0.0%, +0.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/double/host` | 15.0 ms | 13.1 ms | -12.5% | [-15.4%, -9.4%] | +0.0% | faster |  |
| `PointCloudHashGrid/uniform/all1nn/double/host` | 119 ms | 120 ms | +1.2% | [+0.7%, +1.6%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/double/host` | 492 ms | 490 ms | -0.3% | [-0.5%, -0.2%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/double/host` | 143 ms | 144 ms | +0.7% | [+0.6%, +0.8%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/double/host` | 790 ms | 795 ms | +0.6% | [+0.3%, +1.0%] | - | ~ |  |
| `PointCloudBVH/sphere/build/float/host` | 54.3 ms | 42.3 ms | -22.0% | [-22.2%, -21.9%] | +0.0% | faster |  |
| `PointCloudBVH/sphere/all1nn/float/host` | 128 ms | 128 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/float/host` | 266 ms | 269 ms | +1.0% | [+0.4%, +5.4%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/float/host` | 149 ms | 148 ms | -0.3% | [-0.3%, -0.2%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/float/host` | 134 ms | 134 ms | -0.2% | [-0.5%, +0.0%] | - | ~ |  |
| `PointCloudBVH/sphere/build/double/host` | 57.4 ms | 50.1 ms | -12.8% | [-13.1%, -12.5%] | +0.0% | faster |  |
| `PointCloudBVH/sphere/all1nn/double/host` | 139 ms | 139 ms | +0.4% | [+0.3%, +0.5%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/double/host` | 298 ms | 297 ms | -0.5% | [-0.7%, -0.4%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/double/host` | 161 ms | 161 ms | +0.6% | [+0.4%, +0.8%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/double/host` | 147 ms | 147 ms | -0.5% | [-0.9%, -0.1%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/float/host` | 11.9 ms | 8.82 ms | -26.1% | [-27.9%, -24.2%] | +0.0% | faster |  |
| `PointCloudHashGrid/sphere/all1nn/float/host` | 114 ms | 114 ms | +0.2% | [-0.2%, +0.6%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/float/host` | 315 ms | 314 ms | -0.1% | [-0.5%, +0.4%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/float/host` | 154 ms | 155 ms | +0.7% | [+0.6%, +0.8%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/float/host` | 320 ms | 320 ms | +0.1% | [-0.0%, +0.3%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/double/host` | 13.7 ms | 11.6 ms | -15.4% | [-17.3%, -13.5%] | +0.0% | faster |  |
| `PointCloudHashGrid/sphere/all1nn/double/host` | 115 ms | 115 ms | +0.2% | [-0.1%, +0.5%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/double/host` | 347 ms | 345 ms | -0.8% | [-1.0%, -0.6%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/double/host` | 164 ms | 164 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/double/host` | 306 ms | 307 ms | +0.4% | [+0.1%, +0.6%] | - | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/float/host` | 34.8 ms | 34.7 ms | -0.2% | [-0.4%, +0.0%] | +0.0% | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/double/host` | 38.0 ms | 37.9 ms | -0.1% | [-0.5%, +0.4%] | +0.0% | ~ |  |
| `PointCloudHashGridBuild/uniform/rebuild/float/host` | 8.67 ms | 8.85 ms | +2.0% | [-7.4%, +12.3%] | +0.0% | ~ |  |
| `PointCloudHashGridBuild/uniform/rebuild/double/host` | 9.37 ms | 9.52 ms | +1.5% | [-1.0%, +4.1%] | +0.0% | ~ |  |
| `Profiles/nozzle-turned/signedDistance/float/host` | 53.2 ms | 53.3 ms | +0.2% | [+0.0%, +0.3%] | - | ~ |  |
| `Profiles/nozzle-turned/firstHit/float/host` | 18.1 ms | 18.3 ms | +0.7% | [-0.9%, +2.4%] | - | ~ |  |
| `Profiles/nozzle-extruded/signedDistance/float/host` | 54.3 ms | 54.4 ms | +0.0% | [-0.3%, +0.4%] | - | ~ |  |
| `Profiles/nozzle-extruded/firstHit/float/host` | 20.0 ms | 20.0 ms | +0.1% | [+0.0%, +0.1%] | - | ~ |  |
| `Profiles/nozzle-turned/signedDistance/double/host` | 58.8 ms | 58.9 ms | +0.1% | [+0.0%, +0.2%] | - | ~ |  |
| `Profiles/nozzle-turned/firstHit/double/host` | 25.0 ms | 25.0 ms | -0.1% | [-1.0%, +0.8%] | - | ~ |  |
| `Profiles/nozzle-extruded/signedDistance/double/host` | 59.9 ms | 59.9 ms | +0.0% | [-0.1%, +0.2%] | - | ~ |  |
| `Profiles/nozzle-extruded/firstHit/double/host` | 21.3 ms | 21.4 ms | +0.2% | [-0.9%, +1.3%] | - | ~ |  |
| `QueryOrder/random/mortonOrder/float/host` | 60.8 ms | 60.9 ms | +0.3% | [-0.1%, +0.6%] | - | ~ |  |
| `QueryOrder/armadillo/distance-arrived/float/host` | 222 ms | 222 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `QueryOrder/armadillo/distance-ordered/float/host` | 159 ms | 160 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ | arrived/ordered 1.39x |
| `QueryOrder/random/mortonOrder/double/host` | 62.2 ms | 62.2 ms | -0.1% | [-0.1%, -0.0%] | - | ~ |  |
| `QueryOrder/armadillo/distance-arrived/double/host` | 260 ms | 263 ms | +1.2% | [+0.5%, +1.8%] | +0.0% | ~ |  |
| `QueryOrder/armadillo/distance-ordered/double/host` | 170 ms | 170 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ | arrived/ordered 1.55x |
| `Ray/mesh/firstHit/float/host` | 49.3 ms | 42.8 ms | -13.1% | [-23.1%, -0.2%] | +0.0% | faster | hand/api 1.01x (was 0.88x) |
| `Ray/mesh/firstHit-handrolled/float/host` | 43.2 ms | 43.4 ms | +0.5% | [-0.2%, +1.2%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 36.5 ms | 36.4 ms | -0.2% | [-0.4%, -0.1%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 72.7 ms | 72.5 ms | -0.2% | [-0.3%, -0.2%] | +0.0% | ~ | triangles/polygons 0.59x (was 0.68x) |
| `Ray/mesh-polygons/intersects/float/host` | 59.7 ms | 59.8 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 5.20 ms | 5.22 ms | +0.3% | [-0.9%, +1.5%] | - | ~ | tape/fused 1.45x |
| `Ray/csg-tape/firstHit/float/host` | 7.73 ms | 7.59 ms | -1.8% | [-2.8%, -0.8%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 48.0 ms | 47.4 ms | -1.2% | [-1.9%, -0.6%] | +0.0% | ~ | hand/api 0.99x |
| `Ray/mesh/firstHit-handrolled/double/host` | 46.6 ms | 47.0 ms | +0.8% | [+0.5%, +1.1%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 40.6 ms | 40.2 ms | -0.9% | [-1.4%, -0.5%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 81.4 ms | 81.4 ms | -0.0% | [-1.1%, +1.0%] | +0.0% | ~ | triangles/polygons 0.58x |
| `Ray/mesh-polygons/intersects/double/host` | 66.9 ms | 67.0 ms | +0.1% | [-0.8%, +1.1%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.47 ms | 5.43 ms | -0.7% | [-1.3%, -0.1%] | - | ~ | tape/fused 1.45x |
| `Ray/csg-tape/firstHit/double/host` | 7.86 ms | 7.89 ms | +0.4% | [+0.3%, +0.6%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 17.6 ms | 17.6 ms | +0.2% | [-0.9%, +1.2%] | - | ~ | marched/traced 6.65x |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 118 ms | 117 ms | -0.4% | [-0.5%, -0.4%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 18.9 ms | 19.1 ms | +1.0% | [+0.3%, +1.6%] | +0.0% | ~ | marched/traced 7.78x |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 148 ms | 148 ms | +0.5% | [-0.1%, +1.1%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 32.9 ms | 32.5 ms | -1.2% | [-1.3%, -1.1%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 18.9 ms | 19.7 ms | +4.3% | [+3.1%, +5.5%] | - | minor | marched/traced 6.30x (was 6.53x) |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 123 ms | 124 ms | +0.7% | [-0.1%, +1.6%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 20.1 ms | 20.0 ms | -0.1% | [-0.6%, +0.5%] | +0.0% | ~ | marched/traced 7.77x |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 156 ms | 156 ms | -0.2% | [-1.1%, +0.8%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 34.2 ms | 33.9 ms | -0.8% | [-1.4%, -0.2%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 42.9 ms | 42.9 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 43.3 ms | 43.1 ms | -0.4% | [-0.8%, -0.0%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.76 ms | 7.68 ms | -1.1% | [-1.6%, -0.6%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.31 ms | 6.16 ms | -2.3% | [-4.2%, -0.2%] | +0.0% | ~ | hit/crossing 1.25x |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 165 ms | 167 ms | +1.2% | [+0.8%, +1.6%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 146 ms | 147 ms | +0.7% | [-0.5%, +1.8%] | +0.0% | ~ | hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 68.4 ms | 68.7 ms | +0.4% | [+0.1%, +0.8%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 56.2 ms | 56.1 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ | hit/crossing 1.22x |
| `RayCrossing/mesh/firstHit/double/host` | 47.8 ms | 47.6 ms | -0.4% | [-0.8%, +0.0%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 54.2 ms | 47.7 ms | -11.9% | [-21.1%, -0.2%] | +0.0% | faster | hit/crossing 1.00x (was 0.88x) |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.90 ms | 7.89 ms | -0.1% | [-0.8%, +0.6%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.42 ms | 6.27 ms | -2.5% | [-4.3%, -0.6%] | +0.0% | ~ | hit/crossing 1.26x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 188 ms | 187 ms | -0.4% | [-0.7%, -0.0%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 165 ms | 165 ms | +0.3% | [+0.1%, +0.4%] | +0.0% | ~ | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 76.8 ms | 76.3 ms | -0.6% | [-1.2%, -0.0%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 63.6 ms | 63.6 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ | hit/crossing 1.20x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 9.54 ms | 9.54 ms | -0.0% | [-0.5%, +0.5%] | +0.0% | ~ | marched/traced 5.40x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 51.4 ms | 51.5 ms | +0.2% | [+0.1%, +0.2%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 6.46 ms | 6.49 ms | +0.4% | [-0.4%, +1.3%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 1.75 ms | 1.76 ms | +0.4% | [+0.0%, +0.7%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.75 ms | 6.79 ms | +0.6% | [+0.0%, +1.2%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 9.68 ms | 9.65 ms | -0.2% | [-1.0%, +0.5%] | +0.0% | ~ | marched/traced 6.27x |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 61.0 ms | 60.5 ms | -0.7% | [-2.0%, +0.6%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 6.82 ms | 6.62 ms | -3.0% | [-5.5%, -0.3%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 1.86 ms | 1.89 ms | +1.4% | [-1.0%, +3.9%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/double/host` | 7.02 ms | 7.01 ms | -0.1% | [-0.4%, +0.3%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 213 ms | 215 ms | +0.8% | [+0.8%, +0.9%] | +0.0% | ~ | marched/traced 1.52x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 327 ms | 326 ms | -0.3% | [-0.6%, +0.1%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 213 ms | 214 ms | +0.4% | [+0.1%, +0.6%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 222 ms | 221 ms | -0.5% | [-1.3%, +0.3%] | +0.0% | ~ | marched/traced 1.65x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 365 ms | 365 ms | +0.1% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 219 ms | 220 ms | +0.3% | [+0.2%, +0.5%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.23 ms | 7.19 ms | -0.4% | [-1.1%, +0.3%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.9 ms | 11.9 ms | -0.0% | [-0.1%, -0.0%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 271 ms | 274 ms | +0.9% | [+0.9%, +0.9%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/host` | 12.4 ms | 12.4 ms | +0.2% | [+0.1%, +0.2%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 28.3 ms | 28.0 ms | -0.9% | [-3.3%, +1.5%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 19.9 ms | 20.3 ms | +2.1% | [+0.8%, +3.3%] | +0.0% | ~ | regions/hit 1.38x |
| `Regions/particles/region/double/host` | 7.77 ms | 7.75 ms | -0.3% | [-0.6%, +0.1%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.2 ms | 12.2 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 280 ms | 280 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 12.9 ms | 12.9 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 30.0 ms | 29.9 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 21.0 ms | 20.7 ms | -1.0% | [-1.6%, -0.5%] | +0.0% | ~ | regions/hit 1.44x |
| `Render/csg/frame/float/host` | 13.2 ms | 13.2 ms | +0.2% | [-1.2%, +1.7%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.1 ms | 13.3 ms | +1.1% | [+1.0%, +1.3%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 18.7 ms | 18.7 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.0 ms | 14.0 ms | -0.2% | [-0.5%, +0.0%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.9 ms | 13.8 ms | -0.6% | [-1.4%, +0.2%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.5 ms | 19.5 ms | -0.4% | [-0.4%, -0.3%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 66.7 ms | 67.7 ms | +1.6% | [+1.4%, +1.7%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 69.0 ms | 70.0 ms | +1.5% | [+1.2%, +1.7%] | +0.0% | ~ |  |
| `ShapeFamilies/icosahedron/signedDistance/float/host` | 16.5 ms | 16.6 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/float/host` | 12.0 ms | 12.0 ms | -0.1% | [-0.2%, +0.1%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/float/host` | 3.39 ms | 3.40 ms | +0.4% | [-0.2%, +0.9%] | - | ~ |  |
| `ShapeFamilies/hyperboloid/signedDistance/float/host` | 17.0 ms | 17.0 ms | -0.0% | [-0.1%, +0.1%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/host` | 17.2 ms | 17.4 ms | +0.7% | [-0.4%, +1.8%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/float/host` | 10.4 ms | 10.4 ms | -0.0% | [-0.2%, +0.1%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/float/host` | 10.0 ms | 10.1 ms | +0.6% | [-0.0%, +1.2%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/float/host` | 975 µs | 985 µs | +1.1% | [+0.1%, +2.1%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/float/host` | 2.02 ms | 2.03 ms | +0.3% | [-1.6%, +2.2%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/float/host` | 27.0 ms | 27.0 ms | +0.1% | [-0.3%, +0.6%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/float/host` | 5.13 ms | 5.18 ms | +0.9% | [-0.3%, +2.1%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/float/host` | 36.2 ms | 36.4 ms | +0.5% | [-0.0%, +1.0%] | - | ~ |  |
| `ShapeFamilies/icosahedron/signedDistance/double/host` | 16.9 ms | 16.9 ms | +0.1% | [-1.7%, +1.9%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/double/host` | 12.2 ms | 12.2 ms | -0.1% | [-0.4%, +0.2%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/double/host` | 3.30 ms | 3.29 ms | -0.2% | [-1.2%, +0.9%] | - | ~ |  |
| `ShapeFamilies/hyperboloid/signedDistance/double/host` | 27.6 ms | 27.6 ms | -0.0% | [-0.3%, +0.3%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/host` | 28.9 ms | 28.9 ms | +0.1% | [+0.0%, +0.2%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/double/host` | 12.7 ms | 12.6 ms | -0.8% | [-1.5%, -0.0%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/double/host` | 16.4 ms | 16.4 ms | -0.2% | [-0.5%, +0.1%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/double/host` | 1.15 ms | 1.16 ms | +1.0% | [-1.1%, +3.1%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/double/host` | 2.47 ms | 2.47 ms | -0.2% | [-0.9%, +0.5%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/double/host` | 33.6 ms | 33.8 ms | +0.5% | [+0.1%, +0.9%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/double/host` | 10.8 ms | 10.8 ms | -0.1% | [-1.8%, +1.6%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/double/host` | 40.5 ms | 40.4 ms | -0.3% | [-0.8%, +0.2%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/float/host` | 33.0 ms | 33.0 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/float/host` | 5.00 ms | 4.99 ms | -0.2% | [-0.7%, +0.3%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/float/host` | 4.18 ms | 4.17 ms | -0.3% | [-0.6%, +0.1%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/float/host` | 17.3 ms | 17.2 ms | -0.2% | [-2.2%, +1.8%] | - | ~ |  |
| `Shapes/tube/signedDistance/float/host` | 4.36 ms | 4.33 ms | -0.6% | [-2.2%, +1.1%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/float/host` | 4.17 ms | 4.11 ms | -1.4% | [-1.9%, -0.9%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/float/host` | 2.24 ms | 2.22 ms | -0.9% | [-2.0%, +0.3%] | - | ~ |  |
| `Shapes/cut-hollow-sphere/signedDistance/float/host` | 1.45 ms | 1.46 ms | +0.7% | [-1.4%, +2.8%] | - | ~ |  |
| `Shapes/wedge/signedDistance/float/host` | 2.09 ms | 2.08 ms | -0.5% | [-2.2%, +1.3%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/float/host` | 26.3 ms | 26.1 ms | -0.4% | [-1.4%, +0.6%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/double/host` | 46.3 ms | 46.1 ms | -0.3% | [-0.4%, -0.1%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/double/host` | 5.44 ms | 5.38 ms | -1.1% | [-2.3%, +0.1%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/double/host` | 4.49 ms | 4.48 ms | -0.1% | [-0.6%, +0.4%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/double/host` | 22.3 ms | 22.5 ms | +0.7% | [-0.1%, +1.5%] | - | ~ |  |
| `Shapes/tube/signedDistance/double/host` | 4.57 ms | 4.52 ms | -1.0% | [-1.6%, -0.4%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/double/host` | 5.27 ms | 5.32 ms | +1.1% | [-0.5%, +2.6%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/double/host` | 2.51 ms | 2.56 ms | +2.1% | [-2.7%, +7.0%] | - | ~ |  |
| `Shapes/cut-hollow-sphere/signedDistance/double/host` | 1.76 ms | 1.80 ms | +2.2% | [+0.4%, +4.0%] | - | ~ |  |
| `Shapes/wedge/signedDistance/double/host` | 2.08 ms | 2.07 ms | -0.6% | [-2.1%, +0.8%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/double/host` | 30.6 ms | 30.5 ms | -0.2% | [-0.7%, +0.4%] | - | ~ |  |
| `SphereCloudBVH/polydisperse/build/float/host` | 56.3 ms | 43.0 ms | -23.7% | [-24.1%, -23.2%] | +0.0% | faster |  |
| `SphereCloudBVH/polydisperse/rebuild/float/host` | 36.1 ms | 36.0 ms | -0.3% | [-0.4%, -0.2%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/float/host` | 91.8 ms | 91.9 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/build/double/host` | 63.0 ms | 52.3 ms | -16.9% | [-17.1%, -16.8%] | +0.0% | faster |  |
| `SphereCloudBVH/polydisperse/rebuild/double/host` | 41.4 ms | 50.1 ms | +21.0% | [-1.4%, +43.9%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/double/host` | 105 ms | 105 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 72.9 ms | 72.8 ms | -0.1% | [-0.2%, -0.0%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 291 ms | 288 ms | -1.1% | [-1.6%, -0.5%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 291 ms | 289 ms | -0.4% | [-0.9%, +0.0%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 84.0 ms | 84.0 ms | +0.0% | [-0.4%, +0.4%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 337 ms | 339 ms | +0.4% | [-0.1%, +0.9%] | +0.0% | ~ | tape/fused 1.02x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 341 ms | 344 ms | +1.1% | [+0.3%, +1.9%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/float/host` | 165 ms | 165 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/double/host` | 189 ms | 189 ms | -0.2% | [-0.7%, +0.3%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 143 ms | 143 ms | +0.2% | [+0.1%, +0.2%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 89.5 ms | 90.0 ms | +0.5% | [-0.2%, +1.2%] | +0.0% | ~ | surface/leaf 1.59x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 130 ms | 130 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 72.5 ms | 72.6 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ | surface/leaf 1.79x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 59.3 ms | 59.5 ms | +0.3% | [+0.0%, +0.6%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 31.9 ms | 31.8 ms | -0.5% | [-0.7%, -0.2%] | +0.0% | ~ | surface/hit 1.87x |
| `SurfaceParts/boxes/closestSurface/double/host` | 144 ms | 145 ms | +0.4% | [+0.3%, +0.4%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 90.9 ms | 103 ms | +13.9% | [-0.4%, +28.1%] | +0.0% | ~ | surface/leaf 1.40x (was 1.59x) |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 143 ms | 145 ms | +1.1% | [-0.6%, +2.7%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 82.9 ms | 80.2 ms | -3.2% | [-6.0%, -0.3%] | +0.0% | faster | surface/leaf 1.80x (was 1.73x) |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 66.0 ms | 65.4 ms | -0.9% | [-1.6%, -0.3%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 36.0 ms | 35.7 ms | -1.0% | [-1.9%, -0.0%] | +0.0% | ~ | surface/hit 1.83x |
| `Tape/csg/signedDistance/float/host` | 13.3 ms | 13.1 ms | -1.6% | [-2.3%, -0.9%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/float/host` | 4.59 ms | 4.55 ms | -0.8% | [-1.2%, -0.4%] | - | ~ |  |
| `Tape/smooth/signedDistance/float/host` | 25.0 ms | 24.9 ms | -0.6% | [-1.3%, +0.2%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/float/host` | 39.7 ms | 39.8 ms | +0.2% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/float/host` | 1.75 ms | 1.77 ms | +1.0% | [-1.0%, +3.0%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/float/host` | 132 µs | 124 µs | -5.6% | [-8.9%, -2.0%] | - | faster |  |
| `Tape/sphere/signedDistance-x16/float/host` | 29.9 ms | 29.8 ms | -0.3% | [-0.4%, -0.1%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/float/host` | 5.64 ms | 5.67 ms | +0.5% | [-0.3%, +1.3%] | - | ~ |  |
| `Tape/chain16/signedDistance/float/host` | 16.2 ms | 16.4 ms | +1.0% | [+0.9%, +1.1%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/float/host` | 4.65 ms | 4.66 ms | +0.1% | [-0.7%, +0.9%] | - | ~ |  |
| `Tape/csg/signedDistance/double/host` | 13.1 ms | 13.0 ms | -1.0% | [-1.5%, -0.4%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/double/host` | 4.60 ms | 4.62 ms | +0.4% | [-1.2%, +2.1%] | - | ~ |  |
| `Tape/smooth/signedDistance/double/host` | 26.5 ms | 26.2 ms | -1.2% | [-1.9%, -0.5%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/double/host` | 41.3 ms | 41.3 ms | +0.1% | [-0.4%, +0.7%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/double/host` | 1.75 ms | 1.75 ms | -0.2% | [-2.7%, +2.3%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/double/host` | 288 µs | 278 µs | -3.2% | [-6.7%, +0.6%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/double/host` | 29.7 ms | 29.6 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/double/host` | 7.80 ms | 7.72 ms | -1.0% | [-1.1%, -0.9%] | - | ~ |  |
| `Tape/chain16/signedDistance/double/host` | 16.3 ms | 16.3 ms | +0.4% | [-0.1%, +1.0%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/double/host` | 7.75 ms | 7.78 ms | +0.4% | [-0.3%, +1.0%] | - | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/host` | 41.7 ms | 41.9 ms | +0.6% | [+0.1%, +1.0%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/host` | 200 ms | 201 ms | +0.5% | [+0.2%, +0.8%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/host` | 42.4 ms | 42.3 ms | -0.3% | [-1.3%, +0.7%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/host` | 215 ms | 213 ms | -0.7% | [-0.8%, -0.6%] | +0.0% | ~ |  |
| `Weld/particles/region/float/host` | 7.76 ms | 7.78 ms | +0.3% | [+0.0%, +0.5%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.1 ms | 12.1 ms | -0.1% | [-0.2%, -0.0%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 417 µs | 421 µs | +0.8% | [-0.7%, +2.3%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/float/host` | 918 µs | 918 µs | -0.0% | [-0.8%, +0.7%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.89 ms | 3.86 ms | -0.9% | [-2.0%, +0.2%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.24 ms | 8.26 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.1 ms | 13.8 ms | +5.1% | [+4.9%, +5.3%] | +0.0% | minor |  |
| `Weld/blocks/region/double/host` | 424 µs | 428 µs | +0.9% | [+0.4%, +1.3%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 965 µs | 956 µs | -1.0% | [-2.6%, +0.8%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.10 ms | 4.11 ms | +0.3% | [-0.9%, +1.5%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/host` | 5.85 ms | 5.87 ms | +0.3% | [-0.7%, +1.4%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/host` | 2.06 ms | 2.15 ms | +4.3% | [-0.0%, +8.6%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/host` | 3.90 ms | 3.94 ms | +1.0% | [+0.4%, +1.7%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/host` | 1.31 ms | 1.34 ms | +2.1% | [+1.3%, +2.9%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/float/host` | 7.60 ms | 7.65 ms | +0.7% | [+0.5%, +0.8%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/host` | 5.98 ms | 5.97 ms | -0.1% | [-1.1%, +1.0%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/host` | 2.20 ms | 2.20 ms | -0.0% | [-0.8%, +0.7%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/host` | 4.16 ms | 4.13 ms | -0.6% | [-2.0%, +0.8%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/host` | 1.37 ms | 1.37 ms | -0.0% | [-0.2%, +0.2%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/double/host` | 8.88 ms | 8.93 ms | +0.6% | [-0.4%, +1.5%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 992.2 s → 994.4 s (+0.2%), the largest peak 1672 MB → 1670 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.7 s | 9.7 s | +0.4% | 643 MB | 643 MB | +0.1% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | +1.0% | 567 MB | 567 MB | +0.1% | ~ |
| `BVHUnion` | 19.3 s | 19.5 s | +0.9% | 978 MB | 981 MB | +0.3% | ~ |
| `BVHUnionMixed` | 7.8 s | 7.9 s | +0.8% | 600 MB | 601 MB | +0.2% | ~ |
| `ClosestPrimitive` | 38.7 s | 38.8 s | +0.3% | 1519 MB | 1519 MB | -0.0% | ~ |
| `ClosestSurface` | 32.4 s | 32.3 s | -0.4% | 1328 MB | 1329 MB | +0.1% | ~ |
| `ConnectedComponents` | 17.9 s | 18.1 s | +1.1% | 966 MB | 971 MB | +0.5% | ~ |
| `Domain` | 20.8 s | 20.8 s | -0.3% | 1116 MB | 1116 MB | +0.0% | ~ |
| `DomainObject` | 18.4 s | 18.7 s | +1.6% | 1011 MB | 1016 MB | +0.4% | ~ |
| `EBGrid` | 14.6 s | 14.6 s | +0.2% | 832 MB | 832 MB | -0.0% | ~ |
| `Fused` | 27.6 s | 27.3 s | -1.1% | 1341 MB | 1342 MB | +0.1% | ~ |
| `LaunchTuning` | 43.8 s | 43.2 s | -1.4% | 1336 MB | 1338 MB | +0.2% | ~ |
| `Mesh` | 15.9 s | 16.1 s | +1.1% | 835 MB | 835 MB | -0.0% | ~ |
| `MeshBuild` | 8.7 s | 8.9 s | +3.3% | 585 MB | 585 MB | +0.0% | ~ |
| `MeshCSG` | 45.3 s | 46.0 s | +1.7% | 1397 MB | 1399 MB | +0.1% | ~ |
| `MeshClosestPoint` | 14.3 s | 14.7 s | +2.6% | 833 MB | 834 MB | +0.1% | ~ |
| `MeshIngest` | 7.3 s | 7.2 s | -2.1% | 587 MB | 587 MB | -0.1% | ~ |
| `MeshReconcile` | 7.2 s | 7.1 s | -1.5% | 590 MB | 590 MB | +0.1% | ~ |
| `MeshTape` | 47.3 s | 48.6 s | +2.6% | 1428 MB | 1429 MB | +0.1% | ~ |
| `PointCloud` | 7.5 s | 7.5 s | +0.2% | 586 MB | 587 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 4.0 s | +2.8% | 497 MB | 499 MB | +0.4% | ~ |
| `PointCloudHashGridBuild` | 3.5 s | 3.4 s | -2.1% | 474 MB | 475 MB | +0.1% | ~ |
| `Profiles` | 4.8 s | 4.8 s | -0.3% | 558 MB | 558 MB | +0.0% | ~ |
| `QueryOrder` | 11.7 s | 11.6 s | -1.0% | 762 MB | 766 MB | +0.5% | ~ |
| `Ray` | 42.3 s | 42.3 s | -0.0% | 1369 MB | 1369 MB | +0.0% | ~ |
| `RayCSG` | 38.4 s | 37.9 s | -1.5% | 1269 MB | 1258 MB | -0.9% | ~ |
| `RayCrossing` | 53.6 s | 53.2 s | -0.8% | 1651 MB | 1651 MB | +0.0% | ~ |
| `RayParticles` | 56.2 s | 56.2 s | +0.1% | 1625 MB | 1624 MB | -0.0% | ~ |
| `RayShell` | 44.8 s | 44.4 s | -0.9% | 1320 MB | 1320 MB | +0.0% | ~ |
| `Regions` | 35.2 s | 35.2 s | +0.2% | 1286 MB | 1286 MB | +0.0% | ~ |
| `Render` | 42.7 s | 42.7 s | +0.1% | 1320 MB | 1320 MB | -0.0% | ~ |
| `RenderSection` | 35.0 s | 34.9 s | -0.2% | 1286 MB | 1286 MB | +0.0% | ~ |
| `ShapeFamilies` | 8.8 s | 8.6 s | -2.0% | 585 MB | 585 MB | +0.0% | ~ |
| `Shapes` | 9.6 s | 9.5 s | -0.3% | 601 MB | 601 MB | +0.0% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.0 s | -0.6% | 582 MB | 584 MB | +0.3% | ~ |
| `SphereCloudRays` | 33.0 s | 33.6 s | +1.8% | 1293 MB | 1294 MB | +0.1% | ~ |
| `SphereContacts` | 4.5 s | 4.5 s | -0.1% | 516 MB | 550 MB | +6.5% | ~ |
| `SurfaceParts` | 48.7 s | 48.9 s | +0.4% | 1672 MB | 1670 MB | -0.1% | ~ |
| `Tape` | 20.0 s | 20.0 s | -0.3% | 1074 MB | 1076 MB | +0.3% | ~ |
| `TapeBVHUnion` | 18.0 s | 18.1 s | +0.9% | 946 MB | 947 MB | +0.0% | ~ |
| `Weld` | 32.6 s | 32.9 s | +0.9% | 1289 MB | 1289 MB | -0.0% | ~ |
| `WeldedUnion` | 31.3 s | 31.5 s | +0.6% | 1292 MB | 1293 MB | +0.1% | ~ |
| **all, in both** | 992.2 s | 994.4 s | +0.2% | 1672 MB | 1670 MB | -0.1% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (8 cases): BVH/mesh-boxes/ray-nearest/double/host, MeshSDF/build/float/host, MeshCSG/smooth-fused/firstHit/float/host, MeshTape/view/firstHit/float/host, MeshTape/mesh/firstHit/double/host, PointCloudBVH/sphere/all8nn/float/host, RayCSG/scene-fused/firstHit/double/host, Weld/particles/regionDistances/double/host

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 8fb15df5
base-fingerprint: b80ead587d0bfcca9acac85d00b512b47cc29c26
head: cdd4433a
head-fingerprint: 53a12547d4486d6bbf6e4e05e299ca1f89457555
cases: 474
rounds: 2
reps: 3
date: 2026-12-25
-->

## Device comparison (CUDA): green

**Accepted:** -

`cdd4433a` against `8fb15df5` (8fb15df5), 2026-12-25.

**VERDICT: no regression (0 major, 0 minor across 474 cases)**

Performance comparison: 0 major, 0 minor, 12 faster, 0 differ, 0 lost, 474 cases

- base: 8fb15df5 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: cdd4433a (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `BVH/mesh-boxes/ray-nearest-morton/float/hostdevice` | 1.47 ms | 1.46 ms | -0.7% | [-1.9%, +0.5%] | - | ~ | device 12.3x faster than the host |
| `BVH/mesh-boxes/ray-nearest-random/float/hostdevice` | 3.27 ms | 3.27 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 8.3x faster than the host |
| `BVH/mesh-boxes/ray-any-morton/float/hostdevice` | 910 µs | 905 µs | -0.6% | [-2.0%, +0.9%] | - | ~ | device 11.0x faster than the host |
| `BVH/mesh-boxes/ray-any-random/float/hostdevice` | 2.06 ms | 2.05 ms | -0.5% | [-1.6%, +0.6%] | - | ~ | device 6.7x faster than the host |
| `BVH/mesh-boxes/point-nearest-morton/float/hostdevice` | 6.10 ms | 6.20 ms | +1.5% | [+0.5%, +2.6%] | - | ~ | device 7.2x faster than the host |
| `BVH/mesh-boxes/point-nearest-random/float/hostdevice` | 11.9 ms | 11.9 ms | -0.3% | [-2.6%, +2.2%] | - | ~ | device 5.3x faster than the host |
| `BVH/mesh-boxes/ray-nearest-morton/double/hostdevice` | 26.5 ms | 26.5 ms | -0.0% | [-0.5%, +0.4%] | - | ~ | device 0.6x faster than the host |
| `BVH/mesh-boxes/ray-nearest-random/double/hostdevice` | 45.5 ms | 45.3 ms | -0.4% | [-0.8%, -0.0%] | - | ~ | device 0.6x faster than the host |
| `BVH/mesh-boxes/ray-any-morton/double/hostdevice` | 16.3 ms | 16.5 ms | +1.1% | [+0.5%, +1.8%] | - | ~ | device 0.6x faster than the host |
| `BVH/mesh-boxes/ray-any-random/double/hostdevice` | 37.8 ms | 38.0 ms | +0.4% | [-0.0%, +0.9%] | - | ~ | device 0.4x faster than the host |
| `BVH/mesh-boxes/point-nearest-morton/double/hostdevice` | 61.4 ms | 61.2 ms | -0.2% | [-1.4%, +1.0%] | - | ~ | device 0.8x faster than the host |
| `BVH/mesh-boxes/point-nearest-random/double/hostdevice` | 110 ms | 109 ms | -1.7% | [-2.4%, +2.4%] | - | ~ | device 0.6x faster than the host |
| `BVHRefit/uniform/refit/float/hostdevice` | 7.19 ms | 7.01 ms | -2.5% | [-3.9%, -1.0%] | +0.0% | ~ | device 5.7x faster than the host (was 6.7x) |
| `BVHRefit/uniform/refit/double/hostdevice` | 8.95 ms | 8.68 ms | -3.1% | [-4.5%, -1.7%] | +0.0% | faster | device 9.4x faster than the host |
| `BVHUnion/spheres/query-morton/float/hostdevice` | 387 µs | 390 µs | +0.7% | [-1.1%, +2.5%] | - | ~ | device 15.1x faster than the host |
| `BVHUnion/spheres/query-random/float/hostdevice` | 845 µs | 844 µs | -0.1% | [-0.4%, +0.2%] | - | ~ | device 10.0x faster than the host |
| `BVHUnion/spheres/query-morton/double/hostdevice` | 4.54 ms | 4.52 ms | -0.5% | [-0.9%, -0.2%] | - | ~ | device 1.3x faster than the host |
| `BVHUnion/spheres/query-random/double/hostdevice` | 4.68 ms | 4.66 ms | -0.5% | [-1.1%, +0.1%] | - | ~ | device 1.9x faster than the host |
| `BVHUnion/capsules-diagonal/query-morton/float/hostdevice` | 581 µs | 583 µs | +0.4% | [+0.1%, +0.6%] | - | ~ | device 13.0x faster than the host |
| `BVHUnion/capsules-diagonal/query-random/float/hostdevice` | 1.38 ms | 1.38 ms | -0.3% | [-0.5%, -0.0%] | - | ~ | device 8.2x faster than the host |
| `BVHUnion/capsules-diagonal/query-morton/double/hostdevice` | 6.77 ms | 6.77 ms | +0.0% | [-0.5%, +0.5%] | - | ~ | device 1.1x faster than the host |
| `BVHUnion/capsules-diagonal/query-random/double/hostdevice` | 7.04 ms | 7.03 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 1.7x faster than the host |
| `BVHUnion/cylinders-random/query-morton/float/hostdevice` | 897 µs | 900 µs | +0.3% | [+0.1%, +0.5%] | - | ~ | device 14.4x faster than the host |
| `BVHUnion/cylinders-random/query-random/float/hostdevice` | 2.23 ms | 2.23 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 7.9x faster than the host |
| `BVHUnion/cylinders-random/query-morton/double/hostdevice` | 9.46 ms | 9.47 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `BVHUnion/cylinders-random/query-random/double/hostdevice` | 10.1 ms | 10.1 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 1.8x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-morton/float/hostdevice` | 844 µs | 844 µs | +0.0% | [-0.7%, +0.8%] | - | ~ | device 13.5x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/float/hostdevice` | 2.06 ms | 2.06 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 7.9x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-morton/double/hostdevice` | 9.09 ms | 9.12 ms | +0.4% | [+0.1%, +0.8%] | - | ~ | device 1.3x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/double/hostdevice` | 9.83 ms | 9.82 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 1.7x faster than the host |
| `ClosestPrimitive/csg/closestPrimitive/float/hostdevice` | 346 µs | 345 µs | -0.3% | [-0.7%, +0.1%] | - | ~ | device 10.6x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/float/hostdevice` | 1.51 ms | 1.51 ms | -0.2% | [-0.3%, -0.0%] | - | ~ | device 5.2x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/hostdevice` | 51.3 ms | 51.3 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 3.8x faster than the host |
| `ClosestPrimitive/csg/closestPrimitive/double/hostdevice` | 1.31 ms | 1.31 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.9x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/double/hostdevice` | 5.45 ms | 5.45 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.5x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/hostdevice` | 499 ms | 498 ms | -0.2% | [-0.4%, -0.0%] | - | ~ | device 0.4x faster than the host |
| `ClosestSurface/cloud/closestSurface/float/hostdevice` | 19.9 ms | 19.9 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 3.5x faster than the host |
| `ClosestSurface/cloud/closestLeaf/float/hostdevice` | 8.34 ms | 8.34 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 4.8x faster than the host; surface/leaf 2.39x |
| `ClosestSurface/union/closestSurface/float/hostdevice` | 15.6 ms | 15.6 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 8.2x faster than the host |
| `ClosestSurface/union/closestLeaf/float/hostdevice` | 6.19 ms | 6.19 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 10.0x faster than the host; surface/leaf 2.52x |
| `ClosestSurface/cloud/closestSurface/double/hostdevice` | 145 ms | 149 ms | +2.7% | [+1.7%, +3.7%] | - | ~ | device 0.5x faster than the host |
| `ClosestSurface/cloud/closestLeaf/double/hostdevice` | 60.0 ms | 60.1 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 0.7x faster than the host; surface/leaf 2.47x |
| `ClosestSurface/union/closestSurface/double/hostdevice` | 71.9 ms | 71.9 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.7x faster than the host |
| `ClosestSurface/union/closestLeaf/double/hostdevice` | 28.0 ms | 28.0 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 2.3x faster than the host; surface/leaf 2.57x |
| `Domain/particles/labels/float/hostdevice` | 4.07 ms | 4.06 ms | -0.2% | [-0.4%, -0.1%] | - | ~ | device 3.4x faster than the host |
| `Domain/particles/labelAt/float/hostdevice` | 2.74 ms | 2.75 ms | +0.4% | [+0.2%, +0.7%] | - | ~ | device 2.6x faster than the host |
| `Domain/particles/surfaceGroups/float/hostdevice` | 113 µs | 113 µs | -0.2% | [-1.7%, +1.4%] | - | ~ | device 13.2x faster than the host |
| `Domain/particles/labels/double/hostdevice` | 7.03 ms | 7.00 ms | -0.4% | [-2.5%, +1.7%] | - | ~ | device 2.0x faster than the host |
| `Domain/particles/labelAt/double/hostdevice` | 3.41 ms | 3.40 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 2.1x faster than the host |
| `Domain/particles/surfaceGroups/double/hostdevice` | 114 µs | 113 µs | -1.2% | [-2.0%, -0.4%] | - | ~ | device 12.9x faster than the host |
| `DomainObject/partsWhole/labels/float/hostdevice` | 12.3 ms | 12.3 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 3.5x faster than the host |
| `DomainObject/partsWhole/labelAt/float/hostdevice` | 8.86 ms | 8.89 ms | +0.3% | [-0.0%, +0.6%] | - | ~ | device 2.6x faster than the host |
| `DomainObject/partsOwn/labels/float/hostdevice` | 274 µs | 274 µs | -0.1% | [-0.8%, +0.5%] | - | ~ | device 2.4x faster than the host; whole/own 44.95x |
| `DomainObject/partsOwn/labelAt/float/hostdevice` | 168 µs | 169 µs | +0.4% | [-0.0%, +0.9%] | - | ~ | device 2.1x faster than the host (was 2.3x); whole/own 52.62x |
| `DomainObject/partsWhole/labels/double/hostdevice` | 19.0 ms | 19.1 ms | +0.4% | [+0.1%, +0.6%] | - | ~ | device 2.4x faster than the host |
| `DomainObject/partsWhole/labelAt/double/hostdevice` | 11.0 ms | 11.1 ms | +0.5% | [+0.3%, +0.7%] | - | ~ | device 2.1x faster than the host |
| `DomainObject/partsOwn/labels/double/hostdevice` | 387 µs | 386 µs | -0.4% | [-1.4%, +0.7%] | - | ~ | device 1.7x faster than the host (was 1.7x); whole/own 49.45x |
| `DomainObject/partsOwn/labelAt/double/hostdevice` | 229 µs | 230 µs | +0.1% | [-0.4%, +0.6%] | - | ~ | device 1.6x faster than the host; whole/own 48.15x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/hostdevice` | 8.04 ms | 8.03 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ | device 12.9x faster than the host |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/hostdevice` | 7.54 ms | 7.47 ms | -0.9% | [-1.3%, -0.6%] | +0.0% | ~ | device 12.9x faster than the host; grid/morton 1.07x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/hostdevice` | 12.3 ms | 12.4 ms | +0.6% | [-0.5%, +1.8%] | +0.0% | ~ | device 10.7x faster than the host (was 10.3x); grid/shuffled 0.65x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/hostdevice` | 211 ms | 211 ms | -0.3% | [-1.8%, +1.3%] | +0.0% | ~ | device 0.5x faster than the host (was 0.6x) |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/hostdevice` | 154 ms | 149 ms | -3.3% | [-4.6%, -2.0%] | +0.0% | faster | device 0.7x faster than the host (was 0.6x); grid/morton 1.42x (was 1.38x) |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/hostdevice` | 267 ms | 265 ms | -0.5% | [-1.7%, +0.6%] | +0.0% | ~ | device 0.5x faster than the host; grid/shuffled 0.79x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/hostdevice` | 27.1 ms | 27.2 ms | +0.5% | [+0.2%, +0.8%] | +0.0% | ~ | device 4.0x faster than the host |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/hostdevice` | 29.1 ms | 29.0 ms | -0.3% | [-1.0%, +0.5%] | +0.0% | ~ | device 3.4x faster than the host; grid/morton 0.94x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/hostdevice` | 61.4 ms | 61.3 ms | -0.2% | [-0.3%, -0.2%] | +0.0% | ~ | device 2.9x faster than the host (was 2.5x); grid/shuffled 0.44x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/hostdevice` | 205 ms | 207 ms | +1.1% | [+0.4%, +1.8%] | +0.0% | ~ | device 0.5x faster than the host |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/hostdevice` | 157 ms | 158 ms | +0.7% | [-0.8%, +3.6%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.31x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/hostdevice` | 251 ms | 252 ms | +0.5% | [-0.3%, +1.2%] | +0.0% | ~ | device 0.6x faster than the host; grid/shuffled 0.82x |
| `Fused/csg/signedDistance/float/hostdevice` | 48.2 µs | 48.0 µs | -0.4% | [-0.4%, -0.3%] | - | ~ | device 23.1x faster than the host (was 24.1x); tape/fused 4.80x |
| `Fused/smooth/signedDistance/float/hostdevice` | 49.8 µs | 49.8 µs | -0.1% | [-0.5%, +0.3%] | - | ~ | device 43.4x faster than the host; tape/fused 7.68x |
| `Fused/chain16/signedDistance/float/hostdevice` | 47.9 µs | 47.9 µs | -0.0% | [-0.5%, +0.5%] | - | ~ | device 9.4x faster than the host; tape/fused 10.66x |
| `Fused/drilled-mesh/signedDistance/float/hostdevice` | 12.4 ms | 12.4 ms | +0.5% | [-1.1%, +2.1%] | - | ~ | device 9.4x faster than the host; tape/fused 2.51x |
| `Fused/drilled-mesh-tape/signedDistance/float/hostdevice` | 31.2 ms | 31.2 ms | -0.1% | [-0.1%, +0.0%] | - | ~ | device 4.2x faster than the host (was 3.8x) |
| `Fused/csg/signedDistance/double/hostdevice` | 810 µs | 810 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.5x faster than the host; tape/fused 1.06x |
| `Fused/smooth/signedDistance/double/hostdevice` | 1.55 ms | 1.55 ms | -0.0% | [-0.0%, -0.0%] | - | ~ | device 1.6x faster than the host; tape/fused 1.12x |
| `Fused/chain16/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 0.5x faster than the host (was 0.6x); tape/fused 1.01x |
| `Fused/drilled-mesh/signedDistance/double/hostdevice` | 262 ms | 260 ms | -0.8% | [-3.4%, +1.8%] | - | ~ | device 0.5x faster than the host; tape/fused 1.07x |
| `Fused/drilled-mesh-tape/signedDistance/double/hostdevice` | 280 ms | 279 ms | -0.5% | [-3.7%, +2.7%] | - | ~ | device 0.4x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 6.11 ms | 6.01 ms | -1.6% | [-3.9%, +0.8%] | +0.0% | ~ | device 14.7x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 6.09 ms | 6.05 ms | -0.6% | [-3.5%, +2.2%] | +0.0% | ~ | device 14.6x faster than the host (was 16.0x); default/this 0.99x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 6.05 ms | 6.08 ms | +0.5% | [-1.1%, +2.1%] | +0.0% | ~ | device 14.6x faster than the host (was 16.1x); default/this 0.99x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 6.14 ms | 6.14 ms | +0.1% | [-0.4%, +0.6%] | +0.0% | ~ | device 18.0x faster than the host (was 16.0x); default/this 0.98x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 733 µs | 731 µs | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ | device 3.4x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.83 ms | 1.82 ms | -0.2% | [-0.2%, -0.1%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.40x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.09 ms | 1.09 ms | -0.0% | [-0.5%, +0.5%] | +0.0% | ~ | device 2.3x faster than the host; default/this 0.67x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 857 µs | 857 µs | +0.0% | [-1.0%, +1.0%] | +0.0% | ~ | device 3.0x faster than the host; default/this 0.85x |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 726 µs | 724 µs | -0.4% | [-1.0%, +0.3%] | +0.0% | ~ | device 12.4x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 818 µs | 817 µs | -0.1% | [-1.4%, +1.2%] | +0.0% | ~ | device 10.9x faster than the host; default/this 0.89x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 726 µs | 729 µs | +0.3% | [-0.7%, +1.4%] | +0.0% | ~ | device 12.2x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 725 µs | 720 µs | -0.7% | [-0.9%, -0.4%] | +0.0% | ~ | device 12.1x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 148 ms | 149 ms | +0.4% | [-1.0%, +1.9%] | +0.0% | ~ | device 0.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 145 ms | 146 ms | +0.8% | [-1.0%, +2.6%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.02x |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 148 ms | 148 ms | +0.3% | [-1.5%, +2.1%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 147 ms | 148 ms | +0.5% | [-0.3%, +1.2%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.01x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.40 ms | 1.41 ms | +0.3% | [-0.0%, +0.6%] | +0.0% | ~ | device 1.9x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 2.84 ms | 2.81 ms | -1.2% | [-1.4%, -1.0%] | +0.0% | ~ | device 0.9x faster than the host; default/this 0.50x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.96 ms | 1.96 ms | +0.2% | [-0.1%, +0.4%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.72x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.59 ms | 1.60 ms | +0.5% | [+0.2%, +0.9%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.88x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.23 ms | 7.24 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ | device 1.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.26 ms | 7.29 ms | +0.4% | [-0.2%, +1.0%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.27 ms | 7.23 ms | -0.5% | [-0.9%, -0.0%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.30 ms | 7.29 ms | -0.2% | [-0.7%, +0.2%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `TriMeshSDF/w4/query-morton/float/hostdevice` | 6.25 ms | 6.18 ms | -1.1% | [-1.6%, -0.7%] | - | ~ | device 15.2x faster than the host |
| `TriMeshSDF/w4/query-random/float/hostdevice` | 11.9 ms | 11.9 ms | +0.0% | [-0.4%, +0.4%] | - | ~ | device 10.0x faster than the host |
| `TriMeshSDF/w4/query-morton/double/hostdevice` | 151 ms | 152 ms | +1.0% | [+1.0%, +1.1%] | - | ~ | device 0.6x faster than the host |
| `TriMeshSDF/w4/query-random/double/hostdevice` | 259 ms | 262 ms | +1.1% | [-0.6%, +2.8%] | - | ~ | device 0.5x faster than the host |
| `MeshSDF/query-morton/float/hostdevice` | 24.4 ms | 24.6 ms | +0.9% | [+0.4%, +1.5%] | - | ~ | device 4.1x faster than the host |
| `MeshSDF/query-random/float/hostdevice` | 58.7 ms | 58.8 ms | +0.2% | [-0.0%, +0.5%] | - | ~ | device 2.5x faster than the host |
| `MeshSDF/query-morton/double/hostdevice` | 156 ms | 158 ms | +1.6% | [+0.4%, +2.7%] | - | ~ | device 0.7x faster than the host (was 0.6x) |
| `MeshSDF/query-random/double/hostdevice` | 243 ms | 244 ms | +0.6% | [-0.7%, +2.0%] | - | ~ | device 0.6x faster than the host |
| `MeshBuild/armadillo/build-morton/float/hostdevice` | 4.97 ms | 3.83 ms | -22.8% | [-23.0%, -22.6%] | +0.0% | faster | device 2.2x faster than the host (was 2.5x) |
| `MeshBuild/armadillo/query-morton-morton/float/hostdevice` | 8.72 ms | 8.58 ms | -1.6% | [-3.1%, -0.0%] | - | ~ | device 14.6x faster than the host |
| `MeshBuild/armadillo/query-morton-random/float/hostdevice` | 16.9 ms | 17.0 ms | +0.5% | [-1.2%, +2.2%] | - | ~ | device 10.3x faster than the host |
| `MeshBuild/armadillo/build-morton/double/hostdevice` | 7.22 ms | 4.99 ms | -30.9% | [-31.1%, -30.7%] | +0.0% | faster | device 2.6x faster than the host (was 3.2x) |
| `MeshBuild/armadillo/query-morton-morton/double/hostdevice` | 200 ms | 201 ms | +0.5% | [-0.6%, +1.6%] | - | ~ | device 0.6x faster than the host |
| `MeshBuild/armadillo/query-morton-random/double/hostdevice` | 330 ms | 329 ms | -0.1% | [-1.4%, +1.1%] | - | ~ | device 0.5x faster than the host |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.05 ms | 2.05 ms | -0.1% | [-1.0%, +0.9%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.46 ms | 3.45 ms | -0.5% | [-0.8%, -0.2%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.03 ms | 6.07 ms | +0.6% | [+0.3%, +1.0%] | - | ~ | device 3.9x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 62.9 ms | 63.7 ms | +1.3% | [-0.8%, +3.3%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 94.4 ms | 94.3 ms | -0.2% | [-1.0%, +0.6%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 239 ms | 239 ms | -0.0% | [-1.0%, +0.9%] | - | ~ | device 3.6x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 18.2 ms | 18.1 ms | -0.6% | [-0.7%, -0.5%] | - | ~ | device 2.7x faster than the host; tape/fused 3.51x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 20.3 ms | 20.3 ms | +0.3% | [+0.2%, +0.5%] | - | ~ | device 2.9x faster than the host (was 2.8x); tape/fused 4.64x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 50.3 ms | 49.5 ms | -1.6% | [-2.1%, -1.0%] | - | ~ | device 5.1x faster than the host; tape/fused 4.82x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 20.7 ms | 20.7 ms | -0.1% | [-2.6%, +2.4%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 38.7 ms | 37.8 ms | -2.2% | [-2.8%, -1.6%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 41.6 ms | 41.2 ms | -1.1% | [-3.0%, +0.9%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 522 ms | 512 ms | -1.9% | [-4.2%, +0.3%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 844 ms | 859 ms | +1.8% | [+0.5%, +3.1%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.98 s | 1.94 s | -2.3% | [-4.0%, -0.6%] | - | ~ | device 0.5x faster than the host (was 0.4x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 185 ms | 175 ms | -5.5% | [-11.5%, +1.1%] | - | ~ | device 0.3x faster than the host (was 0.3x); tape/fused 2.92x (was 2.82x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 284 ms | 286 ms | +0.6% | [-1.4%, +2.7%] | - | ~ | device 0.2x faster than the host; tape/fused 3.00x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 490 ms | 489 ms | -0.3% | [-5.3%, +4.9%] | - | ~ | device 0.5x faster than the host; tape/fused 3.96x |
| `MeshClosestPoint/tri/closestPoint/float/hostdevice` | 12.2 ms | 12.1 ms | -0.2% | [-1.9%, +1.5%] | - | ~ | device 9.8x faster than the host |
| `MeshClosestPoint/mesh/closestPoint/float/hostdevice` | 59.3 ms | 59.4 ms | +0.2% | [+0.2%, +0.3%] | - | ~ | device 2.5x faster than the host |
| `MeshClosestPoint/tri/closestPoint/double/hostdevice` | 263 ms | 257 ms | -2.2% | [-2.7%, -1.7%] | - | ~ | device 0.5x faster than the host (was 0.5x) |
| `MeshClosestPoint/mesh/closestPoint/double/hostdevice` | 239 ms | 240 ms | +0.1% | [-0.7%, +0.9%] | - | ~ | device 0.7x faster than the host |
| `MeshReconcile/armadillo/reconcile-scheduled/float/hostdevice` | 2.66 ms | 2.66 ms | +0.1% | [+0.1%, +0.2%] | +0.0% | ~ | device 15.4x faster than the host |
| `MeshReconcile/armadillo/reconcile-scheduled/double/hostdevice` | 5.32 ms | 5.32 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | device 10.3x faster than the host |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.27 ms | 1.27 ms | +0.2% | [-0.4%, +0.8%] | - | ~ | device 8.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.27 ms | 1.26 ms | -0.7% | [-0.8%, -0.6%] | - | ~ | device 8.8x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.11 ms | 2.13 ms | +0.7% | [-0.4%, +1.9%] | - | ~ | device 5.4x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.49 ms | 3.49 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 5.6x faster than the host; mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.38 ms | 2.38 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.06 ms | 4.07 ms | +0.2% | [-0.7%, +1.1%] | - | ~ | device 3.7x faster than the host; mesh/tape 0.52x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.73 ms | 3.73 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 5.3x faster than the host; mesh/view 0.34x |
| `MeshTape/view/frame/float/hostdevice` | 5.32 ms | 5.35 ms | +0.7% | [+0.2%, +1.2%] | - | ~ | device 3.1x faster than the host; mesh/view 0.40x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 28.0 ms | 27.9 ms | -0.5% | [-0.8%, -0.3%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 28.0 ms | 28.0 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.5 ms | 24.2 ms | -1.1% | [-3.1%, +0.9%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.1 ms | 40.2 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.69x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.3 ms | 28.2 ms | -0.4% | [-0.7%, -0.0%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 30.8 ms | 31.1 ms | +0.9% | [+0.1%, +1.7%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.6 ms | 40.3 ms | -0.8% | [-1.6%, -0.1%] | - | ~ | device 0.5x faster than the host; mesh/view 0.69x |
| `MeshTape/view/frame/double/hostdevice` | 33.7 ms | 33.8 ms | +0.2% | [-0.9%, +1.3%] | - | ~ | device 0.5x faster than the host; mesh/view 0.72x |
| `PointCloudBVH/uniform/closest-morton/float/hostdevice` | 681 µs | 678 µs | -0.5% | [-0.9%, -0.0%] | - | ~ | device 11.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/float/hostdevice` | 1.82 ms | 1.82 ms | +0.4% | [+0.1%, +0.8%] | - | ~ | device 5.7x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/float/hostdevice` | 993 µs | 994 µs | +0.1% | [-0.2%, +0.3%] | - | ~ | device 9.4x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/float/hostdevice` | 4.61 ms | 4.61 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/float/hostdevice` | 2.96 ms | 2.97 ms | +0.3% | [-0.2%, +0.8%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/uniform/closest-morton/double/hostdevice` | 7.07 ms | 7.08 ms | +0.1% | [+0.1%, +0.2%] | - | ~ | device 1.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/double/hostdevice` | 7.77 ms | 7.78 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/double/hostdevice` | 13.3 ms | 13.4 ms | +0.3% | [+0.2%, +0.3%] | - | ~ | device 0.8x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/double/hostdevice` | 20.9 ms | 20.9 ms | -0.0% | [-0.1%, -0.0%] | - | ~ | device 1.3x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/double/hostdevice` | 11.9 ms | 11.9 ms | -0.2% | [-0.7%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/float/hostdevice` | 1.47 ms | 1.46 ms | -1.1% | [-1.9%, -0.3%] | - | ~ | device 6.4x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/float/hostdevice` | 3.88 ms | 3.88 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 3.3x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/float/hostdevice` | 523 µs | 524 µs | +0.2% | [+0.1%, +0.4%] | - | ~ | device 15.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/float/hostdevice` | 4.57 ms | 4.50 ms | -1.6% | [-2.0%, -1.1%] | - | ~ | device 6.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/float/hostdevice` | 4.19 ms | 4.24 ms | +1.2% | [+0.8%, +1.5%] | - | ~ | device 5.3x faster than the host (was 5.6x) |
| `PointCloudHashGrid/uniform/closest-morton/double/hostdevice` | 8.18 ms | 8.15 ms | -0.3% | [-1.5%, +0.9%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/double/hostdevice` | 15.8 ms | 15.8 ms | +0.4% | [-0.1%, +0.8%] | - | ~ | device 0.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/double/hostdevice` | 4.01 ms | 4.02 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 2.1x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/double/hostdevice` | 17.5 ms | 17.5 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 1.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/double/hostdevice` | 15.0 ms | 14.8 ms | -1.5% | [-2.4%, -0.5%] | - | ~ | device 1.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/float/hostdevice` | 1.59 ms | 1.60 ms | +0.6% | [-0.2%, +1.4%] | - | ~ | device 10.3x faster than the host |
| `PointCloudBVH/sphere/closest-random/float/hostdevice` | 4.59 ms | 4.58 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 5.3x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/float/hostdevice` | 833 µs | 835 µs | +0.3% | [-0.0%, +0.7%] | - | ~ | device 10.2x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/float/hostdevice` | 2.86 ms | 2.86 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 6.9x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/float/hostdevice` | 4.15 ms | 4.14 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/double/hostdevice` | 16.7 ms | 16.4 ms | -1.7% | [-2.4%, -0.9%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/closest-random/double/hostdevice` | 21.1 ms | 21.0 ms | -0.3% | [-0.6%, -0.0%] | - | ~ | device 1.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/double/hostdevice` | 8.97 ms | 8.96 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/double/hostdevice` | 14.6 ms | 14.6 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/double/hostdevice` | 20.2 ms | 20.2 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/float/hostdevice` | 2.72 ms | 2.80 ms | +2.9% | [+2.2%, +3.6%] | - | ~ | device 4.5x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/float/hostdevice` | 6.72 ms | 6.74 ms | +0.4% | [+0.1%, +0.7%] | - | ~ | device 2.3x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/float/hostdevice` | 1.38 ms | 1.38 ms | -0.3% | [-0.9%, +0.3%] | - | ~ | device 6.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/float/hostdevice` | 2.72 ms | 2.74 ms | +0.7% | [+0.1%, +1.2%] | - | ~ | device 7.8x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/float/hostdevice` | 6.40 ms | 6.39 ms | -0.1% | [-0.8%, +0.5%] | - | ~ | device 3.0x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/double/hostdevice` | 33.7 ms | 33.8 ms | +0.4% | [+0.2%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/double/hostdevice` | 68.5 ms | 68.3 ms | -0.3% | [-0.4%, -0.1%] | - | ~ | device 0.2x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/double/hostdevice` | 18.4 ms | 18.5 ms | +0.5% | [-0.4%, +1.3%] | - | ~ | device 0.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/double/hostdevice` | 20.8 ms | 20.8 ms | +0.1% | [-0.8%, +0.9%] | - | ~ | device 1.0x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/double/hostdevice` | 38.4 ms | 38.6 ms | +0.6% | [-1.6%, +2.9%] | - | ~ | device 0.5x faster than the host |
| `PointCloudBVHBuild/uniform/build/float/hostdevice` | 7.89 ms | 6.27 ms | -20.6% | [-20.9%, -20.3%] | +0.0% | faster | device 5.6x faster than the host (was 5.8x) |
| `PointCloudBVHBuild/uniform/rebuild/float/hostdevice` | 4.76 ms | 4.76 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ | device 7.1x faster than the host |
| `PointCloudBVHBuild/uniform/build/double/hostdevice` | 7.94 ms | 7.33 ms | -7.8% | [-7.9%, -7.6%] | +0.0% | faster | device 5.8x faster than the host |
| `PointCloudBVHBuild/uniform/rebuild/double/hostdevice` | 5.34 ms | 5.33 ms | -0.1% | [-0.2%, -0.0%] | +0.0% | ~ | device 7.0x faster than the host |
| `PointCloudHashGridBuild/uniform/build/float/hostdevice` | 2.71 ms | 2.33 ms | -13.9% | [-14.1%, -13.6%] | +0.0% | faster | device 3.9x faster than the host (was 4.5x) |
| `PointCloudHashGridBuild/uniform/rebuild/float/hostdevice` | 1.51 ms | 1.51 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ | device 6.0x faster than the host |
| `PointCloudHashGridBuild/uniform/build/double/hostdevice` | 3.13 ms | 2.95 ms | -5.7% | [-5.8%, -5.6%] | +0.0% | faster | device 3.4x faster than the host (was 3.8x) |
| `PointCloudHashGridBuild/uniform/rebuild/double/hostdevice` | 1.97 ms | 1.97 ms | +0.2% | [-0.3%, +0.7%] | +0.0% | ~ | device 5.2x faster than the host |
| `Profiles/nozzle-turned/signedDistance/float/hostdevice` | 361 µs | 360 µs | -0.3% | [-0.4%, -0.2%] | - | ~ | device 51.3x faster than the host |
| `Profiles/nozzle-turned/firstHit/float/hostdevice` | 1.64 ms | 1.64 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 1.9x faster than the host |
| `Profiles/nozzle-extruded/signedDistance/float/hostdevice` | 419 µs | 418 µs | -0.2% | [-0.3%, +0.0%] | - | ~ | device 46.0x faster than the host |
| `Profiles/nozzle-extruded/firstHit/float/hostdevice` | 647 µs | 647 µs | -0.1% | [-0.2%, +0.0%] | - | ~ | device 5.7x faster than the host |
| `Profiles/nozzle-turned/signedDistance/double/hostdevice` | 11.7 ms | 11.7 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.7x faster than the host |
| `Profiles/nozzle-turned/firstHit/double/hostdevice` | 37.6 ms | 37.8 ms | +0.4% | [+0.3%, +0.4%] | - | ~ | device 0.1x faster than the host |
| `Profiles/nozzle-extruded/signedDistance/double/hostdevice` | 13.8 ms | 13.8 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 1.5x faster than the host |
| `Profiles/nozzle-extruded/firstHit/double/hostdevice` | 14.6 ms | 14.6 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 0.3x faster than the host |
| `QueryOrder/random/mortonOrder/float/hostdevice` | 7.23 ms | 7.23 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 8.1x faster than the host |
| `QueryOrder/armadillo/distance-arrived/float/hostdevice` | 5.74 ms | 5.76 ms | +0.3% | [-0.2%, +0.7%] | +0.0% | ~ | device 7.9x faster than the host |
| `QueryOrder/armadillo/distance-ordered/float/hostdevice` | 5.11 ms | 5.02 ms | -1.8% | [-2.3%, -1.3%] | +0.0% | ~ | device 8.0x faster than the host; arrived/ordered 1.15x |
| `QueryOrder/random/mortonOrder/double/hostdevice` | 7.91 ms | 7.93 ms | +0.2% | [+0.1%, +0.2%] | - | ~ | device 7.5x faster than the host |
| `QueryOrder/armadillo/distance-arrived/double/hostdevice` | 103 ms | 103 ms | +0.1% | [-0.9%, +1.1%] | +0.0% | ~ | device 0.5x faster than the host |
| `QueryOrder/armadillo/distance-ordered/double/hostdevice` | 73.3 ms | 72.0 ms | -1.8% | [-4.9%, +1.4%] | +0.0% | ~ | device 0.6x faster than the host; arrived/ordered 1.43x |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 656 µs | 663 µs | +1.1% | [+0.5%, +1.7%] | - | ~ | device 12.1x faster than the host; hand/api 0.92x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.27 ms | 1.28 ms | +0.6% | [-0.3%, +1.4%] | - | ~ | device 8.7x faster than the host; hand/api 0.94x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 612 µs | 613 µs | +0.2% | [-0.0%, +0.4%] | - | ~ | device 12.0x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.19 ms | 1.19 ms | +0.6% | [+0.2%, +0.9%] | - | ~ | device 8.4x faster than the host |
| `Ray/mesh/intersects-morton/float/hostdevice` | 574 µs | 572 µs | -0.4% | [-1.4%, +0.7%] | - | ~ | device 10.5x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.07 ms | 1.08 ms | +0.5% | [-0.4%, +1.5%] | - | ~ | device 7.7x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.16 ms | 1.16 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 7.5x faster than the host; triangles/polygons 0.57x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.46 ms | 2.46 ms | -0.2% | [-0.4%, -0.0%] | - | ~ | device 5.4x faster than the host; triangles/polygons 0.52x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.04 ms | 1.04 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 7.7x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.14 ms | 2.16 ms | +0.8% | [+0.2%, +1.4%] | - | ~ | device 5.7x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 593 µs | 610 µs | +2.8% | [-0.2%, +5.9%] | - | ~ | device 2.4x faster than the host (was 2.5x); tape/fused 1.20x |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 664 µs | 662 µs | -0.3% | [-0.8%, +0.1%] | - | ~ | device 2.7x faster than the host; tape/fused 1.33x |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 733 µs | 732 µs | -0.1% | [-0.4%, +0.2%] | - | ~ | device 3.4x faster than the host |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 883 µs | 883 µs | +0.0% | [-0.6%, +0.6%] | - | ~ | device 3.3x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 17.3 ms | 17.2 ms | -0.3% | [-0.9%, +0.3%] | - | ~ | device 0.5x faster than the host; hand/api 0.98x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 28.1 ms | 28.1 ms | -0.0% | [-0.6%, +0.6%] | - | ~ | device 0.4x faster than the host; hand/api 0.97x |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 16.8 ms | 16.8 ms | +0.0% | [-0.4%, +0.5%] | - | ~ | device 0.5x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 27.2 ms | 27.2 ms | -0.1% | [-0.8%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh/intersects-morton/double/hostdevice` | 14.7 ms | 14.7 ms | -0.5% | [-1.0%, +0.1%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 24.0 ms | 24.1 ms | +0.3% | [-0.2%, +0.7%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 15.2 ms | 15.1 ms | -0.6% | [-1.5%, +0.3%] | - | ~ | device 0.6x faster than the host; triangles/polygons 1.14x |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 22.4 ms | 22.5 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 0.6x faster than the host; triangles/polygons 1.25x |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 13.1 ms | 13.2 ms | +0.7% | [-0.0%, +1.5%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 20.2 ms | 20.1 ms | -0.3% | [-0.4%, -0.1%] | - | ~ | device 0.6x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.25 ms | 1.24 ms | -0.5% | [-0.7%, -0.3%] | - | ~ | device 1.3x faster than the host; tape/fused 1.13x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.37 ms | 2.37 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 0.8x faster than the host; tape/fused 1.06x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.41 ms | +0.1% | [-0.2%, +0.3%] | - | ~ | device 1.9x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.52 ms | 2.51 ms | -0.4% | [-0.7%, -0.1%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.55 ms | 2.55 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 2.5x faster than the host (was 2.8x); marched/traced 3.53x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.99 ms | 2.99 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 2.3x faster than the host (was 2.6x); marched/traced 4.65x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 9.00 ms | 8.99 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 4.9x faster than the host (was 4.2x) |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.9 ms | 13.9 ms | +0.2% | [-0.2%, +0.6%] | - | ~ | device 3.6x faster than the host (was 3.1x) |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.43 ms | 2.43 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 2.6x faster than the host; marched/traced 12.23x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 6.13 ms | 6.14 ms | +0.2% | [-0.2%, +0.6%] | - | ~ | device 1.3x faster than the host; marched/traced 9.17x |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 29.8 ms | 29.7 ms | -0.3% | [-0.3%, -0.2%] | - | ~ | device 2.3x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 56.4 ms | 56.3 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 2.1x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.78 ms | 5.78 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.6x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 9.76 ms | 9.76 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 6.20 ms | 6.21 ms | +0.2% | [-0.9%, +1.3%] | - | ~ | device 1.2x faster than the host (was 1.2x); marched/traced 25.16x (was 26.22x) |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.5 ms | 10.6 ms | +0.6% | [+0.3%, +0.9%] | - | ~ | device 0.7x faster than the host (was 0.8x); marched/traced 24.47x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 163 ms | 156 ms | -3.8% | [-5.0%, -2.6%] | - | faster | device 0.3x faster than the host (was 0.3x) |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 254 ms | 259 ms | +1.6% | [+0.8%, +2.5%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.79 ms | 4.79 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 1.4x faster than the host; marched/traced 23.48x |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.3 ms | 12.3 ms | +0.2% | [-0.0%, +0.5%] | - | ~ | device 0.7x faster than the host; marched/traced 17.29x (was 17.83x) |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 111 ms | 112 ms | +1.2% | [-1.7%, +2.5%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 219 ms | 213 ms | -2.8% | [-3.6%, -1.9%] | - | ~ | device 0.6x faster than the host (was 0.5x) |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 16.7 ms | 16.7 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 23.5 ms | 23.4 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 0.6x faster than the host |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 662 µs | 666 µs | +0.7% | [-0.5%, +1.9%] | - | ~ | device 12.2x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.27 ms | 1.28 ms | +0.6% | [+0.1%, +1.1%] | - | ~ | device 8.7x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 661 µs | 662 µs | +0.1% | [-0.4%, +0.6%] | - | ~ | device 12.2x faster than the host; hit/crossing 1.01x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.27 ms | 1.27 ms | +0.5% | [+0.2%, +0.7%] | - | ~ | device 8.7x faster than the host; hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 695 µs | 697 µs | +0.3% | [+0.1%, +0.5%] | - | ~ | device 3.7x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 881 µs | 879 µs | -0.2% | [-0.7%, +0.2%] | - | ~ | device 3.4x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 594 µs | 593 µs | -0.1% | [-0.5%, +0.3%] | - | ~ | device 3.3x faster than the host; hit/crossing 1.17x |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 617 µs | 617 µs | +0.1% | [-0.3%, +0.5%] | - | ~ | device 3.8x faster than the host; hit/crossing 1.42x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.69 ms | 4.68 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 6.9x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.2 ms | 10.2 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 4.1x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.09 ms | 4.09 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 6.9x faster than the host; hit/crossing 1.14x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 8.91 ms | 8.92 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 4.1x faster than the host; hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 58.5 ms | 57.2 ms | -2.3% | [-3.0%, -1.6%] | - | ~ | device 3.0x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 83.7 ms | 83.6 ms | -0.2% | [-1.0%, +0.6%] | - | ~ | device 2.5x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 47.6 ms | 46.9 ms | -1.5% | [-2.0%, -0.9%] | - | ~ | device 3.1x faster than the host; hit/crossing 1.22x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 62.3 ms | 62.8 ms | +0.8% | [+0.4%, +1.1%] | - | ~ | device 3.2x faster than the host (was 2.5x); hit/crossing 1.33x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 17.4 ms | 17.3 ms | -0.6% | [-0.9%, -0.4%] | - | ~ | device 0.5x faster than the host |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 27.9 ms | 27.9 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 17.3 ms | 17.3 ms | -0.2% | [-1.1%, +0.7%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.00x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 27.9 ms | 28.1 ms | +0.5% | [-0.2%, +1.1%] | - | ~ | device 0.4x faster than the host; hit/crossing 0.99x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.40 ms | 1.40 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 1.9x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.52 ms | 2.51 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 1.3x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.12 ms | 1.12 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 1.8x faster than the host; hit/crossing 1.25x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.17 ms | 1.17 ms | -0.3% | [-0.6%, +0.0%] | - | ~ | device 2.1x faster than the host; hit/crossing 2.15x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 64.0 ms | 63.8 ms | -0.3% | [-1.0%, +0.5%] | - | ~ | device 0.5x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 122 ms | 122 ms | +0.2% | [-0.0%, +0.4%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 58.1 ms | 57.9 ms | -0.3% | [-1.4%, +0.9%] | - | ~ | device 0.5x faster than the host (was 0.6x); hit/crossing 1.10x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 111 ms | 110 ms | -1.7% | [-2.0%, -1.4%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.11x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 466 ms | 479 ms | +2.7% | [-1.9%, +9.5%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 713 ms | 709 ms | -0.7% | [-1.3%, -0.0%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 393 ms | 372 ms | -5.3% | [-10.0%, -0.5%] | - | faster | device 0.4x faster than the host (was 0.4x); hit/crossing 1.29x (was 1.19x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 537 ms | 527 ms | -2.0% | [-4.0%, +0.1%] | - | ~ | device 0.3x faster than the host; hit/crossing 1.35x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.60 ms | 3.55 ms | -1.3% | [-3.3%, +0.7%] | - | ~ | device 0.9x faster than the host; marched/traced 3.39x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.78 ms | 4.78 ms | -0.1% | [-0.9%, +0.8%] | - | ~ | device 0.7x faster than the host; marched/traced 5.58x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.1 ms | 12.1 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.7 ms | 26.7 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.26 ms | 1.23 ms | -1.7% | [-2.8%, -0.7%] | - | ~ | device 1.8x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.84 ms | 1.84 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 1.2x faster than the host (was 1.3x) |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 93.8 µs | 93.0 µs | -0.8% | [-2.7%, +1.1%] | - | ~ | device 7.8x faster than the host |
| `RayParticles/armadillo/step-random/float/hostdevice` | 144 µs | 144 µs | +0.1% | [-1.7%, +2.0%] | - | ~ | device 6.5x faster than the host |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 824 µs | 821 µs | -0.4% | [-0.5%, -0.3%] | - | ~ | device 2.9x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 960 µs | 961 µs | +0.1% | [-0.2%, +0.3%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 35.4 ms | 35.0 ms | -1.3% | [-5.9%, +3.5%] | - | ~ | device 0.1x faster than the host; marched/traced 3.42x |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 36.1 ms | 36.1 ms | +0.0% | [-1.8%, +1.8%] | - | ~ | device 0.1x faster than the host; marched/traced 6.41x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 120 ms | 119 ms | -0.8% | [-2.7%, +1.3%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 233 ms | 231 ms | -0.9% | [-3.2%, +1.5%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 15.5 ms | 16.3 ms | +5.7% | [-2.7%, +14.5%] | - | ~ | device 0.1x faster than the host (was 0.1x) |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 21.2 ms | 21.2 ms | +0.1% | [-1.0%, +1.2%] | - | ~ | device 0.1x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.03 ms | 998 µs | -3.0% | [-6.1%, +0.2%] | - | ~ | device 0.8x faster than the host |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.19 ms | 2.20 ms | +0.4% | [-0.2%, +1.1%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 6.00 ms | 5.97 ms | -0.5% | [-0.9%, -0.1%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.70 ms | 6.73 ms | +0.5% | [+0.4%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 23.0 ms | 23.0 ms | +0.2% | [-1.5%, +1.9%] | - | ~ | device 2.0x faster than the host; marched/traced 2.73x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.4 ms | 28.4 ms | -0.1% | [-1.3%, +1.0%] | - | ~ | device 1.7x faster than the host; marched/traced 3.75x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 62.9 ms | 62.9 ms | -0.0% | [-0.4%, +0.4%] | - | ~ | device 3.5x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 105 ms | 106 ms | +1.2% | [+0.0%, +2.5%] | - | ~ | device 2.2x faster than the host |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 14.0 ms | 13.9 ms | -0.3% | [-1.4%, +0.7%] | - | ~ | device 3.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.4 ms | 17.6 ms | +0.7% | [+0.3%, +1.1%] | - | ~ | device 2.8x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 300 ms | 305 ms | +1.6% | [-2.3%, +5.7%] | - | ~ | device 0.2x faster than the host; marched/traced 1.83x |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 342 ms | 351 ms | +2.6% | [-0.8%, +6.1%] | - | ~ | device 0.1x faster than the host; marched/traced 2.84x |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 560 ms | 558 ms | -0.3% | [-1.2%, +0.5%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 983 ms | 995 ms | +1.2% | [-0.2%, +2.5%] | - | ~ | device 0.2x faster than the host |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 186 ms | 183 ms | -1.8% | [-3.0%, +3.4%] | - | ~ | device 0.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 240 ms | 237 ms | -1.2% | [-3.9%, +1.6%] | - | ~ | device 0.2x faster than the host |
| `Regions/particles/region/float/hostdevice` | 2.76 ms | 2.76 ms | +0.1% | [-0.2%, +0.3%] | - | ~ | device 2.7x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.68 ms | 3.67 ms | -0.2% | [-0.8%, +0.4%] | - | ~ | device 3.5x faster than the host |
| `Regions/particles/regionByRegion/float/hostdevice` | 91.8 ms | 91.9 ms | +0.1% | [-0.4%, +0.5%] | - | ~ | device 3.5x faster than the host; one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/hostdevice` | 3.75 ms | 3.75 ms | +0.1% | [-0.5%, +0.8%] | - | ~ | device 3.5x faster than the host |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 7.56 ms | 7.55 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 2.0x faster than the host |
| `Regions/assembly/firstHit/float/hostdevice` | 5.97 ms | 5.98 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.3x faster than the host; regions/hit 1.26x |
| `Regions/particles/region/double/hostdevice` | 3.97 ms | 3.97 ms | -0.1% | [-0.6%, +0.5%] | - | ~ | device 1.9x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.75 ms | 5.78 ms | +0.5% | [+0.3%, +0.8%] | - | ~ | device 2.2x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 121 ms | 121 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 2.7x faster than the host (was 2.5x); one-pass/each 0.05x |
| `Regions/particles/domainLabels/double/hostdevice` | 5.82 ms | 5.83 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 2.3x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 14.9 ms | 14.9 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 1.0x faster than the host |
| `Regions/assembly/firstHit/double/hostdevice` | 12.1 ms | 12.1 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 0.7x faster than the host; regions/hit 1.23x |
| `Render/csg/frame/float/hostdevice` | 2.59 ms | 2.59 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.57 ms | 2.57 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.13 ms | 2.12 ms | -0.3% | [-0.7%, +0.1%] | - | ~ | device 5.5x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.74 ms | 5.73 ms | -0.2% | [-0.3%, -0.0%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.74 ms | 5.74 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 24.6 ms | 24.3 ms | -1.0% | [-2.2%, +0.2%] | - | ~ | device 0.5x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.2 ms | -0.7% | [-1.0%, -0.4%] | - | ~ | device 2.2x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.4 ms | 34.4 ms | -0.0% | [-0.4%, +0.3%] | - | ~ | device 1.1x faster than the host |
| `ShapeFamilies/icosahedron/signedDistance/float/hostdevice` | 394 µs | 393 µs | -0.1% | [-0.5%, +0.3%] | - | ~ | device 17.2x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/float/hostdevice` | 207 µs | 206 µs | -0.2% | [-0.4%, +0.1%] | - | ~ | device 23.1x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/float/hostdevice` | 48.1 µs | 48.2 µs | +0.2% | [-0.0%, +0.4%] | - | ~ | device 26.2x faster than the host (was 25.1x) |
| `ShapeFamilies/hyperboloid/signedDistance/float/hostdevice` | 270 µs | 270 µs | +0.0% | [-0.3%, +0.3%] | - | ~ | device 18.7x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/hostdevice` | 277 µs | 277 µs | +0.0% | [-0.3%, +0.3%] | - | ~ | device 17.8x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/float/hostdevice` | 48.2 µs | 48.4 µs | +0.4% | [+0.2%, +0.6%] | - | ~ | device 65.4x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/float/hostdevice` | 90.6 µs | 90.7 µs | +0.0% | [-0.1%, +0.2%] | - | ~ | device 40.4x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/float/hostdevice` | 47.7 µs | 47.7 µs | -0.0% | [-0.6%, +0.6%] | - | ~ | device 10.2x faster than the host (was 9.9x) |
| `ShapeFamilies/vesica/signedDistance/float/hostdevice` | 48.3 µs | 48.1 µs | -0.5% | [-0.7%, -0.3%] | - | ~ | device 17.2x faster than the host |
| `ShapeFamilies/helix/signedDistance/float/hostdevice` | 297 µs | 297 µs | +0.0% | [+0.0%, +0.1%] | - | ~ | device 31.8x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/float/hostdevice` | 47.9 µs | 48.2 µs | +0.5% | [-0.1%, +1.1%] | - | ~ | device 37.5x faster than the host (was 38.9x) |
| `ShapeFamilies/ray-forms/firstHit/float/hostdevice` | 2.25 ms | 2.28 ms | +1.0% | [+0.5%, +1.5%] | - | ~ | device 3.7x faster than the host |
| `ShapeFamilies/icosahedron/signedDistance/double/hostdevice` | 8.51 ms | 8.51 ms | -0.0% | [-0.0%, -0.0%] | - | ~ | device 0.8x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/double/hostdevice` | 4.46 ms | 4.46 ms | -0.0% | [-0.0%, -0.0%] | - | ~ | device 1.1x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/double/hostdevice` | 908 µs | 907 µs | -0.1% | [-0.5%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `ShapeFamilies/hyperboloid/signedDistance/double/hostdevice` | 25.0 ms | 25.0 ms | -0.1% | [-0.1%, +0.0%] | - | ~ | device 0.4x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/hostdevice` | 25.2 ms | 25.2 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 0.3x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/double/hostdevice` | 1.77 ms | 1.77 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 2.2x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/double/hostdevice` | 5.00 ms | 5.00 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 1.2x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/double/hostdevice` | 380 µs | 381 µs | +0.2% | [-0.1%, +0.5%] | - | ~ | device 1.6x faster than the host |
| `ShapeFamilies/vesica/signedDistance/double/hostdevice` | 885 µs | 885 µs | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.2x faster than the host |
| `ShapeFamilies/helix/signedDistance/double/hostdevice` | 14.6 ms | 14.6 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/double/hostdevice` | 1.13 ms | 1.13 ms | -0.0% | [-0.1%, -0.0%] | - | ~ | device 3.5x faster than the host |
| `ShapeFamilies/ray-forms/firstHit/double/hostdevice` | 10.5 ms | 10.5 ms | -0.3% | [-0.6%, +0.1%] | - | ~ | device 0.8x faster than the host |
| `Shapes/ellipsoid/signedDistance/float/hostdevice` | 155 µs | 155 µs | +0.0% | [-0.1%, +0.2%] | - | ~ | device 32.9x faster than the host |
| `Shapes/capped-cone/signedDistance/float/hostdevice` | 47.7 µs | 47.5 µs | -0.3% | [-0.3%, -0.2%] | - | ~ | device 18.5x faster than the host |
| `Shapes/round-cone/signedDistance/float/hostdevice` | 48.1 µs | 47.8 µs | -0.4% | [-0.6%, -0.3%] | - | ~ | device 15.6x faster than the host |
| `Shapes/polygon-prism/signedDistance/float/hostdevice` | 48.2 µs | 48.1 µs | -0.2% | [-0.6%, +0.1%] | - | ~ | device 65.2x faster than the host |
| `Shapes/tube/signedDistance/float/hostdevice` | 47.8 µs | 47.8 µs | +0.1% | [-0.2%, +0.4%] | - | ~ | device 16.3x faster than the host |
| `Shapes/capped-torus/signedDistance/float/hostdevice` | 48.1 µs | 48.5 µs | +0.9% | [+0.4%, +1.3%] | - | ~ | device 17.9x faster than the host (was 17.0x) |
| `Shapes/cut-sphere/signedDistance/float/hostdevice` | 47.8 µs | 47.9 µs | +0.1% | [-0.3%, +0.5%] | - | ~ | device 10.2x faster than the host (was 9.5x) |
| `Shapes/cut-hollow-sphere/signedDistance/float/hostdevice` | 47.9 µs | 47.6 µs | -0.4% | [-0.6%, -0.3%] | - | ~ | device 7.7x faster than the host |
| `Shapes/wedge/signedDistance/float/hostdevice` | 47.5 µs | 47.4 µs | -0.1% | [-0.5%, +0.3%] | - | ~ | device 8.7x faster than the host |
| `Shapes/ray-forms/firstHit/float/hostdevice` | 557 µs | 560 µs | +0.4% | [-0.3%, +1.1%] | - | ~ | device 8.1x faster than the host |
| `Shapes/ellipsoid/signedDistance/double/hostdevice` | 7.23 ms | 7.23 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.0x faster than the host |
| `Shapes/capped-cone/signedDistance/double/hostdevice` | 492 µs | 492 µs | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.0x faster than the host |
| `Shapes/round-cone/signedDistance/double/hostdevice` | 421 µs | 421 µs | +0.1% | [+0.0%, +0.1%] | - | ~ | device 2.0x faster than the host (was 1.8x) |
| `Shapes/polygon-prism/signedDistance/double/hostdevice` | 1.69 ms | 1.69 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Shapes/tube/signedDistance/double/hostdevice` | 358 µs | 358 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 2.2x faster than the host |
| `Shapes/capped-torus/signedDistance/double/hostdevice` | 669 µs | 669 µs | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.6x faster than the host |
| `Shapes/cut-sphere/signedDistance/double/hostdevice` | 413 µs | 413 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.4x faster than the host (was 1.4x) |
| `Shapes/cut-hollow-sphere/signedDistance/double/hostdevice` | 339 µs | 339 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.4x faster than the host (was 1.4x) |
| `Shapes/wedge/signedDistance/double/hostdevice` | 154 µs | 154 µs | -0.0% | [-0.1%, +0.1%] | - | ~ | device 3.1x faster than the host (was 2.8x) |
| `Shapes/ray-forms/firstHit/double/hostdevice` | 8.02 ms | 8.01 ms | -0.1% | [-0.8%, +0.6%] | - | ~ | device 0.7x faster than the host |
| `SphereCloudBVH/polydisperse/closest-morton/float/hostdevice` | 884 µs | 884 µs | +0.0% | [-0.4%, +0.5%] | +0.0% | ~ | device 10.5x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/float/hostdevice` | 2.65 ms | 2.66 ms | +0.4% | [+0.3%, +0.5%] | +0.0% | ~ | device 4.7x faster than the host |
| `SphereCloudBVH/polydisperse/build/float/hostdevice` | 8.63 ms | 6.82 ms | -20.9% | [-21.3%, -20.6%] | +0.0% | faster | device 5.4x faster than the host (was 5.7x) |
| `SphereCloudBVH/polydisperse/rebuild/float/hostdevice` | 5.20 ms | 5.19 ms | -0.2% | [-0.5%, +0.0%] | +0.0% | ~ | device 6.8x faster than the host |
| `SphereCloudBVH/polydisperse/closest-morton/double/hostdevice` | 13.1 ms | 13.0 ms | -0.1% | [-0.8%, +0.5%] | +0.0% | ~ | device 0.8x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/double/hostdevice` | 14.4 ms | 14.3 ms | -0.5% | [-0.7%, -0.3%] | +0.0% | ~ | device 1.0x faster than the host |
| `SphereCloudBVH/polydisperse/build/double/hostdevice` | 9.08 ms | 8.19 ms | -9.8% | [-9.9%, -9.6%] | +0.0% | faster | device 5.2x faster than the host (was 5.6x) |
| `SphereCloudBVH/polydisperse/rebuild/double/hostdevice` | 6.18 ms | 6.17 ms | -0.2% | [-0.4%, +0.0%] | +0.0% | ~ | device 6.7x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 2.94 ms | 2.96 ms | +0.6% | [+0.4%, +0.8%] | +0.0% | ~ | device 4.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.75 ms | 4.74 ms | -0.2% | [-0.6%, +0.3%] | +0.0% | ~ | device 3.1x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.7 ms | 16.7 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ | device 3.3x faster than the host; tape/fused 1.37x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.1 ms | 24.2 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | device 2.5x faster than the host; tape/fused 1.26x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 22.9 ms | 22.9 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ | device 2.5x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.5 ms | 30.4 ms | -0.1% | [-0.2%, -0.1%] | +0.0% | ~ | device 2.0x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 41.3 ms | 41.3 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ | device 0.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 42.8 ms | 42.8 ms | +0.2% | [-0.0%, +0.4%] | +0.0% | ~ | device 0.4x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 117 ms | 116 ms | -0.2% | [-5.0%, +4.7%] | +0.0% | ~ | device 0.5x faster than the host; tape/fused 1.02x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 123 ms | 120 ms | -2.3% | [-2.8%, -1.7%] | +0.0% | ~ | device 0.6x faster than the host; tape/fused 1.06x |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 120 ms | 118 ms | -1.8% | [-4.3%, +0.7%] | +0.0% | ~ | device 0.5x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 126 ms | 127 ms | +0.6% | [-0.8%, +2.0%] | +0.0% | ~ | device 0.5x faster than the host |
| `SphereContacts/polydisperse/force-morton/float/hostdevice` | 1.59 ms | 1.59 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | device 10.7x faster than the host |
| `SphereContacts/polydisperse/force-morton/double/hostdevice` | 31.1 ms | 31.1 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ | device 0.6x faster than the host |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 9.29 ms | 9.30 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 11.5x faster than the host |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.90 ms | 5.89 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 10.1x faster than the host; surface/leaf 1.58x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 95.7 ms | 97.6 ms | +2.0% | [+1.2%, +2.7%] | - | ~ | device 3.6x faster than the host (was 3.9x) |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 63.4 ms | 63.6 ms | +0.2% | [+0.2%, +0.3%] | - | ~ | device 3.2x faster than the host; surface/leaf 1.53x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 29.4 ms | 29.4 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 4.1x faster than the host (was 4.5x) |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 9.90 ms | 9.91 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 4.0x faster than the host; surface/hit 2.97x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.1 ms | 59.1 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.8x faster than the host |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 38.9 ms | 38.9 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 1.5x faster than the host; surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 786 ms | 783 ms | -0.4% | [-0.5%, -0.3%] | - | ~ | device 0.5x faster than the host (was 0.5x) |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 529 ms | 529 ms | -0.1% | [-0.9%, +0.8%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.48x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 311 ms | 312 ms | +0.4% | [-0.3%, +1.2%] | - | ~ | device 0.4x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 117 ms | 117 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 0.4x faster than the host; surface/hit 2.67x |
| `Tape/csg/signedDistance/float/hostdevice` | 229 µs | 230 µs | +0.7% | [+0.4%, +1.0%] | - | ~ | device 10.7x faster than the host |
| `Tape/csg-handwritten/signedDistance/float/hostdevice` | 47.9 µs | 47.8 µs | -0.2% | [-0.5%, +0.0%] | - | ~ | device 23.5x faster than the host |
| `Tape/smooth/signedDistance/float/hostdevice` | 381 µs | 382 µs | +0.2% | [+0.0%, +0.4%] | - | ~ | device 12.1x faster than the host |
| `Tape/union64/signedDistance/float/hostdevice` | 1.63 ms | 1.63 ms | +0.2% | [-0.7%, +1.1%] | - | ~ | device 8.7x faster than the host |
| `Tape/sphere/signedDistance/float/hostdevice` | 75.4 µs | 75.5 µs | +0.2% | [-0.1%, +0.4%] | - | ~ | device 7.1x faster than the host (was 6.7x) |
| `Tape/sphere-handwritten/signedDistance/float/hostdevice` | 47.4 µs | 47.4 µs | +0.1% | [-0.1%, +0.4%] | - | ~ | device 5.1x faster than the host (was 4.8x) |
| `Tape/sphere/signedDistance-x16/float/hostdevice` | 654 µs | 654 µs | +0.0% | [-0.1%, +0.1%] | - | ~ | device 10.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/float/hostdevice` | 133 µs | 133 µs | +0.2% | [+0.1%, +0.3%] | - | ~ | device 11.7x faster than the host |
| `Tape/chain16/signedDistance/float/hostdevice` | 511 µs | 511 µs | -0.1% | [-0.4%, +0.1%] | - | ~ | device 7.0x faster than the host |
| `Tape/chain16-handwritten/signedDistance/float/hostdevice` | 48.4 µs | 48.1 µs | -0.6% | [-0.8%, -0.5%] | - | ~ | device 27.2x faster than the host |
| `Tape/csg/signedDistance/double/hostdevice` | 859 µs | 859 µs | +0.0% | [-0.0%, +0.0%] | - | ~ | device 3.0x faster than the host |
| `Tape/csg-handwritten/signedDistance/double/hostdevice` | 810 µs | 810 µs | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.5x faster than the host |
| `Tape/smooth/signedDistance/double/hostdevice` | 1.73 ms | 1.73 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 2.8x faster than the host |
| `Tape/union64/signedDistance/double/hostdevice` | 6.65 ms | 6.65 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 2.0x faster than the host |
| `Tape/sphere/signedDistance/double/hostdevice` | 192 µs | 192 µs | +0.1% | [+0.0%, +0.1%] | - | ~ | device 2.9x faster than the host |
| `Tape/sphere-handwritten/signedDistance/double/hostdevice` | 163 µs | 164 µs | +0.2% | [+0.1%, +0.3%] | - | ~ | device 1.8x faster than the host |
| `Tape/sphere/signedDistance-x16/double/hostdevice` | 2.78 ms | 2.78 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 2.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/double/hostdevice` | 2.50 ms | 2.50 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `Tape/chain16/signedDistance/double/hostdevice` | 2.12 ms | 2.12 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.8x faster than the host |
| `Tape/chain16-handwritten/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.0x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/hostdevice` | 1.67 ms | 1.68 ms | +0.6% | [+0.4%, +0.8%] | - | ~ | device 7.8x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/hostdevice` | 3.82 ms | 3.82 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 10.5x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/hostdevice` | 6.52 ms | 6.52 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/hostdevice` | 17.8 ms | 17.8 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Weld/particles/region/float/hostdevice` | 3.47 ms | 3.49 ms | +0.6% | [+0.0%, +1.1%] | - | ~ | device 2.3x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 4.30 ms | 4.29 ms | -0.1% | [-0.7%, +0.4%] | - | ~ | device 3.1x faster than the host |
| `Weld/blocks/region/float/hostdevice` | 206 µs | 205 µs | -0.6% | [-1.4%, +0.3%] | - | ~ | device 2.0x faster than the host (was 1.8x) |
| `Weld/blocks/closestSurface/float/hostdevice` | 843 µs | 838 µs | -0.6% | [-1.4%, +0.2%] | - | ~ | device 1.0x faster than the host (was 1.0x) |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.19 ms | 2.20 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 1.8x faster than the host |
| `Weld/particles/region/double/hostdevice` | 5.12 ms | 5.13 ms | +0.3% | [-0.1%, +0.7%] | - | ~ | device 1.6x faster than the host |
| `Weld/particles/regionDistances/double/hostdevice` | 6.89 ms | 6.91 ms | +0.3% | [+0.0%, +0.6%] | - | ~ | device 2.0x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 266 µs | 266 µs | -0.1% | [-0.6%, +0.3%] | - | ~ | device 1.4x faster than the host (was 1.5x) |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.20 ms | 1.20 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 0.8x faster than the host (was 0.7x) |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.51 ms | 3.51 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 1.2x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/hostdevice` | 983 µs | 989 µs | +0.7% | [+0.3%, +1.1%] | - | ~ | device 7.2x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/hostdevice` | 517 µs | 516 µs | -0.2% | [-0.8%, +0.5%] | - | ~ | device 5.2x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/hostdevice` | 619 µs | 618 µs | -0.2% | [-0.5%, +0.2%] | - | ~ | device 6.2x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/hostdevice` | 259 µs | 259 µs | -0.1% | [-0.3%, +0.1%] | - | ~ | device 6.0x faster than the host |
| `WeldedUnion/blocks-bvh/firstHit/float/hostdevice` | 23.7 ms | 23.7 ms | +0.2% | [-0.4%, +0.7%] | - | ~ | device 0.5x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/hostdevice` | 3.61 ms | 3.61 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 1.9x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/hostdevice` | 1.61 ms | 1.61 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 1.7x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/hostdevice` | 2.18 ms | 2.19 ms | +0.3% | [+0.0%, +0.7%] | - | ~ | device 1.8x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/hostdevice` | 3.72 ms | 3.72 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `WeldedUnion/blocks-bvh/firstHit/double/hostdevice` | 71.6 ms | 70.6 ms | -1.4% | [-4.1%, +1.4%] | - | ~ | device 0.2x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 7522.3 s → 7526.9 s (+0.1%), the largest peak 7162 MB → 7162 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.1 s | 14.1 s | -0.1% | 662 MB | 663 MB | +0.1% | ~ |
| `BVHRefit` | 7.6 s | 7.6 s | -0.6% | 570 MB | 570 MB | +0.0% | ~ |
| `BVHUnion` | 26.3 s | 26.2 s | -0.4% | 1086 MB | 1087 MB | +0.1% | ~ |
| `BVHUnionMixed` | 11.8 s | 11.9 s | +1.1% | 680 MB | 681 MB | +0.1% | ~ |
| `ClosestPrimitive` | 179.8 s | 181.5 s | +0.9% | 1648 MB | 1648 MB | -0.0% | ~ |
| `ClosestSurface` | 201.1 s | 201.6 s | +0.2% | 1759 MB | 1758 MB | -0.0% | ~ |
| `ConnectedComponents` | 24.2 s | 24.2 s | -0.0% | 1108 MB | 1108 MB | +0.0% | ~ |
| `Domain` | 69.2 s | 69.2 s | -0.0% | 1160 MB | 1161 MB | +0.0% | ~ |
| `DomainObject` | 67.2 s | 67.7 s | +0.8% | 1120 MB | 1121 MB | +0.1% | ~ |
| `EBGrid` | 20.9 s | 21.1 s | +0.9% | 811 MB | 812 MB | +0.1% | ~ |
| `Fused` | 63.3 s | 63.6 s | +0.5% | 1339 MB | 1340 MB | +0.1% | ~ |
| `LaunchTuning` | 605.9 s | 610.1 s | +0.7% | 4161 MB | 4161 MB | -0.0% | ~ |
| `Mesh` | 23.0 s | 22.7 s | -0.9% | 869 MB | 870 MB | +0.1% | ~ |
| `MeshBuild` | 14.1 s | 14.4 s | +2.3% | 621 MB | 622 MB | +0.1% | ~ |
| `MeshCSG` | 460.8 s | 463.5 s | +0.6% | 6437 MB | 6437 MB | +0.0% | ~ |
| `MeshClosestPoint` | 20.1 s | 20.1 s | -0.3% | 820 MB | 821 MB | +0.1% | ~ |
| `MeshIngest` | 11.7 s | 11.6 s | -1.3% | 594 MB | 594 MB | +0.1% | ~ |
| `MeshReconcile` | 11.3 s | 11.4 s | +0.4% | 571 MB | 571 MB | +0.0% | ~ |
| `MeshTape` | 926.1 s | 926.9 s | +0.1% | 7162 MB | 7162 MB | -0.0% | ~ |
| `PointCloud` | 13.6 s | 13.7 s | +0.8% | 624 MB | 624 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 7.9 s | 8.2 s | +3.7% | 570 MB | 570 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 7.4 s | 7.5 s | +1.3% | 570 MB | 570 MB | +0.0% | ~ |
| `Profiles` | 11.9 s | 11.8 s | -0.3% | 570 MB | 570 MB | +0.0% | ~ |
| `QueryOrder` | 17.3 s | 17.2 s | -0.1% | 752 MB | 752 MB | +0.1% | ~ |
| `Ray` | 212.7 s | 212.7 s | -0.0% | 4060 MB | 4060 MB | +0.0% | ~ |
| `RayCSG` | 244.7 s | 245.1 s | +0.2% | 4346 MB | 4345 MB | -0.0% | ~ |
| `RayCrossing` | 509.4 s | 506.6 s | -0.5% | 4437 MB | 4438 MB | +0.0% | ~ |
| `RayParticles` | 840.3 s | 837.9 s | -0.3% | 6024 MB | 6024 MB | +0.0% | ~ |
| `RayShell` | 490.6 s | 489.7 s | -0.2% | 5855 MB | 5855 MB | +0.0% | ~ |
| `Regions` | 424.2 s | 426.0 s | +0.4% | 4626 MB | 4603 MB | -0.5% | ~ |
| `Render` | 298.4 s | 297.3 s | -0.4% | 6013 MB | 6014 MB | +0.0% | ~ |
| `RenderSection` | 345.0 s | 344.6 s | -0.1% | 6690 MB | 6690 MB | -0.0% | ~ |
| `ShapeFamilies` | 23.6 s | 23.1 s | -2.2% | 631 MB | 632 MB | +0.1% | ~ |
| `Shapes` | 22.4 s | 22.9 s | +2.2% | 645 MB | 644 MB | -0.0% | ~ |
| `SphereCloudBVH` | 9.3 s | 9.4 s | +0.5% | 570 MB | 570 MB | +0.0% | ~ |
| `SphereCloudRays` | 196.2 s | 196.0 s | -0.1% | 4218 MB | 4218 MB | +0.0% | ~ |
| `SphereContacts` | 8.4 s | 8.3 s | -1.2% | 570 MB | 569 MB | -0.1% | ~ |
| `SurfaceParts` | 465.4 s | 464.9 s | -0.1% | 4817 MB | 4818 MB | +0.0% | ~ |
| `Tape` | 72.3 s | 72.5 s | +0.2% | 1153 MB | 1154 MB | +0.0% | ~ |
| `TapeBVHUnion` | 52.4 s | 52.1 s | -0.7% | 1094 MB | 1094 MB | +0.0% | ~ |
| `Weld` | 282.3 s | 282.2 s | -0.0% | 4686 MB | 4687 MB | +0.0% | ~ |
| `WeldedUnion` | 208.0 s | 208.0 s | -0.0% | 4129 MB | 4129 MB | -0.0% | ~ |
| **all, in both** | 7522.3 s | 7526.9 s | +0.1% | 7162 MB | 7162 MB | -0.0% | ~ |

Device kernels: 254 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.


Flagged after 2 rounds, and judged on 10 (6 cases): BVH/mesh-boxes/point-nearest-random/double/hostdevice, EBGrid/MeshSDF/armadillo/distance-morton/double/hostdevice, RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice, RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice, RayShell/armadillo-fused/firstHit-morton/double/hostdevice, SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice

<!-- END receipt cuda -->
