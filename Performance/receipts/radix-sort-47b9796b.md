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
base: 10b50374
base-fingerprint: 95201f437bf77907815a7c85957a8f36822da467
head: 6dbd3519
head-fingerprint: 47b9796ba33a81a175b11b4043bf20074d7e126f
cases: 274
rounds: 2
reps: 3
date: 2026-12-21
-->

## Host comparison: green

**Accepted:** -

`6dbd3519` against `10b50374` (10b503740fe8ddd3b79ac2d05b585af6db702cf4), 2026-12-21.

**VERDICT: no regression (0 major, 0 minor across 274 cases)**

Performance comparison: 0 major, 0 minor, 4 faster, 0 differ, 0 lost, 274 cases

- base: 10b50374 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 6dbd3519 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/host` | 19.5 ms | 19.4 ms | -0.2% | [-0.9%, +0.6%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/float/host` | 39.5 ms | 39.7 ms | +0.4% | [-0.2%, +0.9%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/host` | 72.8 ms | 72.7 ms | -0.1% | [-0.2%, -0.0%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/double/host` | 19.7 ms | 19.5 ms | -1.1% | [-1.8%, -0.5%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/double/host` | 41.1 ms | 41.2 ms | +0.3% | [+0.1%, +0.4%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/host` | 80.3 ms | 80.3 ms | +0.0% | [-0.6%, +0.7%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestSurface/float/host` | 153 ms | 139 ms | -8.7% | [-15.5%, -0.6%] | +0.0% | faster |  |
| `ClosestSurface/cloud/closestLeaf/float/host` | 76.5 ms | 75.9 ms | -0.7% | [-1.7%, +0.3%] | +0.0% | ~ | surface/leaf 1.83x (was 1.99x) |
| `ClosestSurface/union/closestSurface/float/host` | 146 ms | 146 ms | -0.3% | [-0.3%, -0.3%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/float/host` | 76.5 ms | 76.5 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ | surface/leaf 1.90x |
| `ClosestSurface/cloud/closestSurface/double/host` | 157 ms | 157 ms | +0.1% | [-0.7%, +0.8%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/double/host` | 81.2 ms | 80.1 ms | -1.4% | [-2.9%, +0.2%] | +0.0% | ~ | surface/leaf 1.97x |
| `ClosestSurface/union/closestSurface/double/host` | 174 ms | 154 ms | -11.4% | [-12.2%, -10.6%] | +0.0% | faster |  |
| `ClosestSurface/union/closestLeaf/double/host` | 81.1 ms | 82.8 ms | +2.2% | [+0.7%, +3.6%] | +0.0% | ~ | surface/leaf 1.86x (was 2.14x) |
| `Domain/particles/labels/float/host` | 13.5 ms | 13.5 ms | +0.4% | [-0.1%, +0.9%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/float/host` | 6.66 ms | 6.65 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/float/host` | 1.30 ms | 1.31 ms | +0.2% | [-0.8%, +1.3%] | +0.0% | ~ |  |
| `Domain/particles/labels/double/host` | 13.9 ms | 13.9 ms | -0.1% | [-1.1%, +1.0%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/double/host` | 7.20 ms | 7.19 ms | -0.0% | [-1.4%, +1.4%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/double/host` | 1.32 ms | 1.31 ms | -0.7% | [-1.1%, -0.3%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labels/float/host` | 38.0 ms | 37.9 ms | -0.2% | [-0.6%, +0.1%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/float/host` | 21.3 ms | 21.3 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/float/host` | 554 µs | 551 µs | -0.5% | [-2.1%, +1.1%] | +0.0% | ~ | whole/own 68.91x |
| `DomainObject/partsOwn/labelAt/float/host` | 291 µs | 291 µs | +0.1% | [-1.7%, +1.9%] | +0.0% | ~ | whole/own 73.11x |
| `DomainObject/partsWhole/labels/double/host` | 39.6 ms | 39.5 ms | -0.3% | [-0.5%, -0.2%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/double/host` | 21.7 ms | 21.3 ms | -1.5% | [-1.8%, -1.3%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/double/host` | 577 µs | 577 µs | -0.2% | [-1.7%, +1.4%] | +0.0% | ~ | whole/own 68.45x |
| `DomainObject/partsOwn/labelAt/double/host` | 315 µs | 315 µs | -0.0% | [-0.5%, +0.4%] | +0.0% | ~ | whole/own 67.76x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/host` | 63.4 ms | 63.4 ms | -0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/host` | 59.1 ms | 59.2 ms | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/host` | 77.0 ms | 77.1 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | grid/shuffled 0.82x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/host` | 68.0 ms | 68.0 ms | -0.0% | [-0.6%, +0.6%] | +0.0% | ~ |  |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/host` | 63.2 ms | 63.1 ms | -0.1% | [-0.2%, -0.1%] | +0.0% | ~ | grid/morton 1.08x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/host` | 87.9 ms | 87.5 ms | -0.4% | [-1.0%, +0.2%] | +0.0% | ~ | grid/shuffled 0.78x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/host` | 189 ms | 189 ms | -0.2% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/host` | 178 ms | 178 ms | -0.3% | [-1.2%, +0.6%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/host` | 254 ms | 254 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ | grid/shuffled 0.74x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/host` | 206 ms | 200 ms | -3.0% | [-5.9%, -0.0%] | +0.0% | faster |  |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/host` | 186 ms | 186 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ | grid/morton 1.08x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/host` | 285 ms | 284 ms | -0.5% | [-0.8%, -0.2%] | +0.0% | ~ | grid/shuffled 0.70x |
| `Fused/csg/signedDistance/float/host` | 4.49 ms | 4.49 ms | +0.0% | [-0.5%, +0.6%] | - | ~ | tape/fused 2.89x |
| `Fused/smooth/signedDistance/float/host` | 12.3 ms | 12.3 ms | -0.2% | [-0.7%, +0.3%] | - | ~ | tape/fused 2.03x |
| `Fused/chain16/signedDistance/float/host` | 968 µs | 976 µs | +0.8% | [-0.0%, +1.6%] | - | ~ | tape/fused 16.55x |
| `Fused/drilled-mesh/signedDistance/float/host` | 46.0 ms | 45.9 ms | -0.1% | [-0.5%, +0.4%] | +0.0% | ~ | tape/fused 1.00x |
| `Fused/drilled-mesh-tape/signedDistance/float/host` | 46.3 ms | 46.1 ms | -0.4% | [-0.9%, +0.2%] | +0.0% | ~ |  |
| `Fused/csg/signedDistance/double/host` | 4.61 ms | 4.57 ms | -0.9% | [-1.3%, -0.6%] | - | ~ | tape/fused 2.87x |
| `Fused/smooth/signedDistance/double/host` | 12.7 ms | 12.7 ms | -0.3% | [-0.7%, +0.1%] | - | ~ | tape/fused 2.05x |
| `Fused/chain16/signedDistance/double/host` | 3.89 ms | 3.90 ms | +0.2% | [-1.2%, +1.7%] | - | ~ | tape/fused 4.20x |
| `Fused/drilled-mesh/signedDistance/double/host` | 52.2 ms | 52.1 ms | -0.2% | [-0.9%, +0.4%] | +0.0% | ~ | tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/double/host` | 52.8 ms | 52.7 ms | -0.1% | [-0.8%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/firstHit/float/host` | 26.1 ms | 26.2 ms | +0.4% | [+0.2%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.8 ms | 15.8 ms | -0.2% | [-0.4%, -0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 318 ms | 318 ms | +0.2% | [-0.7%, +1.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 230 ms | 230 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.9 ms | 89.6 ms | -0.3% | [-0.4%, -0.1%] | +0.0% | ~ | tape/fused 3.55x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.7 ms | 80.8 ms | +0.1% | [+0.1%, +0.2%] | +0.0% | ~ | tape/fused 2.84x |
| `MeshCSG/union-tape/firstHit/double/host` | 28.7 ms | 28.7 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.2 ms | 17.2 ms | +0.1% | [-1.3%, +1.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 355 ms | 356 ms | +0.5% | [+0.1%, +0.9%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 261 ms | 258 ms | -1.1% | [-11.2%, +10.4%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 96.9 ms | 96.6 ms | -0.4% | [-0.7%, +0.0%] | +0.0% | ~ | tape/fused 3.69x |
| `MeshCSG/smooth-fused/frame/double/host` | 87.2 ms | 86.7 ms | -0.6% | [-1.1%, -0.1%] | +0.0% | ~ | tape/fused 2.98x |
| `MeshTape/mesh/firstHit/float/host` | 48.3 ms | 48.3 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 48.1 ms | 48.3 ms | +0.3% | [+0.1%, +0.4%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 19.7 ms | 19.8 ms | +0.7% | [-0.5%, +1.9%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 80.5 ms | 80.6 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/float/host` | 49.9 ms | 49.8 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ | mesh/tape 0.97x |
| `MeshTape/tape/frame/float/host` | 25.4 ms | 25.2 ms | -0.8% | [-1.9%, +0.2%] | +0.0% | ~ | mesh/tape 0.79x |
| `MeshTape/view/firstHit/float/host` | 83.3 ms | 82.9 ms | -0.5% | [-0.7%, -0.2%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/float/host` | 26.3 ms | 26.2 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ | mesh/view 0.76x |
| `MeshTape/mesh/firstHit/double/host` | 52.7 ms | 53.0 ms | +0.5% | [+0.3%, +0.8%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 52.6 ms | 52.7 ms | +0.0% | [-0.8%, +0.9%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 20.7 ms | 20.4 ms | -1.6% | [-2.2%, -0.9%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 86.5 ms | 86.5 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ | mesh/tape 0.61x |
| `MeshTape/tape/firstCrossing/double/host` | 54.7 ms | 55.1 ms | +0.8% | [+0.4%, +1.3%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/double/host` | 27.0 ms | 27.0 ms | +0.2% | [-0.6%, +0.9%] | +0.0% | ~ | mesh/tape 0.76x |
| `MeshTape/view/firstHit/double/host` | 89.4 ms | 89.5 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ | mesh/view 0.59x |
| `MeshTape/view/frame/double/host` | 29.2 ms | 29.2 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ | mesh/view 0.70x |
| `PointCloudBVH/uniform/build/float/host` | 53.1 ms | 52.7 ms | -0.9% | [-1.0%, -0.7%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/float/host` | 143 ms | 142 ms | -0.7% | [-1.1%, -0.3%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/float/host` | 358 ms | 360 ms | +0.4% | [+0.3%, +0.5%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/float/host` | 80.1 ms | 94.0 ms | +17.3% | [-0.2%, +34.7%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/float/host` | 6.73 ms | 6.83 ms | +1.4% | [-0.5%, +3.3%] | - | ~ |  |
| `PointCloudBVH/uniform/build/double/host` | 55.4 ms | 55.8 ms | +0.6% | [+0.3%, +0.9%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/double/host` | 156 ms | 156 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/double/host` | 392 ms | 393 ms | +0.3% | [-0.5%, +1.1%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/double/host` | 86.8 ms | 86.0 ms | -1.0% | [-1.3%, -0.6%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/double/host` | 6.95 ms | 7.10 ms | +2.1% | [+0.8%, +3.5%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/float/host` | 14.0 ms | 14.1 ms | +0.4% | [-2.1%, +2.9%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/float/host` | 117 ms | 118 ms | +0.8% | [+0.3%, +1.2%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/float/host` | 472 ms | 473 ms | +0.1% | [+0.0%, +0.2%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/float/host` | 141 ms | 142 ms | +0.8% | [+0.3%, +1.2%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/float/host` | 799 ms | 800 ms | +0.2% | [-0.0%, +0.4%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/double/host` | 15.0 ms | 15.1 ms | +0.5% | [-0.4%, +1.4%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/double/host` | 121 ms | 120 ms | -0.5% | [-1.1%, +0.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/double/host` | 490 ms | 490 ms | +0.2% | [+0.0%, +0.4%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/double/host` | 144 ms | 143 ms | -0.4% | [-0.5%, -0.2%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/double/host` | 796 ms | 794 ms | -0.2% | [-0.4%, +0.1%] | - | ~ |  |
| `PointCloudBVH/sphere/build/float/host` | 54.2 ms | 53.9 ms | -0.6% | [-0.9%, -0.2%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/float/host` | 128 ms | 128 ms | +0.2% | [-0.0%, +0.3%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/float/host` | 268 ms | 267 ms | -0.3% | [-1.2%, +0.5%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/float/host` | 148 ms | 149 ms | +0.2% | [+0.0%, +0.4%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/float/host` | 134 ms | 134 ms | +0.0% | [-0.1%, +0.1%] | - | ~ |  |
| `PointCloudBVH/sphere/build/double/host` | 56.8 ms | 57.0 ms | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/double/host` | 139 ms | 139 ms | +0.3% | [-0.1%, +0.6%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/double/host` | 297 ms | 298 ms | +0.2% | [+0.1%, +0.3%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/double/host` | 161 ms | 161 ms | -0.1% | [-0.4%, +0.2%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/double/host` | 148 ms | 148 ms | +0.1% | [-0.3%, +0.5%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/float/host` | 11.9 ms | 14.0 ms | +17.4% | [-0.9%, +36.7%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/float/host` | 114 ms | 130 ms | +13.3% | [-0.3%, +26.9%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/float/host` | 315 ms | 314 ms | -0.1% | [-0.4%, +0.1%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/float/host` | 155 ms | 154 ms | -0.6% | [-0.6%, -0.5%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/float/host` | 320 ms | 320 ms | -0.1% | [-0.1%, -0.1%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/double/host` | 13.6 ms | 13.6 ms | +0.3% | [-2.7%, +3.3%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/double/host` | 115 ms | 116 ms | +0.6% | [+0.5%, +0.8%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/double/host` | 345 ms | 347 ms | +0.6% | [+0.4%, +0.9%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/double/host` | 164 ms | 165 ms | +0.9% | [+0.5%, +1.4%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/double/host` | 308 ms | 309 ms | +0.3% | [-0.2%, +0.8%] | - | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/float/host` | 35.1 ms | 34.8 ms | -0.8% | [-1.1%, -0.5%] | -0.7% | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/double/host` | 38.0 ms | 37.9 ms | -0.4% | [-0.7%, +0.0%] | -0.4% | ~ |  |
| `PointCloudHashGridBuild/uniform/rebuild/float/host` | 8.50 ms | 8.87 ms | +4.4% | [-3.4%, +12.6%] | +0.0% | ~ |  |
| `PointCloudHashGridBuild/uniform/rebuild/double/host` | 9.33 ms | 9.39 ms | +0.7% | [-1.3%, +2.7%] | +0.0% | ~ |  |
| `QueryOrder/random/mortonOrder/float/host` | 61.0 ms | 60.9 ms | -0.1% | [-0.1%, -0.0%] | - | ~ |  |
| `QueryOrder/armadillo/distance-arrived/float/host` | 242 ms | 240 ms | -1.0% | [-15.4%, +16.0%] | +0.0% | ~ |  |
| `QueryOrder/armadillo/distance-ordered/float/host` | 159 ms | 160 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ | arrived/ordered 1.50x |
| `QueryOrder/random/mortonOrder/double/host` | 62.3 ms | 62.3 ms | -0.0% | [-0.3%, +0.2%] | - | ~ |  |
| `QueryOrder/armadillo/distance-arrived/double/host` | 261 ms | 261 ms | -0.1% | [-0.8%, +0.7%] | +0.0% | ~ |  |
| `QueryOrder/armadillo/distance-ordered/double/host` | 170 ms | 170 ms | +0.1% | [+0.1%, +0.2%] | +0.0% | ~ | arrived/ordered 1.54x |
| `Ray/mesh/firstHit/float/host` | 48.3 ms | 48.5 ms | +0.3% | [+0.0%, +0.5%] | +0.0% | ~ | hand/api 0.94x |
| `Ray/mesh/firstHit-handrolled/float/host` | 45.7 ms | 45.7 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 40.3 ms | 40.2 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 77.9 ms | 77.9 ms | -0.0% | [-0.8%, +0.7%] | +0.0% | ~ | triangles/polygons 0.62x |
| `Ray/mesh-polygons/intersects/float/host` | 65.0 ms | 65.1 ms | +0.2% | [-0.0%, +0.5%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 5.16 ms | 5.16 ms | +0.0% | [-1.5%, +1.7%] | - | ~ | tape/fused 1.46x |
| `Ray/csg-tape/firstHit/float/host` | 7.57 ms | 7.53 ms | -0.5% | [-1.3%, +0.3%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 52.9 ms | 52.8 ms | -0.2% | [-0.9%, +0.6%] | +0.0% | ~ | hand/api 0.97x |
| `Ray/mesh/firstHit-handrolled/double/host` | 51.2 ms | 51.4 ms | +0.4% | [-0.0%, +0.8%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 44.8 ms | 45.0 ms | +0.3% | [-0.6%, +1.3%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 88.2 ms | 87.9 ms | -0.3% | [-0.7%, -0.0%] | +0.0% | ~ | triangles/polygons 0.60x |
| `Ray/mesh-polygons/intersects/double/host` | 71.9 ms | 73.6 ms | +2.4% | [+1.3%, +3.5%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.48 ms | 5.53 ms | +0.9% | [+0.2%, +1.5%] | - | ~ | tape/fused 1.43x |
| `Ray/csg-tape/firstHit/double/host` | 7.90 ms | 7.91 ms | +0.2% | [-0.2%, +0.7%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 16.7 ms | 16.8 ms | +0.5% | [-0.5%, +1.5%] | - | ~ | marched/traced 6.91x |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 116 ms | 116 ms | +0.0% | [-0.1%, +0.2%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 22.0 ms | 22.0 ms | +0.3% | [-0.5%, +1.2%] | +0.0% | ~ | marched/traced 6.68x |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 147 ms | 147 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 35.1 ms | 35.1 ms | -0.0% | [-0.1%, +0.0%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 18.6 ms | 18.6 ms | +0.4% | [-1.1%, +1.9%] | - | ~ | marched/traced 6.66x |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 125 ms | 124 ms | -0.5% | [-0.9%, -0.2%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 23.2 ms | 23.1 ms | -0.2% | [-0.5%, +0.2%] | +0.0% | ~ | marched/traced 7.54x (was 6.69x) |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 155 ms | 174 ms | +12.6% | [-0.4%, +25.6%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 37.8 ms | 37.7 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 48.2 ms | 48.3 ms | +0.2% | [-0.1%, +0.6%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 48.2 ms | 48.3 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.65 ms | 7.68 ms | +0.4% | [-0.8%, +1.7%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.21 ms | 6.30 ms | +1.4% | [-0.4%, +3.3%] | +0.0% | ~ | hit/crossing 1.22x |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 177 ms | 177 ms | -0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 157 ms | 157 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 68.5 ms | 68.6 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 56.3 ms | 56.4 ms | +0.2% | [-0.5%, +0.9%] | +0.0% | ~ | hit/crossing 1.22x |
| `RayCrossing/mesh/firstHit/double/host` | 52.6 ms | 53.0 ms | +0.7% | [+0.6%, +0.9%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 52.5 ms | 52.7 ms | +0.4% | [-0.5%, +1.2%] | +0.0% | ~ | hit/crossing 1.01x |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.89 ms | 8.01 ms | +1.6% | [+0.0%, +3.3%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.26 ms | 6.25 ms | -0.3% | [-1.3%, +0.7%] | +0.0% | ~ | hit/crossing 1.28x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 199 ms | 198 ms | -0.3% | [-0.3%, -0.2%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 176 ms | 176 ms | -0.1% | [-0.6%, +0.3%] | +0.0% | ~ | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 76.5 ms | 77.6 ms | +1.4% | [+0.3%, +2.5%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 63.4 ms | 63.4 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ | hit/crossing 1.22x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 11.0 ms | 11.1 ms | +1.0% | [+0.1%, +1.8%] | +0.0% | ~ | marched/traced 4.63x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 51.6 ms | 51.5 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 8.25 ms | 7.99 ms | -3.1% | [-6.8%, +0.8%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 1.99 ms | 1.99 ms | +0.3% | [-0.0%, +0.5%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.73 ms | 6.76 ms | +0.4% | [-0.2%, +1.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 11.8 ms | 11.7 ms | -0.4% | [-0.8%, -0.1%] | +0.0% | ~ | marched/traced 5.14x |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 60.4 ms | 60.2 ms | -0.4% | [-0.9%, +0.2%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 8.56 ms | 8.79 ms | +2.7% | [-0.3%, +5.6%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 2.03 ms | 2.04 ms | +0.1% | [-0.9%, +1.0%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/double/host` | 7.06 ms | 7.09 ms | +0.3% | [+0.2%, +0.5%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 235 ms | 235 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ | marched/traced 1.40x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 327 ms | 328 ms | +0.5% | [-0.3%, +1.2%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 233 ms | 233 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 250 ms | 251 ms | +0.5% | [-0.3%, +1.3%] | +0.0% | ~ | marched/traced 1.46x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 364 ms | 367 ms | +0.9% | [+0.5%, +1.3%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 248 ms | 248 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.23 ms | 7.23 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.9 ms | 11.9 ms | +0.2% | [+0.1%, +0.2%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 272 ms | 272 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/host` | 12.7 ms | 12.4 ms | -2.0% | [-4.8%, +0.9%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 30.3 ms | 30.3 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 22.1 ms | 22.2 ms | +0.8% | [-0.2%, +1.7%] | +0.0% | ~ | regions/hit 1.36x |
| `Regions/particles/region/double/host` | 7.67 ms | 7.69 ms | +0.3% | [-1.3%, +2.0%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.2 ms | 12.2 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 280 ms | 280 ms | +0.1% | [-0.0%, +0.1%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 12.9 ms | 13.0 ms | +0.7% | [-0.1%, +1.5%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 32.5 ms | 32.9 ms | +1.0% | [+0.1%, +2.0%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 24.0 ms | 24.0 ms | -0.2% | [-0.6%, +0.1%] | +0.0% | ~ | regions/hit 1.37x |
| `Render/csg/frame/float/host` | 13.1 ms | 13.1 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.1 ms | 13.1 ms | +0.5% | [-0.3%, +1.3%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 19.8 ms | 19.6 ms | -0.7% | [-1.7%, +0.2%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.3 ms | 14.0 ms | -1.9% | [-5.1%, +1.5%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.8 ms | 13.8 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 20.5 ms | 26.7 ms | +30.2% | [-0.8%, +61.3%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 66.9 ms | 78.5 ms | +17.4% | [-0.3%, +35.1%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 69.2 ms | 70.5 ms | +1.9% | [-0.1%, +3.9%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/build/float/host` | 56.6 ms | 56.0 ms | -1.0% | [-1.6%, -0.5%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/float/host` | 36.1 ms | 36.0 ms | -0.0% | [-0.2%, +0.2%] | -0.6% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/float/host` | 91.9 ms | 91.6 ms | -0.3% | [-0.4%, -0.1%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/build/double/host` | 63.5 ms | 62.8 ms | -1.1% | [-1.5%, -0.7%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/double/host` | 41.6 ms | 41.0 ms | -1.4% | [-2.1%, -0.8%] | -0.4% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/double/host` | 105 ms | 106 ms | +0.4% | [+0.1%, +0.7%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 74.6 ms | 74.5 ms | -0.2% | [-0.4%, +0.0%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 294 ms | 293 ms | -0.2% | [-0.5%, +0.0%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 294 ms | 295 ms | +0.2% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 86.0 ms | 85.2 ms | -0.9% | [-1.5%, -0.3%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 340 ms | 339 ms | -0.3% | [-0.9%, +0.2%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 343 ms | 343 ms | -0.1% | [-0.8%, +0.6%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/float/host` | 165 ms | 165 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/double/host` | 189 ms | 190 ms | +0.5% | [-0.1%, +1.1%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 143 ms | 143 ms | +0.3% | [+0.2%, +0.3%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 118 ms | 89.6 ms | -23.8% | [-24.9%, -22.7%] | +0.0% | faster | surface/leaf 1.60x (was 1.22x) |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 130 ms | 130 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 72.6 ms | 72.7 ms | +0.1% | [+0.1%, +0.2%] | +0.0% | ~ | surface/leaf 1.79x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 61.3 ms | 61.4 ms | +0.2% | [-0.3%, +0.7%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 34.1 ms | 34.1 ms | +0.0% | [-0.3%, +0.3%] | +0.0% | ~ | surface/hit 1.80x |
| `SurfaceParts/boxes/closestSurface/double/host` | 145 ms | 145 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 91.1 ms | 90.7 ms | -0.4% | [-0.6%, -0.1%] | +0.0% | ~ | surface/leaf 1.60x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 143 ms | 144 ms | +0.5% | [+0.3%, +0.7%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 80.5 ms | 80.4 ms | -0.1% | [-0.7%, +0.5%] | +0.0% | ~ | surface/leaf 1.78x |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 68.3 ms | 68.6 ms | +0.4% | [+0.1%, +0.7%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 39.1 ms | 38.9 ms | -0.4% | [-0.8%, -0.0%] | +0.0% | ~ | surface/hit 1.76x |
| `Tape/csg/signedDistance/float/host` | 13.0 ms | 13.0 ms | -0.5% | [-0.6%, -0.4%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/float/host` | 4.60 ms | 4.55 ms | -1.0% | [-1.6%, -0.4%] | - | ~ |  |
| `Tape/smooth/signedDistance/float/host` | 24.7 ms | 24.9 ms | +0.6% | [-0.1%, +1.3%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/float/host` | 39.8 ms | 39.8 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/float/host` | 1.74 ms | 1.75 ms | +0.7% | [-0.1%, +1.4%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/float/host` | 135 µs | 134 µs | -0.6% | [-3.4%, +2.3%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/float/host` | 29.9 ms | 29.9 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/float/host` | 5.69 ms | 5.67 ms | -0.4% | [-2.0%, +1.2%] | - | ~ |  |
| `Tape/chain16/signedDistance/float/host` | 16.2 ms | 16.1 ms | -0.2% | [-1.3%, +0.9%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/float/host` | 4.63 ms | 4.67 ms | +0.9% | [+0.2%, +1.7%] | - | ~ |  |
| `Tape/csg/signedDistance/double/host` | 13.1 ms | 13.1 ms | +0.1% | [+0.0%, +0.1%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/double/host` | 4.62 ms | 4.56 ms | -1.5% | [-1.9%, -1.1%] | - | ~ |  |
| `Tape/smooth/signedDistance/double/host` | 26.2 ms | 26.1 ms | -0.5% | [-0.7%, -0.2%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/double/host` | 41.5 ms | 41.5 ms | -0.2% | [-0.7%, +0.3%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/double/host` | 1.76 ms | 1.75 ms | -0.4% | [-1.5%, +0.7%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/double/host` | 290 µs | 290 µs | +0.2% | [-5.5%, +6.3%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/double/host` | 29.7 ms | 29.6 ms | -0.2% | [-0.3%, -0.0%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/double/host` | 7.73 ms | 7.78 ms | +0.7% | [+0.3%, +1.1%] | - | ~ |  |
| `Tape/chain16/signedDistance/double/host` | 16.4 ms | 16.4 ms | -0.0% | [-0.6%, +0.6%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/double/host` | 7.80 ms | 7.79 ms | -0.1% | [-1.2%, +1.1%] | - | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/host` | 41.7 ms | 41.8 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/host` | 200 ms | 200 ms | -0.2% | [-0.2%, -0.1%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/host` | 42.3 ms | 42.3 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/host` | 218 ms | 218 ms | -0.2% | [-0.2%, -0.1%] | +0.0% | ~ |  |
| `Weld/particles/region/float/host` | 7.75 ms | 7.75 ms | -0.0% | [-0.3%, +0.2%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.1 ms | 12.1 ms | +0.5% | [+0.1%, +0.9%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 417 µs | 416 µs | -0.2% | [-1.0%, +0.6%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/float/host` | 925 µs | 924 µs | -0.2% | [-1.2%, +0.8%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.79 ms | 3.83 ms | +1.3% | [+1.0%, +1.6%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.26 ms | 8.25 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.7 ms | 13.8 ms | +0.7% | [-0.5%, +2.1%] | +0.0% | ~ |  |
| `Weld/blocks/region/double/host` | 427 µs | 420 µs | -1.6% | [-3.8%, +0.6%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 955 µs | 958 µs | +0.4% | [+0.1%, +0.6%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.10 ms | 4.08 ms | -0.4% | [-1.6%, +0.9%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/host` | 5.93 ms | 5.79 ms | -2.4% | [-4.6%, -0.1%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/host` | 2.05 ms | 2.06 ms | +0.3% | [-0.4%, +0.9%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/host` | 3.93 ms | 3.94 ms | +0.4% | [-0.5%, +1.4%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/host` | 1.33 ms | 1.31 ms | -1.1% | [-3.8%, +1.6%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/float/host` | 7.68 ms | 7.68 ms | +0.0% | [-3.6%, +3.8%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/host` | 5.98 ms | 5.99 ms | +0.2% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/host` | 2.19 ms | 2.19 ms | -0.0% | [-0.8%, +0.7%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/host` | 4.09 ms | 4.05 ms | -0.8% | [-2.3%, +0.7%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/host` | 1.36 ms | 1.38 ms | +1.5% | [-0.3%, +3.3%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/double/host` | 8.96 ms | 8.92 ms | -0.4% | [-2.1%, +1.3%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 994.0 s → 983.7 s (-1.0%), the largest peak 1670 MB → 1671 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 10.0 s | 9.8 s | -2.4% | 640 MB | 641 MB | +0.1% | ~ |
| `BVHRefit` | 4.5 s | 4.4 s | -1.2% | 533 MB | 533 MB | +0.1% | ~ |
| `BVHUnion` | 19.6 s | 19.2 s | -2.0% | 975 MB | 975 MB | +0.0% | ~ |
| `BVHUnionMixed` | 8.0 s | 7.8 s | -2.1% | 595 MB | 596 MB | +0.1% | ~ |
| `ClosestPrimitive` | 39.6 s | 39.2 s | -1.2% | 1516 MB | 1516 MB | +0.0% | ~ |
| `ClosestSurface` | 32.8 s | 32.1 s | -2.2% | 1325 MB | 1324 MB | -0.0% | ~ |
| `ConnectedComponents` | 18.5 s | 17.9 s | -3.4% | 967 MB | 968 MB | +0.1% | ~ |
| `Domain` | 21.4 s | 21.0 s | -1.6% | 1108 MB | 1108 MB | +0.1% | ~ |
| `DomainObject` | 19.2 s | 18.4 s | -4.1% | 1001 MB | 1002 MB | +0.1% | ~ |
| `EBGrid` | 15.0 s | 14.4 s | -3.6% | 830 MB | 830 MB | -0.0% | ~ |
| `Fused` | 28.4 s | 27.7 s | -2.7% | 1339 MB | 1339 MB | +0.0% | ~ |
| `LaunchTuning` | 45.0 s | 43.4 s | -3.5% | 1333 MB | 1332 MB | -0.1% | ~ |
| `Mesh` | 16.1 s | 16.0 s | -0.8% | 834 MB | 834 MB | -0.0% | ~ |
| `MeshCSG` | 45.8 s | 45.3 s | -1.1% | 1391 MB | 1392 MB | +0.1% | ~ |
| `MeshClosestPoint` | 14.6 s | 14.3 s | -1.9% | 833 MB | 833 MB | +0.0% | ~ |
| `MeshIngest` | 7.4 s | 7.2 s | -2.6% | 587 MB | 586 MB | -0.1% | ~ |
| `MeshReconcile` | 7.2 s | 7.0 s | -2.1% | 589 MB | 589 MB | +0.0% | ~ |
| `MeshTape` | 47.8 s | 48.3 s | +1.2% | 1424 MB | 1427 MB | +0.2% | ~ |
| `PointCloud` | 7.6 s | 7.5 s | -1.2% | 587 MB | 586 MB | -0.2% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 3.9 s | -1.8% | 498 MB | 496 MB | -0.3% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.4 s | -0.7% | 471 MB | 474 MB | +0.5% | ~ |
| `Profiles` | 4.9 s | 4.8 s | -1.6% | 525 MB | 525 MB | +0.1% | ~ |
| `QueryOrder` | 11.6 s | 11.7 s | +1.0% | 757 MB | 757 MB | +0.1% | ~ |
| `Ray` | 42.2 s | 41.9 s | -0.6% | 1360 MB | 1363 MB | +0.2% | ~ |
| `RayCSG` | 38.8 s | 38.5 s | -0.6% | 1272 MB | 1271 MB | -0.1% | ~ |
| `RayCrossing` | 53.5 s | 54.1 s | +1.0% | 1648 MB | 1648 MB | +0.0% | ~ |
| `RayParticles` | 56.4 s | 55.9 s | -1.0% | 1624 MB | 1620 MB | -0.2% | ~ |
| `RayShell` | 44.2 s | 44.2 s | -0.1% | 1319 MB | 1318 MB | -0.1% | ~ |
| `Regions` | 36.0 s | 35.3 s | -1.9% | 1286 MB | 1285 MB | -0.1% | ~ |
| `Render` | 42.9 s | 42.5 s | -0.9% | 1319 MB | 1318 MB | -0.1% | ~ |
| `RenderSection` | 35.5 s | 35.0 s | -1.4% | 1286 MB | 1286 MB | -0.1% | ~ |
| `ShapeFamilies` | 8.7 s | 8.7 s | +0.6% | 584 MB | 584 MB | -0.0% | ~ |
| `Shapes` | 8.9 s | 8.7 s | -2.8% | 585 MB | 585 MB | -0.0% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.1 s | +1.4% | 582 MB | 581 MB | -0.2% | ~ |
| `SphereCloudRays` | 33.8 s | 33.1 s | -2.0% | 1294 MB | 1293 MB | -0.1% | ~ |
| `SphereContacts` | 4.4 s | 4.5 s | +2.3% | 516 MB | 515 MB | -0.2% | ~ |
| `SurfaceParts` | 49.1 s | 48.8 s | -0.6% | 1670 MB | 1671 MB | +0.1% | ~ |
| `Tape` | 20.2 s | 20.3 s | +0.7% | 1069 MB | 1070 MB | +0.1% | ~ |
| `TapeBVHUnion` | 17.9 s | 18.2 s | +1.8% | 938 MB | 938 MB | +0.0% | ~ |
| `Weld` | 33.0 s | 32.7 s | -0.9% | 1288 MB | 1288 MB | +0.0% | ~ |
| `WeldedUnion` | 31.4 s | 31.6 s | +0.5% | 1285 MB | 1286 MB | +0.1% | ~ |
| **all, in both** | 994.0 s | 983.7 s | -1.0% | 1670 MB | 1671 MB | +0.1% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (2 cases): RayCrossing/csg-tape/firstCrossing/double/host, RayShell/armadillo-tape/firstHit/float/host

These probes compiled to the same code on both sides and were not run (112 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ConnectedComponents (4), Mesh (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), Profiles (8), ShapeFamilies (24), Shapes (20)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: red
base: 10b50374
base-fingerprint: 95201f437bf77907815a7c85957a8f36822da467
head: 6dbd3519
head-fingerprint: 47b9796ba33a81a175b11b4043bf20074d7e126f
cases: 372
rounds: 2
reps: 3
date: 2026-12-21
-->

## Device comparison (CUDA): red

**Accepted:** A change of algorithm that favors the most used point BVH class.

`6dbd3519` against `10b50374` (10b503740fe8ddd3b79ac2d05b585af6db702cf4), 2026-12-21.

**VERDICT: MAJOR regression in 6 cases; do not merge until it is fixed or accepted (see Flagged above)**

Performance comparison: 6 major, 2 minor, 11 faster, 0 differ, 0 lost, 372 cases

- base: 10b50374 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 6dbd3519 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/hostdevice` | 359 µs | 361 µs | +0.6% | [+0.3%, +1.0%] | - | ~ | device 10.0x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/float/hostdevice` | 1.51 ms | 1.51 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 5.2x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/hostdevice` | 58.9 ms | 59.0 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 3.3x faster than the host |
| `ClosestPrimitive/csg/closestPrimitive/double/hostdevice` | 1.31 ms | 1.31 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 2.9x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/double/hostdevice` | 5.45 ms | 5.45 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 1.5x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/hostdevice` | 521 ms | 522 ms | +0.1% | [-1.0%, +1.2%] | - | ~ | device 0.4x faster than the host |
| `ClosestSurface/cloud/closestSurface/float/hostdevice` | 19.9 ms | 20.0 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 3.4x faster than the host |
| `ClosestSurface/cloud/closestLeaf/float/hostdevice` | 8.35 ms | 8.36 ms | +0.1% | [+0.0%, +0.3%] | - | ~ | device 4.8x faster than the host; surface/leaf 2.39x |
| `ClosestSurface/union/closestSurface/float/hostdevice` | 15.6 ms | 15.6 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 7.9x faster than the host (was 8.8x) |
| `ClosestSurface/union/closestLeaf/float/hostdevice` | 6.20 ms | 6.20 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 10.0x faster than the host; surface/leaf 2.52x |
| `ClosestSurface/cloud/closestSurface/double/hostdevice` | 148 ms | 144 ms | -2.5% | [-3.3%, -1.6%] | - | ~ | device 0.5x faster than the host |
| `ClosestSurface/cloud/closestLeaf/double/hostdevice` | 60.0 ms | 60.1 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 0.7x faster than the host; surface/leaf 2.40x |
| `ClosestSurface/union/closestSurface/double/hostdevice` | 71.8 ms | 71.6 ms | -0.2% | [-1.0%, +0.5%] | - | ~ | device 1.8x faster than the host (was 2.3x) |
| `ClosestSurface/union/closestLeaf/double/hostdevice` | 28.0 ms | 28.0 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.3x faster than the host; surface/leaf 2.56x |
| `Domain/particles/labels/float/hostdevice` | 4.00 ms | 4.00 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 3.5x faster than the host |
| `Domain/particles/labelAt/float/hostdevice` | 2.76 ms | 2.77 ms | +0.2% | [-0.2%, +0.6%] | - | ~ | device 2.5x faster than the host |
| `Domain/particles/surfaceGroups/float/hostdevice` | 115 µs | 114 µs | -1.2% | [-2.6%, +0.2%] | - | ~ | device 13.2x faster than the host (was 12.8x) |
| `Domain/particles/labels/double/hostdevice` | 7.32 ms | 7.14 ms | -2.4% | [-2.8%, -2.0%] | - | ~ | device 2.0x faster than the host |
| `Domain/particles/labelAt/double/hostdevice` | 3.22 ms | 3.21 ms | -0.2% | [-0.5%, +0.2%] | - | ~ | device 2.2x faster than the host |
| `Domain/particles/surfaceGroups/double/hostdevice` | 120 µs | 121 µs | +0.6% | [-0.7%, +2.0%] | - | ~ | device 12.4x faster than the host |
| `DomainObject/partsWhole/labels/float/hostdevice` | 12.3 ms | 12.3 ms | +0.1% | [-0.5%, +0.7%] | - | ~ | device 3.5x faster than the host (was 4.2x) |
| `DomainObject/partsWhole/labelAt/float/hostdevice` | 8.83 ms | 8.83 ms | +0.0% | [-0.2%, +0.3%] | - | ~ | device 3.1x faster than the host |
| `DomainObject/partsOwn/labels/float/hostdevice` | 272 µs | 275 µs | +0.9% | [+0.3%, +1.5%] | - | ~ | device 2.4x faster than the host (was 2.5x); whole/own 44.89x |
| `DomainObject/partsOwn/labelAt/float/hostdevice` | 167 µs | 168 µs | +0.3% | [-0.5%, +1.2%] | - | ~ | device 2.2x faster than the host (was 2.0x); whole/own 52.69x |
| `DomainObject/partsWhole/labels/double/hostdevice` | 19.3 ms | 19.3 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 2.3x faster than the host |
| `DomainObject/partsWhole/labelAt/double/hostdevice` | 10.5 ms | 10.5 ms | -0.1% | [-0.6%, +0.3%] | - | ~ | device 2.2x faster than the host |
| `DomainObject/partsOwn/labels/double/hostdevice` | 407 µs | 405 µs | -0.3% | [-0.9%, +0.3%] | - | ~ | device 1.7x faster than the host; whole/own 47.66x |
| `DomainObject/partsOwn/labelAt/double/hostdevice` | 226 µs | 224 µs | -0.9% | [-1.5%, -0.3%] | - | ~ | device 1.5x faster than the host (was 1.7x); whole/own 46.87x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/hostdevice` | 10.4 ms | 10.3 ms | -1.0% | [-1.5%, -0.4%] | +0.0% | ~ | device 10.0x faster than the host |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/hostdevice` | 10.4 ms | 10.3 ms | -1.4% | [-2.6%, -0.2%] | +0.0% | ~ | device 9.4x faster than the host; grid/morton 1.01x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/hostdevice` | 17.5 ms | 17.3 ms | -1.2% | [-2.0%, -0.4%] | +0.0% | ~ | device 7.7x faster than the host (was 9.0x); grid/shuffled 0.60x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/hostdevice` | 226 ms | 226 ms | -0.2% | [-1.6%, +1.3%] | +0.0% | ~ | device 0.5x faster than the host |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/hostdevice` | 164 ms | 163 ms | -0.6% | [-2.9%, +1.7%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.38x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/hostdevice` | 287 ms | 287 ms | -0.1% | [-1.0%, +0.9%] | +0.0% | ~ | device 0.4x faster than the host; grid/shuffled 0.79x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/hostdevice` | 27.2 ms | 27.2 ms | +0.1% | [-0.7%, +0.9%] | +0.0% | ~ | device 5.3x faster than the host (was 4.2x) |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/hostdevice` | 29.2 ms | 29.3 ms | +0.2% | [+0.0%, +0.4%] | +0.0% | ~ | device 4.1x faster than the host (was 3.4x); grid/morton 0.93x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/hostdevice` | 61.3 ms | 61.3 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ | device 2.5x faster than the host (was 2.4x); grid/shuffled 0.44x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/hostdevice` | 207 ms | 205 ms | -1.1% | [-2.0%, -0.2%] | +0.0% | ~ | device 0.5x faster than the host |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/hostdevice` | 158 ms | 161 ms | +2.0% | [+0.5%, +3.4%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.27x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/hostdevice` | 253 ms | 252 ms | -0.5% | [-0.9%, -0.2%] | +0.0% | ~ | device 0.6x faster than the host; grid/shuffled 0.81x |
| `Fused/csg/signedDistance/float/hostdevice` | 48.0 µs | 48.0 µs | -0.1% | [-0.7%, +0.4%] | - | ~ | device 23.2x faster than the host; tape/fused 4.79x |
| `Fused/smooth/signedDistance/float/hostdevice` | 50.0 µs | 49.8 µs | -0.3% | [-0.8%, +0.2%] | - | ~ | device 44.6x faster than the host; tape/fused 7.67x |
| `Fused/chain16/signedDistance/float/hostdevice` | 47.8 µs | 47.8 µs | +0.1% | [-0.1%, +0.3%] | - | ~ | device 9.1x faster than the host; tape/fused 10.69x |
| `Fused/drilled-mesh/signedDistance/float/hostdevice` | 17.3 ms | 17.3 ms | +0.1% | [-0.6%, +0.8%] | - | ~ | device 6.8x faster than the host; tape/fused 1.80x |
| `Fused/drilled-mesh-tape/signedDistance/float/hostdevice` | 31.2 ms | 31.2 ms | -0.1% | [-0.4%, +0.3%] | - | ~ | device 3.8x faster than the host (was 4.1x) |
| `Fused/csg/signedDistance/double/hostdevice` | 810 µs | 810 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.5x faster than the host; tape/fused 1.06x |
| `Fused/smooth/signedDistance/double/hostdevice` | 1.55 ms | 1.55 ms | +0.0% | [+0.0%, +0.1%] | - | ~ | device 1.6x faster than the host; tape/fused 1.12x |
| `Fused/chain16/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 0.6x faster than the host (was 0.6x); tape/fused 1.01x |
| `Fused/drilled-mesh/signedDistance/double/hostdevice` | 282 ms | 284 ms | +0.5% | [-2.6%, +3.8%] | - | ~ | device 0.4x faster than the host; tape/fused 0.99x |
| `Fused/drilled-mesh-tape/signedDistance/double/hostdevice` | 282 ms | 282 ms | -0.0% | [-1.1%, +1.1%] | - | ~ | device 0.4x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 8.27 ms | 8.23 ms | -0.5% | [-1.4%, +0.4%] | +0.0% | ~ | device 10.7x faster than the host (was 11.3x) |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 8.33 ms | 8.39 ms | +0.8% | [+0.1%, +1.5%] | +0.0% | ~ | device 10.5x faster than the host; default/this 0.98x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 8.19 ms | 8.21 ms | +0.3% | [-1.5%, +2.2%] | +0.0% | ~ | device 10.8x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 8.20 ms | 8.33 ms | +1.5% | [+0.7%, +2.4%] | +0.0% | ~ | device 10.8x faster than the host; default/this 0.99x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 729 µs | 729 µs | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ | device 3.5x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.81 ms | 1.81 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.40x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.07 ms | 1.07 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ | device 2.4x faster than the host; default/this 0.68x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 843 µs | 847 µs | +0.5% | [+0.1%, +0.9%] | +0.0% | ~ | device 3.0x faster than the host; default/this 0.86x |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 729 µs | 729 µs | -0.1% | [-0.6%, +0.5%] | +0.0% | ~ | device 12.2x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 816 µs | 813 µs | -0.3% | [-1.1%, +0.5%] | +0.0% | ~ | device 10.9x faster than the host; default/this 0.90x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 730 µs | 728 µs | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ | device 12.2x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 725 µs | 727 µs | +0.2% | [-0.6%, +1.0%] | +0.0% | ~ | device 12.1x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 162 ms | 160 ms | -1.2% | [-2.9%, +0.5%] | +0.0% | ~ | device 0.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 159 ms | 162 ms | +2.0% | [-1.3%, +4.3%] | +0.0% | ~ | device 0.5x faster than the host (was 0.6x); default/this 0.99x (was 1.02x) |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 161 ms | 160 ms | -0.3% | [-3.4%, +2.9%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 163 ms | 159 ms | -2.5% | [-4.8%, -0.2%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.01x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.41 ms | 1.42 ms | +0.3% | [+0.1%, +0.6%] | +0.0% | ~ | device 1.9x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 2.82 ms | 2.83 ms | +0.3% | [-0.3%, +0.8%] | +0.0% | ~ | device 0.9x faster than the host; default/this 0.50x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.99 ms | 1.99 ms | -0.4% | [-1.1%, +0.2%] | +0.0% | ~ | device 1.3x faster than the host; default/this 0.71x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.60 ms | 1.60 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.89x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.25 ms | 7.24 ms | -0.2% | [-0.3%, -0.0%] | +0.0% | ~ | device 1.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.27 ms | 7.29 ms | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.25 ms | 7.29 ms | +0.5% | [+0.4%, +0.6%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.26 ms | 7.32 ms | +0.7% | [-0.2%, +1.6%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.04 ms | 2.03 ms | -0.5% | [-0.9%, -0.0%] | - | ~ | device 5.0x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.43 ms | 3.44 ms | +0.2% | [-0.4%, +0.7%] | - | ~ | device 4.0x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.41 ms | 6.39 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 4.4x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 62.7 ms | 63.6 ms | +1.5% | [-0.9%, +3.9%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 92.9 ms | 94.3 ms | +1.5% | [+0.1%, +3.0%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 234 ms | 237 ms | +1.4% | [-1.2%, +4.2%] | - | ~ | device 3.5x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 24.6 ms | 24.5 ms | -0.5% | [-1.5%, +0.4%] | - | ~ | device 2.0x faster than the host; tape/fused 2.60x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 26.6 ms | 27.1 ms | +1.9% | [+1.2%, +2.6%] | - | ~ | device 2.2x faster than the host; tape/fused 3.47x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 64.8 ms | 65.2 ms | +0.6% | [-0.3%, +1.5%] | - | ~ | device 3.9x faster than the host; tape/fused 3.64x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 20.3 ms | 20.5 ms | +1.0% | [-0.2%, +2.1%] | - | ~ | device 0.5x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 39.0 ms | 39.1 ms | +0.1% | [-1.0%, +1.2%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 42.0 ms | 42.6 ms | +1.6% | [-0.2%, +3.5%] | - | ~ | device 0.7x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 541 ms | 549 ms | +1.5% | [-0.7%, +3.7%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 850 ms | 856 ms | +0.7% | [-2.4%, +3.9%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.97 s | 1.96 s | -0.7% | [-1.5%, +0.1%] | - | ~ | device 0.5x faster than the host (was 0.4x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 205 ms | 204 ms | -0.5% | [-6.6%, +5.8%] | - | ~ | device 0.2x faster than the host; tape/fused 2.69x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 300 ms | 308 ms | +2.6% | [+1.7%, +3.5%] | - | ~ | device 0.2x faster than the host; tape/fused 2.78x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 534 ms | 526 ms | -1.4% | [-3.3%, +0.5%] | - | ~ | device 0.5x faster than the host; tape/fused 3.72x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.31 ms | 1.31 ms | +0.2% | [-0.0%, +0.4%] | - | ~ | device 15.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.32 ms | 1.32 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 15.6x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.14 ms | 2.15 ms | +0.7% | [+0.1%, +1.2%] | - | ~ | device 7.8x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.51 ms | 3.50 ms | -0.2% | [-0.4%, -0.0%] | - | ~ | device 10.4x faster than the host; mesh/tape 0.37x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.77 ms | 2.77 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 7.7x faster than the host; mesh/tape 0.48x |
| `MeshTape/tape/frame/float/hostdevice` | 4.56 ms | 4.57 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 4.8x faster than the host; mesh/tape 0.47x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.78 ms | 3.79 ms | +0.3% | [-0.1%, +0.6%] | - | ~ | device 9.7x faster than the host; mesh/view 0.35x |
| `MeshTape/view/frame/float/hostdevice` | 5.82 ms | 5.82 ms | +0.0% | [-0.2%, +0.3%] | - | ~ | device 4.1x faster than the host; mesh/view 0.37x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 30.3 ms | 30.2 ms | -0.4% | [-0.5%, -0.2%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 30.4 ms | 30.2 ms | -0.6% | [-1.2%, +0.1%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 26.0 ms | 25.9 ms | -0.5% | [-1.9%, +0.8%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 43.4 ms | 43.4 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 0.8x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 30.4 ms | 30.5 ms | +0.2% | [-0.3%, +0.7%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 33.0 ms | 33.1 ms | +0.4% | [+0.1%, +0.8%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 43.4 ms | 43.4 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 0.9x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 36.1 ms | 36.2 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 0.7x faster than the host; mesh/view 0.72x |
| `PointCloudBVH/uniform/closest-morton/float/hostdevice` | 678 µs | 681 µs | +0.4% | [-0.0%, +0.9%] | - | ~ | device 11.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/float/hostdevice` | 1.82 ms | 1.82 ms | -0.1% | [-0.5%, +0.2%] | - | ~ | device 5.7x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/float/hostdevice` | 994 µs | 994 µs | -0.1% | [-0.6%, +0.4%] | - | ~ | device 9.4x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/float/hostdevice` | 4.61 ms | 4.61 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 5.4x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/float/hostdevice` | 2.97 ms | 2.97 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/uniform/closest-morton/double/hostdevice` | 7.09 ms | 7.09 ms | -0.0% | [-0.7%, +0.6%] | - | ~ | device 1.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/double/hostdevice` | 7.80 ms | 7.76 ms | -0.5% | [-0.9%, -0.1%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/double/hostdevice` | 13.3 ms | 13.4 ms | +0.2% | [+0.1%, +0.4%] | - | ~ | device 0.8x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/double/hostdevice` | 20.9 ms | 20.9 ms | -0.1% | [-0.2%, -0.1%] | - | ~ | device 1.3x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/double/hostdevice` | 11.9 ms | 11.9 ms | -0.2% | [-0.2%, -0.1%] | - | ~ | device 1.4x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/float/hostdevice` | 1.45 ms | 1.45 ms | -0.1% | [-2.3%, +2.1%] | - | ~ | device 6.5x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/float/hostdevice` | 3.88 ms | 3.88 ms | +0.0% | [-0.4%, +0.5%] | - | ~ | device 3.3x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/float/hostdevice` | 524 µs | 526 µs | +0.4% | [-0.1%, +1.0%] | - | ~ | device 15.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/float/hostdevice` | 4.53 ms | 4.52 ms | -0.1% | [-0.6%, +0.3%] | - | ~ | device 6.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/float/hostdevice` | 4.33 ms | 4.26 ms | -1.6% | [-2.7%, -0.5%] | - | ~ | device 5.3x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/double/hostdevice` | 8.11 ms | 8.23 ms | +1.5% | [-0.4%, +3.5%] | - | ~ | device 1.1x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/double/hostdevice` | 15.7 ms | 15.7 ms | -0.1% | [-0.8%, +0.6%] | - | ~ | device 0.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/double/hostdevice` | 4.02 ms | 4.00 ms | -0.7% | [-0.9%, -0.5%] | - | ~ | device 2.1x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/double/hostdevice` | 17.5 ms | 17.5 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 1.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/double/hostdevice` | 14.9 ms | 14.9 ms | -0.2% | [-0.6%, +0.1%] | - | ~ | device 1.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/float/hostdevice` | 1.59 ms | 1.58 ms | -0.7% | [-2.6%, +1.1%] | - | ~ | device 10.4x faster than the host |
| `PointCloudBVH/sphere/closest-random/float/hostdevice` | 4.58 ms | 4.59 ms | +0.1% | [+0.1%, +0.2%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/float/hostdevice` | 835 µs | 833 µs | -0.2% | [-0.9%, +0.6%] | - | ~ | device 10.3x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/float/hostdevice` | 2.87 ms | 2.87 ms | +0.2% | [-0.0%, +0.5%] | - | ~ | device 6.9x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/float/hostdevice` | 4.15 ms | 4.16 ms | +0.2% | [-0.3%, +0.7%] | - | ~ | device 5.4x faster than the host |
| `PointCloudBVH/sphere/closest-morton/double/hostdevice` | 16.4 ms | 16.5 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/closest-random/double/hostdevice` | 21.0 ms | 21.0 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/double/hostdevice` | 8.93 ms | 8.95 ms | +0.2% | [-0.1%, +0.6%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/double/hostdevice` | 14.5 ms | 14.5 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/double/hostdevice` | 20.3 ms | 20.2 ms | -0.6% | [-1.9%, +0.6%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/float/hostdevice` | 2.73 ms | 2.72 ms | -0.2% | [-1.2%, +0.7%] | - | ~ | device 4.6x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/float/hostdevice` | 6.71 ms | 6.73 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 2.3x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/float/hostdevice` | 1.38 ms | 1.38 ms | +0.1% | [-0.5%, +0.7%] | - | ~ | device 6.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/float/hostdevice` | 2.73 ms | 2.73 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 7.9x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/float/hostdevice` | 6.37 ms | 6.41 ms | +0.6% | [-0.1%, +1.2%] | - | ~ | device 3.0x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/double/hostdevice` | 34.0 ms | 33.8 ms | -0.6% | [-1.2%, +0.0%] | - | ~ | device 0.4x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/double/hostdevice` | 68.3 ms | 68.6 ms | +0.4% | [+0.3%, +0.5%] | - | ~ | device 0.2x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/double/hostdevice` | 18.4 ms | 18.3 ms | -0.7% | [-1.0%, -0.5%] | - | ~ | device 0.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/double/hostdevice` | 20.7 ms | 20.8 ms | +0.5% | [-0.1%, +1.0%] | - | ~ | device 1.0x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/double/hostdevice` | 38.4 ms | 38.2 ms | -0.4% | [-2.4%, +1.5%] | - | ~ | device 0.5x faster than the host |
| `PointCloudBVHBuild/uniform/build/float/hostdevice` | 12.8 ms | 11.2 ms | -12.3% | [-12.6%, -12.1%] | +0.0% | faster | device 4.1x faster than the host (was 3.6x) |
| `PointCloudBVHBuild/uniform/rebuild/float/hostdevice` | 9.64 ms | 7.86 ms | -18.4% | [-18.6%, -18.0%] | +13.7% | **MAJOR** | pool bytes up; device 4.3x faster than the host (was 3.5x) |
| `PointCloudBVHBuild/uniform/build/double/hostdevice` | 12.8 ms | 11.3 ms | -12.0% | [-12.4%, -11.6%] | +0.0% | faster | device 4.1x faster than the host (was 3.6x) |
| `PointCloudBVHBuild/uniform/rebuild/double/hostdevice` | 10.2 ms | 8.56 ms | -16.2% | [-16.3%, -15.8%] | +8.9% | minor | pool bytes up; device 4.4x faster than the host (was 3.7x) |
| `PointCloudHashGridBuild/uniform/build/float/hostdevice` | 3.28 ms | 4.14 ms | +26.1% | [+25.7%, +26.8%] | +24.9% | **MAJOR** | pool bytes up; device 3.0x faster than the host (was 3.7x) |
| `PointCloudHashGridBuild/uniform/rebuild/float/hostdevice` | 2.59 ms | 2.92 ms | +13.0% | [+12.2%, +14.1%] | +24.9% | **MAJOR** | pool bytes up; device 3.1x faster than the host (was 3.4x) |
| `PointCloudHashGridBuild/uniform/build/double/hostdevice` | 4.56 ms | 4.51 ms | -1.1% | [-1.6%, -0.9%] | +18.2% | **MAJOR** | pool bytes up; device 2.7x faster than the host (was 2.6x) |
| `PointCloudHashGridBuild/uniform/rebuild/double/hostdevice` | 3.05 ms | 3.35 ms | +9.8% | [+9.6%, +10.3%] | +18.2% | **MAJOR** | pool bytes up; device 3.0x faster than the host (was 3.3x) |
| `QueryOrder/random/mortonOrder/float/hostdevice` | 16.9 ms | 11.4 ms | -32.4% | [-32.7%, -32.2%] | - | faster | device 5.1x faster than the host (was 3.5x) |
| `QueryOrder/armadillo/distance-arrived/float/hostdevice` | 9.06 ms | 9.11 ms | +0.5% | [-0.1%, +1.1%] | +0.0% | ~ | device 5.0x faster than the host |
| `QueryOrder/armadillo/distance-ordered/float/hostdevice` | 7.26 ms | 7.32 ms | +0.8% | [-2.0%, +3.7%] | +0.0% | ~ | device 5.5x faster than the host; arrived/ordered 1.24x |
| `QueryOrder/random/mortonOrder/double/hostdevice` | 17.5 ms | 11.9 ms | -31.9% | [-31.9%, -31.9%] | - | faster | device 5.0x faster than the host (was 3.5x) |
| `QueryOrder/armadillo/distance-arrived/double/hostdevice` | 111 ms | 113 ms | +2.2% | [+1.2%, +3.2%] | +0.0% | ~ | device 0.4x faster than the host |
| `QueryOrder/armadillo/distance-ordered/double/hostdevice` | 80.5 ms | 79.3 ms | -1.4% | [-3.4%, +0.6%] | +0.0% | ~ | device 0.5x faster than the host; arrived/ordered 1.43x (was 1.38x) |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 706 µs | 702 µs | -0.5% | [-1.0%, -0.0%] | - | ~ | device 17.2x faster than the host; hand/api 0.94x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.31 ms | 1.32 ms | +0.5% | [-0.2%, +1.2%] | - | ~ | device 15.1x faster than the host; hand/api 0.93x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 658 µs | 663 µs | +0.8% | [+0.6%, +1.1%] | - | ~ | device 17.7x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.24 ms | 1.23 ms | -0.7% | [-0.9%, -0.4%] | - | ~ | device 15.8x faster than the host |
| `Ray/mesh/intersects-morton/float/hostdevice` | 620 µs | 624 µs | +0.7% | [-0.1%, +1.5%] | - | ~ | device 16.1x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.16 ms | 1.15 ms | -0.3% | [-0.6%, -0.1%] | - | ~ | device 14.9x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.19 ms | 1.19 ms | -0.4% | [-0.7%, -0.2%] | - | ~ | device 11.9x faster than the host; triangles/polygons 0.59x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.49 ms | 2.49 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 9.6x faster than the host; triangles/polygons 0.53x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.07 ms | 1.07 ms | -0.2% | [-0.9%, +0.4%] | - | ~ | device 11.8x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.18 ms | 2.18 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 9.8x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 612 µs | 630 µs | +3.0% | [+0.0%, +6.1%] | - | ~ | device 2.4x faster than the host (was 2.5x); tape/fused 1.15x (was 1.19x) |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 729 µs | 663 µs | -9.1% | [-9.3%, -8.9%] | - | faster | device 2.7x faster than the host (was 2.5x); tape/fused 1.32x (was 1.20x) |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 727 µs | 723 µs | -0.5% | [-0.9%, -0.2%] | - | ~ | device 3.5x faster than the host |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 874 µs | 872 µs | -0.2% | [-0.6%, +0.2%] | - | ~ | device 3.4x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 18.7 ms | 18.7 ms | -0.1% | [-0.3%, +0.0%] | - | ~ | device 0.7x faster than the host; hand/api 0.96x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 30.3 ms | 30.3 ms | -0.0% | [-0.4%, +0.4%] | - | ~ | device 0.7x faster than the host; hand/api 0.96x |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 18.0 ms | 18.0 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 29.1 ms | 29.1 ms | +0.2% | [-0.2%, +0.6%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh/intersects-morton/double/hostdevice` | 15.8 ms | 15.9 ms | +0.5% | [-0.9%, +2.0%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 25.9 ms | 25.9 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 17.1 ms | 17.1 ms | +0.0% | [-0.9%, +0.9%] | - | ~ | device 0.8x faster than the host; triangles/polygons 1.09x |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 25.5 ms | 25.6 ms | +0.8% | [+0.3%, +1.3%] | - | ~ | device 1.0x faster than the host; triangles/polygons 1.18x |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 15.0 ms | 15.0 ms | +0.3% | [-0.7%, +1.3%] | - | ~ | device 0.9x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 22.9 ms | 23.0 ms | +0.1% | [-0.8%, +1.0%] | - | ~ | device 1.0x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.25 ms | 1.25 ms | +0.3% | [-0.6%, +1.2%] | - | ~ | device 1.3x faster than the host; tape/fused 1.13x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.36 ms | 2.36 ms | +0.2% | [-0.1%, +0.6%] | - | ~ | device 0.8x faster than the host; tape/fused 1.06x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.41 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 1.9x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.51 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.54 ms | 2.54 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 2.9x faster than the host; marched/traced 3.54x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.99 ms | 2.99 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 2.6x faster than the host; marched/traced 4.63x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 9.01 ms | 9.01 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 4.2x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.9 ms | 13.9 ms | -0.1% | [-0.4%, +0.1%] | - | ~ | device 3.1x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.42 ms | 2.42 ms | -0.1% | [-0.6%, +0.3%] | - | ~ | device 3.5x faster than the host; marched/traced 12.26x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 6.11 ms | 6.10 ms | -0.1% | [-0.4%, +0.1%] | - | ~ | device 2.5x faster than the host; marched/traced 9.18x |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 29.6 ms | 29.6 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 2.3x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 56.0 ms | 56.0 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 2.3x faster than the host (was 2.8x) |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.85 ms | 5.87 ms | +0.3% | [-0.0%, +0.7%] | - | ~ | device 2.7x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 9.83 ms | 9.83 ms | -0.1% | [-0.1%, +0.0%] | - | ~ | device 2.8x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 6.18 ms | 6.17 ms | -0.1% | [-0.2%, -0.1%] | - | ~ | device 1.2x faster than the host; marched/traced 26.03x |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.5 ms | 10.6 ms | +0.5% | [+0.2%, +0.8%] | - | ~ | device 0.8x faster than the host; marched/traced 24.45x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 159 ms | 161 ms | +0.9% | [+0.3%, +1.4%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 259 ms | 259 ms | -0.2% | [-1.1%, +0.8%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.98 ms | 4.98 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 1.7x faster than the host; marched/traced 22.06x |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.6 ms | 12.6 ms | -0.1% | [-0.3%, +0.2%] | - | ~ | device 1.2x faster than the host; marched/traced 17.12x |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 113 ms | 110 ms | -2.5% | [-5.5%, +0.6%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 215 ms | 215 ms | +0.3% | [-1.2%, +1.8%] | - | ~ | device 0.5x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 19.3 ms | 19.4 ms | +0.3% | [-0.1%, +0.6%] | - | ~ | device 0.8x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 27.1 ms | 27.0 ms | -0.3% | [-0.7%, +0.1%] | - | ~ | device 1.0x faster than the host |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 708 µs | 707 µs | -0.2% | [-0.5%, +0.2%] | - | ~ | device 17.6x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.32 ms | 1.31 ms | -0.7% | [-1.2%, -0.1%] | - | ~ | device 15.7x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 709 µs | 700 µs | -1.2% | [-3.0%, +0.5%] | - | ~ | device 17.8x faster than the host; hit/crossing 1.01x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.31 ms | 1.31 ms | -0.2% | [-0.3%, +0.0%] | - | ~ | device 15.8x faster than the host; hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 735 µs | 735 µs | +0.1% | [-0.0%, +0.2%] | - | ~ | device 3.5x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 881 µs | 882 µs | +0.1% | [-0.7%, +0.9%] | - | ~ | device 3.4x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 632 µs | 629 µs | -0.5% | [-0.7%, -0.4%] | - | ~ | device 3.1x faster than the host; hit/crossing 1.17x |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 647 µs | 647 µs | -0.0% | [-0.5%, +0.5%] | - | ~ | device 3.6x faster than the host; hit/crossing 1.36x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.76 ms | 4.77 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 10.1x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.3 ms | 10.3 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 9.9x faster than the host (was 6.9x) |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.20 ms | 4.20 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 10.0x faster than the host; hit/crossing 1.14x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 9.11 ms | 9.10 ms | -0.1% | [-0.1%, +0.0%] | - | ~ | device 6.9x faster than the host; hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 58.0 ms | 57.1 ms | -1.6% | [-3.2%, -0.0%] | - | ~ | device 3.4x faster than the host (was 3.0x) |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 82.6 ms | 82.7 ms | +0.2% | [-1.3%, +1.7%] | - | ~ | device 2.5x faster than the host (was 2.3x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 46.9 ms | 47.4 ms | +1.1% | [+0.2%, +1.9%] | - | ~ | device 3.0x faster than the host; hit/crossing 1.20x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 62.8 ms | 62.8 ms | -0.0% | [-0.5%, +0.5%] | - | ~ | device 2.5x faster than the host; hit/crossing 1.32x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 18.8 ms | 18.7 ms | -0.4% | [-1.2%, +0.4%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 30.3 ms | 30.3 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 18.7 ms | 18.8 ms | +0.5% | [-0.5%, +1.4%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.00x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 30.3 ms | 30.3 ms | -0.2% | [-1.0%, +0.6%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.42 ms | +0.5% | [+0.3%, +0.7%] | - | ~ | device 1.9x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.52 ms | 2.52 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 1.2x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.11 ms | 1.11 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 1.9x faster than the host; hit/crossing 1.28x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.16 ms | 1.16 ms | -0.4% | [-1.2%, +0.4%] | - | ~ | device 2.1x faster than the host; hit/crossing 2.17x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 68.9 ms | 68.9 ms | +0.1% | [-0.0%, +0.1%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 129 ms | 129 ms | -0.4% | [-0.4%, -0.4%] | - | ~ | device 0.6x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 62.1 ms | 62.4 ms | +0.5% | [+0.2%, +0.7%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.10x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 117 ms | 120 ms | +2.0% | [+0.8%, +3.3%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.08x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 488 ms | 455 ms | -6.8% | [-12.4%, -0.5%] | - | faster | device 0.4x faster than the host (was 0.4x) |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 704 ms | 713 ms | +1.2% | [+0.9%, +1.6%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 393 ms | 410 ms | +4.5% | [-1.5%, +10.7%] | - | ~ | device 0.4x faster than the host (was 0.4x); hit/crossing 1.11x (was 1.24x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 519 ms | 534 ms | +2.9% | [+0.3%, +5.6%] | - | ~ | device 0.3x faster than the host; hit/crossing 1.33x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.57 ms | 3.66 ms | +2.4% | [-1.5%, +6.5%] | - | ~ | device 1.2x faster than the host; marched/traced 3.33x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.80 ms | 4.74 ms | -1.2% | [-1.6%, -0.7%] | - | ~ | device 0.9x faster than the host; marched/traced 5.63x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.1 ms | 12.2 ms | +0.4% | [+0.2%, +0.6%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.7 ms | 26.7 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.25 ms | 1.27 ms | +1.0% | [-0.2%, +2.1%] | - | ~ | device 2.4x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.85 ms | 1.86 ms | +0.3% | [-0.1%, +0.6%] | - | ~ | device 1.8x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 96.9 µs | 98.6 µs | +1.8% | [-1.6%, +5.3%] | - | ~ | device 14.6x faster than the host (was 15.3x) |
| `RayParticles/armadillo/step-random/float/hostdevice` | 154 µs | 153 µs | -0.1% | [-0.9%, +0.7%] | - | ~ | device 10.9x faster than the host |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 815 µs | 815 µs | -0.0% | [-0.3%, +0.3%] | - | ~ | device 2.9x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 954 µs | 958 µs | +0.3% | [+0.2%, +0.5%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 36.4 ms | 36.0 ms | -1.0% | [-1.9%, -0.1%] | - | ~ | device 0.1x faster than the host; marched/traced 3.38x (was 3.26x) |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 36.4 ms | 37.1 ms | +2.0% | [-0.8%, +4.8%] | - | ~ | device 0.1x faster than the host; marched/traced 6.27x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 119 ms | 122 ms | +2.5% | [+0.5%, +4.5%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 235 ms | 233 ms | -0.8% | [-3.3%, +1.7%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 16.1 ms | 16.5 ms | +2.3% | [-1.8%, +6.3%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 22.1 ms | 21.8 ms | -1.3% | [-3.4%, +0.7%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.17 ms | 1.11 ms | -4.7% | [-7.0%, -2.4%] | - | faster | device 1.3x faster than the host (was 1.3x) |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.54 ms | 2.53 ms | -0.5% | [-2.1%, +1.2%] | - | ~ | device 0.7x faster than the host |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 5.99 ms | 5.98 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.75 ms | 6.76 ms | +0.1% | [-0.7%, +0.9%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 23.1 ms | 23.0 ms | -0.5% | [-1.2%, +0.1%] | - | ~ | device 2.2x faster than the host; marched/traced 2.73x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.3 ms | 28.4 ms | +0.4% | [-0.4%, +1.2%] | - | ~ | device 1.9x faster than the host; marched/traced 3.71x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 62.9 ms | 62.6 ms | -0.5% | [-1.1%, +0.0%] | - | ~ | device 3.6x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 105 ms | 105 ms | -0.1% | [-1.6%, +1.5%] | - | ~ | device 2.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 13.8 ms | 13.7 ms | -0.6% | [-0.9%, -0.4%] | - | ~ | device 3.6x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.4 ms | 17.5 ms | +0.2% | [-0.3%, +0.7%] | - | ~ | device 3.1x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 300 ms | 306 ms | +2.0% | [+0.0%, +4.0%] | - | ~ | device 0.2x faster than the host; marched/traced 1.84x |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 347 ms | 350 ms | +0.8% | [-2.8%, +5.1%] | - | ~ | device 0.2x faster than the host; marched/traced 2.84x |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 558 ms | 563 ms | +1.1% | [-0.2%, +2.4%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 1.00 s | 994 ms | -0.8% | [-1.2%, -0.5%] | - | ~ | device 0.3x faster than the host (was 0.2x) |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 188 ms | 186 ms | -0.8% | [-3.0%, +1.5%] | - | ~ | device 0.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 237 ms | 233 ms | -1.6% | [-1.8%, -1.4%] | - | ~ | device 0.2x faster than the host |
| `Regions/particles/region/float/hostdevice` | 2.76 ms | 2.75 ms | -0.3% | [-0.4%, -0.1%] | - | ~ | device 2.7x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.67 ms | 3.67 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 3.5x faster than the host |
| `Regions/particles/regionByRegion/float/hostdevice` | 94.0 ms | 94.7 ms | +0.8% | [+0.5%, +1.0%] | - | ~ | device 3.0x faster than the host; one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/hostdevice` | 3.74 ms | 3.76 ms | +0.6% | [+0.4%, +0.7%] | - | ~ | device 3.5x faster than the host |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 7.51 ms | 7.52 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 3.3x faster than the host |
| `Regions/assembly/firstHit/float/hostdevice` | 6.00 ms | 6.02 ms | +0.3% | [+0.2%, +0.5%] | - | ~ | device 2.9x faster than the host; regions/hit 1.25x |
| `Regions/particles/region/double/hostdevice` | 3.70 ms | 3.70 ms | +0.1% | [-0.3%, +0.4%] | - | ~ | device 2.0x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.66 ms | 5.65 ms | -0.3% | [-0.6%, +0.1%] | - | ~ | device 2.3x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 127 ms | 127 ms | +0.6% | [-0.1%, +1.4%] | - | ~ | device 2.3x faster than the host; one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/hostdevice` | 5.87 ms | 5.84 ms | -0.5% | [-1.0%, -0.1%] | - | ~ | device 2.3x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 15.9 ms | 15.9 ms | -0.0% | [-0.4%, +0.3%] | - | ~ | device 1.6x faster than the host |
| `Regions/assembly/firstHit/double/hostdevice` | 13.1 ms | 13.1 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 1.4x faster than the host; regions/hit 1.21x |
| `Render/csg/frame/float/hostdevice` | 2.60 ms | 2.61 ms | +0.2% | [+0.1%, +0.4%] | - | ~ | device 2.7x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.59 ms | 2.59 ms | +0.0% | [-0.2%, +0.3%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.14 ms | 2.15 ms | +0.2% | [-1.6%, +2.0%] | - | ~ | device 7.7x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.74 ms | 5.73 ms | -0.2% | [-0.2%, -0.2%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.73 ms | 5.72 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 25.8 ms | 25.7 ms | -0.4% | [-0.9%, +0.1%] | - | ~ | device 0.7x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.3 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 2.2x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.6 ms | 34.5 ms | -0.2% | [-0.6%, +0.2%] | - | ~ | device 1.1x faster than the host |
| `SphereCloudBVH/polydisperse/closest-morton/float/hostdevice` | 885 µs | 887 µs | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ | device 10.5x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/float/hostdevice` | 2.65 ms | 2.65 ms | -0.0% | [-0.5%, +0.5%] | +0.0% | ~ | device 4.8x faster than the host |
| `SphereCloudBVH/polydisperse/build/float/hostdevice` | 13.5 ms | 12.0 ms | -11.5% | [-11.6%, -11.4%] | +0.0% | faster | device 4.1x faster than the host (was 3.6x) |
| `SphereCloudBVH/polydisperse/rebuild/float/hostdevice` | 10.2 ms | 8.46 ms | -16.9% | [-17.0%, -16.7%] | +12.5% | **MAJOR** | pool bytes up; device 4.2x faster than the host (was 3.5x) |
| `SphereCloudBVH/polydisperse/closest-morton/double/hostdevice` | 13.1 ms | 13.1 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ | device 0.8x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/double/hostdevice` | 14.4 ms | 14.3 ms | -0.4% | [-0.7%, -0.1%] | +0.0% | ~ | device 1.0x faster than the host |
| `SphereCloudBVH/polydisperse/build/double/hostdevice` | 14.0 ms | 12.4 ms | -11.5% | [-11.6%, -11.4%] | +0.0% | faster | device 4.2x faster than the host (was 3.7x) |
| `SphereCloudBVH/polydisperse/rebuild/double/hostdevice` | 11.0 ms | 9.48 ms | -14.0% | [-14.2%, -13.8%] | +7.9% | minor | pool bytes up; device 4.4x faster than the host (was 3.7x) |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 3.00 ms | 3.01 ms | +0.4% | [-0.2%, +1.0%] | +0.0% | ~ | device 7.2x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.76 ms | 4.77 ms | +0.1% | [-0.4%, +0.7%] | +0.0% | ~ | device 5.1x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.8 ms | 16.8 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | device 5.1x faster than the host; tape/fused 1.38x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.0 ms | 24.0 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ | device 3.8x faster than the host; tape/fused 1.28x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 23.2 ms | 23.1 ms | -0.2% | [-0.2%, -0.1%] | +0.0% | ~ | device 3.7x faster than the host (was 4.1x) |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.7 ms | 30.7 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ | device 3.0x faster than the host (was 3.3x) |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 44.1 ms | 44.1 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | device 0.5x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 45.5 ms | 45.6 ms | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ | device 0.6x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 122 ms | 125 ms | +2.3% | [+0.2%, +4.5%] | +0.0% | ~ | device 0.7x faster than the host; tape/fused 1.02x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 129 ms | 124 ms | -3.3% | [-3.5%, -3.0%] | +0.0% | faster | device 0.8x faster than the host (was 0.8x); tape/fused 1.08x (was 1.04x) |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 128 ms | 127 ms | -0.7% | [-1.6%, +0.3%] | +0.0% | ~ | device 0.7x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 133 ms | 135 ms | +1.0% | [-1.4%, +3.4%] | +0.0% | ~ | device 0.7x faster than the host |
| `SphereContacts/polydisperse/force-morton/float/hostdevice` | 1.59 ms | 1.59 ms | -0.2% | [-0.5%, +0.0%] | +0.0% | ~ | device 10.7x faster than the host |
| `SphereContacts/polydisperse/force-morton/double/hostdevice` | 31.1 ms | 31.1 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ | device 0.6x faster than the host |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 9.30 ms | 9.30 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 11.5x faster than the host (was 12.0x) |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.90 ms | 5.89 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 11.1x faster than the host; surface/leaf 1.58x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 96.9 ms | 96.8 ms | -0.1% | [-1.5%, +1.4%] | - | ~ | device 4.1x faster than the host (was 3.9x) |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 63.5 ms | 63.4 ms | -0.2% | [-0.2%, -0.2%] | - | ~ | device 3.1x faster than the host (was 3.5x); surface/leaf 1.53x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 29.4 ms | 29.4 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 5.5x faster than the host (was 5.0x) |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 10.0 ms | 10.0 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 6.9x faster than the host; surface/hit 2.93x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.1 ms | 59.1 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 1.8x faster than the host |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 38.9 ms | 38.9 ms | +0.1% | [+0.1%, +0.2%] | - | ~ | device 1.5x faster than the host; surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 787 ms | 784 ms | -0.4% | [-0.5%, -0.2%] | - | ~ | device 0.5x faster than the host (was 0.6x) |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 530 ms | 524 ms | -1.2% | [-1.8%, -0.5%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.50x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 315 ms | 314 ms | -0.5% | [-2.1%, +1.2%] | - | ~ | device 0.5x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 127 ms | 127 ms | +0.3% | [-2.2%, +2.8%] | - | ~ | device 0.6x faster than the host; surface/hit 2.46x |
| `Tape/csg/signedDistance/float/hostdevice` | 229 µs | 230 µs | +0.1% | [-0.2%, +0.4%] | - | ~ | device 10.6x faster than the host |
| `Tape/csg-handwritten/signedDistance/float/hostdevice` | 47.8 µs | 47.7 µs | -0.1% | [-0.2%, -0.0%] | - | ~ | device 23.8x faster than the host |
| `Tape/smooth/signedDistance/float/hostdevice` | 382 µs | 382 µs | +0.0% | [-0.1%, +0.2%] | - | ~ | device 12.1x faster than the host |
| `Tape/union64/signedDistance/float/hostdevice` | 1.62 ms | 1.62 ms | -0.2% | [-0.9%, +0.6%] | - | ~ | device 8.8x faster than the host |
| `Tape/sphere/signedDistance/float/hostdevice` | 75.8 µs | 75.6 µs | -0.3% | [-0.6%, +0.1%] | - | ~ | device 6.7x faster than the host |
| `Tape/sphere-handwritten/signedDistance/float/hostdevice` | 47.6 µs | 47.6 µs | -0.2% | [-0.6%, +0.3%] | - | ~ | device 4.8x faster than the host (was 5.0x) |
| `Tape/sphere/signedDistance-x16/float/hostdevice` | 695 µs | 686 µs | -1.3% | [-2.6%, +0.1%] | - | ~ | device 9.9x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/float/hostdevice` | 133 µs | 133 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 11.7x faster than the host |
| `Tape/chain16/signedDistance/float/hostdevice` | 512 µs | 512 µs | -0.0% | [-0.5%, +0.4%] | - | ~ | device 7.0x faster than the host |
| `Tape/chain16-handwritten/signedDistance/float/hostdevice` | 48.3 µs | 48.3 µs | -0.0% | [-0.3%, +0.3%] | - | ~ | device 27.1x faster than the host |
| `Tape/csg/signedDistance/double/hostdevice` | 858 µs | 859 µs | +0.1% | [+0.0%, +0.1%] | - | ~ | device 3.0x faster than the host (was 3.1x) |
| `Tape/csg-handwritten/signedDistance/double/hostdevice` | 810 µs | 810 µs | -0.0% | [-0.1%, -0.0%] | - | ~ | device 1.5x faster than the host |
| `Tape/smooth/signedDistance/double/hostdevice` | 1.74 ms | 1.74 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 2.8x faster than the host |
| `Tape/union64/signedDistance/double/hostdevice` | 6.65 ms | 6.65 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 2.0x faster than the host |
| `Tape/sphere/signedDistance/double/hostdevice` | 193 µs | 193 µs | +0.0% | [-0.1%, +0.1%] | - | ~ | device 2.9x faster than the host |
| `Tape/sphere-handwritten/signedDistance/double/hostdevice` | 163 µs | 163 µs | +0.1% | [-0.0%, +0.2%] | - | ~ | device 1.8x faster than the host (was 1.9x) |
| `Tape/sphere/signedDistance-x16/double/hostdevice` | 2.78 ms | 2.78 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 2.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/double/hostdevice` | 2.50 ms | 2.50 ms | -0.0% | [-0.0%, -0.0%] | - | ~ | device 0.8x faster than the host |
| `Tape/chain16/signedDistance/double/hostdevice` | 2.13 ms | 2.12 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 1.8x faster than the host |
| `Tape/chain16-handwritten/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.0x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/hostdevice` | 1.68 ms | 1.67 ms | -0.2% | [-0.6%, +0.2%] | - | ~ | device 7.9x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/hostdevice` | 3.82 ms | 3.82 ms | +0.2% | [+0.1%, +0.2%] | - | ~ | device 10.7x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/hostdevice` | 6.52 ms | 6.52 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 2.0x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/hostdevice` | 17.8 ms | 17.8 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Weld/particles/region/float/hostdevice` | 3.60 ms | 3.59 ms | -0.4% | [-0.6%, -0.2%] | - | ~ | device 2.2x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 4.47 ms | 4.45 ms | -0.5% | [-0.9%, -0.2%] | - | ~ | device 3.0x faster than the host |
| `Weld/blocks/region/float/hostdevice` | 210 µs | 210 µs | +0.1% | [-0.2%, +0.5%] | - | ~ | device 1.9x faster than the host (was 1.8x) |
| `Weld/blocks/closestSurface/float/hostdevice` | 858 µs | 859 µs | +0.1% | [-0.3%, +0.4%] | - | ~ | device 1.0x faster than the host |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.23 ms | 2.23 ms | +0.2% | [-0.0%, +0.4%] | - | ~ | device 1.8x faster than the host |
| `Weld/particles/region/double/hostdevice` | 4.91 ms | 4.94 ms | +0.6% | [+0.1%, +1.2%] | - | ~ | device 1.7x faster than the host |
| `Weld/particles/regionDistances/double/hostdevice` | 7.19 ms | 7.21 ms | +0.2% | [-1.7%, +2.1%] | - | ~ | device 1.9x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 264 µs | 264 µs | -0.1% | [-0.3%, -0.0%] | - | ~ | device 1.5x faster than the host (was 1.4x) |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.21 ms | 1.20 ms | -0.4% | [-0.7%, -0.1%] | - | ~ | device 0.7x faster than the host |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.53 ms | 3.53 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 1.2x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/hostdevice` | 991 µs | 992 µs | +0.0% | [-0.5%, +0.6%] | - | ~ | device 7.2x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/hostdevice` | 519 µs | 518 µs | -0.1% | [-0.2%, +0.1%] | - | ~ | device 5.2x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/hostdevice` | 617 µs | 617 µs | +0.1% | [-0.4%, +0.5%] | - | ~ | device 6.2x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/hostdevice` | 259 µs | 258 µs | -0.3% | [-0.5%, -0.2%] | - | ~ | device 5.9x faster than the host (was 6.1x) |
| `WeldedUnion/blocks-bvh/firstHit/float/hostdevice` | 23.9 ms | 23.7 ms | -0.8% | [-0.9%, -0.6%] | - | ~ | device 0.5x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/hostdevice` | 3.62 ms | 3.61 ms | -0.2% | [-0.9%, +0.5%] | - | ~ | device 1.9x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/hostdevice` | 1.61 ms | 1.61 ms | -0.1% | [-0.6%, +0.3%] | - | ~ | device 1.6x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/hostdevice` | 2.17 ms | 2.18 ms | +0.2% | [+0.2%, +0.3%] | - | ~ | device 1.8x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/hostdevice` | 3.71 ms | 3.72 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `WeldedUnion/blocks-bvh/firstHit/double/hostdevice` | 73.5 ms | 70.6 ms | -3.9% | [-4.0%, -3.8%] | - | faster | device 0.2x faster than the host (was 0.2x) |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 7505.9 s → 7490.3 s (-0.2%), the largest peak 7127 MB → 7126 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.0 s | 14.0 s | +0.2% | 660 MB | 660 MB | -0.0% | ~ |
| `BVHRefit` | 7.6 s | 7.5 s | -0.6% | 568 MB | 568 MB | +0.0% | ~ |
| `BVHUnion` | 26.4 s | 25.9 s | -2.0% | 1084 MB | 1084 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.7 s | 11.7 s | +0.0% | 678 MB | 679 MB | +0.0% | ~ |
| `ClosestPrimitive` | 180.0 s | 178.8 s | -0.7% | 1642 MB | 1642 MB | +0.0% | ~ |
| `ClosestSurface` | 203.9 s | 203.5 s | -0.2% | 1758 MB | 1759 MB | +0.1% | ~ |
| `ConnectedComponents` | 24.6 s | 24.4 s | -0.6% | 1106 MB | 1106 MB | +0.0% | ~ |
| `Domain` | 68.9 s | 69.6 s | +1.0% | 1155 MB | 1154 MB | -0.0% | ~ |
| `DomainObject` | 67.2 s | 67.0 s | -0.2% | 1114 MB | 1115 MB | +0.0% | ~ |
| `EBGrid` | 20.5 s | 20.8 s | +1.4% | 808 MB | 808 MB | +0.0% | ~ |
| `Fused` | 62.3 s | 62.7 s | +0.7% | 1334 MB | 1334 MB | +0.0% | ~ |
| `LaunchTuning` | 603.0 s | 604.1 s | +0.2% | 4144 MB | 4140 MB | -0.1% | ~ |
| `Mesh` | 22.6 s | 22.5 s | -0.3% | 865 MB | 865 MB | +0.0% | ~ |
| `MeshCSG` | 457.4 s | 458.9 s | +0.3% | 6399 MB | 6399 MB | +0.0% | ~ |
| `MeshClosestPoint` | 19.7 s | 19.5 s | -0.9% | 818 MB | 818 MB | +0.0% | ~ |
| `MeshIngest` | 11.4 s | 11.3 s | -1.3% | 592 MB | 592 MB | +0.0% | ~ |
| `MeshReconcile` | 11.4 s | 11.3 s | -0.4% | 570 MB | 570 MB | +0.0% | ~ |
| `MeshTape` | 922.0 s | 919.5 s | -0.3% | 7127 MB | 7126 MB | -0.0% | ~ |
| `PointCloud` | 13.1 s | 13.4 s | +2.6% | 622 MB | 622 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 8.0 s | 7.9 s | -1.3% | 568 MB | 569 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 7.2 s | 7.3 s | +1.5% | 568 MB | 569 MB | +0.1% | ~ |
| `Profiles` | 11.8 s | 11.5 s | -1.9% | 568 MB | 569 MB | +0.0% | ~ |
| `QueryOrder` | 16.9 s | 17.0 s | +0.8% | 749 MB | 750 MB | +0.1% | ~ |
| `Ray` | 212.4 s | 214.1 s | +0.8% | 4047 MB | 4047 MB | +0.0% | ~ |
| `RayCSG` | 244.4 s | 242.9 s | -0.6% | 4337 MB | 4336 MB | -0.0% | ~ |
| `RayCrossing` | 508.7 s | 509.4 s | +0.1% | 4408 MB | 4409 MB | +0.0% | ~ |
| `RayParticles` | 861.8 s | 859.1 s | -0.3% | 6073 MB | 6073 MB | +0.0% | ~ |
| `RayShell` | 488.1 s | 487.6 s | -0.1% | 5819 MB | 5819 MB | +0.0% | ~ |
| `Regions` | 421.9 s | 421.8 s | -0.0% | 4598 MB | 4598 MB | +0.0% | ~ |
| `Render` | 295.1 s | 291.6 s | -1.2% | 5981 MB | 5981 MB | +0.0% | ~ |
| `RenderSection` | 343.4 s | 340.5 s | -0.8% | 6652 MB | 6651 MB | -0.0% | ~ |
| `ShapeFamilies` | 23.4 s | 22.8 s | -2.2% | 630 MB | 630 MB | +0.0% | ~ |
| `Shapes` | 22.6 s | 23.3 s | +3.1% | 643 MB | 644 MB | +0.0% | ~ |
| `SphereCloudBVH` | 8.9 s | 9.4 s | +6.4% | 568 MB | 569 MB | +0.1% | ~ |
| `SphereCloudRays` | 195.1 s | 192.9 s | -1.1% | 4137 MB | 4133 MB | -0.1% | ~ |
| `SphereContacts` | 8.8 s | 8.5 s | -3.7% | 568 MB | 568 MB | +0.1% | ~ |
| `SurfaceParts` | 466.3 s | 465.6 s | -0.1% | 4800 MB | 4800 MB | -0.0% | ~ |
| `Tape` | 72.6 s | 72.0 s | -0.7% | 1148 MB | 1148 MB | -0.0% | ~ |
| `TapeBVHUnion` | 52.4 s | 51.7 s | -1.4% | 1088 MB | 1088 MB | +0.0% | ~ |
| `Weld` | 281.8 s | 280.5 s | -0.5% | 4670 MB | 4670 MB | +0.0% | ~ |
| `WeldedUnion` | 206.7 s | 206.1 s | -0.3% | 4114 MB | 4114 MB | +0.0% | ~ |
| **all, in both** | 7505.9 s | 7490.3 s | -0.2% | 7127 MB | 7126 MB | -0.0% | ~ |

Device kernels: 252 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 22 new, 0 gone. Spills are bytes stored/loaded per thread.


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (11 cases): Domain/particles/surfaceGroups/double/hostdevice, LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice, PointCloudBVHBuild/uniform/rebuild/float/hostdevice, PointCloudBVHBuild/uniform/rebuild/double/hostdevice, PointCloudHashGridBuild/uniform/build/float/hostdevice, PointCloudHashGridBuild/uniform/rebuild/float/hostdevice, PointCloudHashGridBuild/uniform/build/double/hostdevice, PointCloudHashGridBuild/uniform/rebuild/double/hostdevice, RayShell/armadillo-tape/firstHit-random/double/hostdevice, SphereCloudBVH/polydisperse/rebuild/float/hostdevice, SphereCloudBVH/polydisperse/rebuild/double/hostdevice

These probes compiled to the same code on both sides and were not run (96 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), Mesh (8), MeshClosestPoint (4), MeshReconcile (2), Profiles (8), ShapeFamilies (24), Shapes (20)

<!-- END receipt cuda -->
