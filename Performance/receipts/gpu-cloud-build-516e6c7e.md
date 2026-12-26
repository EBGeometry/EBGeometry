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
base: 72080d04
base-fingerprint: 53a12547d4486d6bbf6e4e05e299ca1f89457555
head: 26c78ea9
head-fingerprint: 516e6c7e1e2e9429d47a2f320e1b9acf523312ff
cases: 260
rounds: 2
reps: 3
date: 2026-12-26
-->

## Host comparison: green

**Accepted:** -

`26c78ea9` against `72080d04` (72080d04b6015b442db0b99c3d6fd413f22cae3c), 2026-12-26.

**VERDICT: no regression (0 major, 0 minor across 260 cases)**

Performance comparison: 0 major, 0 minor, 4 faster, 0 differ, 0 lost, 260 cases

- base: 72080d04 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 26c78ea9 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/host` | 18.7 ms | 18.9 ms | +0.8% | [-0.4%, +2.1%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/float/host` | 39.3 ms | 39.2 ms | -0.3% | [-1.1%, +0.5%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/host` | 73.3 ms | 73.6 ms | +0.4% | [-1.8%, +2.7%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/double/host` | 19.5 ms | 19.7 ms | +1.2% | [+0.8%, +1.5%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/double/host` | 41.8 ms | 41.7 ms | -0.3% | [-0.7%, +0.2%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/host` | 80.4 ms | 79.9 ms | -0.6% | [-1.2%, -0.0%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestSurface/float/host` | 139 ms | 140 ms | +0.5% | [-0.0%, +1.1%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/float/host` | 77.3 ms | 75.9 ms | -1.7% | [-3.5%, +0.0%] | +0.0% | ~ | surface/leaf 1.84x |
| `ClosestSurface/union/closestSurface/float/host` | 146 ms | 146 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/float/host` | 76.4 ms | 76.3 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ | surface/leaf 1.91x |
| `ClosestSurface/cloud/closestSurface/double/host` | 158 ms | 157 ms | -0.8% | [-1.5%, -0.1%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/double/host` | 80.4 ms | 80.3 ms | -0.2% | [-0.7%, +0.4%] | +0.0% | ~ | surface/leaf 1.95x |
| `ClosestSurface/union/closestSurface/double/host` | 153 ms | 153 ms | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/double/host` | 81.5 ms | 81.7 ms | +0.3% | [-0.4%, +0.9%] | +0.0% | ~ | surface/leaf 1.87x |
| `Domain/particles/labels/float/host` | 13.5 ms | 13.4 ms | -1.0% | [-2.0%, +0.0%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/float/host` | 6.61 ms | 6.64 ms | +0.4% | [-0.2%, +1.0%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/float/host` | 1.31 ms | 1.31 ms | +0.1% | [-0.5%, +0.7%] | +0.0% | ~ |  |
| `Domain/particles/labels/double/host` | 13.9 ms | 13.8 ms | -0.6% | [-1.3%, +0.1%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/double/host` | 7.14 ms | 7.17 ms | +0.4% | [-1.0%, +1.7%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/double/host` | 1.33 ms | 1.33 ms | +0.3% | [-1.6%, +2.2%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labels/float/host` | 38.0 ms | 38.1 ms | +0.3% | [+0.0%, +0.5%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/float/host` | 21.6 ms | 21.4 ms | -0.8% | [-1.6%, +0.0%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/float/host` | 553 µs | 552 µs | -0.3% | [-1.2%, +0.7%] | +0.0% | ~ | whole/own 69.03x |
| `DomainObject/partsOwn/labelAt/float/host` | 294 µs | 294 µs | -0.1% | [-0.6%, +0.5%] | +0.0% | ~ | whole/own 72.82x |
| `DomainObject/partsWhole/labels/double/host` | 39.6 ms | 39.5 ms | -0.3% | [-0.7%, -0.0%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/double/host` | 21.4 ms | 21.6 ms | +0.7% | [-0.3%, +1.6%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/double/host` | 583 µs | 574 µs | -1.6% | [-3.0%, -0.1%] | +0.0% | ~ | whole/own 68.85x |
| `DomainObject/partsOwn/labelAt/double/host` | 314 µs | 313 µs | -0.3% | [-1.2%, +0.6%] | +0.0% | ~ | whole/own 68.95x |
| `Fused/csg/signedDistance/float/host` | 4.51 ms | 4.52 ms | +0.1% | [-1.6%, +1.9%] | - | ~ | tape/fused 2.88x |
| `Fused/smooth/signedDistance/float/host` | 12.3 ms | 12.3 ms | +0.2% | [-0.1%, +0.6%] | - | ~ | tape/fused 2.02x |
| `Fused/chain16/signedDistance/float/host` | 979 µs | 968 µs | -1.1% | [-2.5%, +0.3%] | - | ~ | tape/fused 16.82x |
| `Fused/drilled-mesh/signedDistance/float/host` | 46.2 ms | 45.9 ms | -0.8% | [-1.2%, -0.3%] | +0.0% | ~ | tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/float/host` | 46.1 ms | 46.1 ms | +0.2% | [-0.0%, +0.3%] | +0.0% | ~ |  |
| `Fused/csg/signedDistance/double/host` | 4.62 ms | 4.58 ms | -0.8% | [-1.2%, -0.4%] | - | ~ | tape/fused 2.88x |
| `Fused/smooth/signedDistance/double/host` | 12.7 ms | 12.8 ms | +0.4% | [+0.2%, +0.6%] | - | ~ | tape/fused 2.05x |
| `Fused/chain16/signedDistance/double/host` | 3.93 ms | 3.88 ms | -1.3% | [-3.2%, +0.7%] | - | ~ | tape/fused 4.22x |
| `Fused/drilled-mesh/signedDistance/double/host` | 52.3 ms | 52.1 ms | -0.4% | [-0.7%, -0.1%] | +0.0% | ~ | tape/fused 1.02x |
| `Fused/drilled-mesh-tape/signedDistance/double/host` | 52.8 ms | 53.2 ms | +0.6% | [-1.1%, +2.4%] | +0.0% | ~ |  |
| `MeshBuild/armadillo/build-morton/float/host` | 12.4 ms | 12.4 ms | -0.3% | [-0.8%, +0.2%] | +0.0% | ~ |  |
| `MeshBuild/armadillo/query-random-morton/float/host` | 319 ms | 319 ms | -0.1% | [-0.6%, +0.5%] | +0.0% | ~ |  |
| `MeshBuild/armadillo/build-morton/double/host` | 20.1 ms | 19.5 ms | -3.2% | [-7.3%, +1.3%] | +0.0% | ~ |  |
| `MeshBuild/armadillo/query-random-morton/double/host` | 363 ms | 363 ms | -0.0% | [-0.4%, +0.4%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/firstHit/float/host` | 25.4 ms | 25.4 ms | -0.2% | [-1.0%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.3 ms | 15.3 ms | -0.1% | [-0.2%, -0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 317 ms | 318 ms | +0.2% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 230 ms | 230 ms | -0.1% | [-0.1%, -0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.5 ms | 89.5 ms | -0.0% | [-0.1%, +0.0%] | +0.0% | ~ | tape/fused 3.55x |
| `MeshCSG/smooth-fused/frame/float/host` | 81.1 ms | 80.6 ms | -0.6% | [-0.9%, -0.3%] | +0.0% | ~ | tape/fused 2.86x |
| `MeshCSG/union-tape/firstHit/double/host` | 28.5 ms | 28.1 ms | -1.6% | [-2.6%, -0.5%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 16.9 ms | 16.9 ms | +0.4% | [-1.4%, +2.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 353 ms | 354 ms | +0.2% | [-0.3%, +0.7%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 246 ms | 246 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 96.3 ms | 95.9 ms | -0.4% | [-1.0%, +0.2%] | +0.0% | ~ | tape/fused 3.69x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.5 ms | 87.1 ms | +0.7% | [+0.2%, +1.1%] | +0.0% | ~ | tape/fused 2.83x |
| `MeshTape/mesh/firstHit/float/host` | 43.0 ms | 43.1 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 43.1 ms | 43.1 ms | -0.2% | [-0.2%, -0.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 18.7 ms | 18.7 ms | +0.1% | [-0.4%, +0.6%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 74.3 ms | 74.4 ms | +0.1% | [-0.4%, +0.7%] | +0.0% | ~ | mesh/tape 0.58x |
| `MeshTape/tape/firstCrossing/float/host` | 45.4 ms | 45.3 ms | -0.0% | [-0.2%, +0.5%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/float/host` | 24.5 ms | 24.1 ms | -1.6% | [-1.9%, -1.2%] | +0.0% | ~ | mesh/tape 0.78x |
| `MeshTape/view/firstHit/float/host` | 79.1 ms | 76.9 ms | -2.8% | [-5.4%, -0.1%] | +0.0% | ~ | mesh/view 0.56x (was 0.54x) |
| `MeshTape/view/frame/float/host` | 25.0 ms | 25.0 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ | mesh/view 0.75x |
| `MeshTape/mesh/firstHit/double/host` | 48.0 ms | 48.1 ms | +0.1% | [-0.6%, +0.8%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 47.7 ms | 47.7 ms | +0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 19.6 ms | 19.5 ms | -0.4% | [-0.9%, +0.2%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 80.2 ms | 81.5 ms | +1.7% | [-0.0%, +3.3%] | +0.0% | ~ | mesh/tape 0.59x |
| `MeshTape/tape/firstCrossing/double/host` | 50.1 ms | 49.9 ms | -0.4% | [-0.8%, +0.1%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/double/host` | 26.0 ms | 25.9 ms | -0.2% | [-0.9%, +0.6%] | +0.0% | ~ | mesh/tape 0.75x |
| `MeshTape/view/firstHit/double/host` | 84.4 ms | 83.5 ms | -1.0% | [-2.4%, +0.3%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/double/host` | 28.2 ms | 28.3 ms | +0.4% | [-0.5%, +1.4%] | +0.0% | ~ | mesh/view 0.69x |
| `PointCloudBVH/uniform/build/float/host` | 40.9 ms | 40.9 ms | +0.2% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/float/host` | 143 ms | 143 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/float/host` | 360 ms | 362 ms | +0.4% | [+0.2%, +0.7%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/float/host` | 80.1 ms | 80.4 ms | +0.3% | [+0.0%, +0.7%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/float/host` | 6.75 ms | 6.77 ms | +0.2% | [-0.4%, +0.8%] | - | ~ |  |
| `PointCloudBVH/uniform/build/double/host` | 48.1 ms | 48.1 ms | -0.0% | [-0.5%, +0.4%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/double/host` | 155 ms | 165 ms | +6.5% | [-0.2%, +13.2%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/double/host` | 392 ms | 393 ms | +0.3% | [-0.2%, +0.7%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/double/host` | 86.6 ms | 87.4 ms | +0.9% | [+0.0%, +1.7%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/double/host` | 6.98 ms | 6.94 ms | -0.6% | [-1.1%, -0.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/float/host` | 10.6 ms | 10.4 ms | -1.7% | [-5.9%, +2.8%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/float/host` | 117 ms | 117 ms | +0.6% | [+0.3%, +0.9%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/float/host` | 472 ms | 470 ms | -0.3% | [-0.4%, -0.2%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/float/host` | 141 ms | 142 ms | +0.9% | [+0.8%, +1.0%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/float/host` | 799 ms | 799 ms | +0.0% | [-0.1%, +0.2%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/double/host` | 13.4 ms | 13.8 ms | +2.9% | [-1.8%, +7.9%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/double/host` | 120 ms | 120 ms | -0.4% | [-0.8%, -0.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/double/host` | 490 ms | 493 ms | +0.5% | [+0.5%, +0.6%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/double/host` | 144 ms | 144 ms | -0.4% | [-0.7%, +0.0%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/double/host` | 793 ms | 798 ms | +0.6% | [+0.4%, +0.8%] | - | ~ |  |
| `PointCloudBVH/sphere/build/float/host` | 42.1 ms | 42.2 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/float/host` | 128 ms | 128 ms | -0.1% | [-0.1%, -0.0%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/float/host` | 268 ms | 268 ms | +0.0% | [-0.1%, +0.1%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/float/host` | 148 ms | 149 ms | +0.2% | [-0.1%, +0.4%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/float/host` | 134 ms | 134 ms | +0.0% | [-0.0%, +0.1%] | - | ~ |  |
| `PointCloudBVH/sphere/build/double/host` | 49.9 ms | 49.8 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/double/host` | 139 ms | 139 ms | +0.0% | [-0.3%, +0.3%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/double/host` | 297 ms | 298 ms | +0.4% | [-0.2%, +0.9%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/double/host` | 162 ms | 161 ms | -0.4% | [-0.6%, -0.3%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/double/host` | 148 ms | 147 ms | -0.2% | [-1.0%, +0.6%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/float/host` | 8.62 ms | 8.78 ms | +1.8% | [-26.0%, +45.2%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/float/host` | 115 ms | 114 ms | -0.3% | [-1.0%, +0.5%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/float/host` | 314 ms | 315 ms | +0.3% | [+0.2%, +0.4%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/float/host` | 155 ms | 155 ms | -0.2% | [-0.3%, -0.1%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/float/host` | 324 ms | 320 ms | -1.1% | [-2.3%, +0.0%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/double/host` | 11.5 ms | 11.8 ms | +2.1% | [-0.1%, +4.3%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/double/host` | 115 ms | 116 ms | +1.0% | [+0.6%, +1.5%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/double/host` | 362 ms | 348 ms | -3.8% | [-8.5%, +1.3%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/double/host` | 164 ms | 165 ms | +0.3% | [+0.1%, +0.5%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/double/host` | 307 ms | 308 ms | +0.1% | [-0.1%, +0.4%] | - | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/float/host` | 34.7 ms | 34.7 ms | -0.0% | [-0.4%, +0.3%] | +0.0% | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/double/host` | 37.9 ms | 38.0 ms | +0.2% | [-0.3%, +0.8%] | +0.0% | ~ |  |
| `PointCloudHashGridBuild/uniform/rebuild/float/host` | 8.34 ms | 8.69 ms | +4.2% | [-1.3%, +9.7%] | +0.0% | ~ |  |
| `PointCloudHashGridBuild/uniform/rebuild/double/host` | 9.54 ms | 9.01 ms | -5.5% | [-10.8%, -0.0%] | +0.0% | faster |  |
| `Ray/mesh/firstHit/float/host` | 42.9 ms | 43.0 ms | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ | hand/api 1.00x |
| `Ray/mesh/firstHit-handrolled/float/host` | 43.1 ms | 42.9 ms | -0.5% | [-0.9%, +0.0%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 36.4 ms | 36.3 ms | -0.4% | [-0.7%, -0.0%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 72.7 ms | 72.8 ms | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ | triangles/polygons 0.59x |
| `Ray/mesh-polygons/intersects/float/host` | 59.7 ms | 59.8 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 5.25 ms | 5.23 ms | -0.5% | [-1.2%, +0.2%] | - | ~ | tape/fused 1.45x |
| `Ray/csg-tape/firstHit/float/host` | 7.55 ms | 7.55 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 48.0 ms | 47.7 ms | -0.6% | [-1.7%, +0.6%] | +0.0% | ~ | hand/api 0.99x |
| `Ray/mesh/firstHit-handrolled/double/host` | 47.3 ms | 47.1 ms | -0.5% | [-0.6%, -0.3%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 40.4 ms | 40.4 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 81.1 ms | 81.5 ms | +0.5% | [+0.3%, +0.7%] | +0.0% | ~ | triangles/polygons 0.59x |
| `Ray/mesh-polygons/intersects/double/host` | 66.7 ms | 66.4 ms | -0.5% | [-0.9%, -0.0%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.41 ms | 5.44 ms | +0.6% | [-0.1%, +1.3%] | - | ~ | tape/fused 1.45x |
| `Ray/csg-tape/firstHit/double/host` | 7.90 ms | 7.91 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 17.6 ms | 17.4 ms | -1.0% | [-2.1%, +0.0%] | - | ~ | marched/traced 6.73x |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 117 ms | 117 ms | -0.1% | [-0.2%, +0.1%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 19.1 ms | 19.2 ms | +0.5% | [+0.3%, +0.7%] | +0.0% | ~ | marched/traced 7.76x (was 8.14x) |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 155 ms | 149 ms | -4.2% | [-9.4%, +1.5%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 32.6 ms | 32.6 ms | -0.0% | [-1.2%, +1.2%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 19.7 ms | 19.7 ms | +0.2% | [-0.4%, +0.9%] | - | ~ | marched/traced 6.29x |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 124 ms | 124 ms | -0.1% | [-1.1%, +0.9%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 19.9 ms | 19.9 ms | +0.1% | [-0.5%, +0.8%] | +0.0% | ~ | marched/traced 7.82x |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 155 ms | 156 ms | +0.4% | [-0.3%, +1.0%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 33.8 ms | 33.9 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 43.0 ms | 43.0 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 42.9 ms | 43.0 ms | +0.1% | [+0.1%, +0.2%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.76 ms | 7.68 ms | -0.9% | [-1.1%, -0.7%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.16 ms | 6.20 ms | +0.6% | [-0.3%, +1.5%] | +0.0% | ~ | hit/crossing 1.24x |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 167 ms | 167 ms | -0.4% | [-1.2%, +0.4%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 147 ms | 147 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ | hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 68.5 ms | 68.6 ms | +0.1% | [+0.0%, +0.1%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 56.3 ms | 56.2 ms | -0.2% | [-0.3%, -0.0%] | +0.0% | ~ | hit/crossing 1.22x |
| `RayCrossing/mesh/firstHit/double/host` | 47.6 ms | 47.4 ms | -0.5% | [-0.7%, -0.4%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 47.6 ms | 47.7 ms | +0.1% | [-0.1%, +0.4%] | +0.0% | ~ | hit/crossing 0.99x |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.91 ms | 7.92 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.26 ms | 6.24 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ | hit/crossing 1.27x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 188 ms | 188 ms | -0.4% | [-0.6%, -0.2%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 166 ms | 166 ms | -0.3% | [-0.8%, +0.3%] | +0.0% | ~ | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 76.9 ms | 77.1 ms | +0.2% | [-0.9%, +1.3%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 63.9 ms | 64.3 ms | +0.7% | [+0.1%, +1.2%] | +0.0% | ~ | hit/crossing 1.20x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 9.59 ms | 9.59 ms | -0.1% | [-0.9%, +0.7%] | +0.0% | ~ | marched/traced 5.37x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 51.4 ms | 51.4 ms | +0.1% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 6.44 ms | 6.45 ms | +0.2% | [-0.4%, +0.8%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 1.75 ms | 1.77 ms | +1.1% | [+0.2%, +2.0%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.74 ms | 6.79 ms | +0.7% | [+0.4%, +1.0%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 9.62 ms | 9.68 ms | +0.6% | [-0.2%, +1.3%] | +0.0% | ~ | marched/traced 6.18x |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 60.0 ms | 59.8 ms | -0.4% | [-0.6%, -0.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 6.60 ms | 6.53 ms | -1.0% | [-1.5%, -0.6%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 1.86 ms | 1.89 ms | +1.6% | [-1.1%, +4.4%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/double/host` | 7.01 ms | 7.20 ms | +2.8% | [-0.3%, +5.9%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 227 ms | 215 ms | -5.0% | [-10.0%, +0.6%] | +0.0% | ~ | marched/traced 1.51x (was 1.44x) |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 327 ms | 326 ms | -0.2% | [-0.5%, +0.0%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 214 ms | 216 ms | +0.9% | [-0.0%, +1.8%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 221 ms | 221 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ | marched/traced 1.65x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 368 ms | 364 ms | -1.0% | [-1.4%, -0.6%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 220 ms | 220 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.22 ms | 7.24 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.9 ms | 11.9 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 274 ms | 273 ms | -0.0% | [-0.1%, +0.1%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/host` | 12.4 ms | 12.4 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 27.8 ms | 28.0 ms | +0.5% | [+0.5%, +0.6%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 20.1 ms | 20.1 ms | +0.0% | [-0.5%, +0.5%] | +0.0% | ~ | regions/hit 1.39x |
| `Regions/particles/region/double/host` | 7.74 ms | 7.75 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.2 ms | 12.3 ms | +0.7% | [-0.1%, +1.5%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 280 ms | 280 ms | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 13.0 ms | 13.2 ms | +1.4% | [-1.0%, +3.8%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 29.9 ms | 29.9 ms | +0.0% | [-0.4%, +0.5%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 22.4 ms | 20.8 ms | -7.2% | [-12.6%, -1.1%] | +0.0% | faster | regions/hit 1.44x (was 1.34x) |
| `Render/csg/frame/float/host` | 13.1 ms | 13.1 ms | +0.4% | [-1.7%, +2.5%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.3 ms | 13.2 ms | -0.3% | [-1.0%, +0.3%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 18.7 ms | 19.0 ms | +1.4% | [+0.2%, +2.5%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.0 ms | 13.9 ms | -0.9% | [-1.5%, -0.2%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 14.0 ms | 13.8 ms | -1.0% | [-1.9%, -0.0%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.6 ms | 19.5 ms | -0.4% | [-0.5%, -0.4%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 67.7 ms | 67.7 ms | +0.1% | [+0.0%, +0.1%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 69.8 ms | 70.0 ms | +0.2% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/build/float/host` | 42.5 ms | 42.6 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/float/host` | 36.0 ms | 36.0 ms | +0.1% | [-0.4%, +0.5%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/float/host` | 91.8 ms | 91.9 ms | +0.1% | [+0.0%, +0.3%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/build/double/host` | 51.9 ms | 51.5 ms | -0.8% | [-1.0%, -0.6%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/double/host` | 41.2 ms | 41.0 ms | -0.6% | [-1.0%, -0.1%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/double/host` | 105 ms | 106 ms | +0.7% | [+0.5%, +1.0%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 72.8 ms | 73.0 ms | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 291 ms | 290 ms | -0.1% | [-0.7%, +0.6%] | +0.0% | ~ | tape/fused 1.00x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 290 ms | 290 ms | +0.2% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 84.4 ms | 83.7 ms | -0.8% | [-1.6%, +0.0%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 338 ms | 339 ms | +0.2% | [-0.6%, +1.0%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 345 ms | 342 ms | -0.8% | [-1.1%, -0.5%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/float/host` | 165 ms | 166 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/double/host` | 189 ms | 191 ms | +1.1% | [+0.2%, +2.0%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 157 ms | 143 ms | -9.0% | [-16.3%, -0.2%] | +0.0% | faster |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 89.4 ms | 89.5 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | surface/leaf 1.60x (was 1.76x) |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 130 ms | 130 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 72.8 ms | 72.5 ms | -0.3% | [-0.5%, -0.2%] | +0.0% | ~ | surface/leaf 1.79x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 59.5 ms | 59.3 ms | -0.3% | [-0.8%, +0.1%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 31.8 ms | 31.9 ms | +0.1% | [-0.4%, +0.5%] | +0.0% | ~ | surface/hit 1.86x |
| `SurfaceParts/boxes/closestSurface/double/host` | 145 ms | 145 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 90.5 ms | 90.7 ms | +0.3% | [+0.0%, +0.5%] | +0.0% | ~ | surface/leaf 1.60x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 143 ms | 143 ms | +0.0% | [-0.5%, +0.6%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 80.4 ms | 80.4 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ | surface/leaf 1.78x |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 65.8 ms | 65.9 ms | +0.2% | [-0.8%, +1.2%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 35.6 ms | 35.8 ms | +0.4% | [+0.4%, +0.5%] | +0.0% | ~ | surface/hit 1.84x |
| `Tape/csg/signedDistance/float/host` | 13.0 ms | 13.0 ms | +0.0% | [-0.5%, +0.5%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/float/host` | 4.57 ms | 4.55 ms | -0.5% | [-0.8%, -0.2%] | - | ~ |  |
| `Tape/smooth/signedDistance/float/host` | 24.9 ms | 24.9 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/float/host` | 39.8 ms | 39.7 ms | -0.1% | [-0.2%, -0.0%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/float/host` | 1.73 ms | 1.76 ms | +1.2% | [+0.0%, +2.5%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/float/host` | 136 µs | 134 µs | -1.4% | [-4.5%, +2.0%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/float/host` | 29.9 ms | 29.9 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/float/host` | 5.66 ms | 5.64 ms | -0.3% | [-2.1%, +1.5%] | - | ~ |  |
| `Tape/chain16/signedDistance/float/host` | 16.2 ms | 16.3 ms | +0.4% | [-0.8%, +1.6%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/float/host` | 4.62 ms | 4.61 ms | -0.2% | [-1.6%, +1.1%] | - | ~ |  |
| `Tape/csg/signedDistance/double/host` | 13.1 ms | 13.2 ms | +0.9% | [-0.2%, +2.1%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/double/host` | 4.58 ms | 4.60 ms | +0.4% | [-0.4%, +1.2%] | - | ~ |  |
| `Tape/smooth/signedDistance/double/host` | 26.3 ms | 26.3 ms | -0.1% | [-1.4%, +1.3%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/double/host` | 41.5 ms | 41.6 ms | +0.2% | [-0.1%, +0.6%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/double/host` | 1.77 ms | 1.73 ms | -2.6% | [-4.2%, -1.0%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/double/host` | 273 µs | 276 µs | +1.1% | [-9.7%, +13.0%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/double/host` | 29.7 ms | 29.7 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/double/host` | 7.71 ms | 7.74 ms | +0.5% | [+0.1%, +0.9%] | - | ~ |  |
| `Tape/chain16/signedDistance/double/host` | 16.4 ms | 16.3 ms | -0.3% | [-1.9%, +1.4%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/double/host` | 7.65 ms | 7.72 ms | +0.9% | [-0.1%, +1.9%] | - | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/host` | 41.8 ms | 41.9 ms | +0.3% | [-0.1%, +0.6%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/host` | 201 ms | 201 ms | -0.0% | [-0.1%, +0.0%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/host` | 42.3 ms | 42.7 ms | +1.0% | [-0.6%, +2.6%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/host` | 213 ms | 214 ms | +0.2% | [-0.1%, +0.6%] | +0.0% | ~ |  |
| `Weld/particles/region/float/host` | 7.75 ms | 7.74 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.1 ms | 12.1 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 416 µs | 427 µs | +2.7% | [+1.3%, +4.2%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/float/host` | 920 µs | 918 µs | -0.1% | [-0.5%, +0.2%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.82 ms | 3.85 ms | +0.8% | [-2.1%, +3.8%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.25 ms | 8.41 ms | +2.0% | [+1.8%, +2.2%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.8 ms | 13.8 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `Weld/blocks/region/double/host` | 424 µs | 424 µs | -0.1% | [-0.7%, +0.4%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 973 µs | 961 µs | -1.2% | [-2.5%, +0.2%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.09 ms | 4.08 ms | -0.2% | [-2.0%, +1.6%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/host` | 5.86 ms | 5.85 ms | -0.1% | [-0.6%, +0.3%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/host` | 2.06 ms | 2.07 ms | +0.3% | [-1.3%, +2.6%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/host` | 3.95 ms | 3.94 ms | -0.2% | [-2.1%, +1.7%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/host` | 1.32 ms | 1.33 ms | +0.6% | [-0.9%, +2.2%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/float/host` | 7.59 ms | 7.65 ms | +0.7% | [+0.2%, +1.2%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/host` | 5.94 ms | 5.98 ms | +0.6% | [+0.5%, +0.8%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/host` | 2.19 ms | 2.19 ms | +0.0% | [-0.7%, +0.7%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/host` | 4.43 ms | 4.10 ms | -7.5% | [-8.6%, -6.4%] | +0.0% | faster |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/host` | 1.35 ms | 1.35 ms | -0.1% | [-0.7%, +0.5%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/double/host` | 8.94 ms | 8.82 ms | -1.3% | [-2.3%, -0.3%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1009.9 s → 1003.1 s (-0.7%), the largest peak 1674 MB → 1673 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.9 s | 9.7 s | -1.9% | 643 MB | 643 MB | +0.1% | ~ |
| `BVHRefit` | 4.6 s | 4.4 s | -2.4% | 567 MB | 567 MB | +0.0% | ~ |
| `BVHUnion` | 19.8 s | 19.6 s | -1.0% | 981 MB | 981 MB | +0.0% | ~ |
| `BVHUnionMixed` | 8.0 s | 7.8 s | -1.5% | 601 MB | 602 MB | +0.1% | ~ |
| `ClosestPrimitive` | 39.4 s | 39.1 s | -0.9% | 1519 MB | 1519 MB | +0.0% | ~ |
| `ClosestSurface` | 33.0 s | 32.8 s | -0.8% | 1329 MB | 1328 MB | -0.0% | ~ |
| `ConnectedComponents` | 18.3 s | 18.2 s | -0.9% | 971 MB | 971 MB | -0.0% | ~ |
| `Domain` | 21.2 s | 21.3 s | +0.3% | 1116 MB | 1116 MB | -0.0% | ~ |
| `DomainObject` | 19.4 s | 18.9 s | -2.5% | 1016 MB | 1016 MB | -0.0% | ~ |
| `EBGrid` | 15.3 s | 15.1 s | -1.7% | 831 MB | 832 MB | +0.0% | ~ |
| `Fused` | 28.1 s | 27.5 s | -2.2% | 1343 MB | 1342 MB | -0.1% | ~ |
| `LaunchTuning` | 44.0 s | 45.0 s | +2.3% | 1338 MB | 1339 MB | +0.1% | ~ |
| `Mesh` | 16.4 s | 16.0 s | -2.3% | 835 MB | 835 MB | +0.0% | ~ |
| `MeshBuild` | 9.1 s | 9.0 s | -1.2% | 586 MB | 586 MB | +0.0% | ~ |
| `MeshCSG` | 47.0 s | 45.5 s | -3.0% | 1399 MB | 1399 MB | +0.0% | ~ |
| `MeshClosestPoint` | 15.0 s | 14.8 s | -1.4% | 834 MB | 834 MB | +0.0% | ~ |
| `MeshIngest` | 7.4 s | 7.3 s | -2.0% | 587 MB | 587 MB | -0.0% | ~ |
| `MeshReconcile` | 7.2 s | 7.1 s | -2.5% | 590 MB | 590 MB | -0.0% | ~ |
| `MeshTape` | 48.5 s | 48.2 s | -0.8% | 1430 MB | 1430 MB | -0.0% | ~ |
| `PointCloud` | 7.7 s | 7.6 s | -1.3% | 586 MB | 587 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 4.1 s | 4.0 s | -1.8% | 498 MB | 501 MB | +0.4% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.4 s | -0.6% | 475 MB | 476 MB | +0.2% | ~ |
| `Profiles` | 5.0 s | 4.9 s | -2.0% | 559 MB | 558 MB | -0.1% | ~ |
| `QueryOrder` | 11.8 s | 11.7 s | -1.2% | 766 MB | 766 MB | +0.1% | ~ |
| `Ray` | 42.6 s | 42.5 s | -0.3% | 1369 MB | 1369 MB | +0.0% | ~ |
| `RayCSG` | 38.5 s | 38.8 s | +0.9% | 1258 MB | 1257 MB | -0.0% | ~ |
| `RayCrossing` | 55.1 s | 54.1 s | -1.7% | 1651 MB | 1651 MB | +0.0% | ~ |
| `RayParticles` | 57.5 s | 56.4 s | -2.0% | 1624 MB | 1625 MB | +0.0% | ~ |
| `RayShell` | 44.6 s | 44.2 s | -1.0% | 1320 MB | 1321 MB | +0.1% | ~ |
| `Regions` | 35.6 s | 36.2 s | +1.8% | 1286 MB | 1286 MB | +0.0% | ~ |
| `Render` | 42.9 s | 42.7 s | -0.6% | 1320 MB | 1320 MB | +0.0% | ~ |
| `RenderSection` | 35.3 s | 35.1 s | -0.4% | 1286 MB | 1286 MB | +0.0% | ~ |
| `ShapeFamilies` | 8.8 s | 8.7 s | -0.4% | 585 MB | 585 MB | +0.0% | ~ |
| `Shapes` | 9.6 s | 9.6 s | -0.1% | 601 MB | 601 MB | -0.0% | ~ |
| `SphereCloudBVH` | 5.1 s | 5.1 s | -1.2% | 584 MB | 586 MB | +0.5% | ~ |
| `SphereCloudRays` | 33.8 s | 33.6 s | -0.4% | 1294 MB | 1293 MB | -0.1% | ~ |
| `SphereContacts` | 4.5 s | 4.5 s | -0.3% | 550 MB | 552 MB | +0.5% | ~ |
| `SurfaceParts` | 49.1 s | 49.2 s | +0.3% | 1674 MB | 1673 MB | -0.0% | ~ |
| `Tape` | 20.2 s | 20.6 s | +2.0% | 1076 MB | 1076 MB | -0.0% | ~ |
| `TapeBVHUnion` | 18.5 s | 18.4 s | -0.9% | 947 MB | 946 MB | -0.0% | ~ |
| `Weld` | 33.0 s | 33.1 s | +0.4% | 1288 MB | 1288 MB | +0.0% | ~ |
| `WeldedUnion` | 31.6 s | 31.7 s | +0.2% | 1293 MB | 1293 MB | -0.0% | ~ |
| **all, in both** | 1009.9 s | 1003.1 s | -0.7% | 1674 MB | 1673 MB | -0.0% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

The head's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (5 cases): DomainObject/partsWhole/labels/float/host, MeshTape/tape/firstCrossing/float/host, PointCloudHashGrid/sphere/build/float/host, Regions/assembly/firstRegionChange/double/host, WeldedUnion/blocks-bvh-random/signedDistance/float/host

These probes compiled to the same code on both sides and were not run (130 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ConnectedComponents (4), EBGrid (12), Mesh (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), Profiles (8), QueryOrder (6), ShapeFamilies (24), Shapes (20)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 72080d04
base-fingerprint: 53a12547d4486d6bbf6e4e05e299ca1f89457555
head: 26c78ea9
head-fingerprint: 516e6c7e1e2e9429d47a2f320e1b9acf523312ff
cases: 378
rounds: 2
reps: 3
date: 2026-12-26
-->

## Device comparison (CUDA): green

**Accepted:** -

`26c78ea9` against `72080d04` (72080d04b6015b442db0b99c3d6fd413f22cae3c), 2026-12-26.

**VERDICT: no regression (0 major, 0 minor across 378 cases)**

Performance comparison: 0 major, 0 minor, 19 faster, 0 differ, 0 lost, 378 cases

- base: 72080d04 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 26c78ea9 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/hostdevice` | 345 µs | 346 µs | +0.1% | [-0.0%, +0.3%] | - | ~ | device 10.5x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/float/hostdevice` | 1.51 ms | 1.51 ms | -0.3% | [-0.5%, -0.2%] | - | ~ | device 5.2x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/hostdevice` | 51.2 ms | 51.2 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 3.8x faster than the host |
| `ClosestPrimitive/csg/closestPrimitive/double/hostdevice` | 1.31 ms | 1.31 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 2.8x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/double/hostdevice` | 5.46 ms | 5.45 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 1.5x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/hostdevice` | 498 ms | 499 ms | +0.2% | [-0.3%, +0.8%] | - | ~ | device 0.4x faster than the host |
| `ClosestSurface/cloud/closestSurface/float/hostdevice` | 19.9 ms | 19.9 ms | +0.1% | [+0.1%, +0.1%] | - | ~ | device 3.5x faster than the host (was 4.9x) |
| `ClosestSurface/cloud/closestLeaf/float/hostdevice` | 8.35 ms | 8.35 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 4.9x faster than the host; surface/leaf 2.39x |
| `ClosestSurface/union/closestSurface/float/hostdevice` | 15.6 ms | 15.6 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 9.1x faster than the host (was 8.3x) |
| `ClosestSurface/union/closestLeaf/float/hostdevice` | 6.20 ms | 6.19 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 10.0x faster than the host; surface/leaf 2.52x |
| `ClosestSurface/cloud/closestSurface/double/hostdevice` | 147 ms | 144 ms | -2.2% | [-3.1%, -1.4%] | - | ~ | device 0.5x faster than the host (was 0.5x) |
| `ClosestSurface/cloud/closestLeaf/double/hostdevice` | 60.0 ms | 60.0 ms | +0.0% | [+0.0%, +0.1%] | - | ~ | device 0.7x faster than the host; surface/leaf 2.40x |
| `ClosestSurface/union/closestSurface/double/hostdevice` | 71.6 ms | 71.9 ms | +0.5% | [+0.1%, +1.0%] | - | ~ | device 1.8x faster than the host |
| `ClosestSurface/union/closestLeaf/double/hostdevice` | 28.0 ms | 28.0 ms | -0.1% | [-0.3%, +0.0%] | - | ~ | device 2.3x faster than the host; surface/leaf 2.57x |
| `Domain/particles/labels/float/hostdevice` | 4.04 ms | 4.05 ms | +0.4% | [-0.3%, +1.1%] | - | ~ | device 3.4x faster than the host |
| `Domain/particles/labelAt/float/hostdevice` | 2.74 ms | 2.75 ms | +0.3% | [-0.1%, +0.8%] | - | ~ | device 2.5x faster than the host |
| `Domain/particles/surfaceGroups/float/hostdevice` | 113 µs | 114 µs | +1.5% | [-0.7%, +3.6%] | - | ~ | device 12.9x faster than the host |
| `Domain/particles/labels/double/hostdevice` | 7.07 ms | 7.01 ms | -0.8% | [-2.1%, +0.4%] | - | ~ | device 2.0x faster than the host |
| `Domain/particles/labelAt/double/hostdevice` | 3.36 ms | 3.38 ms | +0.5% | [-0.0%, +1.0%] | - | ~ | device 2.1x faster than the host |
| `Domain/particles/surfaceGroups/double/hostdevice` | 118 µs | 116 µs | -1.2% | [-2.6%, +0.1%] | - | ~ | device 12.8x faster than the host |
| `DomainObject/partsWhole/labels/float/hostdevice` | 12.4 ms | 12.4 ms | +0.2% | [-0.3%, +0.7%] | - | ~ | device 3.5x faster than the host |
| `DomainObject/partsWhole/labelAt/float/hostdevice` | 8.93 ms | 8.91 ms | -0.2% | [-0.2%, -0.2%] | - | ~ | device 2.6x faster than the host |
| `DomainObject/partsOwn/labels/float/hostdevice` | 271 µs | 273 µs | +1.0% | [+0.6%, +1.4%] | - | ~ | device 2.4x faster than the host; whole/own 45.39x |
| `DomainObject/partsOwn/labelAt/float/hostdevice` | 167 µs | 168 µs | +0.8% | [+0.3%, +1.3%] | - | ~ | device 2.0x faster than the host; whole/own 52.91x |
| `DomainObject/partsWhole/labels/double/hostdevice` | 19.1 ms | 19.1 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 2.4x faster than the host |
| `DomainObject/partsWhole/labelAt/double/hostdevice` | 11.0 ms | 11.0 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 2.1x faster than the host |
| `DomainObject/partsOwn/labels/double/hostdevice` | 387 µs | 384 µs | -0.9% | [-1.2%, -0.5%] | - | ~ | device 1.8x faster than the host (was 1.7x); whole/own 49.73x |
| `DomainObject/partsOwn/labelAt/double/hostdevice` | 230 µs | 230 µs | -0.2% | [-0.6%, +0.3%] | - | ~ | device 1.5x faster than the host (was 1.6x); whole/own 47.77x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/hostdevice` | 7.95 ms | 7.92 ms | -0.4% | [-1.2%, +0.5%] | +0.0% | ~ | device 13.1x faster than the host |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/hostdevice` | 7.50 ms | 7.51 ms | +0.1% | [-1.6%, +1.9%] | +0.0% | ~ | device 12.8x faster than the host; grid/morton 1.05x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/hostdevice` | 12.4 ms | 12.4 ms | +0.6% | [+0.3%, +1.0%] | +0.0% | ~ | device 9.7x faster than the host; grid/shuffled 0.64x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/hostdevice` | 202 ms | 203 ms | +0.1% | [-1.3%, +1.5%] | +0.0% | ~ | device 0.5x faster than the host |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/hostdevice` | 153 ms | 151 ms | -1.2% | [-3.2%, +0.8%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.34x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/hostdevice` | 264 ms | 265 ms | +0.3% | [-1.5%, +2.2%] | +0.0% | ~ | device 0.5x faster than the host; grid/shuffled 0.76x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/hostdevice` | 27.0 ms | 27.1 ms | +0.3% | [-0.1%, +0.6%] | +0.0% | ~ | device 4.0x faster than the host |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/hostdevice` | 29.2 ms | 29.2 ms | -0.3% | [-0.8%, +0.2%] | +0.0% | ~ | device 3.4x faster than the host; grid/morton 0.93x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/hostdevice` | 61.7 ms | 61.6 ms | -0.2% | [-0.3%, -0.0%] | +0.0% | ~ | device 3.0x faster than the host (was 2.4x); grid/shuffled 0.44x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/hostdevice` | 205 ms | 202 ms | -1.3% | [-2.6%, -0.1%] | +0.0% | ~ | device 0.5x faster than the host |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/hostdevice` | 159 ms | 155 ms | -2.4% | [-4.9%, +0.1%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.31x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/hostdevice` | 252 ms | 250 ms | -0.9% | [-2.9%, +1.1%] | +0.0% | ~ | device 0.6x faster than the host; grid/shuffled 0.81x |
| `Fused/csg/signedDistance/float/hostdevice` | 48.1 µs | 47.9 µs | -0.4% | [-0.5%, -0.3%] | - | ~ | device 24.4x faster than the host; tape/fused 4.79x |
| `Fused/smooth/signedDistance/float/hostdevice` | 49.9 µs | 49.9 µs | +0.0% | [-0.6%, +0.7%] | - | ~ | device 43.5x faster than the host; tape/fused 7.65x |
| `Fused/chain16/signedDistance/float/hostdevice` | 47.8 µs | 48.1 µs | +0.7% | [+0.3%, +1.0%] | - | ~ | device 8.6x faster than the host (was 9.3x); tape/fused 10.64x |
| `Fused/drilled-mesh/signedDistance/float/hostdevice` | 12.2 ms | 12.3 ms | +0.4% | [-0.0%, +0.8%] | - | ~ | device 9.6x faster than the host; tape/fused 2.54x |
| `Fused/drilled-mesh-tape/signedDistance/float/hostdevice` | 31.3 ms | 31.2 ms | -0.3% | [-0.5%, -0.0%] | - | ~ | device 4.2x faster than the host (was 3.8x) |
| `Fused/csg/signedDistance/double/hostdevice` | 809 µs | 810 µs | +0.1% | [-0.0%, +0.3%] | - | ~ | device 1.5x faster than the host; tape/fused 1.06x |
| `Fused/smooth/signedDistance/double/hostdevice` | 1.55 ms | 1.55 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.6x faster than the host; tape/fused 1.12x |
| `Fused/chain16/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 0.6x faster than the host; tape/fused 1.01x |
| `Fused/drilled-mesh/signedDistance/double/hostdevice` | 261 ms | 260 ms | -0.5% | [-1.8%, +0.7%] | - | ~ | device 0.5x faster than the host; tape/fused 1.10x |
| `Fused/drilled-mesh-tape/signedDistance/double/hostdevice` | 289 ms | 286 ms | -0.8% | [-1.8%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 5.99 ms | 6.03 ms | +0.7% | [-1.5%, +2.9%] | +0.0% | ~ | device 14.6x faster than the host (was 15.7x) |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 5.97 ms | 6.01 ms | +0.6% | [-1.1%, +2.3%] | +0.0% | ~ | device 14.7x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 6.11 ms | 6.05 ms | -0.9% | [-2.6%, +0.8%] | +0.0% | ~ | device 14.6x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 6.09 ms | 6.21 ms | +2.1% | [+1.1%, +3.0%] | +0.0% | ~ | device 14.3x faster than the host; default/this 0.97x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 730 µs | 732 µs | +0.3% | [-0.3%, +0.9%] | +0.0% | ~ | device 3.5x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.82 ms | 1.83 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.40x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.09 ms | 1.08 ms | -0.2% | [-0.2%, -0.2%] | +0.0% | ~ | device 2.4x faster than the host; default/this 0.67x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 854 µs | 857 µs | +0.4% | [-0.4%, +1.3%] | +0.0% | ~ | device 3.0x faster than the host; default/this 0.85x |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 726 µs | 728 µs | +0.3% | [-0.1%, +0.7%] | +0.0% | ~ | device 12.1x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 814 µs | 811 µs | -0.3% | [-0.4%, -0.2%] | +0.0% | ~ | device 10.9x faster than the host; default/this 0.90x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 727 µs | 723 µs | -0.6% | [-1.0%, -0.2%] | +0.0% | ~ | device 12.3x faster than the host; default/this 1.01x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 718 µs | 720 µs | +0.3% | [-0.1%, +0.8%] | +0.0% | ~ | device 12.1x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 147 ms | 150 ms | +2.0% | [+1.3%, +2.8%] | +0.0% | ~ | device 0.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 143 ms | 145 ms | +1.9% | [+0.5%, +3.3%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.03x |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 148 ms | 147 ms | -0.7% | [-1.7%, +0.3%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.02x |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 148 ms | 148 ms | +0.2% | [-3.1%, +3.6%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.01x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.41 ms | 1.40 ms | -0.2% | [-0.4%, -0.0%] | +0.0% | ~ | device 1.9x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 2.82 ms | 2.81 ms | -0.4% | [-1.1%, +0.2%] | +0.0% | ~ | device 1.0x faster than the host; default/this 0.50x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.96 ms | 1.95 ms | -0.2% | [-0.5%, +0.2%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.72x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.59 ms | 1.59 ms | +0.2% | [+0.0%, +0.3%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.88x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.25 ms | 7.23 ms | -0.2% | [-1.0%, +0.6%] | +0.0% | ~ | device 1.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.29 ms | 7.36 ms | +0.9% | [+0.1%, +1.8%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.98x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.22 ms | 7.28 ms | +0.8% | [+0.2%, +1.3%] | +0.0% | ~ | device 1.3x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.31 ms | 7.28 ms | -0.5% | [-1.0%, -0.0%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `MeshBuild/armadillo/build-morton/float/hostdevice` | 3.85 ms | 3.72 ms | -3.3% | [-3.6%, -2.9%] | +0.0% | faster | device 2.3x faster than the host |
| `MeshBuild/armadillo/query-morton-morton/float/hostdevice` | 8.62 ms | 8.67 ms | +0.6% | [-1.9%, +3.2%] | - | ~ | device 14.4x faster than the host |
| `MeshBuild/armadillo/query-morton-random/float/hostdevice` | 17.1 ms | 17.2 ms | +0.7% | [-0.3%, +1.8%] | - | ~ | device 11.4x faster than the host (was 9.7x) |
| `MeshBuild/armadillo/build-morton/double/hostdevice` | 4.99 ms | 4.70 ms | -5.9% | [-6.3%, -5.5%] | +0.0% | faster | device 2.7x faster than the host (was 2.5x) |
| `MeshBuild/armadillo/query-morton-morton/double/hostdevice` | 204 ms | 202 ms | -1.0% | [-1.3%, -0.8%] | - | ~ | device 0.6x faster than the host |
| `MeshBuild/armadillo/query-morton-random/double/hostdevice` | 327 ms | 327 ms | +0.0% | [-1.4%, +1.4%] | - | ~ | device 0.5x faster than the host |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.05 ms | 2.03 ms | -0.8% | [-1.3%, -0.2%] | - | ~ | device 4.2x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.45 ms | 3.48 ms | +0.7% | [+0.1%, +1.3%] | - | ~ | device 3.0x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.05 ms | 6.04 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 3.9x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 64.1 ms | 64.1 ms | +0.1% | [-0.5%, +0.7%] | - | ~ | device 3.1x faster than the host (was 3.4x) |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 94.6 ms | 92.1 ms | -2.6% | [-3.7%, -1.6%] | - | ~ | device 2.3x faster than the host (was 2.5x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 243 ms | 234 ms | -3.8% | [-4.7%, -2.9%] | - | faster | device 3.4x faster than the host (was 3.3x) |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 18.5 ms | 18.4 ms | -0.8% | [-1.9%, +0.4%] | - | ~ | device 2.6x faster than the host; tape/fused 3.49x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 20.2 ms | 20.1 ms | -0.7% | [-1.5%, +0.2%] | - | ~ | device 2.8x faster than the host; tape/fused 4.58x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 49.7 ms | 49.2 ms | -1.0% | [-1.9%, -0.2%] | - | ~ | device 5.1x faster than the host; tape/fused 4.75x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 21.7 ms | 21.3 ms | -1.9% | [-7.6%, +4.5%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 38.5 ms | 38.4 ms | -0.2% | [-0.9%, +0.4%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 41.2 ms | 41.2 ms | +0.0% | [-2.8%, +2.9%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 552 ms | 534 ms | -3.2% | [-8.9%, +3.4%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 845 ms | 860 ms | +1.9% | [+0.1%, +3.7%] | - | ~ | device 0.3x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.97 s | 1.94 s | -1.5% | [-2.7%, -0.2%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 188 ms | 177 ms | -5.7% | [-9.1%, -2.3%] | - | faster | device 0.3x faster than the host (was 0.3x); tape/fused 3.02x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 289 ms | 281 ms | -3.0% | [-9.4%, +3.9%] | - | ~ | device 0.2x faster than the host; tape/fused 3.07x (was 2.92x) |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 501 ms | 511 ms | +2.0% | [-3.6%, +7.7%] | - | ~ | device 0.5x faster than the host; tape/fused 3.80x (was 3.93x) |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.27 ms | 1.27 ms | +0.2% | [-0.2%, +0.6%] | - | ~ | device 8.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.27 ms | 1.27 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 8.8x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.11 ms | 2.11 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 5.4x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.50 ms | 3.50 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 5.6x faster than the host; mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.39 ms | 2.38 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.06 ms | 4.09 ms | +0.5% | [+0.4%, +0.7%] | - | ~ | device 3.7x faster than the host; mesh/tape 0.52x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.74 ms | 3.73 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 5.4x faster than the host; mesh/view 0.34x |
| `MeshTape/view/frame/float/hostdevice` | 5.35 ms | 5.33 ms | -0.3% | [-0.8%, +0.1%] | - | ~ | device 3.1x faster than the host; mesh/view 0.40x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 28.0 ms | 28.0 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 27.9 ms | 27.9 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.6 ms | 24.2 ms | -1.3% | [-1.7%, -1.0%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.3 ms | 40.2 ms | -0.4% | [-0.7%, -0.1%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.4 ms | 28.3 ms | -0.5% | [-0.8%, -0.1%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 31.0 ms | 30.9 ms | -0.4% | [-1.3%, +0.6%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.3 ms | 40.4 ms | +0.3% | [-0.2%, +0.9%] | - | ~ | device 0.5x faster than the host; mesh/view 0.69x |
| `MeshTape/view/frame/double/hostdevice` | 33.8 ms | 33.7 ms | -0.3% | [-0.7%, +0.1%] | - | ~ | device 0.5x faster than the host; mesh/view 0.72x |
| `PointCloudBVH/uniform/closest-morton/float/hostdevice` | 680 µs | 677 µs | -0.4% | [-0.6%, -0.1%] | - | ~ | device 11.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/float/hostdevice` | 1.82 ms | 1.82 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 5.7x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/float/hostdevice` | 997 µs | 995 µs | -0.2% | [-0.3%, -0.1%] | - | ~ | device 9.4x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/float/hostdevice` | 4.60 ms | 4.61 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/float/hostdevice` | 2.97 ms | 2.97 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/uniform/closest-morton/double/hostdevice` | 7.11 ms | 7.08 ms | -0.5% | [-0.7%, -0.2%] | - | ~ | device 1.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/double/hostdevice` | 7.78 ms | 7.79 ms | +0.1% | [-0.4%, +0.7%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/double/hostdevice` | 13.3 ms | 13.4 ms | +0.1% | [-0.2%, +0.3%] | - | ~ | device 0.8x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/double/hostdevice` | 20.9 ms | 20.9 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 1.3x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/double/hostdevice` | 11.9 ms | 11.9 ms | +0.3% | [+0.3%, +0.4%] | - | ~ | device 1.4x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/float/hostdevice` | 1.46 ms | 1.47 ms | +0.7% | [-0.6%, +2.1%] | - | ~ | device 6.4x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/float/hostdevice` | 3.87 ms | 3.87 ms | +0.1% | [-0.3%, +0.4%] | - | ~ | device 3.3x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/float/hostdevice` | 525 µs | 525 µs | -0.0% | [-0.4%, +0.3%] | - | ~ | device 15.7x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/float/hostdevice` | 4.56 ms | 4.58 ms | +0.4% | [-0.1%, +0.8%] | - | ~ | device 6.6x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/float/hostdevice` | 4.24 ms | 4.24 ms | -0.1% | [-1.7%, +1.5%] | - | ~ | device 5.3x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/double/hostdevice` | 8.05 ms | 8.13 ms | +1.0% | [+0.7%, +1.3%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/double/hostdevice` | 15.7 ms | 15.7 ms | +0.3% | [-0.0%, +0.6%] | - | ~ | device 0.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/double/hostdevice` | 4.02 ms | 4.00 ms | -0.5% | [-0.8%, -0.2%] | - | ~ | device 2.1x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/double/hostdevice` | 17.4 ms | 17.5 ms | +0.4% | [+0.2%, +0.6%] | - | ~ | device 1.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/double/hostdevice` | 14.9 ms | 15.0 ms | +0.6% | [-0.4%, +1.7%] | - | ~ | device 1.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/float/hostdevice` | 1.59 ms | 1.59 ms | +0.0% | [-0.4%, +0.5%] | - | ~ | device 10.3x faster than the host |
| `PointCloudBVH/sphere/closest-random/float/hostdevice` | 4.62 ms | 4.66 ms | +0.7% | [+0.6%, +0.8%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/float/hostdevice` | 833 µs | 830 µs | -0.4% | [-1.2%, +0.3%] | - | ~ | device 10.3x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/float/hostdevice` | 2.86 ms | 2.86 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 6.9x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/float/hostdevice` | 4.12 ms | 4.15 ms | +0.8% | [+0.1%, +1.4%] | - | ~ | device 5.4x faster than the host |
| `PointCloudBVH/sphere/closest-morton/double/hostdevice` | 16.6 ms | 16.5 ms | -0.9% | [-1.8%, +0.1%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/closest-random/double/hostdevice` | 21.0 ms | 21.1 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 1.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/double/hostdevice` | 8.93 ms | 8.97 ms | +0.5% | [+0.2%, +0.7%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/double/hostdevice` | 14.5 ms | 14.6 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/double/hostdevice` | 20.2 ms | 20.1 ms | -0.4% | [-0.6%, -0.1%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/float/hostdevice` | 2.76 ms | 2.75 ms | -0.2% | [-1.3%, +0.9%] | - | ~ | device 4.6x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/float/hostdevice` | 6.74 ms | 6.73 ms | -0.0% | [-0.6%, +0.5%] | - | ~ | device 2.3x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/float/hostdevice` | 1.38 ms | 1.38 ms | -0.1% | [-0.7%, +0.5%] | - | ~ | device 6.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/float/hostdevice` | 2.72 ms | 2.71 ms | -0.3% | [-0.8%, +0.1%] | - | ~ | device 7.9x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/float/hostdevice` | 6.44 ms | 6.43 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 3.0x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/double/hostdevice` | 33.6 ms | 34.1 ms | +1.2% | [+0.2%, +2.2%] | - | ~ | device 0.4x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/double/hostdevice` | 68.2 ms | 68.3 ms | +0.2% | [-0.2%, +0.5%] | - | ~ | device 0.2x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/double/hostdevice` | 18.4 ms | 18.4 ms | +0.2% | [-0.7%, +1.1%] | - | ~ | device 0.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/double/hostdevice` | 20.8 ms | 20.7 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 1.0x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/double/hostdevice` | 38.0 ms | 38.8 ms | +2.1% | [-0.2%, +4.4%] | - | ~ | device 0.5x faster than the host |
| `PointCloudBVHBuild/uniform/build/float/hostdevice` | 6.25 ms | 5.65 ms | -9.6% | [-9.9%, -9.3%] | +0.0% | faster | device 6.3x faster than the host (was 5.7x) |
| `PointCloudBVHBuild/uniform/rebuild/float/hostdevice` | 4.75 ms | 4.16 ms | -12.4% | [-12.6%, -12.1%] | +0.0% | faster | device 8.1x faster than the host (was 7.1x) |
| `PointCloudBVHBuild/uniform/build/double/hostdevice` | 7.36 ms | 6.88 ms | -6.6% | [-7.2%, -5.9%] | +0.0% | faster | device 5.7x faster than the host (was 5.3x) |
| `PointCloudBVHBuild/uniform/rebuild/double/hostdevice` | 5.33 ms | 4.89 ms | -8.4% | [-8.7%, -8.0%] | +0.0% | faster | device 7.7x faster than the host (was 7.0x) |
| `PointCloudHashGridBuild/uniform/build/float/hostdevice` | 2.34 ms | 2.15 ms | -8.0% | [-8.4%, -7.7%] | +0.0% | faster | device 4.2x faster than the host (was 3.9x) |
| `PointCloudHashGridBuild/uniform/rebuild/float/hostdevice` | 1.53 ms | 1.25 ms | -18.1% | [-19.2%, -17.1%] | +0.0% | faster | device 7.3x faster than the host (was 5.9x) |
| `PointCloudHashGridBuild/uniform/build/double/hostdevice` | 2.95 ms | 2.44 ms | -17.4% | [-17.5%, -17.3%] | +0.0% | faster | device 4.2x faster than the host (was 3.4x) |
| `PointCloudHashGridBuild/uniform/rebuild/double/hostdevice` | 1.96 ms | 1.41 ms | -28.0% | [-28.2%, -27.9%] | +0.0% | faster | device 7.2x faster than the host (was 5.2x) |
| `QueryOrder/random/mortonOrder/float/hostdevice` | 7.25 ms | 6.71 ms | -7.4% | [-7.8%, -7.1%] | - | faster | device 8.7x faster than the host (was 8.1x) |
| `QueryOrder/armadillo/distance-arrived/float/hostdevice` | 5.75 ms | 5.79 ms | +0.7% | [-0.6%, +2.1%] | +0.0% | ~ | device 7.8x faster than the host |
| `QueryOrder/armadillo/distance-ordered/float/hostdevice` | 5.00 ms | 5.05 ms | +1.0% | [+0.6%, +1.4%] | +0.0% | ~ | device 7.9x faster than the host; arrived/ordered 1.15x |
| `QueryOrder/random/mortonOrder/double/hostdevice` | 7.93 ms | 6.79 ms | -14.4% | [-14.6%, -14.2%] | - | faster | device 8.8x faster than the host (was 7.5x) |
| `QueryOrder/armadillo/distance-arrived/double/hostdevice` | 104 ms | 102 ms | -1.2% | [-2.5%, +0.1%] | +0.0% | ~ | device 0.5x faster than the host |
| `QueryOrder/armadillo/distance-ordered/double/hostdevice` | 72.6 ms | 70.7 ms | -2.6% | [-4.0%, -1.2%] | +0.0% | ~ | device 0.6x faster than the host; arrived/ordered 1.45x |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 660 µs | 659 µs | -0.1% | [-1.5%, +1.3%] | - | ~ | device 12.2x faster than the host; hand/api 0.93x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.27 ms | 1.27 ms | -0.6% | [-0.8%, -0.5%] | - | ~ | device 8.7x faster than the host; hand/api 0.94x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 614 µs | 613 µs | -0.2% | [-1.5%, +1.1%] | - | ~ | device 11.9x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.19 ms | 1.19 ms | +0.3% | [-0.1%, +0.7%] | - | ~ | device 8.3x faster than the host |
| `Ray/mesh/intersects-morton/float/hostdevice` | 571 µs | 577 µs | +1.0% | [-0.3%, +2.3%] | - | ~ | device 10.4x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.08 ms | 1.09 ms | +0.6% | [+0.3%, +1.0%] | - | ~ | device 7.6x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.17 ms | 1.16 ms | -0.9% | [-1.5%, -0.2%] | - | ~ | device 7.5x faster than the host; triangles/polygons 0.57x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.45 ms | 2.45 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 5.4x faster than the host; triangles/polygons 0.52x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.04 ms | 1.04 ms | -0.3% | [-0.8%, +0.3%] | - | ~ | device 7.7x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.14 ms | 2.15 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 5.8x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 628 µs | 612 µs | -2.6% | [-5.3%, +0.2%] | - | ~ | device 2.4x faster than the host; tape/fused 1.20x (was 1.16x) |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 727 µs | 665 µs | -8.5% | [-8.7%, -8.3%] | - | faster | device 2.7x faster than the host (was 2.5x); tape/fused 1.33x (was 1.22x) |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 730 µs | 734 µs | +0.5% | [+0.3%, +0.7%] | - | ~ | device 3.4x faster than the host |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 889 µs | 884 µs | -0.6% | [-1.4%, +0.1%] | - | ~ | device 3.3x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 17.3 ms | 17.3 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 0.5x faster than the host; hand/api 0.97x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 27.9 ms | 27.8 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 0.4x faster than the host; hand/api 0.98x |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 16.8 ms | 16.8 ms | +0.2% | [-0.6%, +0.9%] | - | ~ | device 0.5x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 27.1 ms | 27.3 ms | +0.7% | [+0.2%, +1.1%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh/intersects-morton/double/hostdevice` | 14.7 ms | 14.6 ms | -0.8% | [-1.0%, -0.7%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 24.0 ms | 24.0 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 15.3 ms | 15.2 ms | -0.8% | [-1.9%, +0.3%] | - | ~ | device 0.6x faster than the host; triangles/polygons 1.14x |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 22.5 ms | 22.5 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 0.6x faster than the host; triangles/polygons 1.23x |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 13.2 ms | 13.2 ms | -0.3% | [-1.8%, +1.2%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 20.1 ms | 20.2 ms | +0.7% | [+0.1%, +1.3%] | - | ~ | device 0.6x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.25 ms | 1.25 ms | +0.2% | [-0.2%, +0.7%] | - | ~ | device 1.3x faster than the host; tape/fused 1.12x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.37 ms | 2.36 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 0.8x faster than the host; tape/fused 1.06x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.41 ms | -0.1% | [-0.4%, +0.3%] | - | ~ | device 1.9x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.51 ms | -0.1% | [-0.4%, +0.3%] | - | ~ | device 1.2x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.54 ms | 2.54 ms | -0.3% | [-0.5%, -0.2%] | - | ~ | device 2.5x faster than the host; marched/traced 3.55x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.98 ms | 2.98 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 2.3x faster than the host; marched/traced 4.65x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 8.99 ms | 9.01 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 4.8x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.9 ms | 13.9 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 3.6x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.42 ms | 2.42 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 2.6x faster than the host; marched/traced 12.32x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 6.11 ms | 6.12 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 1.3x faster than the host; marched/traced 9.23x |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 29.8 ms | 29.8 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 2.3x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 56.4 ms | 56.5 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 2.3x faster than the host (was 2.2x) |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.78 ms | 5.76 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 1.6x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 9.77 ms | 9.79 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 6.20 ms | 6.17 ms | -0.5% | [-1.2%, +0.3%] | - | ~ | device 1.2x faster than the host; marched/traced 25.62x |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.6 ms | 10.6 ms | +0.1% | [-0.6%, +0.7%] | - | ~ | device 0.7x faster than the host; marched/traced 24.03x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 159 ms | 158 ms | -0.4% | [-2.2%, +1.4%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 259 ms | 254 ms | -1.6% | [-2.8%, -0.5%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.78 ms | 4.78 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.4x faster than the host; marched/traced 22.98x |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.4 ms | 12.3 ms | -0.3% | [-0.5%, -0.0%] | - | ~ | device 0.7x faster than the host; marched/traced 17.79x |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 113 ms | 110 ms | -2.3% | [-3.7%, -1.0%] | - | ~ | device 0.6x faster than the host (was 0.6x) |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 213 ms | 219 ms | +2.7% | [+1.4%, +4.0%] | - | ~ | device 0.5x faster than the host (was 0.6x) |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 16.8 ms | 16.8 ms | +0.4% | [-0.2%, +1.0%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 23.5 ms | 23.5 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 0.6x faster than the host (was 0.6x) |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 664 µs | 665 µs | +0.2% | [-0.2%, +0.6%] | - | ~ | device 12.1x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.27 ms | 1.26 ms | -0.7% | [-1.3%, -0.2%] | - | ~ | device 8.8x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 660 µs | 664 µs | +0.7% | [-0.2%, +1.5%] | - | ~ | device 12.2x faster than the host; hit/crossing 1.00x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.26 ms | 1.27 ms | +0.8% | [+0.7%, +0.8%] | - | ~ | device 8.8x faster than the host; hit/crossing 0.99x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 694 µs | 697 µs | +0.4% | [+0.0%, +0.8%] | - | ~ | device 3.7x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 879 µs | 881 µs | +0.2% | [-0.2%, +0.7%] | - | ~ | device 3.4x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 593 µs | 594 µs | +0.1% | [-0.2%, +0.4%] | - | ~ | device 3.4x faster than the host; hit/crossing 1.17x |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 619 µs | 620 µs | +0.1% | [-0.4%, +0.7%] | - | ~ | device 3.8x faster than the host; hit/crossing 1.42x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.69 ms | 4.69 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 6.9x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.2 ms | 10.2 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 4.0x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.08 ms | 4.09 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 6.9x faster than the host; hit/crossing 1.15x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 8.94 ms | 8.91 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 4.1x faster than the host; hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 58.4 ms | 57.0 ms | -2.3% | [-5.1%, +0.6%] | - | ~ | device 3.0x faster than the host (was 3.3x) |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 83.1 ms | 83.7 ms | +0.7% | [-0.4%, +1.9%] | - | ~ | device 2.2x faster than the host (was 2.5x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 47.5 ms | 47.6 ms | +0.3% | [-0.2%, +0.9%] | - | ~ | device 3.0x faster than the host; hit/crossing 1.20x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 62.7 ms | 62.4 ms | -0.5% | [-1.0%, -0.0%] | - | ~ | device 3.2x faster than the host (was 2.5x); hit/crossing 1.34x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 17.3 ms | 17.3 ms | -0.4% | [-1.0%, +0.2%] | - | ~ | device 0.5x faster than the host |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 27.9 ms | 28.1 ms | +0.5% | [+0.2%, +0.9%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 17.2 ms | 17.2 ms | -0.1% | [-0.7%, +0.4%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.00x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 27.9 ms | 27.8 ms | -0.4% | [-0.5%, -0.2%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.01x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.41 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 1.9x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.51 ms | -0.2% | [-0.6%, +0.1%] | - | ~ | device 1.3x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.12 ms | 1.12 ms | +0.1% | [-0.0%, +0.1%] | - | ~ | device 1.8x faster than the host; hit/crossing 1.26x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.17 ms | 1.17 ms | +0.1% | [-0.3%, +0.4%] | - | ~ | device 2.1x faster than the host; hit/crossing 2.15x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 64.1 ms | 63.9 ms | -0.3% | [-1.0%, +0.4%] | - | ~ | device 0.5x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 121 ms | 121 ms | -0.5% | [-1.8%, +0.9%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 57.6 ms | 57.8 ms | +0.3% | [-0.0%, +0.7%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.11x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 112 ms | 110 ms | -2.2% | [-3.3%, -1.1%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.10x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 453 ms | 469 ms | +3.6% | [-7.1%, +15.2%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 716 ms | 704 ms | -1.7% | [-2.0%, -1.5%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 390 ms | 378 ms | -3.0% | [-8.4%, +2.8%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.24x (was 1.16x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 535 ms | 534 ms | -0.2% | [-3.3%, +3.0%] | - | ~ | device 0.3x faster than the host; hit/crossing 1.32x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.62 ms | 3.64 ms | +0.6% | [-2.1%, +3.4%] | - | ~ | device 0.9x faster than the host; marched/traced 3.32x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.75 ms | 4.79 ms | +0.8% | [-0.2%, +1.8%] | - | ~ | device 0.7x faster than the host; marched/traced 5.58x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.1 ms | 12.1 ms | -0.1% | [-0.7%, +0.6%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.7 ms | 26.7 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.25 ms | 1.24 ms | -0.6% | [-1.8%, +0.5%] | - | ~ | device 1.8x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.84 ms | 1.83 ms | -1.0% | [-2.9%, +0.9%] | - | ~ | device 1.3x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 92.7 µs | 91.2 µs | -1.6% | [-2.6%, -0.6%] | - | ~ | device 8.4x faster than the host (was 7.9x) |
| `RayParticles/armadillo/step-random/float/hostdevice` | 144 µs | 143 µs | -0.8% | [-1.4%, -0.3%] | - | ~ | device 5.9x faster than the host (was 6.4x) |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 820 µs | 823 µs | +0.4% | [+0.1%, +0.8%] | - | ~ | device 2.9x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 960 µs | 961 µs | +0.1% | [-0.2%, +0.3%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 35.6 ms | 34.6 ms | -3.0% | [-5.1%, -0.8%] | - | ~ | device 0.1x faster than the host; marched/traced 3.52x (was 3.40x) |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 36.0 ms | 35.7 ms | -0.8% | [-1.1%, -0.6%] | - | ~ | device 0.1x faster than the host; marched/traced 6.41x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 121 ms | 122 ms | +0.5% | [-1.2%, +2.1%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 228 ms | 229 ms | +0.4% | [-0.3%, +1.2%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 16.0 ms | 16.2 ms | +1.7% | [-4.7%, +5.0%] | - | ~ | device 0.1x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 21.2 ms | 21.2 ms | -0.0% | [-1.1%, +1.1%] | - | ~ | device 0.1x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.12 ms | 1.06 ms | -5.5% | [-15.7%, +6.6%] | - | ~ | device 0.7x faster than the host |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.23 ms | 2.20 ms | -1.2% | [-3.4%, +1.2%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 5.97 ms | 5.97 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.74 ms | 6.72 ms | -0.3% | [-0.7%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 23.3 ms | 23.2 ms | -0.4% | [-0.8%, -0.0%] | - | ~ | device 2.0x faster than the host; marched/traced 2.72x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.4 ms | 28.4 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 1.7x faster than the host; marched/traced 3.79x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 63.3 ms | 63.1 ms | -0.3% | [-0.6%, +0.0%] | - | ~ | device 3.5x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 106 ms | 107 ms | +1.3% | [+0.6%, +2.0%] | - | ~ | device 2.2x faster than the host |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 13.8 ms | 13.8 ms | -0.0% | [-0.8%, +0.8%] | - | ~ | device 3.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.4 ms | 17.5 ms | +0.7% | [+0.4%, +1.0%] | - | ~ | device 2.8x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 310 ms | 307 ms | -0.9% | [-5.0%, +3.6%] | - | ~ | device 0.2x faster than the host; marched/traced 1.81x |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 344 ms | 353 ms | +2.6% | [-0.7%, +6.0%] | - | ~ | device 0.1x faster than the host; marched/traced 2.82x |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 568 ms | 555 ms | -2.4% | [-4.9%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 985 ms | 995 ms | +1.0% | [-0.6%, +2.6%] | - | ~ | device 0.2x faster than the host |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 185 ms | 189 ms | +2.0% | [-2.1%, +6.5%] | - | ~ | device 0.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 237 ms | 238 ms | +0.4% | [-4.5%, +5.6%] | - | ~ | device 0.2x faster than the host |
| `Regions/particles/region/float/hostdevice` | 2.75 ms | 2.75 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 2.7x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.67 ms | 3.67 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 3.5x faster than the host |
| `Regions/particles/regionByRegion/float/hostdevice` | 92.0 ms | 91.8 ms | -0.2% | [-0.7%, +0.4%] | - | ~ | device 3.3x faster than the host (was 4.2x); one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/hostdevice` | 3.74 ms | 3.75 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 3.5x faster than the host |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 7.56 ms | 7.56 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `Regions/assembly/firstHit/float/hostdevice` | 5.98 ms | 5.99 ms | +0.1% | [-0.2%, +0.3%] | - | ~ | device 1.3x faster than the host; regions/hit 1.26x |
| `Regions/particles/region/double/hostdevice` | 3.93 ms | 3.96 ms | +0.8% | [-0.0%, +1.6%] | - | ~ | device 1.9x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.80 ms | 5.79 ms | -0.2% | [-0.4%, +0.0%] | - | ~ | device 2.2x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 121 ms | 121 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 2.5x faster than the host (was 2.6x); one-pass/each 0.05x |
| `Regions/particles/domainLabels/double/hostdevice` | 5.84 ms | 5.81 ms | -0.6% | [-0.8%, -0.4%] | - | ~ | device 2.3x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 14.8 ms | 14.8 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 1.0x faster than the host |
| `Regions/assembly/firstHit/double/hostdevice` | 12.1 ms | 12.1 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 0.7x faster than the host; regions/hit 1.23x |
| `Render/csg/frame/float/hostdevice` | 2.59 ms | 2.59 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.58 ms | 2.58 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.11 ms | 2.12 ms | +0.8% | [+0.5%, +1.1%] | - | ~ | device 5.4x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.73 ms | 5.74 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.74 ms | 5.73 ms | -0.1% | [-0.4%, +0.1%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 24.2 ms | 24.1 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 0.5x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.3 ms | -0.1% | [-1.1%, +0.9%] | - | ~ | device 2.7x faster than the host (was 2.2x) |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.4 ms | 34.4 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 1.1x faster than the host (was 1.4x) |
| `SphereCloudBVH/polydisperse/closest-morton/float/hostdevice` | 886 µs | 886 µs | +0.1% | [-0.2%, +0.3%] | +0.0% | ~ | device 10.5x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/float/hostdevice` | 2.65 ms | 2.64 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ | device 4.8x faster than the host |
| `SphereCloudBVH/polydisperse/build/float/hostdevice` | 6.82 ms | 5.88 ms | -13.8% | [-13.9%, -13.7%] | +0.0% | faster | device 6.3x faster than the host (was 5.4x) |
| `SphereCloudBVH/polydisperse/rebuild/float/hostdevice` | 5.18 ms | 4.27 ms | -17.5% | [-17.9%, -17.2%] | +0.0% | faster | device 8.3x faster than the host (was 6.8x) |
| `SphereCloudBVH/polydisperse/closest-morton/double/hostdevice` | 13.1 ms | 13.1 ms | +0.3% | [-0.1%, +0.8%] | +0.0% | ~ | device 0.8x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/double/hostdevice` | 14.4 ms | 14.4 ms | +0.0% | [-1.0%, +1.0%] | +0.0% | ~ | device 1.0x faster than the host |
| `SphereCloudBVH/polydisperse/build/double/hostdevice` | 8.20 ms | 7.47 ms | -9.0% | [-9.1%, -8.9%] | +0.0% | faster | device 5.8x faster than the host (was 5.2x) |
| `SphereCloudBVH/polydisperse/rebuild/double/hostdevice` | 6.18 ms | 5.43 ms | -12.1% | [-12.2%, -12.0%] | +0.0% | faster | device 7.6x faster than the host (was 6.7x) |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 2.93 ms | 2.94 ms | +0.5% | [-0.1%, +1.0%] | +0.0% | ~ | device 4.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.72 ms | 4.71 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ | device 3.1x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.6 ms | 16.7 ms | +0.3% | [+0.1%, +0.6%] | +0.0% | ~ | device 3.4x faster than the host; tape/fused 1.37x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.1 ms | 24.1 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ | device 2.5x faster than the host; tape/fused 1.26x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 22.9 ms | 22.8 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ | device 3.3x faster than the host (was 2.8x) |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.4 ms | 30.4 ms | -0.1% | [-0.1%, -0.0%] | +0.0% | ~ | device 2.0x faster than the host (was 2.2x) |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 41.4 ms | 41.2 ms | -0.4% | [-0.7%, -0.2%] | +0.0% | ~ | device 0.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 42.9 ms | 42.7 ms | -0.4% | [-1.3%, +0.4%] | +0.0% | ~ | device 0.4x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 116 ms | 115 ms | -1.2% | [-2.2%, -0.2%] | +0.0% | ~ | device 0.5x faster than the host; tape/fused 1.05x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 120 ms | 118 ms | -2.1% | [-5.3%, +1.3%] | +0.0% | ~ | device 0.6x faster than the host; tape/fused 1.04x |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 120 ms | 120 ms | -0.3% | [-2.7%, +2.2%] | +0.0% | ~ | device 0.5x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 124 ms | 123 ms | -0.6% | [-1.0%, -0.2%] | +0.0% | ~ | device 0.6x faster than the host |
| `SphereContacts/polydisperse/force-morton/float/hostdevice` | 1.59 ms | 1.59 ms | -0.4% | [-0.5%, -0.3%] | +0.0% | ~ | device 10.8x faster than the host |
| `SphereContacts/polydisperse/force-morton/double/hostdevice` | 31.1 ms | 31.1 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ | device 0.6x faster than the host |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 9.28 ms | 9.28 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 11.3x faster than the host |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.90 ms | 5.90 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 10.1x faster than the host; surface/leaf 1.57x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 96.1 ms | 97.6 ms | +1.6% | [+0.3%, +2.9%] | - | ~ | device 3.8x faster than the host (was 3.6x) |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 63.5 ms | 63.5 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 3.5x faster than the host (was 3.2x); surface/leaf 1.54x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 29.4 ms | 29.5 ms | +0.2% | [+0.2%, +0.3%] | - | ~ | device 4.0x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 9.92 ms | 9.92 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 4.0x faster than the host (was 4.5x); surface/hit 2.97x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.0 ms | 59.1 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 2.2x faster than the host (was 1.8x) |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 38.9 ms | 38.9 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.5x faster than the host; surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 788 ms | 785 ms | -0.4% | [-0.9%, +0.0%] | - | ~ | device 0.4x faster than the host |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 532 ms | 528 ms | -0.8% | [-1.7%, +0.2%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.49x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 313 ms | 305 ms | -2.5% | [-4.1%, -0.8%] | - | ~ | device 0.4x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 118 ms | 118 ms | +0.3% | [-1.3%, +1.9%] | - | ~ | device 0.4x faster than the host; surface/hit 2.58x |
| `Tape/csg/signedDistance/float/hostdevice` | 229 µs | 229 µs | +0.1% | [-0.5%, +0.6%] | - | ~ | device 10.7x faster than the host |
| `Tape/csg-handwritten/signedDistance/float/hostdevice` | 47.7 µs | 47.8 µs | +0.1% | [-0.1%, +0.4%] | - | ~ | device 23.7x faster than the host |
| `Tape/smooth/signedDistance/float/hostdevice` | 381 µs | 381 µs | +0.1% | [-0.0%, +0.2%] | - | ~ | device 12.1x faster than the host |
| `Tape/union64/signedDistance/float/hostdevice` | 1.63 ms | 1.62 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 8.7x faster than the host |
| `Tape/sphere/signedDistance/float/hostdevice` | 75.6 µs | 75.4 µs | -0.2% | [-0.3%, -0.2%] | - | ~ | device 6.8x faster than the host |
| `Tape/sphere-handwritten/signedDistance/float/hostdevice` | 47.5 µs | 47.5 µs | +0.0% | [-0.2%, +0.2%] | - | ~ | device 4.8x faster than the host |
| `Tape/sphere/signedDistance-x16/float/hostdevice` | 654 µs | 654 µs | +0.1% | [+0.0%, +0.1%] | - | ~ | device 10.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/float/hostdevice` | 133 µs | 133 µs | -0.0% | [-0.1%, -0.0%] | - | ~ | device 11.7x faster than the host |
| `Tape/chain16/signedDistance/float/hostdevice` | 512 µs | 511 µs | -0.1% | [-0.2%, -0.0%] | - | ~ | device 7.0x faster than the host |
| `Tape/chain16-handwritten/signedDistance/float/hostdevice` | 48.1 µs | 48.5 µs | +0.8% | [+0.2%, +1.3%] | - | ~ | device 27.3x faster than the host (was 26.4x) |
| `Tape/csg/signedDistance/double/hostdevice` | 858 µs | 859 µs | +0.1% | [+0.0%, +0.1%] | - | ~ | device 3.0x faster than the host |
| `Tape/csg-handwritten/signedDistance/double/hostdevice` | 810 µs | 810 µs | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.5x faster than the host |
| `Tape/smooth/signedDistance/double/hostdevice` | 1.74 ms | 1.74 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 2.8x faster than the host |
| `Tape/union64/signedDistance/double/hostdevice` | 6.64 ms | 6.65 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `Tape/sphere/signedDistance/double/hostdevice` | 192 µs | 192 µs | +0.0% | [-0.2%, +0.2%] | - | ~ | device 2.9x faster than the host (was 3.0x) |
| `Tape/sphere-handwritten/signedDistance/double/hostdevice` | 163 µs | 163 µs | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.9x faster than the host (was 2.0x) |
| `Tape/sphere/signedDistance-x16/double/hostdevice` | 2.78 ms | 2.78 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 2.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/double/hostdevice` | 2.50 ms | 2.50 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `Tape/chain16/signedDistance/double/hostdevice` | 2.12 ms | 2.12 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 1.7x faster than the host |
| `Tape/chain16-handwritten/signedDistance/double/hostdevice` | 2.10 ms | 2.11 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.0x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/hostdevice` | 1.66 ms | 1.67 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 7.9x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/hostdevice` | 3.82 ms | 3.82 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 10.5x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/hostdevice` | 6.52 ms | 6.52 ms | -0.1% | [-0.1%, +0.0%] | - | ~ | device 2.0x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/hostdevice` | 17.8 ms | 17.8 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Weld/particles/region/float/hostdevice` | 3.50 ms | 3.47 ms | -0.7% | [-1.2%, -0.1%] | - | ~ | device 2.3x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 4.29 ms | 4.29 ms | +0.2% | [-0.6%, +1.0%] | - | ~ | device 3.1x faster than the host |
| `Weld/blocks/region/float/hostdevice` | 205 µs | 206 µs | +0.4% | [-0.6%, +1.4%] | - | ~ | device 1.8x faster than the host |
| `Weld/blocks/closestSurface/float/hostdevice` | 845 µs | 840 µs | -0.6% | [-0.6%, -0.5%] | - | ~ | device 1.0x faster than the host |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.20 ms | 2.19 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 1.8x faster than the host |
| `Weld/particles/region/double/hostdevice` | 5.11 ms | 5.11 ms | -0.1% | [-0.6%, +0.3%] | - | ~ | device 1.6x faster than the host |
| `Weld/particles/regionDistances/double/hostdevice` | 6.91 ms | 6.88 ms | -0.5% | [-1.3%, +0.3%] | - | ~ | device 2.0x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 266 µs | 266 µs | -0.2% | [-0.7%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.20 ms | 1.20 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 0.8x faster than the host |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.51 ms | 3.52 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 1.2x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/hostdevice` | 990 µs | 989 µs | -0.1% | [-0.3%, +0.2%] | - | ~ | device 7.3x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/hostdevice` | 517 µs | 518 µs | +0.1% | [-0.3%, +0.5%] | - | ~ | device 5.2x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/hostdevice` | 617 µs | 615 µs | -0.4% | [-0.7%, +0.0%] | - | ~ | device 6.2x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/hostdevice` | 258 µs | 259 µs | +0.2% | [+0.0%, +0.4%] | - | ~ | device 5.9x faster than the host (was 6.1x) |
| `WeldedUnion/blocks-bvh/firstHit/float/hostdevice` | 23.7 ms | 23.9 ms | +0.6% | [-0.3%, +1.6%] | - | ~ | device 0.5x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/hostdevice` | 3.62 ms | 3.60 ms | -0.4% | [-1.0%, +0.3%] | - | ~ | device 1.9x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/hostdevice` | 1.61 ms | 1.60 ms | -0.7% | [-0.8%, -0.6%] | - | ~ | device 1.8x faster than the host (was 1.6x) |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/hostdevice` | 2.19 ms | 2.18 ms | -0.4% | [-1.0%, +0.1%] | - | ~ | device 1.8x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/hostdevice` | 3.73 ms | 3.72 ms | -0.4% | [-0.6%, -0.1%] | - | ~ | device 0.4x faster than the host |
| `WeldedUnion/blocks-bvh/firstHit/double/hostdevice` | 70.7 ms | 72.0 ms | +1.9% | [-0.3%, +4.1%] | - | ~ | device 0.2x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 7543.8 s → 7528.3 s (-0.2%), the largest peak 7161 MB → 7162 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.1 s | 14.2 s | +0.4% | 662 MB | 663 MB | +0.0% | ~ |
| `BVHRefit` | 7.6 s | 7.7 s | +0.4% | 570 MB | 570 MB | +0.0% | ~ |
| `BVHUnion` | 26.7 s | 26.6 s | -0.3% | 1087 MB | 1088 MB | +0.1% | ~ |
| `BVHUnionMixed` | 11.9 s | 11.8 s | -0.7% | 680 MB | 681 MB | +0.0% | ~ |
| `ClosestPrimitive` | 181.0 s | 180.9 s | -0.1% | 1648 MB | 1648 MB | +0.0% | ~ |
| `ClosestSurface` | 202.5 s | 203.0 s | +0.3% | 1759 MB | 1759 MB | +0.0% | ~ |
| `ConnectedComponents` | 24.8 s | 24.4 s | -1.7% | 1108 MB | 1108 MB | +0.0% | ~ |
| `Domain` | 68.9 s | 69.2 s | +0.5% | 1161 MB | 1161 MB | +0.0% | ~ |
| `DomainObject` | 67.6 s | 67.4 s | -0.2% | 1121 MB | 1121 MB | +0.0% | ~ |
| `EBGrid` | 21.3 s | 21.3 s | -0.0% | 812 MB | 812 MB | +0.0% | ~ |
| `Fused` | 62.6 s | 63.9 s | +2.1% | 1339 MB | 1339 MB | +0.0% | ~ |
| `LaunchTuning` | 609.9 s | 606.2 s | -0.6% | 4161 MB | 4157 MB | -0.1% | ~ |
| `Mesh` | 23.0 s | 22.9 s | -0.7% | 870 MB | 870 MB | -0.0% | ~ |
| `MeshBuild` | 14.1 s | 14.2 s | +0.8% | 622 MB | 622 MB | +0.1% | ~ |
| `MeshCSG` | 466.3 s | 461.0 s | -1.1% | 6438 MB | 6437 MB | -0.0% | ~ |
| `MeshClosestPoint` | 20.2 s | 20.2 s | +0.3% | 821 MB | 820 MB | -0.0% | ~ |
| `MeshIngest` | 11.4 s | 11.5 s | +1.0% | 594 MB | 594 MB | +0.1% | ~ |
| `MeshReconcile` | 11.5 s | 11.3 s | -1.7% | 571 MB | 571 MB | +0.0% | ~ |
| `MeshTape` | 927.9 s | 928.6 s | +0.1% | 7161 MB | 7162 MB | +0.0% | ~ |
| `PointCloud` | 13.5 s | 14.1 s | +4.1% | 624 MB | 625 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 7.9 s | 8.3 s | +5.6% | 570 MB | 570 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 7.4 s | 7.5 s | +1.1% | 570 MB | 570 MB | +0.0% | ~ |
| `Profiles` | 11.8 s | 11.8 s | -0.1% | 570 MB | 570 MB | +0.0% | ~ |
| `QueryOrder` | 17.2 s | 17.3 s | +0.3% | 753 MB | 753 MB | +0.0% | ~ |
| `Ray` | 214.5 s | 214.0 s | -0.2% | 4060 MB | 4060 MB | +0.0% | ~ |
| `RayCSG` | 245.4 s | 244.4 s | -0.4% | 4346 MB | 4345 MB | -0.0% | ~ |
| `RayCrossing` | 513.2 s | 507.4 s | -1.1% | 4438 MB | 4438 MB | -0.0% | ~ |
| `RayParticles` | 840.5 s | 837.6 s | -0.3% | 6024 MB | 6024 MB | -0.0% | ~ |
| `RayShell` | 493.1 s | 491.6 s | -0.3% | 5855 MB | 5855 MB | -0.0% | ~ |
| `Regions` | 423.0 s | 424.4 s | +0.3% | 4626 MB | 4603 MB | -0.5% | ~ |
| `Render` | 300.4 s | 295.8 s | -1.5% | 6013 MB | 6013 MB | -0.0% | ~ |
| `RenderSection` | 344.4 s | 346.8 s | +0.7% | 6691 MB | 6692 MB | +0.0% | ~ |
| `ShapeFamilies` | 23.5 s | 23.5 s | +0.4% | 631 MB | 631 MB | +0.0% | ~ |
| `Shapes` | 22.2 s | 22.9 s | +3.1% | 645 MB | 645 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.2 s | 9.7 s | +5.6% | 570 MB | 570 MB | +0.0% | ~ |
| `SphereCloudRays` | 197.3 s | 195.8 s | -0.8% | 4218 MB | 4219 MB | +0.0% | ~ |
| `SphereContacts` | 8.7 s | 8.7 s | +0.0% | 570 MB | 570 MB | +0.0% | ~ |
| `SurfaceParts` | 462.5 s | 465.6 s | +0.7% | 4818 MB | 4817 MB | -0.0% | ~ |
| `Tape` | 72.3 s | 71.8 s | -0.7% | 1154 MB | 1154 MB | +0.0% | ~ |
| `TapeBVHUnion` | 52.5 s | 52.0 s | -0.9% | 1094 MB | 1094 MB | +0.0% | ~ |
| `Weld` | 281.4 s | 281.1 s | -0.1% | 4687 MB | 4687 MB | +0.0% | ~ |
| `WeldedUnion` | 209.0 s | 210.2 s | +0.6% | 4128 MB | 4129 MB | +0.0% | ~ |
| **all, in both** | 7543.8 s | 7528.3 s | -0.2% | 7161 MB | 7162 MB | +0.0% | ~ |

Device kernels: 254 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 7 new, 0 gone. Spills are bytes stored/loaded per thread.


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

The head's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (1 cases): RayParticles/armadillo-shell-fused/step-morton/double/hostdevice

These probes compiled to the same code on both sides and were not run (96 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), Mesh (8), MeshClosestPoint (4), MeshReconcile (2), Profiles (8), ShapeFamilies (24), Shapes (20)

<!-- END receipt cuda -->
