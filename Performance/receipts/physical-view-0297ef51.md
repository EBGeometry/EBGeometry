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
base: d785b8b5
base-fingerprint: c10ae1a670a04ed241185861954fb13e7db518ef
head: b631070e
head-fingerprint: 0297ef5105f6aa5b5ac968287284f9a155cce6d2
cases: 42
rounds: 2
reps: 3
date: 2026-12-28
-->

## Host comparison: green

**Accepted:** -

`b631070e` against `d785b8b5` (d785b8b5c1d25b3cc9345c84596e14d8ca981bbe), 2026-12-28.

**VERDICT: no regression (0 major, 0 minor across 42 cases)**

Performance comparison: 0 major, 0 minor, 2 faster, 0 differ, 0 lost, 42 cases

- base: d785b8b5 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: b631070e (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 25.5 ms | 25.4 ms | -0.6% | [-1.3%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.4 ms | 15.3 ms | -0.7% | [-1.3%, -0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 321 ms | 317 ms | -1.1% | [-2.1%, -0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 231 ms | 232 ms | +0.3% | [-0.7%, +1.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.6 ms | 89.6 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ | tape/fused 3.54x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.8 ms | 80.9 ms | +0.2% | [-0.3%, +0.8%] | +0.0% | ~ | tape/fused 2.86x |
| `MeshCSG/union-tape/firstHit/double/host` | 27.8 ms | 27.9 ms | +0.1% | [-0.5%, +0.9%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 16.8 ms | 16.9 ms | +0.3% | [-0.8%, +1.4%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 354 ms | 352 ms | -0.4% | [-0.9%, +0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 246 ms | 246 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 95.7 ms | 96.1 ms | +0.4% | [-0.1%, +0.8%] | +0.0% | ~ | tape/fused 3.66x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.4 ms | 86.4 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ | tape/fused 2.84x |
| `MeshTape/mesh/firstHit/float/host` | 43.0 ms | 42.8 ms | -0.5% | [-0.6%, -0.4%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 42.9 ms | 42.9 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 22.0 ms | 17.9 ms | -18.3% | [-28.8%, -4.6%] | +0.0% | faster |  |
| `MeshTape/tape/firstHit/float/host` | 74.0 ms | 74.4 ms | +0.5% | [+0.3%, +0.6%] | +0.0% | ~ | mesh/tape 0.58x |
| `MeshTape/tape/firstCrossing/float/host` | 45.5 ms | 45.3 ms | -0.3% | [-0.7%, +0.0%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/float/host` | 24.0 ms | 24.1 ms | +0.3% | [+0.3%, +0.4%] | +0.0% | ~ | mesh/tape 0.75x (was 0.92x) |
| `MeshTape/view/firstHit/float/host` | 77.2 ms | 77.1 ms | -0.1% | [-1.3%, +1.1%] | +0.0% | ~ | mesh/view 0.56x |
| `MeshTape/view/frame/float/host` | 25.0 ms | 25.3 ms | +1.0% | [+0.6%, +1.4%] | +0.0% | ~ | mesh/view 0.71x (was 0.88x) |
| `MeshTape/mesh/firstHit/double/host` | 47.9 ms | 47.9 ms | -0.1% | [-0.8%, +0.7%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 47.8 ms | 48.1 ms | +0.5% | [-0.5%, +1.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 19.6 ms | 19.5 ms | -0.4% | [-0.5%, -0.2%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 80.9 ms | 80.2 ms | -0.9% | [-1.4%, -0.3%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/double/host` | 50.2 ms | 50.3 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/double/host` | 26.1 ms | 25.9 ms | -0.9% | [-1.4%, -0.4%] | +0.0% | ~ | mesh/tape 0.75x |
| `MeshTape/view/firstHit/double/host` | 83.9 ms | 83.2 ms | -0.8% | [-0.8%, -0.8%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/double/host` | 35.1 ms | 28.7 ms | -18.3% | [-32.7%, +3.0%] | +0.0% | ~ | mesh/view 0.68x (was 0.56x) |
| `Render/csg/frame/float/host` | 13.1 ms | 13.1 ms | +0.2% | [-0.7%, +1.0%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.0 ms | 13.2 ms | +1.5% | [+0.7%, +2.2%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 18.7 ms | 17.9 ms | -4.1% | [-4.3%, -3.9%] | +0.0% | faster |  |
| `Render/csg/frame/double/host` | 14.0 ms | 14.0 ms | -0.2% | [-1.0%, +0.6%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.8 ms | 13.8 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.6 ms | 19.5 ms | -0.4% | [-0.9%, +0.1%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/float/host` | - | - | - | - | - | new |  |
| `RenderPhysical/csg/frame-clear/float/host` | - | - | - | - | - | new |  |
| `RenderPhysical/csg/frame-metal/double/host` | - | - | - | - | - | new |  |
| `RenderPhysical/csg/frame-clear/double/host` | - | - | - | - | - | new |  |
| `RenderSection/assembly/frame-section/float/host` | 67.7 ms | 67.8 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 70.3 ms | 70.2 ms | -0.1% | [-0.3%, +0.0%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/float/host` | 17.3 ms | 17.4 ms | +0.8% | [-0.4%, +2.0%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/double/host` | 18.7 ms | 18.5 ms | -1.0% | [-2.0%, +0.1%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1037.7 s → 1040.1 s (+0.2%), the largest peak 1674 MB → 1696 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.8 s | 9.8 s | -0.3% | 644 MB | 644 MB | +0.1% | ~ |
| `BVHRefit` | 4.5 s | 4.4 s | -0.8% | 568 MB | 569 MB | +0.1% | ~ |
| `BVHUnion` | 19.5 s | 19.5 s | -0.0% | 981 MB | 981 MB | +0.0% | ~ |
| `BVHUnionMixed` | 8.0 s | 7.9 s | -1.1% | 602 MB | 602 MB | +0.0% | ~ |
| `ClosestPrimitive` | 39.0 s | 38.3 s | -1.8% | 1519 MB | 1521 MB | +0.1% | ~ |
| `ClosestSurface` | 32.4 s | 32.2 s | -0.6% | 1330 MB | 1330 MB | +0.0% | ~ |
| `ConnectedComponents` | 18.2 s | 17.9 s | -1.4% | 971 MB | 970 MB | -0.1% | ~ |
| `Domain` | 20.8 s | 20.8 s | -0.2% | 1115 MB | 1114 MB | -0.1% | ~ |
| `DomainObject` | 18.6 s | 18.5 s | -0.6% | 1015 MB | 1013 MB | -0.1% | ~ |
| `EBGrid` | 14.6 s | 14.5 s | -0.5% | 833 MB | 835 MB | +0.2% | ~ |
| `Fused` | 27.3 s | 27.3 s | +0.0% | 1344 MB | 1345 MB | +0.1% | ~ |
| `LaunchTuning` | 43.9 s | 43.4 s | -1.3% | 1338 MB | 1338 MB | -0.0% | ~ |
| `Mesh` | 16.0 s | 15.7 s | -1.5% | 836 MB | 838 MB | +0.2% | ~ |
| `MeshBuild` | 8.8 s | 8.7 s | -0.9% | 586 MB | 588 MB | +0.3% | ~ |
| `MeshCSG` | 46.2 s | 47.6 s | +2.8% | 1402 MB | 1436 MB | +2.4% | ~ |
| `MeshClosestPoint` | 14.5 s | 14.2 s | -2.2% | 835 MB | 836 MB | +0.2% | ~ |
| `MeshIngest` | 7.4 s | 7.1 s | -3.4% | 588 MB | 589 MB | +0.2% | ~ |
| `MeshReconcile` | 7.0 s | 7.1 s | +2.1% | 591 MB | 591 MB | +0.1% | ~ |
| `MeshTape` | 48.1 s | 51.1 s | +6.2% | 1436 MB | 1476 MB | +2.8% | ~ |
| `PointCloud` | 7.7 s | 7.5 s | -2.6% | 587 MB | 588 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 4.0 s | +2.2% | 501 MB | 502 MB | +0.2% | ~ |
| `PointCloudHashGridBuild` | 3.5 s | 3.4 s | -2.3% | 477 MB | 478 MB | +0.3% | ~ |
| `PointCloudWithin` | 5.8 s | 5.7 s | -2.0% | 594 MB | 595 MB | +0.2% | ~ |
| `Profiles` | 4.8 s | 4.9 s | +3.3% | 559 MB | 560 MB | +0.1% | ~ |
| `QueryOrder` | 11.5 s | 11.4 s | -1.4% | 791 MB | 793 MB | +0.2% | ~ |
| `Ray` | 42.3 s | 42.1 s | -0.4% | 1369 MB | 1369 MB | -0.0% | ~ |
| `RayCSG` | 38.2 s | 37.5 s | -1.9% | 1263 MB | 1266 MB | +0.3% | ~ |
| `RayCrossing` | 53.6 s | 53.4 s | -0.4% | 1652 MB | 1653 MB | +0.1% | ~ |
| `RayParticles` | 56.3 s | 56.8 s | +0.8% | 1626 MB | 1628 MB | +0.1% | ~ |
| `RayShell` | 44.5 s | 44.7 s | +0.4% | 1322 MB | 1324 MB | +0.2% | ~ |
| `Regions` | 35.4 s | 35.3 s | -0.4% | 1289 MB | 1291 MB | +0.1% | ~ |
| `Render` | 43.5 s | 44.4 s | +2.0% | 1321 MB | 1325 MB | +0.2% | ~ |
| `RenderPhysical` | - | 34.7 s | | - | 1297 MB | | new |
| `RenderSection` | 35.5 s | 36.0 s | +1.4% | 1288 MB | 1286 MB | -0.2% | ~ |
| `RenderSkies` | 33.9 s | 34.8 s | +2.5% | 1294 MB | 1296 MB | +0.2% | ~ |
| `ShapeFamilies` | 8.5 s | 8.5 s | +0.3% | 586 MB | 587 MB | +0.2% | ~ |
| `Shapes` | 9.4 s | 9.6 s | +1.8% | 601 MB | 601 MB | +0.0% | ~ |
| `SphereCloudBVH` | 5.1 s | 4.9 s | -3.3% | 587 MB | 588 MB | +0.1% | ~ |
| `SphereCloudRays` | 33.4 s | 33.8 s | +1.0% | 1295 MB | 1298 MB | +0.2% | ~ |
| `SphereContacts` | 4.5 s | 4.6 s | +0.5% | 552 MB | 553 MB | +0.2% | ~ |
| `SurfaceParts` | 49.6 s | 49.5 s | -0.1% | 1674 MB | 1696 MB | +1.3% | ~ |
| `Tape` | 20.0 s | 20.3 s | +1.3% | 1075 MB | 1074 MB | -0.1% | ~ |
| `TapeBVHUnion` | 18.3 s | 18.0 s | -1.5% | 948 MB | 947 MB | -0.1% | ~ |
| `Weld` | 32.9 s | 32.3 s | -1.7% | 1290 MB | 1293 MB | +0.2% | ~ |
| `WeldedUnion` | 30.8 s | 30.7 s | -0.2% | 1293 MB | 1293 MB | +0.0% | ~ |
| **all, in both** | 1037.7 s | 1040.1 s | +0.2% | 1674 MB | 1696 MB | +1.3% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

These probes compiled to the same code on both sides and were not run (366 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshBuild (4), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

The probes differ between the sides (each side ran its own): Performance/RenderPhysical/main.cpp

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: d785b8b5
base-fingerprint: c10ae1a670a04ed241185861954fb13e7db518ef
head: b631070e
head-fingerprint: 0297ef5105f6aa5b5ac968287284f9a155cce6d2
cases: 48
rounds: 2
reps: 3
date: 2026-12-28
-->

## Device comparison (CUDA): green

**Accepted:** -

`b631070e` against `d785b8b5` (d785b8b5c1d25b3cc9345c84596e14d8ca981bbe), 2026-12-28.

**VERDICT: no regression (0 major, 0 minor across 48 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 48 cases

- base: d785b8b5 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: b631070e (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.06 ms | 2.04 ms | -0.9% | [-1.4%, -0.4%] | - | ~ | device 4.2x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.45 ms | 3.44 ms | -0.2% | [-0.7%, +0.2%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.08 ms | 6.08 ms | -0.1% | [-0.7%, +0.4%] | - | ~ | device 3.8x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.5 ms | 63.6 ms | +0.2% | [-0.5%, +1.0%] | - | ~ | device 3.7x faster than the host (was 3.1x) |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 93.9 ms | 94.6 ms | +0.7% | [+0.2%, +1.2%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 239 ms | 238 ms | -0.3% | [-3.6%, +3.2%] | - | ~ | device 3.3x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 18.2 ms | 18.3 ms | +0.3% | [-0.4%, +0.9%] | - | ~ | device 2.7x faster than the host (was 2.9x); tape/fused 3.48x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 20.1 ms | 20.3 ms | +0.6% | [-0.8%, +2.0%] | - | ~ | device 2.8x faster than the host; tape/fused 4.67x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 50.1 ms | 49.7 ms | -0.9% | [-1.2%, -0.5%] | - | ~ | device 5.0x faster than the host; tape/fused 4.79x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 20.3 ms | 20.6 ms | +1.5% | [-6.1%, +9.7%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 37.7 ms | 38.1 ms | +1.0% | [-0.0%, +2.1%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 41.2 ms | 40.9 ms | -0.5% | [-2.4%, +1.4%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 518 ms | 517 ms | -0.2% | [-4.0%, +3.6%] | - | ~ | device 0.5x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 839 ms | 838 ms | -0.2% | [-1.0%, +0.7%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.94 s | 1.95 s | +0.7% | [-2.5%, +4.0%] | - | ~ | device 0.5x faster than the host (was 0.4x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 183 ms | 183 ms | -0.1% | [-2.3%, +3.4%] | - | ~ | device 0.3x faster than the host; tape/fused 2.83x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 284 ms | 290 ms | +2.2% | [-2.1%, +6.8%] | - | ~ | device 0.2x faster than the host; tape/fused 2.89x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 508 ms | 495 ms | -2.5% | [-3.0%, -1.9%] | - | ~ | device 0.5x faster than the host; tape/fused 3.94x (was 3.82x) |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.27 ms | 1.27 ms | +0.2% | [-0.2%, +0.6%] | - | ~ | device 8.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.28 ms | 1.27 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 8.7x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.11 ms | 2.11 ms | -0.1% | [-0.9%, +0.7%] | - | ~ | device 5.4x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.50 ms | 3.50 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 5.5x faster than the host; mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.38 ms | 2.38 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.05 ms | 4.07 ms | +0.5% | [+0.3%, +0.7%] | - | ~ | device 3.7x faster than the host; mesh/tape 0.52x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.73 ms | 3.74 ms | +0.3% | [+0.0%, +0.5%] | - | ~ | device 5.3x faster than the host; mesh/view 0.34x |
| `MeshTape/view/frame/float/hostdevice` | 5.34 ms | 5.35 ms | +0.1% | [-0.3%, +0.6%] | - | ~ | device 3.1x faster than the host; mesh/view 0.39x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 28.0 ms | 28.0 ms | +0.1% | [-0.3%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 27.9 ms | 28.0 ms | +0.1% | [-0.5%, +0.8%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.8 ms | 24.3 ms | -2.0% | [-3.2%, -0.8%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.1 ms | 40.3 ms | +0.3% | [+0.0%, +0.6%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.2 ms | 28.2 ms | -0.2% | [-0.8%, +0.6%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 30.9 ms | 30.8 ms | -0.2% | [-1.1%, +0.7%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.79x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.3 ms | 40.3 ms | -0.1% | [-0.6%, +0.3%] | - | ~ | device 0.5x faster than the host (was 0.5x); mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 33.9 ms | 33.6 ms | -0.7% | [-1.2%, -0.3%] | - | ~ | device 0.5x faster than the host; mesh/view 0.72x |
| `Render/csg/frame/float/hostdevice` | 2.59 ms | 2.59 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 2.7x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.58 ms | 2.58 ms | -0.1% | [-0.4%, +0.3%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.11 ms | 2.10 ms | -0.0% | [-0.7%, +0.6%] | - | ~ | device 5.5x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.74 ms | 5.74 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.73 ms | 5.74 ms | +0.0% | [-0.2%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 24.3 ms | 24.3 ms | +0.2% | [-0.4%, +0.8%] | - | ~ | device 0.5x faster than the host |
| `RenderPhysical/csg/frame-metal/float/hostdevice` | - | - | - | - | - | new |  |
| `RenderPhysical/csg/frame-clear/float/hostdevice` | - | - | - | - | - | new |  |
| `RenderPhysical/csg/frame-metal/double/hostdevice` | - | - | - | - | - | new |  |
| `RenderPhysical/csg/frame-clear/double/hostdevice` | - | - | - | - | - | new |  |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.3 ms | +0.1% | [-0.4%, +0.7%] | - | ~ | device 2.2x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.3 ms | 34.4 ms | +0.3% | [-0.1%, +0.7%] | - | ~ | device 1.1x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/float/hostdevice` | 3.38 ms | 3.38 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 2.9x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/double/hostdevice` | 7.77 ms | 7.71 ms | -0.8% | [-1.2%, -0.4%] | - | ~ | device 1.4x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 7864.4 s → 7893.5 s (+0.4%), the largest peak 7024 MB → 7025 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.1 s | 14.2 s | +0.9% | 664 MB | 665 MB | +0.1% | ~ |
| `BVHRefit` | 7.7 s | 7.7 s | +0.5% | 571 MB | 573 MB | +0.3% | ~ |
| `BVHUnion` | 26.1 s | 26.2 s | +0.2% | 1088 MB | 1089 MB | +0.1% | ~ |
| `BVHUnionMixed` | 11.8 s | 11.8 s | +0.0% | 681 MB | 682 MB | +0.1% | ~ |
| `ClosestPrimitive` | 179.8 s | 181.2 s | +0.8% | 1648 MB | 1648 MB | +0.0% | ~ |
| `ClosestSurface` | 205.0 s | 201.5 s | -1.7% | 1759 MB | 1759 MB | -0.0% | ~ |
| `ConnectedComponents` | 24.4 s | 24.3 s | -0.5% | 1109 MB | 1110 MB | +0.1% | ~ |
| `Domain` | 69.3 s | 69.2 s | -0.1% | 1162 MB | 1163 MB | +0.1% | ~ |
| `DomainObject` | 67.2 s | 68.1 s | +1.4% | 1122 MB | 1123 MB | +0.1% | ~ |
| `EBGrid` | 21.3 s | 21.2 s | -0.7% | 813 MB | 814 MB | +0.1% | ~ |
| `Fused` | 62.5 s | 64.1 s | +2.5% | 1340 MB | 1341 MB | +0.1% | ~ |
| `LaunchTuning` | 606.0 s | 609.0 s | +0.5% | 4157 MB | 4157 MB | +0.0% | ~ |
| `Mesh` | 22.6 s | 22.8 s | +0.9% | 871 MB | 872 MB | +0.1% | ~ |
| `MeshBuild` | 14.3 s | 14.5 s | +1.7% | 623 MB | 624 MB | +0.2% | ~ |
| `MeshCSG` | 466.4 s | 467.8 s | +0.3% | 6294 MB | 6293 MB | -0.0% | ~ |
| `MeshClosestPoint` | 19.8 s | 19.6 s | -0.6% | 822 MB | 822 MB | +0.1% | ~ |
| `MeshIngest` | 11.4 s | 11.5 s | +1.1% | 595 MB | 596 MB | +0.2% | ~ |
| `MeshReconcile` | 11.2 s | 11.4 s | +2.0% | 572 MB | 573 MB | +0.2% | ~ |
| `MeshTape` | 941.6 s | 950.7 s | +1.0% | 7024 MB | 7025 MB | +0.0% | ~ |
| `PointCloud` | 13.6 s | 14.2 s | +4.2% | 626 MB | 627 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 8.2 s | 8.0 s | -2.9% | 571 MB | 573 MB | +0.3% | ~ |
| `PointCloudHashGridBuild` | 7.5 s | 7.4 s | -1.7% | 571 MB | 573 MB | +0.3% | ~ |
| `PointCloudWithin` | 10.8 s | 10.8 s | -0.2% | 571 MB | 573 MB | +0.4% | ~ |
| `Profiles` | 11.6 s | 11.6 s | -0.1% | 571 MB | 573 MB | +0.3% | ~ |
| `QueryOrder` | 17.0 s | 17.3 s | +1.6% | 753 MB | 755 MB | +0.2% | ~ |
| `Ray` | 212.9 s | 213.5 s | +0.3% | 4060 MB | 4060 MB | +0.0% | ~ |
| `RayCSG` | 243.9 s | 244.6 s | +0.3% | 4345 MB | 4345 MB | +0.0% | ~ |
| `RayCrossing` | 506.0 s | 507.0 s | +0.2% | 4438 MB | 4438 MB | -0.0% | ~ |
| `RayParticles` | 852.3 s | 863.0 s | +1.3% | 6024 MB | 6025 MB | +0.0% | ~ |
| `RayShell` | 489.9 s | 491.5 s | +0.3% | 5855 MB | 5855 MB | -0.0% | ~ |
| `Regions` | 426.5 s | 427.0 s | +0.1% | 4626 MB | 4603 MB | -0.5% | ~ |
| `Render` | 299.3 s | 299.2 s | -0.0% | 6060 MB | 6061 MB | +0.0% | ~ |
| `RenderPhysical` | - | 269.4 s | | - | 5677 MB | | new |
| `RenderSection` | 355.7 s | 352.4 s | -1.0% | 6943 MB | 6943 MB | -0.0% | ~ |
| `RenderSkies` | 271.9 s | 279.5 s | +2.8% | 6028 MB | 6028 MB | +0.0% | ~ |
| `ShapeFamilies` | 23.4 s | 22.5 s | -4.0% | 632 MB | 633 MB | +0.2% | ~ |
| `Shapes` | 22.2 s | 22.1 s | -0.5% | 645 MB | 646 MB | +0.2% | ~ |
| `SphereCloudBVH` | 9.2 s | 9.4 s | +2.1% | 571 MB | 573 MB | +0.3% | ~ |
| `SphereCloudRays` | 201.8 s | 202.8 s | +0.5% | 4219 MB | 4219 MB | -0.0% | ~ |
| `SphereContacts` | 8.3 s | 9.4 s | +12.3% | 571 MB | 573 MB | +0.3% | ~ |
| `SurfaceParts` | 470.4 s | 470.7 s | +0.1% | 4818 MB | 4818 MB | +0.0% | ~ |
| `Tape` | 76.3 s | 74.1 s | -2.8% | 1154 MB | 1156 MB | +0.1% | ~ |
| `TapeBVHUnion` | 52.4 s | 54.8 s | +4.6% | 1095 MB | 1096 MB | +0.1% | ~ |
| `Weld` | 281.2 s | 278.3 s | -1.0% | 4687 MB | 4687 MB | -0.0% | ~ |
| `WeldedUnion` | 209.3 s | 205.3 s | -1.9% | 4128 MB | 4129 MB | +0.0% | ~ |
| **all, in both** | 7864.4 s | 7893.5 s | +0.4% | 7024 MB | 7025 MB | +0.0% | ~ |

Device kernels: 268 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 2 new, 0 gone. Spills are bytes stored/loaded per thread.


Flagged after 2 rounds, and judged on 10 (1 cases): MeshCSG/smooth-fused/firstHit-morton/double/hostdevice

These probes compiled to the same code on both sides and were not run (444 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshBuild (6), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

The probes differ between the sides (each side ran its own): Performance/RenderPhysical/main.cpp

<!-- END receipt cuda -->
