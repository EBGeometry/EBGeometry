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
base: d0d4df50
base-fingerprint: 607425ee7882eecf250fcb09dce6db4eef0a329c
head: 8d1845d8
head-fingerprint: c10ae1a670a04ed241185861954fb13e7db518ef
cases: 38
rounds: 2
reps: 3
date: 2026-12-28
-->

## Host comparison: green

**Accepted:** -

`8d1845d8` against `d0d4df50` (d0d4df50), 2026-12-28.

**VERDICT: no regression (0 major, 0 minor across 38 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 38 cases

- base: d0d4df50 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 8d1845d8 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 25.3 ms | 25.8 ms | +2.0% | [-0.1%, +4.1%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.4 ms | 15.3 ms | -0.3% | [-1.3%, +0.7%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 317 ms | 318 ms | +0.1% | [+0.0%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 230 ms | 230 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.5 ms | 89.5 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ | tape/fused 3.55x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.6 ms | 80.7 ms | +0.2% | [-0.0%, +0.4%] | +0.0% | ~ | tape/fused 2.85x |
| `MeshCSG/union-tape/firstHit/double/host` | 27.9 ms | 27.9 ms | +0.1% | [-1.1%, +1.3%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 16.9 ms | 17.0 ms | +0.2% | [-1.4%, +1.8%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 354 ms | 353 ms | -0.2% | [-1.0%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 251 ms | 246 ms | -2.0% | [-3.9%, +0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 95.6 ms | 95.9 ms | +0.3% | [+0.3%, +0.4%] | +0.0% | ~ | tape/fused 3.68x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.8 ms | 86.7 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ | tape/fused 2.83x |
| `MeshTape/mesh/firstHit/float/host` | 43.1 ms | 43.3 ms | +0.5% | [-0.7%, +1.7%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 43.0 ms | 43.4 ms | +0.9% | [-0.1%, +1.9%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 19.0 ms | 18.7 ms | -1.9% | [-2.5%, -1.4%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 74.5 ms | 74.6 ms | +0.2% | [-0.6%, +0.9%] | +0.0% | ~ | mesh/tape 0.58x |
| `MeshTape/tape/firstCrossing/float/host` | 45.7 ms | 46.6 ms | +2.0% | [+0.0%, +3.9%] | +0.0% | ~ | mesh/tape 0.93x |
| `MeshTape/tape/frame/float/host` | 24.1 ms | 24.2 ms | +0.5% | [-0.3%, +1.3%] | +0.0% | ~ | mesh/tape 0.77x |
| `MeshTape/view/firstHit/float/host` | 77.1 ms | 76.9 ms | -0.3% | [-0.8%, +0.1%] | +0.0% | ~ | mesh/view 0.56x |
| `MeshTape/view/frame/float/host` | 25.2 ms | 25.3 ms | +0.2% | [-2.0%, +2.5%] | +0.0% | ~ | mesh/view 0.74x |
| `MeshTape/mesh/firstHit/double/host` | 48.2 ms | 48.2 ms | -0.1% | [-1.1%, +0.8%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 47.8 ms | 47.8 ms | +0.1% | [-1.1%, +1.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 20.1 ms | 19.7 ms | -2.0% | [-6.0%, +2.1%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 80.9 ms | 81.2 ms | +0.3% | [-0.7%, +1.4%] | +0.0% | ~ | mesh/tape 0.59x |
| `MeshTape/tape/firstCrossing/double/host` | 50.4 ms | 53.7 ms | +6.4% | [-0.9%, +13.6%] | +0.0% | ~ | mesh/tape 0.89x (was 0.95x) |
| `MeshTape/tape/frame/double/host` | 26.1 ms | 26.1 ms | +0.0% | [-0.8%, +0.8%] | +0.0% | ~ | mesh/tape 0.76x |
| `MeshTape/view/firstHit/double/host` | 83.7 ms | 83.8 ms | +0.1% | [-0.8%, +1.0%] | +0.0% | ~ | mesh/view 0.57x |
| `MeshTape/view/frame/double/host` | 28.4 ms | 29.0 ms | +2.1% | [-1.7%, +6.0%] | +0.0% | ~ | mesh/view 0.68x (was 0.71x) |
| `Render/csg/frame/float/host` | 13.2 ms | 13.1 ms | -1.0% | [-1.3%, -0.7%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.2 ms | 13.1 ms | -1.1% | [-1.4%, -0.8%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 18.9 ms | 18.7 ms | -1.1% | [-2.5%, +0.4%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.1 ms | 14.0 ms | -0.5% | [-0.9%, -0.1%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.8 ms | 13.9 ms | +0.7% | [+0.3%, +1.0%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.8 ms | 19.8 ms | +0.0% | [-0.9%, +1.0%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 68.6 ms | 67.9 ms | -1.1% | [-2.4%, +0.2%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 70.0 ms | 70.4 ms | +0.6% | [+0.4%, +0.8%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/float/host` | - | - | - | - | - | new |  |
| `RenderSkies/csg/frame-clouds-mirror/double/host` | - | - | - | - | - | new |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1000.6 s → 1010.0 s (+0.9%), the largest peak 1674 MB → 1674 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.8 s | 9.8 s | +0.4% | 644 MB | 644 MB | -0.0% | ~ |
| `BVHRefit` | 4.4 s | 4.6 s | +3.8% | 568 MB | 568 MB | +0.0% | ~ |
| `BVHUnion` | 19.5 s | 19.8 s | +1.7% | 981 MB | 981 MB | +0.0% | ~ |
| `BVHUnionMixed` | 7.9 s | 7.9 s | +0.7% | 602 MB | 602 MB | +0.0% | ~ |
| `ClosestPrimitive` | 38.4 s | 39.0 s | +1.6% | 1519 MB | 1519 MB | -0.0% | ~ |
| `ClosestSurface` | 32.4 s | 32.9 s | +1.5% | 1329 MB | 1330 MB | +0.0% | ~ |
| `ConnectedComponents` | 17.9 s | 18.1 s | +1.5% | 971 MB | 971 MB | -0.0% | ~ |
| `Domain` | 20.7 s | 21.4 s | +3.3% | 1116 MB | 1115 MB | -0.1% | ~ |
| `DomainObject` | 18.6 s | 19.1 s | +2.7% | 1015 MB | 1014 MB | -0.1% | ~ |
| `EBGrid` | 14.6 s | 14.8 s | +1.6% | 832 MB | 834 MB | +0.1% | ~ |
| `Fused` | 27.4 s | 27.6 s | +1.0% | 1342 MB | 1343 MB | +0.1% | ~ |
| `LaunchTuning` | 43.4 s | 43.7 s | +0.7% | 1339 MB | 1338 MB | -0.1% | ~ |
| `Mesh` | 15.8 s | 16.4 s | +3.7% | 836 MB | 837 MB | +0.1% | ~ |
| `MeshBuild` | 8.6 s | 9.0 s | +4.3% | 586 MB | 586 MB | +0.0% | ~ |
| `MeshCSG` | 45.9 s | 45.7 s | -0.6% | 1398 MB | 1402 MB | +0.3% | ~ |
| `MeshClosestPoint` | 14.3 s | 14.9 s | +4.3% | 835 MB | 835 MB | +0.0% | ~ |
| `MeshIngest` | 7.1 s | 7.3 s | +2.8% | 588 MB | 588 MB | +0.1% | ~ |
| `MeshReconcile` | 7.2 s | 7.1 s | -0.5% | 591 MB | 591 MB | +0.1% | ~ |
| `MeshTape` | 48.0 s | 48.8 s | +1.6% | 1430 MB | 1436 MB | +0.4% | ~ |
| `PointCloud` | 7.7 s | 7.7 s | +0.1% | 587 MB | 588 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 4.1 s | +4.0% | 501 MB | 501 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.5 s | +3.4% | 477 MB | 478 MB | +0.1% | ~ |
| `PointCloudWithin` | 5.7 s | 5.7 s | -0.5% | 593 MB | 594 MB | +0.1% | ~ |
| `Profiles` | 4.8 s | 4.8 s | -0.9% | 559 MB | 559 MB | +0.0% | ~ |
| `QueryOrder` | 11.6 s | 11.8 s | +1.5% | 791 MB | 792 MB | +0.1% | ~ |
| `Ray` | 41.8 s | 43.3 s | +3.5% | 1368 MB | 1369 MB | +0.0% | ~ |
| `RayCSG` | 37.7 s | 38.0 s | +0.8% | 1263 MB | 1263 MB | +0.0% | ~ |
| `RayCrossing` | 54.3 s | 54.1 s | -0.3% | 1651 MB | 1652 MB | +0.1% | ~ |
| `RayParticles` | 56.6 s | 57.1 s | +0.9% | 1626 MB | 1626 MB | -0.0% | ~ |
| `RayShell` | 44.5 s | 44.5 s | -0.0% | 1322 MB | 1322 MB | +0.0% | ~ |
| `Regions` | 35.6 s | 35.6 s | +0.0% | 1288 MB | 1288 MB | +0.1% | ~ |
| `Render` | 42.4 s | 42.7 s | +0.6% | 1321 MB | 1321 MB | +0.0% | ~ |
| `RenderSection` | 35.2 s | 35.3 s | +0.4% | 1288 MB | 1288 MB | +0.0% | ~ |
| `RenderSkies` | - | 34.4 s | | - | 1294 MB | | new |
| `ShapeFamilies` | 8.5 s | 8.8 s | +2.4% | 586 MB | 586 MB | +0.0% | ~ |
| `Shapes` | 9.4 s | 9.7 s | +3.0% | 601 MB | 601 MB | -0.0% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.1 s | +2.7% | 587 MB | 587 MB | -0.0% | ~ |
| `SphereCloudRays` | 33.5 s | 33.7 s | +0.7% | 1294 MB | 1295 MB | +0.0% | ~ |
| `SphereContacts` | 4.5 s | 4.6 s | +1.0% | 553 MB | 553 MB | +0.0% | ~ |
| `SurfaceParts` | 49.5 s | 49.3 s | -0.3% | 1674 MB | 1674 MB | +0.0% | ~ |
| `Tape` | 20.4 s | 20.2 s | -0.9% | 1075 MB | 1076 MB | +0.0% | ~ |
| `TapeBVHUnion` | 18.4 s | 18.2 s | -1.0% | 947 MB | 947 MB | -0.0% | ~ |
| `Weld` | 32.8 s | 33.3 s | +1.6% | 1290 MB | 1290 MB | +0.0% | ~ |
| `WeldedUnion` | 31.5 s | 31.0 s | -1.7% | 1293 MB | 1293 MB | +0.0% | ~ |
| **all, in both** | 1000.6 s | 1010.0 s | +0.9% | 1674 MB | 1674 MB | +0.0% | ~ |


These probes compiled to the same code on both sides and were not run (366 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshBuild (4), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

The probes differ between the sides (each side ran its own): Performance/RenderSkies/main.cpp

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: d0d4df50
base-fingerprint: 607425ee7882eecf250fcb09dce6db4eef0a329c
head: 8d1845d8
head-fingerprint: c10ae1a670a04ed241185861954fb13e7db518ef
cases: 44
rounds: 2
reps: 3
date: 2026-12-28
-->

## Device comparison (CUDA): green

**Accepted:** -

`8d1845d8` against `d0d4df50` (d0d4df50), 2026-12-28.

**VERDICT: no regression (0 major, 0 minor across 44 cases)**

Performance comparison: 0 major, 0 minor, 2 faster, 0 differ, 0 lost, 44 cases

- base: d0d4df50 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 8d1845d8 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.06 ms | 2.06 ms | -0.2% | [-2.3%, +1.8%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.44 ms | 3.42 ms | -0.6% | [-1.1%, -0.1%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.06 ms | 6.04 ms | -0.4% | [-0.5%, -0.2%] | - | ~ | device 3.9x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.5 ms | 63.6 ms | +0.1% | [-0.8%, +1.0%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 94.8 ms | 93.0 ms | -2.0% | [-2.9%, -1.0%] | - | ~ | device 2.5x faster than the host (was 2.3x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 235 ms | 236 ms | +0.5% | [-0.3%, +1.3%] | - | ~ | device 3.6x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 18.3 ms | 18.3 ms | -0.1% | [-1.0%, +0.7%] | - | ~ | device 2.7x faster than the host; tape/fused 3.47x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 20.3 ms | 20.2 ms | -0.1% | [-1.0%, +0.8%] | - | ~ | device 2.8x faster than the host; tape/fused 4.60x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 49.7 ms | 49.3 ms | -0.8% | [-1.9%, +0.3%] | - | ~ | device 5.1x faster than the host; tape/fused 4.79x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 22.1 ms | 20.6 ms | -6.6% | [-8.1%, -5.1%] | - | faster | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 37.6 ms | 38.1 ms | +1.2% | [-0.8%, +3.2%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 41.1 ms | 40.7 ms | -0.8% | [-1.6%, +0.0%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 559 ms | 537 ms | -4.0% | [-6.6%, -1.3%] | - | faster | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 849 ms | 842 ms | -0.9% | [-4.8%, +3.3%] | - | ~ | device 0.3x faster than the host (was 0.3x) |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.93 s | 1.92 s | -0.2% | [-1.4%, +1.0%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 183 ms | 184 ms | +0.6% | [-7.9%, +9.5%] | - | ~ | device 0.3x faster than the host; tape/fused 2.91x (was 3.05x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 283 ms | 281 ms | -0.6% | [-5.8%, +4.9%] | - | ~ | device 0.2x faster than the host; tape/fused 2.99x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 498 ms | 489 ms | -1.8% | [-4.6%, +1.0%] | - | ~ | device 0.5x faster than the host; tape/fused 3.94x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.27 ms | 1.27 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 8.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.27 ms | 1.27 ms | +0.6% | [+0.1%, +1.0%] | - | ~ | device 8.7x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.12 ms | 2.10 ms | -1.0% | [-1.9%, -0.0%] | - | ~ | device 5.4x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.49 ms | 3.50 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 5.6x faster than the host; mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.38 ms | 2.38 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.09 ms | 4.08 ms | -0.3% | [-0.9%, +0.3%] | - | ~ | device 3.7x faster than the host; mesh/tape 0.52x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.74 ms | 3.74 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 5.3x faster than the host; mesh/view 0.34x |
| `MeshTape/view/frame/float/hostdevice` | 5.35 ms | 5.33 ms | -0.5% | [-0.8%, -0.1%] | - | ~ | device 3.1x faster than the host; mesh/view 0.39x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 27.9 ms | 27.9 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 27.9 ms | 28.0 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.2 ms | 24.4 ms | +0.7% | [+0.4%, +1.0%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.2 ms | 40.2 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.2 ms | 28.2 ms | +0.1% | [-0.4%, +0.7%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 30.9 ms | 31.3 ms | +1.3% | [-0.8%, +3.5%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.4 ms | 40.5 ms | +0.2% | [-0.2%, +0.6%] | - | ~ | device 0.5x faster than the host; mesh/view 0.69x |
| `MeshTape/view/frame/double/hostdevice` | 33.6 ms | 34.0 ms | +1.1% | [+0.4%, +1.7%] | - | ~ | device 0.5x faster than the host; mesh/view 0.72x |
| `Render/csg/frame/float/hostdevice` | 2.59 ms | 2.59 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.58 ms | 2.57 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.12 ms | 2.11 ms | -0.5% | [-1.2%, +0.2%] | - | ~ | device 5.4x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.73 ms | 5.74 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.72 ms | 5.73 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 24.2 ms | 24.3 ms | +0.4% | [-0.0%, +0.8%] | - | ~ | device 0.5x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.2 ms | 16.4 ms | +1.0% | [+0.8%, +1.2%] | - | ~ | device 2.2x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.5 ms | 34.4 ms | -0.3% | [-0.6%, -0.0%] | - | ~ | device 1.1x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/float/hostdevice` | - | - | - | - | - | new |  |
| `RenderSkies/csg/frame-clouds-mirror/double/hostdevice` | - | - | - | - | - | new |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 7537.7 s → 7593.9 s (+0.7%), the largest peak 7162 MB → 7024 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.1 s | 14.2 s | +0.7% | 664 MB | 664 MB | +0.0% | ~ |
| `BVHRefit` | 7.7 s | 7.6 s | -0.3% | 571 MB | 571 MB | +0.1% | ~ |
| `BVHUnion` | 26.2 s | 26.1 s | -0.6% | 1088 MB | 1088 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.8 s | 11.8 s | +0.3% | 681 MB | 682 MB | +0.1% | ~ |
| `ClosestPrimitive` | 183.8 s | 181.2 s | -1.4% | 1648 MB | 1648 MB | +0.0% | ~ |
| `ClosestSurface` | 202.3 s | 205.7 s | +1.7% | 1759 MB | 1759 MB | +0.0% | ~ |
| `ConnectedComponents` | 24.3 s | 24.2 s | -0.5% | 1109 MB | 1109 MB | -0.0% | ~ |
| `Domain` | 68.9 s | 68.9 s | +0.0% | 1162 MB | 1161 MB | -0.0% | ~ |
| `DomainObject` | 67.5 s | 67.5 s | +0.0% | 1121 MB | 1122 MB | +0.0% | ~ |
| `EBGrid` | 21.0 s | 20.9 s | -0.3% | 813 MB | 813 MB | +0.0% | ~ |
| `Fused` | 62.7 s | 63.4 s | +1.1% | 1340 MB | 1340 MB | +0.0% | ~ |
| `LaunchTuning` | 604.7 s | 605.0 s | +0.1% | 4157 MB | 4157 MB | -0.0% | ~ |
| `Mesh` | 23.1 s | 22.7 s | -1.5% | 871 MB | 871 MB | +0.1% | ~ |
| `MeshBuild` | 14.3 s | 14.1 s | -1.0% | 623 MB | 623 MB | +0.0% | ~ |
| `MeshCSG` | 459.6 s | 461.8 s | +0.5% | 6438 MB | 6295 MB | -2.2% | ~ |
| `MeshClosestPoint` | 20.1 s | 19.9 s | -0.8% | 821 MB | 822 MB | +0.0% | ~ |
| `MeshIngest` | 11.2 s | 11.4 s | +2.2% | 594 MB | 595 MB | +0.1% | ~ |
| `MeshReconcile` | 11.3 s | 11.4 s | +0.2% | 571 MB | 572 MB | +0.1% | ~ |
| `MeshTape` | 924.2 s | 945.1 s | +2.3% | 7162 MB | 7024 MB | -1.9% | ~ |
| `PointCloud` | 13.6 s | 13.9 s | +2.5% | 626 MB | 626 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 8.3 s | 8.2 s | -1.9% | 571 MB | 571 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 7.5 s | 7.4 s | -1.9% | 571 MB | 571 MB | +0.1% | ~ |
| `PointCloudWithin` | 10.7 s | 10.7 s | +0.0% | 571 MB | 571 MB | +0.1% | ~ |
| `Profiles` | 11.8 s | 11.6 s | -2.1% | 571 MB | 571 MB | +0.1% | ~ |
| `QueryOrder` | 17.1 s | 17.2 s | +0.6% | 754 MB | 754 MB | +0.0% | ~ |
| `Ray` | 214.7 s | 215.3 s | +0.3% | 4060 MB | 4060 MB | +0.0% | ~ |
| `RayCSG` | 247.0 s | 244.6 s | -1.0% | 4346 MB | 4346 MB | -0.0% | ~ |
| `RayCrossing` | 507.1 s | 510.3 s | +0.6% | 4438 MB | 4438 MB | +0.0% | ~ |
| `RayParticles` | 837.5 s | 849.1 s | +1.4% | 6024 MB | 6025 MB | +0.0% | ~ |
| `RayShell` | 491.3 s | 493.8 s | +0.5% | 5854 MB | 5855 MB | +0.0% | ~ |
| `Regions` | 421.9 s | 424.8 s | +0.7% | 4626 MB | 4626 MB | +0.0% | ~ |
| `Render` | 298.4 s | 297.9 s | -0.2% | 6013 MB | 6060 MB | +0.8% | ~ |
| `RenderSection` | 346.7 s | 348.9 s | +0.6% | 6691 MB | 6943 MB | +3.8% | ~ |
| `RenderSkies` | - | 275.1 s | | - | 6028 MB | | new |
| `ShapeFamilies` | 23.0 s | 22.9 s | -0.3% | 632 MB | 632 MB | +0.0% | ~ |
| `Shapes` | 23.0 s | 22.0 s | -4.4% | 645 MB | 646 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.7 s | 9.4 s | -3.6% | 571 MB | 571 MB | +0.1% | ~ |
| `SphereCloudRays` | 196.5 s | 200.3 s | +1.9% | 4219 MB | 4219 MB | -0.0% | ~ |
| `SphereContacts` | 8.6 s | 8.8 s | +1.9% | 571 MB | 571 MB | +0.1% | ~ |
| `SurfaceParts` | 467.0 s | 471.3 s | +0.9% | 4818 MB | 4818 MB | +0.0% | ~ |
| `Tape` | 72.5 s | 77.2 s | +6.5% | 1154 MB | 1155 MB | +0.0% | ~ |
| `TapeBVHUnion` | 52.3 s | 52.6 s | +0.5% | 1095 MB | 1095 MB | +0.0% | ~ |
| `Weld` | 283.5 s | 282.8 s | -0.2% | 4686 MB | 4687 MB | +0.0% | ~ |
| `WeldedUnion` | 209.0 s | 209.8 s | +0.4% | 4129 MB | 4129 MB | -0.0% | ~ |
| **all, in both** | 7537.7 s | 7593.9 s | +0.7% | 7162 MB | 7024 MB | -1.9% | ~ |

Device kernels: 266 in both, 7 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 2 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Fused::Node<Fused::SmoothCombineOp<f…` | 168 → 168 | 3248 → 3312 | 624/764 → 624/764 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double, TriMeshSDF<…` | 168 → 168 | 21488 → 21552 | 3004/2620 → 3004/2620 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, TriMeshSDF<double, 4ul, 4ul> >, uns…` | 168 → 168 | 2160 → 2224 | 1004/908 → 1000/904 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, TriMeshSDF<float, 4ul, 4ul> >, unsig…` | 168 → 168 | 1392 → 1392 | 108/116 → 100/108 | ~ |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, TriMeshSDF<double, 4ul, 4ul> >, uns…` | 168 → 168 | 2160 → 2224 | 1004/908 → 1000/904 | ~ |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float> >, unsigned int const, f…` | 168 → 168 | 14384 → 14448 | 1452/1216 → 1452/1216 | ~ |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, TriMeshSDF<float, 4ul, 4ul> >, unsig…` | 168 → 168 | 1392 → 1392 | 108/116 → 100/108 | ~ |


These probes compiled to the same code on both sides and were not run (444 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshBuild (6), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

The probes differ between the sides (each side ran its own): Performance/RenderSkies/main.cpp

<!-- END receipt cuda -->
