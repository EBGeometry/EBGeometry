<!--
SPDX-FileCopyrightText: 2027 Robert Marskar <robert.marskar@sintef.no>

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
base: 930d8e26
base-fingerprint: cb1b3e6e430e39ffbdd24df260bf5cb484c4bf01
head: 0fe1689b
head-fingerprint: c1b9ffeef6a4ef0d6ac06253aa27d2241058a524
cases: 46
rounds: 2
reps: 3
date: 2027-01-01
-->

## Host comparison: green

**Accepted:** -

`0fe1689b` against `930d8e26` (930d8e2615d79c08213f61de07db04384bdb8cf1), 2027-01-01.

**VERDICT: no regression (0 major, 0 minor across 46 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 46 cases

- base: 930d8e26 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 0fe1689b (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 25.1 ms | 25.3 ms | +0.5% | [+0.2%, +0.9%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.4 ms | 15.2 ms | -1.0% | [-1.3%, -0.7%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 317 ms | 317 ms | -0.0% | [-0.1%, +0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 230 ms | 230 ms | -0.2% | [-0.3%, -0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.1 ms | 89.5 ms | +0.5% | [-0.2%, +1.1%] | +0.0% | ~ | tape/fused 3.54x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.6 ms | 81.0 ms | +0.4% | [-0.1%, +0.9%] | +0.0% | ~ | tape/fused 2.84x |
| `MeshCSG/union-tape/firstHit/double/host` | 27.9 ms | 27.7 ms | -0.9% | [-1.6%, -0.3%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.2 ms | 16.8 ms | -2.2% | [-3.1%, -1.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 352 ms | 350 ms | -0.5% | [-0.8%, -0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 246 ms | 245 ms | -0.3% | [-0.7%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 95.6 ms | 95.2 ms | -0.4% | [-0.6%, -0.2%] | +0.0% | ~ | tape/fused 3.68x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.5 ms | 86.6 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ | tape/fused 2.83x |
| `MeshTape/mesh/firstHit/float/host` | 43.7 ms | 43.1 ms | -1.2% | [-2.5%, +0.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 43.0 ms | 43.3 ms | +0.5% | [+0.4%, +0.7%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 17.5 ms | 17.6 ms | +0.7% | [+0.6%, +0.8%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 73.9 ms | 73.6 ms | -0.4% | [-0.7%, -0.2%] | +0.0% | ~ | mesh/tape 0.59x |
| `MeshTape/tape/firstCrossing/float/host` | 45.4 ms | 45.2 ms | -0.3% | [-0.5%, -0.2%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/float/host` | 24.5 ms | 24.0 ms | -2.2% | [-4.0%, -0.3%] | +0.0% | ~ | mesh/tape 0.74x |
| `MeshTape/view/firstHit/float/host` | 77.0 ms | 76.7 ms | -0.4% | [-0.5%, -0.2%] | +0.0% | ~ | mesh/view 0.56x |
| `MeshTape/view/frame/float/host` | 25.1 ms | 25.1 ms | +0.1% | [-0.7%, +0.9%] | +0.0% | ~ | mesh/view 0.70x |
| `MeshTape/mesh/firstHit/double/host` | 48.5 ms | 48.6 ms | +0.3% | [-0.3%, +0.8%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 48.0 ms | 48.3 ms | +0.5% | [+0.2%, +0.7%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 19.9 ms | 19.6 ms | -1.2% | [-2.6%, +0.2%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 81.3 ms | 81.2 ms | -0.1% | [-0.8%, +0.6%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/double/host` | 51.4 ms | 50.9 ms | -1.0% | [-1.5%, -0.5%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/double/host` | 26.1 ms | 26.4 ms | +1.2% | [+0.4%, +1.9%] | +0.0% | ~ | mesh/tape 0.74x |
| `MeshTape/view/firstHit/double/host` | 84.1 ms | 84.0 ms | -0.2% | [-0.4%, +0.0%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/double/host` | 28.7 ms | 28.3 ms | -1.2% | [-2.6%, +0.3%] | +0.0% | ~ | mesh/view 0.69x |
| `Render/csg/frame/float/host` | 13.1 ms | 13.2 ms | +0.5% | [-0.3%, +1.2%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.2 ms | 13.2 ms | +0.2% | [-0.9%, +1.3%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 17.6 ms | 17.7 ms | +0.5% | [+0.4%, +0.6%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.0 ms | 14.0 ms | -0.2% | [-1.1%, +0.8%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.7 ms | 13.8 ms | +0.7% | [+0.4%, +0.9%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.6 ms | 20.1 ms | +2.3% | [-0.0%, +4.6%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-assembled/float/host` | 68.9 ms | 68.8 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-exploded/float/host` | 24.0 ms | 23.9 ms | -0.4% | [-0.7%, -0.1%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-assembled/double/host` | 68.8 ms | 68.8 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-exploded/double/host` | 26.1 ms | 26.3 ms | +1.0% | [+0.6%, +1.4%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/float/host` | 89.5 ms | 86.8 ms | -3.0% | [-5.4%, -0.5%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/float/host` | 146 ms | 146 ms | -0.0% | [-0.1%, +0.0%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/double/host` | 93.7 ms | 93.8 ms | +0.1% | [-0.7%, +1.0%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/double/host` | 157 ms | 157 ms | +0.0% | [-0.7%, +0.8%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 66.4 ms | 66.6 ms | +0.2% | [+0.1%, +0.4%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 69.0 ms | 73.7 ms | +6.8% | [-0.1%, +13.8%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/float/host` | 17.3 ms | 17.6 ms | +1.7% | [+1.1%, +2.4%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/double/host` | 18.4 ms | 18.4 ms | -0.3% | [-0.9%, +0.4%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1146.6 s → 1152.3 s (+0.5%), the largest peak 1688 MB → 1667 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.9 s | 9.7 s | -1.6% | 646 MB | 652 MB | +1.0% | ~ |
| `BVHRefit` | 4.5 s | 4.5 s | +0.2% | 572 MB | 573 MB | +0.3% | ~ |
| `BVHUnion` | 19.8 s | 19.6 s | -0.9% | 984 MB | 988 MB | +0.4% | ~ |
| `BVHUnionMixed` | 8.0 s | 7.9 s | -1.8% | 603 MB | 612 MB | +1.4% | ~ |
| `ClosestPrimitive` | 40.1 s | 38.9 s | -3.1% | 1522 MB | 1528 MB | +0.4% | ~ |
| `ClosestSurface` | 33.3 s | 33.4 s | +0.4% | 1338 MB | 1330 MB | -0.7% | ~ |
| `ConnectedComponents` | 18.4 s | 18.2 s | -1.2% | 969 MB | 979 MB | +1.0% | ~ |
| `Domain` | 21.3 s | 21.2 s | -0.5% | 1113 MB | 1129 MB | +1.4% | ~ |
| `DomainObject` | 19.6 s | 19.3 s | -1.5% | 1012 MB | 1028 MB | +1.5% | ~ |
| `EBGrid` | 15.0 s | 15.0 s | +0.2% | 899 MB | 832 MB | -7.5% | ~ |
| `Fused` | 28.0 s | 27.9 s | -0.6% | 1352 MB | 1340 MB | -0.9% | ~ |
| `LaunchTuning` | 44.4 s | 43.7 s | -1.4% | 1345 MB | 1346 MB | +0.1% | ~ |
| `Mesh` | 16.4 s | 16.1 s | -2.2% | 843 MB | 836 MB | -0.8% | ~ |
| `MeshBuild` | 9.0 s | 8.8 s | -2.0% | 592 MB | 586 MB | -0.9% | ~ |
| `MeshCSG` | 49.7 s | 50.8 s | +2.2% | 1445 MB | 1475 MB | +2.1% | ~ |
| `MeshClosestPoint` | 15.1 s | 14.8 s | -2.4% | 841 MB | 835 MB | -0.8% | ~ |
| `MeshIngest` | 7.5 s | 7.3 s | -3.0% | 592 MB | 588 MB | -0.8% | ~ |
| `MeshReconcile` | 7.2 s | 7.3 s | +0.3% | 594 MB | 590 MB | -0.8% | ~ |
| `MeshTape` | 53.9 s | 56.7 s | +5.3% | 1567 MB | 1599 MB | +2.1% | ~ |
| `PointCloud` | 7.9 s | 7.8 s | -1.3% | 591 MB | 587 MB | -0.7% | ~ |
| `PointCloudBVHBuild` | 4.1 s | 4.0 s | -0.6% | 504 MB | 506 MB | +0.4% | ~ |
| `PointCloudHashGridBuild` | 3.6 s | 3.5 s | -1.9% | 481 MB | 482 MB | +0.4% | ~ |
| `PointCloudWithin` | 5.9 s | 5.8 s | -3.0% | 598 MB | 593 MB | -0.9% | ~ |
| `Profiles` | 4.9 s | 5.0 s | +0.4% | 563 MB | 564 MB | +0.2% | ~ |
| `QueryOrder` | 11.6 s | 11.7 s | +0.1% | 795 MB | 797 MB | +0.2% | ~ |
| `Ray` | 43.6 s | 43.2 s | -0.9% | 1373 MB | 1378 MB | +0.3% | ~ |
| `RayCSG` | 39.7 s | 39.4 s | -0.7% | 1277 MB | 1270 MB | -0.5% | ~ |
| `RayCrossing` | 54.8 s | 54.5 s | -0.7% | 1660 MB | 1657 MB | -0.2% | ~ |
| `RayParticles` | 57.0 s | 57.7 s | +1.3% | 1636 MB | 1629 MB | -0.4% | ~ |
| `RayShell` | 44.4 s | 44.6 s | +0.5% | 1331 MB | 1322 MB | -0.7% | ~ |
| `Regions` | 36.2 s | 35.7 s | -1.5% | 1299 MB | 1285 MB | -1.1% | ~ |
| `Render` | 45.8 s | 48.2 s | +5.3% | 1341 MB | 1374 MB | +2.5% | ~ |
| `RenderExploded` | 41.8 s | 43.2 s | +3.5% | 1320 MB | 1306 MB | -1.1% | ~ |
| `RenderPhysical` | 35.8 s | 37.1 s | +3.4% | 1302 MB | 1283 MB | -1.4% | ~ |
| `RenderSection` | 37.3 s | 38.1 s | +2.2% | 1292 MB | 1276 MB | -1.3% | ~ |
| `RenderSkies` | 36.3 s | 36.6 s | +0.9% | 1301 MB | 1284 MB | -1.3% | ~ |
| `ShapeFamilies` | 9.0 s | 8.9 s | -1.1% | 590 MB | 586 MB | -0.8% | ~ |
| `Shapes` | 9.3 s | 9.1 s | -1.7% | 594 MB | 601 MB | +1.2% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.1 s | +1.7% | 591 MB | 592 MB | +0.2% | ~ |
| `SphereCloudRays` | 34.2 s | 34.1 s | -0.4% | 1305 MB | 1290 MB | -1.1% | ~ |
| `SphereContacts` | 4.6 s | 4.6 s | +1.3% | 557 MB | 558 MB | +0.2% | ~ |
| `SurfaceParts` | 50.7 s | 50.9 s | +0.3% | 1688 MB | 1667 MB | -1.2% | ~ |
| `Tape` | 20.4 s | 20.7 s | +1.7% | 1074 MB | 1088 MB | +1.3% | ~ |
| `TapeBVHUnion` | 18.0 s | 17.9 s | -0.7% | 948 MB | 957 MB | +1.0% | ~ |
| `Weld` | 32.6 s | 32.8 s | +0.7% | 1301 MB | 1287 MB | -1.1% | ~ |
| `WeldedUnion` | 30.8 s | 31.0 s | +0.7% | 1296 MB | 1294 MB | -0.2% | ~ |
| **all, in both** | 1146.6 s | 1152.3 s | +0.5% | 1688 MB | 1667 MB | -1.2% | ~ |


These probes compiled to the same code on both sides and were not run (366 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshBuild (4), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 930d8e26
base-fingerprint: cb1b3e6e430e39ffbdd24df260bf5cb484c4bf01
head: 0fe1689b
head-fingerprint: c1b9ffeef6a4ef0d6ac06253aa27d2241058a524
cases: 52
rounds: 2
reps: 3
date: 2027-01-02
-->

## Device comparison (CUDA): green

**Accepted:** -

`0fe1689b` against `930d8e26` (930d8e2615d79c08213f61de07db04384bdb8cf1), 2027-01-02.

**VERDICT: no regression (0 major, 0 minor across 52 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 52 cases

- base: 930d8e26 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 0fe1689b (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.07 ms | 2.07 ms | -0.1% | [-1.0%, +0.7%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.46 ms | 3.46 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 3.0x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.17 ms | 6.16 ms | -0.1% | [-0.9%, +0.7%] | - | ~ | device 3.8x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.7 ms | 64.0 ms | +0.5% | [-0.4%, +1.4%] | - | ~ | device 3.1x faster than the host (was 3.5x) |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 93.5 ms | 93.7 ms | +0.2% | [-2.4%, +2.9%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 239 ms | 242 ms | +1.2% | [-1.3%, +3.8%] | - | ~ | device 3.5x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 18.2 ms | 18.2 ms | -0.0% | [-0.8%, +0.8%] | - | ~ | device 2.6x faster than the host; tape/fused 3.51x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 20.4 ms | 20.4 ms | -0.1% | [-0.6%, +0.3%] | - | ~ | device 2.9x faster than the host; tape/fused 4.59x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 49.6 ms | 50.1 ms | +1.0% | [-0.0%, +2.0%] | - | ~ | device 5.5x faster than the host (was 5.2x); tape/fused 4.83x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 21.4 ms | 20.4 ms | -4.6% | [-12.3%, +3.9%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 38.6 ms | 38.5 ms | -0.1% | [-1.6%, +1.5%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 40.3 ms | 40.8 ms | +1.2% | [-1.4%, +3.8%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 525 ms | 535 ms | +1.9% | [-2.2%, +6.2%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 832 ms | 845 ms | +1.6% | [-0.6%, +3.9%] | - | ~ | device 0.3x faster than the host (was 0.3x) |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.94 s | 1.95 s | +0.6% | [-3.8%, +5.3%] | - | ~ | device 0.5x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 181 ms | 197 ms | +8.8% | [-0.9%, +19.3%] | - | ~ | device 0.2x faster than the host (was 0.3x); tape/fused 2.72x (was 2.91x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 280 ms | 279 ms | -0.3% | [-3.7%, +3.2%] | - | ~ | device 0.2x faster than the host; tape/fused 3.03x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 492 ms | 499 ms | +1.4% | [-2.4%, +5.4%] | - | ~ | device 0.5x faster than the host; tape/fused 3.91x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.26 ms | 1.27 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 9.1x faster than the host (was 8.8x) |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.26 ms | 1.26 ms | -0.1% | [-0.8%, +0.7%] | - | ~ | device 9.1x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.15 ms | 2.14 ms | -0.4% | [-0.9%, -0.0%] | - | ~ | device 5.5x faster than the host (was 5.3x) |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.54 ms | 3.53 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 5.7x faster than the host (was 5.5x); mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.39 ms | 2.40 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 5.1x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.06 ms | 4.05 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 3.8x faster than the host (was 3.7x); mesh/tape 0.53x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.78 ms | 3.78 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 5.5x faster than the host (was 5.3x); mesh/view 0.33x |
| `MeshTape/view/frame/float/hostdevice` | 5.33 ms | 5.34 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 3.2x faster than the host; mesh/view 0.40x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 27.9 ms | 28.0 ms | +0.5% | [+0.0%, +0.9%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 28.0 ms | 27.9 ms | -0.4% | [-0.6%, -0.2%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.0 ms | 23.9 ms | -0.3% | [-2.1%, +1.5%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.2 ms | 40.2 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.2 ms | 28.3 ms | +0.4% | [+0.1%, +0.6%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.98x |
| `MeshTape/tape/frame/double/hostdevice` | 30.4 ms | 30.6 ms | +0.6% | [-0.6%, +1.7%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.4 ms | 40.2 ms | -0.5% | [-1.2%, +0.3%] | - | ~ | device 0.5x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 33.0 ms | 33.2 ms | +0.6% | [-0.3%, +1.6%] | - | ~ | device 0.5x faster than the host; mesh/view 0.72x |
| `Render/csg/frame/float/hostdevice` | 2.58 ms | 2.59 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.58 ms | 2.57 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.13 ms | 2.12 ms | -0.3% | [-0.6%, -0.1%] | - | ~ | device 5.5x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.74 ms | 5.74 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.73 ms | 5.72 ms | -0.1% | [-0.2%, -0.1%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 23.9 ms | 23.9 ms | +0.1% | [-0.3%, +0.6%] | - | ~ | device 0.5x faster than the host |
| `RenderExploded/assembly/frame-assembled/float/hostdevice` | 13.3 ms | 13.3 ms | -0.3% | [-0.9%, +0.3%] | - | ~ | device 2.9x faster than the host |
| `RenderExploded/assembly/frame-exploded/float/hostdevice` | 12.8 ms | 12.8 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 1.1x faster than the host |
| `RenderExploded/assembly/frame-assembled/double/hostdevice` | 28.0 ms | 27.9 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 1.5x faster than the host |
| `RenderExploded/assembly/frame-exploded/double/hostdevice` | 20.7 ms | 20.7 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 0.8x faster than the host |
| `RenderPhysical/csg/frame-metal/float/hostdevice` | 23.5 ms | 23.7 ms | +0.8% | [+0.5%, +1.0%] | - | ~ | device 2.2x faster than the host |
| `RenderPhysical/csg/frame-clear/float/hostdevice` | 45.2 ms | 45.5 ms | +0.7% | [+0.3%, +1.1%] | - | ~ | device 1.9x faster than the host |
| `RenderPhysical/csg/frame-metal/double/hostdevice` | 53.2 ms | 53.2 ms | +0.0% | [-1.4%, +1.4%] | - | ~ | device 1.1x faster than the host |
| `RenderPhysical/csg/frame-clear/double/hostdevice` | 107 ms | 104 ms | -2.4% | [-3.0%, -1.8%] | - | ~ | device 0.9x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.4 ms | +0.4% | [+0.0%, +0.8%] | - | ~ | device 2.2x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.3 ms | 34.4 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 1.1x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/float/hostdevice` | 3.38 ms | 3.39 ms | +0.2% | [-0.0%, +0.3%] | - | ~ | device 2.9x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/double/hostdevice` | 7.74 ms | 7.75 ms | +0.1% | [-0.5%, +0.7%] | - | ~ | device 1.4x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 8860.9 s → 8884.4 s (+0.3%), the largest peak 7232 MB → 7235 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.2 s | 14.5 s | +2.0% | 674 MB | 674 MB | +0.1% | ~ |
| `BVHRefit` | 7.7 s | 7.7 s | -0.2% | 580 MB | 582 MB | +0.4% | ~ |
| `BVHUnion` | 26.5 s | 26.4 s | -0.4% | 1098 MB | 1099 MB | +0.1% | ~ |
| `BVHUnionMixed` | 11.9 s | 12.0 s | +0.6% | 691 MB | 692 MB | +0.1% | ~ |
| `ClosestPrimitive` | 180.5 s | 181.1 s | +0.3% | 1648 MB | 1648 MB | +0.0% | ~ |
| `ClosestSurface` | 201.7 s | 204.0 s | +1.1% | 1759 MB | 1758 MB | -0.0% | ~ |
| `ConnectedComponents` | 24.6 s | 24.4 s | -0.7% | 1119 MB | 1119 MB | +0.1% | ~ |
| `Domain` | 69.2 s | 69.4 s | +0.2% | 1171 MB | 1172 MB | +0.1% | ~ |
| `DomainObject` | 68.0 s | 68.5 s | +0.7% | 1132 MB | 1133 MB | +0.1% | ~ |
| `EBGrid` | 21.4 s | 21.6 s | +0.9% | 822 MB | 824 MB | +0.2% | ~ |
| `Fused` | 62.8 s | 63.9 s | +1.8% | 1350 MB | 1351 MB | +0.1% | ~ |
| `LaunchTuning` | 611.2 s | 607.8 s | -0.6% | 4167 MB | 4167 MB | -0.0% | ~ |
| `Mesh` | 23.0 s | 23.4 s | +1.8% | 881 MB | 881 MB | +0.0% | ~ |
| `MeshBuild` | 14.3 s | 14.3 s | -0.2% | 633 MB | 634 MB | +0.1% | ~ |
| `MeshCSG` | 476.4 s | 472.6 s | -0.8% | 6504 MB | 6504 MB | +0.0% | ~ |
| `MeshClosestPoint` | 20.4 s | 20.4 s | -0.1% | 832 MB | 832 MB | +0.1% | ~ |
| `MeshIngest` | 11.6 s | 11.8 s | +1.4% | 604 MB | 605 MB | +0.1% | ~ |
| `MeshReconcile` | 11.6 s | 11.3 s | -2.4% | 582 MB | 582 MB | +0.1% | ~ |
| `MeshTape` | 962.8 s | 976.6 s | +1.4% | 7232 MB | 7235 MB | +0.0% | ~ |
| `PointCloud` | 13.8 s | 14.2 s | +2.3% | 636 MB | 636 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 8.3 s | 8.4 s | +0.8% | 580 MB | 583 MB | +0.5% | ~ |
| `PointCloudHashGridBuild` | 7.6 s | 7.5 s | -1.7% | 580 MB | 582 MB | +0.4% | ~ |
| `PointCloudWithin` | 10.9 s | 10.8 s | -0.8% | 580 MB | 583 MB | +0.5% | ~ |
| `Profiles` | 11.9 s | 12.0 s | +0.8% | 580 MB | 582 MB | +0.4% | ~ |
| `QueryOrder` | 17.1 s | 17.4 s | +2.1% | 764 MB | 764 MB | +0.1% | ~ |
| `Ray` | 215.6 s | 214.5 s | -0.5% | 4152 MB | 4152 MB | +0.0% | ~ |
| `RayCSG` | 248.2 s | 248.0 s | -0.1% | 4444 MB | 4445 MB | +0.0% | ~ |
| `RayCrossing` | 507.6 s | 509.5 s | +0.4% | 4390 MB | 4390 MB | -0.0% | ~ |
| `RayParticles` | 874.6 s | 874.1 s | -0.1% | 6035 MB | 6034 MB | -0.0% | ~ |
| `RayShell` | 492.6 s | 490.3 s | -0.5% | 5863 MB | 5863 MB | -0.0% | ~ |
| `Regions` | 428.5 s | 426.4 s | -0.5% | 4626 MB | 4626 MB | -0.0% | ~ |
| `Render` | 306.3 s | 307.8 s | +0.5% | 6070 MB | 6070 MB | +0.0% | ~ |
| `RenderExploded` | 616.3 s | 619.9 s | +0.6% | 6835 MB | 6834 MB | -0.0% | ~ |
| `RenderPhysical` | 279.6 s | 286.2 s | +2.4% | 5860 MB | 5887 MB | +0.5% | ~ |
| `RenderSection` | 358.5 s | 361.8 s | +0.9% | 6758 MB | 6758 MB | -0.0% | ~ |
| `RenderSkies` | 287.7 s | 289.3 s | +0.6% | 6230 MB | 6229 MB | -0.0% | ~ |
| `ShapeFamilies` | 23.8 s | 23.4 s | -1.6% | 642 MB | 643 MB | +0.1% | ~ |
| `Shapes` | 23.6 s | 23.8 s | +0.6% | 655 MB | 656 MB | +0.1% | ~ |
| `SphereCloudBVH` | 10.1 s | 9.9 s | -1.6% | 580 MB | 583 MB | +0.4% | ~ |
| `SphereCloudRays` | 208.4 s | 208.1 s | -0.2% | 4162 MB | 4162 MB | +0.0% | ~ |
| `SphereContacts` | 9.2 s | 9.2 s | +0.1% | 580 MB | 582 MB | +0.4% | ~ |
| `SurfaceParts` | 491.8 s | 491.2 s | -0.1% | 4826 MB | 4826 MB | +0.0% | ~ |
| `Tape` | 76.5 s | 76.1 s | -0.5% | 1164 MB | 1165 MB | +0.1% | ~ |
| `TapeBVHUnion` | 52.6 s | 52.1 s | -1.0% | 1105 MB | 1106 MB | +0.0% | ~ |
| `Weld` | 263.3 s | 266.1 s | +1.1% | 4691 MB | 4691 MB | -0.0% | ~ |
| `WeldedUnion` | 196.5 s | 194.8 s | -0.9% | 4059 MB | 4059 MB | +0.0% | ~ |
| **all, in both** | 8860.9 s | 8884.4 s | +0.3% | 7232 MB | 7235 MB | +0.0% | ~ |

Device kernels: 274 in both, 1 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `RenderPhysical` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float> >, unsigned int const, f…` | 168 → 168 | 14896 → 14960 | 180/188 → 180/188 | ~ |


These probes compiled to the same code on both sides and were not run (444 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshBuild (6), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt cuda -->
