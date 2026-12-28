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
head: 9f52f805
head-fingerprint: 6edf52cfadd5b4ad2bb891648c7f97ffd536e089
cases: 42
rounds: 2
reps: 3
date: 2026-12-28
-->

## Host comparison: green

**Accepted:** -

`9f52f805` against `d785b8b5` (d785b8b5), 2026-12-28.

**VERDICT: no regression (0 major, 0 minor across 42 cases)**

Performance comparison: 0 major, 0 minor, 1 faster, 0 differ, 0 lost, 42 cases

- base: d785b8b5 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 9f52f805 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 25.5 ms | 25.6 ms | +0.4% | [-1.1%, +1.9%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.4 ms | 15.5 ms | +0.5% | [-2.1%, +3.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 334 ms | 319 ms | -4.3% | [-8.8%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 230 ms | 230 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.4 ms | 89.5 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ | tape/fused 3.57x (was 3.73x) |
| `MeshCSG/smooth-fused/frame/float/host` | 80.5 ms | 80.6 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | tape/fused 2.86x |
| `MeshCSG/union-tape/firstHit/double/host` | 27.6 ms | 27.8 ms | +0.5% | [-0.1%, +1.0%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 16.7 ms | 17.0 ms | +1.5% | [+1.1%, +1.9%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 354 ms | 352 ms | -0.4% | [-1.1%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 246 ms | 245 ms | -0.2% | [-0.4%, -0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 95.4 ms | 95.8 ms | +0.4% | [-0.0%, +0.9%] | +0.0% | ~ | tape/fused 3.68x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.3 ms | 86.4 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ | tape/fused 2.83x |
| `MeshTape/mesh/firstHit/float/host` | 43.3 ms | 43.1 ms | -0.4% | [-1.6%, +0.8%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 43.0 ms | 42.9 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 18.6 ms | 17.9 ms | -3.9% | [-4.7%, -3.1%] | +0.0% | faster |  |
| `MeshTape/tape/firstHit/float/host` | 74.0 ms | 74.4 ms | +0.5% | [+0.2%, +0.7%] | +0.0% | ~ | mesh/tape 0.58x |
| `MeshTape/tape/firstCrossing/float/host` | 45.3 ms | 45.3 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/float/host` | 24.0 ms | 24.2 ms | +1.1% | [+0.9%, +1.2%] | +0.0% | ~ | mesh/tape 0.74x (was 0.78x) |
| `MeshTape/view/firstHit/float/host` | 76.5 ms | 76.9 ms | +0.5% | [+0.4%, +0.5%] | +0.0% | ~ | mesh/view 0.56x |
| `MeshTape/view/frame/float/host` | 25.0 ms | 25.2 ms | +0.9% | [+0.6%, +1.2%] | +0.0% | ~ | mesh/view 0.71x (was 0.75x) |
| `MeshTape/mesh/firstHit/double/host` | 47.7 ms | 47.9 ms | +0.3% | [-0.5%, +1.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 47.4 ms | 47.9 ms | +1.1% | [+0.9%, +1.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 19.5 ms | 19.7 ms | +1.3% | [+0.5%, +2.0%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 80.8 ms | 81.0 ms | +0.3% | [-1.1%, +1.6%] | +0.0% | ~ | mesh/tape 0.59x |
| `MeshTape/tape/firstCrossing/double/host` | 50.2 ms | 50.1 ms | -0.1% | [-0.5%, +0.4%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/double/host` | 26.1 ms | 25.9 ms | -0.8% | [-1.2%, -0.5%] | +0.0% | ~ | mesh/tape 0.76x |
| `MeshTape/view/firstHit/double/host` | 83.4 ms | 83.4 ms | -0.0% | [-0.4%, +0.4%] | +0.0% | ~ | mesh/view 0.57x |
| `MeshTape/view/frame/double/host` | 28.1 ms | 28.6 ms | +1.8% | [+1.6%, +2.0%] | +0.0% | ~ | mesh/view 0.69x |
| `Render/csg/frame/float/host` | 13.1 ms | 13.2 ms | +0.7% | [+0.7%, +0.8%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.0 ms | 13.2 ms | +1.1% | [+0.9%, +1.2%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 18.7 ms | 18.3 ms | -2.2% | [-4.3%, -0.0%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.1 ms | 14.0 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.9 ms | 13.8 ms | -0.4% | [-0.6%, -0.1%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.6 ms | 19.6 ms | -0.1% | [-1.1%, +0.8%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/float/host` | - | - | - | - | - | new |  |
| `RenderPhysical/csg/frame-clear/float/host` | - | - | - | - | - | new |  |
| `RenderPhysical/csg/frame-metal/double/host` | - | - | - | - | - | new |  |
| `RenderPhysical/csg/frame-clear/double/host` | - | - | - | - | - | new |  |
| `RenderSection/assembly/frame-section/float/host` | 67.6 ms | 68.4 ms | +1.2% | [+0.0%, +2.3%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 71.0 ms | 70.4 ms | -0.9% | [-2.1%, +0.3%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/float/host` | 17.3 ms | 17.5 ms | +1.0% | [+0.4%, +1.6%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/double/host` | 18.8 ms | 18.8 ms | -0.1% | [-1.6%, +1.5%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1037.7 s → 1048.8 s (+1.1%), the largest peak 1674 MB → 1696 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.8 s | 9.7 s | -0.9% | 644 MB | 644 MB | +0.0% | ~ |
| `BVHRefit` | 4.5 s | 4.4 s | -1.3% | 568 MB | 569 MB | +0.1% | ~ |
| `BVHUnion` | 19.5 s | 19.6 s | +0.7% | 981 MB | 981 MB | +0.1% | ~ |
| `BVHUnionMixed` | 8.0 s | 7.8 s | -1.6% | 602 MB | 602 MB | +0.0% | ~ |
| `ClosestPrimitive` | 39.0 s | 38.9 s | -0.4% | 1519 MB | 1520 MB | +0.1% | ~ |
| `ClosestSurface` | 32.4 s | 33.0 s | +1.8% | 1330 MB | 1331 MB | +0.1% | ~ |
| `ConnectedComponents` | 18.2 s | 18.0 s | -0.8% | 971 MB | 971 MB | -0.1% | ~ |
| `Domain` | 20.8 s | 21.1 s | +1.1% | 1115 MB | 1114 MB | -0.1% | ~ |
| `DomainObject` | 18.6 s | 18.8 s | +1.0% | 1015 MB | 1013 MB | -0.1% | ~ |
| `EBGrid` | 14.6 s | 14.8 s | +1.2% | 833 MB | 834 MB | +0.1% | ~ |
| `Fused` | 27.3 s | 28.3 s | +3.6% | 1344 MB | 1343 MB | -0.0% | ~ |
| `LaunchTuning` | 43.9 s | 43.9 s | -0.1% | 1338 MB | 1338 MB | +0.0% | ~ |
| `Mesh` | 16.0 s | 16.4 s | +2.8% | 836 MB | 838 MB | +0.2% | ~ |
| `MeshBuild` | 8.8 s | 8.9 s | +1.1% | 586 MB | 588 MB | +0.3% | ~ |
| `MeshCSG` | 46.2 s | 47.8 s | +3.4% | 1402 MB | 1436 MB | +2.4% | ~ |
| `MeshClosestPoint` | 14.5 s | 14.4 s | -1.0% | 835 MB | 836 MB | +0.2% | ~ |
| `MeshIngest` | 7.4 s | 7.2 s | -2.0% | 588 MB | 589 MB | +0.2% | ~ |
| `MeshReconcile` | 7.0 s | 7.1 s | +2.2% | 591 MB | 591 MB | +0.1% | ~ |
| `MeshTape` | 48.1 s | 51.1 s | +6.2% | 1436 MB | 1476 MB | +2.8% | ~ |
| `PointCloud` | 7.7 s | 7.7 s | -1.1% | 587 MB | 588 MB | +0.2% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 3.9 s | -0.2% | 501 MB | 502 MB | +0.2% | ~ |
| `PointCloudHashGridBuild` | 3.5 s | 3.5 s | +0.5% | 477 MB | 478 MB | +0.2% | ~ |
| `PointCloudWithin` | 5.8 s | 5.7 s | -0.7% | 594 MB | 595 MB | +0.2% | ~ |
| `Profiles` | 4.8 s | 4.9 s | +3.2% | 559 MB | 560 MB | +0.2% | ~ |
| `QueryOrder` | 11.5 s | 11.9 s | +2.8% | 791 MB | 793 MB | +0.2% | ~ |
| `Ray` | 42.3 s | 42.3 s | +0.1% | 1369 MB | 1369 MB | -0.0% | ~ |
| `RayCSG` | 38.2 s | 38.2 s | -0.1% | 1263 MB | 1266 MB | +0.3% | ~ |
| `RayCrossing` | 53.6 s | 53.9 s | +0.6% | 1652 MB | 1652 MB | +0.0% | ~ |
| `RayParticles` | 56.3 s | 57.3 s | +1.8% | 1626 MB | 1628 MB | +0.1% | ~ |
| `RayShell` | 44.5 s | 44.5 s | +0.1% | 1322 MB | 1324 MB | +0.1% | ~ |
| `Regions` | 35.4 s | 35.8 s | +1.2% | 1289 MB | 1291 MB | +0.1% | ~ |
| `Render` | 43.5 s | 44.2 s | +1.6% | 1321 MB | 1325 MB | +0.3% | ~ |
| `RenderPhysical` | - | 34.9 s | | - | 1296 MB | | new |
| `RenderSection` | 35.5 s | 36.1 s | +1.6% | 1288 MB | 1286 MB | -0.1% | ~ |
| `RenderSkies` | 33.9 s | 34.8 s | +2.6% | 1294 MB | 1296 MB | +0.1% | ~ |
| `ShapeFamilies` | 8.5 s | 8.7 s | +2.3% | 586 MB | 587 MB | +0.2% | ~ |
| `Shapes` | 9.4 s | 9.5 s | +1.1% | 601 MB | 601 MB | -0.0% | ~ |
| `SphereCloudBVH` | 5.1 s | 5.0 s | -2.8% | 587 MB | 588 MB | +0.1% | ~ |
| `SphereCloudRays` | 33.4 s | 33.6 s | +0.6% | 1295 MB | 1298 MB | +0.2% | ~ |
| `SphereContacts` | 4.5 s | 4.6 s | +0.4% | 552 MB | 553 MB | +0.1% | ~ |
| `SurfaceParts` | 49.6 s | 49.9 s | +0.7% | 1674 MB | 1696 MB | +1.3% | ~ |
| `Tape` | 20.0 s | 20.0 s | -0.2% | 1075 MB | 1075 MB | -0.1% | ~ |
| `TapeBVHUnion` | 18.3 s | 18.3 s | -0.1% | 948 MB | 947 MB | -0.0% | ~ |
| `Weld` | 32.9 s | 32.4 s | -1.5% | 1290 MB | 1293 MB | +0.2% | ~ |
| `WeldedUnion` | 30.8 s | 30.8 s | -0.0% | 1293 MB | 1293 MB | -0.0% | ~ |
| **all, in both** | 1037.7 s | 1048.8 s | +1.1% | 1674 MB | 1696 MB | +1.3% | ~ |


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
head: 9f52f805
head-fingerprint: 6edf52cfadd5b4ad2bb891648c7f97ffd536e089
cases: 48
rounds: 2
reps: 3
date: 2026-12-28
-->

## Device comparison (CUDA): green

**Accepted:** -

`9f52f805` against `d785b8b5` (d785b8b5), 2026-12-28.

**VERDICT: no regression (0 major, 0 minor across 48 cases)**

Performance comparison: 0 major, 0 minor, 1 faster, 0 differ, 0 lost, 48 cases

- base: d785b8b5 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 9f52f805 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.04 ms | 2.06 ms | +1.1% | [+0.3%, +1.9%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.43 ms | 3.43 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.06 ms | 6.06 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 3.9x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.8 ms | 63.7 ms | -0.2% | [-1.2%, +0.8%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 92.8 ms | 93.9 ms | +1.2% | [-0.9%, +3.3%] | - | ~ | device 2.3x faster than the host (was 2.5x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 242 ms | 240 ms | -0.9% | [-1.4%, -0.5%] | - | ~ | device 3.3x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 18.2 ms | 18.4 ms | +1.2% | [+0.6%, +1.9%] | - | ~ | device 2.6x faster than the host; tape/fused 3.46x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 20.3 ms | 20.2 ms | -0.3% | [-1.8%, +1.1%] | - | ~ | device 2.8x faster than the host; tape/fused 4.64x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 50.0 ms | 49.4 ms | -1.1% | [-2.7%, +0.6%] | - | ~ | device 5.0x faster than the host; tape/fused 4.85x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 21.2 ms | 19.8 ms | -6.6% | [-7.9%, -5.3%] | - | faster | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 37.8 ms | 38.0 ms | +0.4% | [-1.3%, +2.2%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 40.4 ms | 40.9 ms | +1.2% | [-1.5%, +4.0%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 532 ms | 531 ms | -0.1% | [-3.2%, +3.0%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 844 ms | 843 ms | -0.1% | [-0.9%, +0.8%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.93 s | 1.96 s | +1.7% | [+0.2%, +3.1%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 187 ms | 186 ms | -0.5% | [-4.7%, +3.9%] | - | ~ | device 0.3x faster than the host; tape/fused 2.85x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 281 ms | 279 ms | -0.4% | [-2.7%, +2.0%] | - | ~ | device 0.2x faster than the host; tape/fused 3.02x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 495 ms | 496 ms | +0.1% | [-2.2%, +2.4%] | - | ~ | device 0.5x faster than the host; tape/fused 3.96x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.27 ms | 1.27 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 8.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.27 ms | 1.27 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 8.7x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.11 ms | 2.11 ms | -0.1% | [-0.5%, +0.2%] | - | ~ | device 5.4x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.51 ms | 3.50 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 5.5x faster than the host; mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.38 ms | 2.38 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.08 ms | 4.08 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 3.7x faster than the host; mesh/tape 0.52x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.73 ms | 3.74 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 5.3x faster than the host; mesh/view 0.34x |
| `MeshTape/view/frame/float/hostdevice` | 5.32 ms | 5.32 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 3.1x faster than the host; mesh/view 0.40x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 28.1 ms | 28.0 ms | -0.0% | [-0.4%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 28.0 ms | 28.0 ms | -0.1% | [-0.5%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.4 ms | 24.1 ms | -0.9% | [-1.8%, +0.0%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.3 ms | 40.1 ms | -0.5% | [-0.8%, -0.3%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.2 ms | 28.2 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 30.9 ms | 30.8 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.2 ms | 40.3 ms | +0.2% | [-0.0%, +0.3%] | - | ~ | device 0.5x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 33.6 ms | 33.6 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 0.5x faster than the host; mesh/view 0.72x |
| `Render/csg/frame/float/hostdevice` | 2.59 ms | 2.58 ms | -0.1% | [-0.3%, +0.0%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.58 ms | 2.58 ms | -0.2% | [-0.6%, +0.1%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.12 ms | 2.11 ms | -0.6% | [-1.1%, -0.1%] | - | ~ | device 5.4x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.74 ms | 5.73 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.72 ms | 5.74 ms | +0.5% | [+0.3%, +0.7%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 24.2 ms | 24.4 ms | +0.8% | [+0.3%, +1.3%] | - | ~ | device 0.5x faster than the host |
| `RenderPhysical/csg/frame-metal/float/hostdevice` | - | - | - | - | - | new |  |
| `RenderPhysical/csg/frame-clear/float/hostdevice` | - | - | - | - | - | new |  |
| `RenderPhysical/csg/frame-metal/double/hostdevice` | - | - | - | - | - | new |  |
| `RenderPhysical/csg/frame-clear/double/hostdevice` | - | - | - | - | - | new |  |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.3 ms | +0.5% | [+0.2%, +0.7%] | - | ~ | device 2.2x faster than the host (was 2.4x) |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.5 ms | 34.6 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 1.1x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/float/hostdevice` | 3.38 ms | 3.37 ms | -0.1% | [-0.3%, +0.2%] | - | ~ | device 2.9x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/double/hostdevice` | 7.72 ms | 7.75 ms | +0.4% | [-0.4%, +1.2%] | - | ~ | device 1.4x faster than the host (was 1.5x) |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 7873.0 s → 7883.9 s (+0.1%), the largest peak 7024 MB → 7025 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.3 s | 14.1 s | -1.4% | 664 MB | 665 MB | +0.1% | ~ |
| `BVHRefit` | 7.6 s | 7.6 s | +0.1% | 571 MB | 573 MB | +0.4% | ~ |
| `BVHUnion` | 26.4 s | 26.5 s | +0.5% | 1088 MB | 1089 MB | +0.1% | ~ |
| `BVHUnionMixed` | 12.0 s | 11.8 s | -1.8% | 681 MB | 682 MB | +0.1% | ~ |
| `ClosestPrimitive` | 183.3 s | 180.1 s | -1.8% | 1648 MB | 1648 MB | -0.0% | ~ |
| `ClosestSurface` | 204.8 s | 201.4 s | -1.6% | 1759 MB | 1759 MB | -0.0% | ~ |
| `ConnectedComponents` | 24.6 s | 24.2 s | -1.4% | 1109 MB | 1110 MB | +0.1% | ~ |
| `Domain` | 69.3 s | 68.8 s | -0.8% | 1162 MB | 1163 MB | +0.1% | ~ |
| `DomainObject` | 67.4 s | 67.3 s | -0.2% | 1121 MB | 1123 MB | +0.1% | ~ |
| `EBGrid` | 20.9 s | 21.0 s | +0.5% | 813 MB | 814 MB | +0.1% | ~ |
| `Fused` | 63.0 s | 63.0 s | +0.0% | 1340 MB | 1341 MB | +0.1% | ~ |
| `LaunchTuning` | 606.5 s | 600.9 s | -0.9% | 4157 MB | 4157 MB | +0.0% | ~ |
| `Mesh` | 23.3 s | 23.2 s | -0.4% | 871 MB | 872 MB | +0.1% | ~ |
| `MeshBuild` | 14.2 s | 14.3 s | +0.7% | 623 MB | 624 MB | +0.1% | ~ |
| `MeshCSG` | 461.1 s | 462.5 s | +0.3% | 6295 MB | 6293 MB | -0.0% | ~ |
| `MeshClosestPoint` | 19.9 s | 20.3 s | +2.4% | 822 MB | 823 MB | +0.1% | ~ |
| `MeshIngest` | 11.3 s | 11.4 s | +0.4% | 594 MB | 596 MB | +0.2% | ~ |
| `MeshReconcile` | 11.5 s | 11.3 s | -1.3% | 572 MB | 573 MB | +0.2% | ~ |
| `MeshTape` | 943.0 s | 957.1 s | +1.5% | 7024 MB | 7025 MB | +0.0% | ~ |
| `PointCloud` | 13.8 s | 14.2 s | +2.5% | 626 MB | 627 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 8.1 s | 8.2 s | +2.1% | 571 MB | 573 MB | +0.3% | ~ |
| `PointCloudHashGridBuild` | 7.6 s | 7.4 s | -2.1% | 571 MB | 573 MB | +0.3% | ~ |
| `PointCloudWithin` | 10.8 s | 10.6 s | -1.6% | 571 MB | 573 MB | +0.3% | ~ |
| `Profiles` | 11.8 s | 11.9 s | +0.4% | 571 MB | 573 MB | +0.3% | ~ |
| `QueryOrder` | 17.0 s | 16.8 s | -1.4% | 754 MB | 754 MB | +0.1% | ~ |
| `Ray` | 213.9 s | 212.7 s | -0.5% | 4060 MB | 4060 MB | +0.0% | ~ |
| `RayCSG` | 247.6 s | 247.2 s | -0.2% | 4346 MB | 4346 MB | +0.0% | ~ |
| `RayCrossing` | 505.8 s | 505.1 s | -0.1% | 4438 MB | 4438 MB | -0.0% | ~ |
| `RayParticles` | 850.7 s | 853.0 s | +0.3% | 6024 MB | 6024 MB | +0.0% | ~ |
| `RayShell` | 491.8 s | 490.5 s | -0.3% | 5855 MB | 5855 MB | +0.0% | ~ |
| `Regions` | 425.7 s | 427.2 s | +0.4% | 4603 MB | 4604 MB | +0.0% | ~ |
| `Render` | 301.8 s | 306.3 s | +1.5% | 6060 MB | 6061 MB | +0.0% | ~ |
| `RenderPhysical` | - | 269.8 s | | - | 5678 MB | | new |
| `RenderSection` | 353.9 s | 353.6 s | -0.1% | 6942 MB | 6943 MB | +0.0% | ~ |
| `RenderSkies` | 274.7 s | 281.5 s | +2.5% | 6028 MB | 6028 MB | +0.0% | ~ |
| `ShapeFamilies` | 22.8 s | 23.0 s | +0.9% | 632 MB | 633 MB | +0.2% | ~ |
| `Shapes` | 22.6 s | 23.1 s | +2.4% | 646 MB | 646 MB | +0.1% | ~ |
| `SphereCloudBVH` | 9.2 s | 9.7 s | +5.5% | 571 MB | 573 MB | +0.3% | ~ |
| `SphereCloudRays` | 199.3 s | 202.9 s | +1.8% | 4219 MB | 4219 MB | +0.0% | ~ |
| `SphereContacts` | 9.0 s | 9.3 s | +3.3% | 571 MB | 573 MB | +0.3% | ~ |
| `SurfaceParts` | 471.2 s | 469.2 s | -0.4% | 4817 MB | 4818 MB | +0.0% | ~ |
| `Tape` | 76.1 s | 75.3 s | -1.1% | 1155 MB | 1156 MB | +0.1% | ~ |
| `TapeBVHUnion` | 52.6 s | 55.3 s | +5.2% | 1095 MB | 1096 MB | +0.1% | ~ |
| `Weld` | 281.8 s | 277.1 s | -1.7% | 4687 MB | 4687 MB | +0.0% | ~ |
| `WeldedUnion` | 209.2 s | 206.0 s | -1.5% | 4129 MB | 4129 MB | -0.0% | ~ |
| **all, in both** | 7873.0 s | 7883.9 s | +0.1% | 7024 MB | 7025 MB | +0.0% | ~ |

Device kernels: 268 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 2 new, 0 gone. Spills are bytes stored/loaded per thread.


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

These probes compiled to the same code on both sides and were not run (444 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshBuild (6), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

The probes differ between the sides (each side ran its own): Performance/RenderPhysical/main.cpp

<!-- END receipt cuda -->
