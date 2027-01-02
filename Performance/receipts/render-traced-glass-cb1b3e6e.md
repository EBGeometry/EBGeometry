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
base: e1212935
base-fingerprint: 4021ef1e3f2116e0914e3f439071e223cabdaf85
head: 930d8e26
head-fingerprint: cb1b3e6e430e39ffbdd24df260bf5cb484c4bf01
cases: 46
rounds: 2
reps: 3
date: 2027-01-02
-->

## Host comparison: green

**Accepted:** -

`930d8e26` against `e1212935` (e1212935a7b734261ed00fafe855a5fa1937242d), 2027-01-02.

**VERDICT: no regression (0 major, 0 minor across 46 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 46 cases

- base: e1212935 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 930d8e26 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 25.4 ms | 25.2 ms | -0.5% | [-1.6%, +0.7%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.3 ms | 15.4 ms | +0.9% | [+0.3%, +1.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 317 ms | 318 ms | +0.2% | [+0.0%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 238 ms | 230 ms | -3.3% | [-6.5%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.2 ms | 89.1 ms | -0.2% | [-0.3%, -0.0%] | +0.0% | ~ | tape/fused 3.57x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.8 ms | 80.8 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ | tape/fused 2.85x (was 2.95x) |
| `MeshCSG/union-tape/firstHit/double/host` | 27.7 ms | 27.6 ms | -0.2% | [-0.9%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.9 ms | 17.1 ms | -4.6% | [-9.9%, +1.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 352 ms | 352 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 246 ms | 246 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 95.4 ms | 95.4 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ | tape/fused 3.69x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.7 ms | 86.7 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ | tape/fused 2.84x |
| `MeshTape/mesh/firstHit/float/host` | 43.1 ms | 43.2 ms | +0.1% | [-0.4%, +0.7%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 43.0 ms | 43.2 ms | +0.4% | [+0.4%, +0.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 17.6 ms | 17.5 ms | -0.7% | [-1.1%, -0.4%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 74.2 ms | 73.9 ms | -0.4% | [-0.6%, -0.1%] | +0.0% | ~ | mesh/tape 0.58x |
| `MeshTape/tape/firstCrossing/float/host` | 45.5 ms | 45.3 ms | -0.3% | [-0.6%, +0.0%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/float/host` | 24.1 ms | 24.1 ms | +0.0% | [-0.3%, +0.3%] | +0.0% | ~ | mesh/tape 0.73x |
| `MeshTape/view/firstHit/float/host` | 77.3 ms | 77.2 ms | -0.1% | [-0.5%, +0.2%] | +0.0% | ~ | mesh/view 0.56x |
| `MeshTape/view/frame/float/host` | 25.2 ms | 25.1 ms | -0.6% | [-1.4%, +0.3%] | +0.0% | ~ | mesh/view 0.70x |
| `MeshTape/mesh/firstHit/double/host` | 48.2 ms | 48.4 ms | +0.6% | [+0.4%, +0.7%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 48.4 ms | 48.6 ms | +0.4% | [-0.4%, +1.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 19.7 ms | 19.9 ms | +1.0% | [+0.4%, +1.6%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 80.9 ms | 81.0 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/double/host` | 50.6 ms | 51.1 ms | +1.0% | [+0.7%, +1.3%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/double/host` | 26.2 ms | 26.1 ms | -0.2% | [-1.0%, +0.5%] | +0.0% | ~ | mesh/tape 0.76x |
| `MeshTape/view/firstHit/double/host` | 84.2 ms | 85.0 ms | +0.9% | [+0.3%, +1.5%] | +0.0% | ~ | mesh/view 0.57x |
| `MeshTape/view/frame/double/host` | 28.2 ms | 28.4 ms | +0.6% | [+0.4%, +0.9%] | +0.0% | ~ | mesh/view 0.70x |
| `Render/csg/frame/float/host` | 13.1 ms | 13.1 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.1 ms | 13.0 ms | -0.2% | [-0.3%, -0.0%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 17.8 ms | 17.6 ms | -1.1% | [-2.0%, -0.2%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.0 ms | 14.0 ms | -0.3% | [-0.5%, -0.0%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.8 ms | 13.8 ms | -0.3% | [-0.4%, -0.2%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.7 ms | 19.6 ms | -0.6% | [-1.4%, +0.3%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-assembled/float/host` | 69.2 ms | 69.0 ms | -0.3% | [-1.0%, +0.3%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-exploded/float/host` | 24.0 ms | 23.9 ms | -0.1% | [-0.8%, +0.6%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-assembled/double/host` | 69.1 ms | 69.1 ms | +0.1% | [-0.5%, +0.7%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-exploded/double/host` | 26.2 ms | 26.2 ms | -0.0% | [-0.6%, +0.6%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/float/host` | 86.5 ms | 86.5 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/float/host` | 146 ms | 146 ms | -0.1% | [-1.4%, +1.2%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/double/host` | 93.6 ms | 93.7 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/double/host` | 156 ms | 157 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 66.4 ms | 66.4 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 69.1 ms | 68.7 ms | -0.6% | [-0.8%, -0.4%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/float/host` | 17.3 ms | 17.4 ms | +0.7% | [+0.0%, +1.4%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/double/host` | 18.3 ms | 18.4 ms | +0.4% | [-0.3%, +1.1%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1146.6 s → 1141.6 s (-0.4%), the largest peak 1685 MB → 1686 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 10.0 s | 9.9 s | -0.6% | 647 MB | 646 MB | -0.2% | ~ |
| `BVHRefit` | 4.5 s | 4.5 s | -0.0% | 572 MB | 572 MB | -0.0% | ~ |
| `BVHUnion` | 19.9 s | 20.0 s | +0.2% | 984 MB | 983 MB | -0.2% | ~ |
| `BVHUnionMixed` | 8.0 s | 8.0 s | -0.5% | 604 MB | 604 MB | -0.1% | ~ |
| `ClosestPrimitive` | 39.7 s | 39.8 s | +0.5% | 1522 MB | 1522 MB | -0.0% | ~ |
| `ClosestSurface` | 33.6 s | 33.0 s | -1.8% | 1338 MB | 1338 MB | -0.0% | ~ |
| `ConnectedComponents` | 18.6 s | 18.7 s | +0.3% | 970 MB | 969 MB | -0.1% | ~ |
| `Domain` | 21.6 s | 21.3 s | -1.4% | 1113 MB | 1112 MB | -0.1% | ~ |
| `DomainObject` | 19.3 s | 19.3 s | +0.3% | 1012 MB | 1012 MB | -0.1% | ~ |
| `EBGrid` | 15.4 s | 14.9 s | -3.1% | 898 MB | 897 MB | -0.1% | ~ |
| `Fused` | 28.3 s | 27.6 s | -2.6% | 1352 MB | 1351 MB | -0.1% | ~ |
| `LaunchTuning` | 44.5 s | 44.9 s | +0.8% | 1345 MB | 1345 MB | +0.0% | ~ |
| `Mesh` | 16.4 s | 16.1 s | -1.8% | 843 MB | 842 MB | -0.0% | ~ |
| `MeshBuild` | 9.3 s | 8.9 s | -4.0% | 592 MB | 591 MB | -0.0% | ~ |
| `MeshCSG` | 49.7 s | 49.4 s | -0.6% | 1445 MB | 1445 MB | +0.0% | ~ |
| `MeshClosestPoint` | 15.0 s | 14.6 s | -2.6% | 841 MB | 841 MB | -0.1% | ~ |
| `MeshIngest` | 7.5 s | 7.2 s | -4.0% | 593 MB | 592 MB | -0.1% | ~ |
| `MeshReconcile` | 7.4 s | 7.2 s | -3.7% | 594 MB | 594 MB | -0.1% | ~ |
| `MeshTape` | 54.6 s | 54.0 s | -1.1% | 1568 MB | 1567 MB | -0.1% | ~ |
| `PointCloud` | 7.8 s | 7.7 s | -1.9% | 590 MB | 591 MB | +0.2% | ~ |
| `PointCloudBVHBuild` | 4.2 s | 4.0 s | -2.8% | 504 MB | 504 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 3.6 s | 3.5 s | -2.2% | 480 MB | 480 MB | +0.0% | ~ |
| `PointCloudWithin` | 5.9 s | 5.8 s | -1.1% | 598 MB | 599 MB | +0.2% | ~ |
| `Profiles` | 5.0 s | 4.9 s | -2.2% | 563 MB | 563 MB | -0.0% | ~ |
| `QueryOrder` | 11.7 s | 11.6 s | -0.7% | 796 MB | 796 MB | -0.1% | ~ |
| `Ray` | 42.5 s | 43.1 s | +1.2% | 1374 MB | 1373 MB | -0.0% | ~ |
| `RayCSG` | 39.6 s | 39.6 s | +0.0% | 1277 MB | 1278 MB | +0.1% | ~ |
| `RayCrossing` | 55.2 s | 53.8 s | -2.5% | 1660 MB | 1660 MB | +0.0% | ~ |
| `RayParticles` | 56.7 s | 56.5 s | -0.4% | 1636 MB | 1636 MB | +0.0% | ~ |
| `RayShell` | 44.5 s | 44.3 s | -0.3% | 1331 MB | 1331 MB | +0.0% | ~ |
| `Regions` | 36.0 s | 36.1 s | +0.2% | 1299 MB | 1299 MB | +0.0% | ~ |
| `Render` | 45.8 s | 46.3 s | +1.1% | 1340 MB | 1341 MB | +0.0% | ~ |
| `RenderExploded` | 41.3 s | 42.0 s | +1.7% | 1320 MB | 1319 MB | -0.1% | ~ |
| `RenderPhysical` | 35.5 s | 35.8 s | +1.0% | 1302 MB | 1302 MB | -0.0% | ~ |
| `RenderSection` | 37.7 s | 37.5 s | -0.4% | 1292 MB | 1292 MB | +0.0% | ~ |
| `RenderSkies` | 36.1 s | 35.9 s | -0.5% | 1301 MB | 1300 MB | -0.0% | ~ |
| `ShapeFamilies` | 8.9 s | 9.0 s | +1.7% | 590 MB | 590 MB | -0.0% | ~ |
| `Shapes` | 9.2 s | 9.1 s | -1.1% | 594 MB | 594 MB | -0.1% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.0 s | +0.5% | 591 MB | 591 MB | +0.0% | ~ |
| `SphereCloudRays` | 33.9 s | 34.0 s | +0.1% | 1306 MB | 1306 MB | +0.0% | ~ |
| `SphereContacts` | 4.6 s | 4.6 s | +1.3% | 556 MB | 556 MB | +0.1% | ~ |
| `SurfaceParts` | 50.6 s | 50.3 s | -0.7% | 1685 MB | 1686 MB | +0.0% | ~ |
| `Tape` | 20.3 s | 20.4 s | +0.0% | 1074 MB | 1074 MB | -0.0% | ~ |
| `TapeBVHUnion` | 18.1 s | 18.1 s | -0.0% | 948 MB | 947 MB | -0.1% | ~ |
| `Weld` | 32.8 s | 32.7 s | -0.3% | 1302 MB | 1301 MB | -0.0% | ~ |
| `WeldedUnion` | 31.0 s | 30.8 s | -0.5% | 1297 MB | 1296 MB | -0.1% | ~ |
| **all, in both** | 1146.6 s | 1141.6 s | -0.4% | 1685 MB | 1686 MB | +0.0% | ~ |


These probes compiled to the same code on both sides and were not run (366 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshBuild (4), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: e1212935
base-fingerprint: 4021ef1e3f2116e0914e3f439071e223cabdaf85
head: 930d8e26
head-fingerprint: cb1b3e6e430e39ffbdd24df260bf5cb484c4bf01
cases: 52
rounds: 2
reps: 3
date: 2027-01-02
-->

## Device comparison (CUDA): green

**Accepted:** -

`930d8e26` against `e1212935` (e1212935a7b734261ed00fafe855a5fa1937242d), 2027-01-02.

**VERDICT: no regression (0 major, 0 minor across 52 cases)**

Performance comparison: 0 major, 0 minor, 1 faster, 0 differ, 0 lost, 52 cases

- base: e1212935 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 930d8e26 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.06 ms | 2.07 ms | +0.4% | [-0.6%, +1.5%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.46 ms | 3.48 ms | +0.7% | [+0.5%, +0.9%] | - | ~ | device 3.0x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.14 ms | 6.17 ms | +0.4% | [+0.0%, +0.8%] | - | ~ | device 3.8x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.7 ms | 63.8 ms | +0.1% | [-0.2%, +0.5%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 94.6 ms | 94.8 ms | +0.2% | [-1.5%, +2.0%] | - | ~ | device 2.5x faster than the host (was 2.3x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 235 ms | 241 ms | +2.6% | [-0.2%, +5.6%] | - | ~ | device 3.6x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 18.2 ms | 18.4 ms | +0.8% | [+0.4%, +1.2%] | - | ~ | device 2.6x faster than the host; tape/fused 3.47x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 20.3 ms | 20.4 ms | +0.8% | [+0.1%, +1.6%] | - | ~ | device 2.8x faster than the host; tape/fused 4.64x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 49.5 ms | 49.7 ms | +0.2% | [-0.6%, +1.1%] | - | ~ | device 5.1x faster than the host (was 5.6x); tape/fused 4.85x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 21.6 ms | 21.0 ms | -2.5% | [-10.5%, +6.3%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 38.2 ms | 37.9 ms | -0.8% | [-0.9%, -0.8%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 39.8 ms | 40.6 ms | +1.9% | [+0.7%, +3.2%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 538 ms | 519 ms | -3.6% | [-8.7%, +1.7%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 848 ms | 849 ms | +0.1% | [-2.5%, +2.8%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.97 s | 1.98 s | +0.7% | [-1.6%, +2.8%] | - | ~ | device 0.5x faster than the host (was 0.4x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 184 ms | 176 ms | -4.3% | [-8.5%, -0.1%] | - | faster | device 0.3x faster than the host (was 0.3x); tape/fused 2.94x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 287 ms | 285 ms | -0.5% | [-3.8%, +2.8%] | - | ~ | device 0.2x faster than the host; tape/fused 2.98x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 493 ms | 489 ms | -0.8% | [-6.5%, +5.1%] | - | ~ | device 0.5x faster than the host; tape/fused 4.04x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.26 ms | 1.26 ms | +0.2% | [-0.6%, +1.0%] | - | ~ | device 8.8x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.26 ms | 1.27 ms | +0.7% | [+0.5%, +0.9%] | - | ~ | device 8.8x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.13 ms | 2.13 ms | -0.0% | [-0.6%, +0.5%] | - | ~ | device 5.3x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.53 ms | 3.53 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 5.5x faster than the host; mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.40 ms | 2.39 ms | -0.3% | [-0.6%, -0.0%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.06 ms | 4.06 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 3.7x faster than the host; mesh/tape 0.52x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.78 ms | 3.78 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 5.3x faster than the host; mesh/view 0.33x |
| `MeshTape/view/frame/float/hostdevice` | 5.33 ms | 5.33 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 3.1x faster than the host; mesh/view 0.40x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 28.1 ms | 27.9 ms | -0.6% | [-1.3%, +0.1%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 27.9 ms | 28.0 ms | +0.2% | [-0.0%, +0.5%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 23.8 ms | 23.9 ms | +0.4% | [-0.5%, +1.3%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.4 ms | 40.1 ms | -0.7% | [-1.2%, -0.3%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.2 ms | 28.2 ms | -0.2% | [-0.4%, +0.0%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 30.2 ms | 30.3 ms | +0.2% | [-0.3%, +0.7%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.79x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.2 ms | 40.5 ms | +0.6% | [+0.2%, +1.0%] | - | ~ | device 0.5x faster than the host; mesh/view 0.69x |
| `MeshTape/view/frame/double/hostdevice` | 33.1 ms | 33.2 ms | +0.3% | [-0.4%, +1.0%] | - | ~ | device 0.5x faster than the host; mesh/view 0.72x |
| `Render/csg/frame/float/hostdevice` | 2.59 ms | 2.58 ms | -0.4% | [-0.6%, -0.1%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.58 ms | 2.58 ms | +0.2% | [-0.0%, +0.4%] | - | ~ | device 2.8x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.14 ms | 2.15 ms | +0.1% | [-1.2%, +1.5%] | - | ~ | device 5.3x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.73 ms | 5.73 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.72 ms | 5.73 ms | +0.2% | [+0.1%, +0.4%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 23.8 ms | 23.8 ms | +0.2% | [-0.8%, +1.2%] | - | ~ | device 0.5x faster than the host |
| `RenderExploded/assembly/frame-assembled/float/hostdevice` | 13.3 ms | 13.2 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 2.9x faster than the host |
| `RenderExploded/assembly/frame-exploded/float/hostdevice` | 12.8 ms | 12.7 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 1.1x faster than the host |
| `RenderExploded/assembly/frame-assembled/double/hostdevice` | 28.0 ms | 27.9 ms | -0.4% | [-0.9%, +0.0%] | - | ~ | device 1.5x faster than the host |
| `RenderExploded/assembly/frame-exploded/double/hostdevice` | 20.7 ms | 20.7 ms | +0.2% | [+0.2%, +0.2%] | - | ~ | device 0.8x faster than the host |
| `RenderPhysical/csg/frame-metal/float/hostdevice` | 23.6 ms | 23.6 ms | -0.3% | [-0.6%, +0.1%] | - | ~ | device 2.6x faster than the host (was 2.3x) |
| `RenderPhysical/csg/frame-clear/float/hostdevice` | 45.1 ms | 45.1 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 1.9x faster than the host |
| `RenderPhysical/csg/frame-metal/double/hostdevice` | 52.9 ms | 53.1 ms | +0.3% | [-0.4%, +1.0%] | - | ~ | device 1.1x faster than the host (was 1.1x) |
| `RenderPhysical/csg/frame-clear/double/hostdevice` | 105 ms | 106 ms | +1.4% | [-0.3%, +3.1%] | - | ~ | device 1.1x faster than the host (was 0.9x) |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.3 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 2.5x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.4 ms | 34.4 ms | +0.1% | [-0.3%, +0.4%] | - | ~ | device 1.2x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/float/hostdevice` | 3.39 ms | 3.40 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 2.9x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/double/hostdevice` | 7.74 ms | 7.77 ms | +0.4% | [-0.1%, +0.9%] | - | ~ | device 1.4x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 8858.1 s → 8863.1 s (+0.1%), the largest peak 7235 MB → 7232 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.2 s | 14.1 s | -0.4% | 674 MB | 674 MB | +0.0% | ~ |
| `BVHRefit` | 7.6 s | 7.6 s | -0.5% | 580 MB | 580 MB | +0.0% | ~ |
| `BVHUnion` | 26.6 s | 26.3 s | -1.1% | 1098 MB | 1098 MB | +0.0% | ~ |
| `BVHUnionMixed` | 12.0 s | 11.8 s | -1.3% | 691 MB | 691 MB | +0.0% | ~ |
| `ClosestPrimitive` | 180.1 s | 180.1 s | +0.0% | 1648 MB | 1648 MB | -0.0% | ~ |
| `ClosestSurface` | 202.5 s | 203.4 s | +0.5% | 1759 MB | 1759 MB | -0.0% | ~ |
| `ConnectedComponents` | 24.4 s | 24.6 s | +0.9% | 1119 MB | 1119 MB | -0.0% | ~ |
| `Domain` | 69.7 s | 69.3 s | -0.6% | 1171 MB | 1171 MB | +0.0% | ~ |
| `DomainObject` | 67.9 s | 68.0 s | +0.2% | 1131 MB | 1132 MB | +0.0% | ~ |
| `EBGrid` | 21.5 s | 21.0 s | -2.1% | 823 MB | 823 MB | +0.0% | ~ |
| `Fused` | 63.1 s | 63.0 s | -0.1% | 1350 MB | 1350 MB | +0.0% | ~ |
| `LaunchTuning` | 607.2 s | 608.0 s | +0.1% | 4167 MB | 4167 MB | -0.0% | ~ |
| `Mesh` | 23.1 s | 23.1 s | -0.1% | 881 MB | 881 MB | +0.0% | ~ |
| `MeshBuild` | 14.5 s | 14.4 s | -0.8% | 633 MB | 633 MB | +0.0% | ~ |
| `MeshCSG` | 466.2 s | 472.3 s | +1.3% | 6505 MB | 6504 MB | -0.0% | ~ |
| `MeshClosestPoint` | 20.4 s | 20.5 s | +0.6% | 831 MB | 832 MB | +0.0% | ~ |
| `MeshIngest` | 11.8 s | 11.7 s | -0.8% | 604 MB | 605 MB | +0.0% | ~ |
| `MeshReconcile` | 11.3 s | 11.5 s | +1.5% | 582 MB | 582 MB | +0.0% | ~ |
| `MeshTape` | 972.2 s | 974.2 s | +0.2% | 7235 MB | 7232 MB | -0.0% | ~ |
| `PointCloud` | 13.7 s | 14.1 s | +3.0% | 636 MB | 636 MB | -0.0% | ~ |
| `PointCloudBVHBuild` | 8.4 s | 8.5 s | +1.2% | 580 MB | 580 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 7.6 s | 7.5 s | -1.1% | 580 MB | 580 MB | +0.0% | ~ |
| `PointCloudWithin` | 10.8 s | 10.6 s | -1.9% | 580 MB | 580 MB | +0.0% | ~ |
| `Profiles` | 11.9 s | 11.7 s | -1.3% | 580 MB | 580 MB | +0.1% | ~ |
| `QueryOrder` | 17.1 s | 17.4 s | +1.5% | 764 MB | 763 MB | -0.1% | ~ |
| `Ray` | 216.1 s | 216.3 s | +0.1% | 4152 MB | 4152 MB | +0.0% | ~ |
| `RayCSG` | 247.0 s | 245.5 s | -0.6% | 4444 MB | 4444 MB | +0.0% | ~ |
| `RayCrossing` | 508.6 s | 509.0 s | +0.1% | 4390 MB | 4390 MB | -0.0% | ~ |
| `RayParticles` | 875.4 s | 876.6 s | +0.1% | 6035 MB | 6034 MB | -0.0% | ~ |
| `RayShell` | 492.3 s | 492.9 s | +0.1% | 5863 MB | 5863 MB | +0.0% | ~ |
| `Regions` | 426.7 s | 425.4 s | -0.3% | 4626 MB | 4626 MB | -0.0% | ~ |
| `Render` | 308.5 s | 303.7 s | -1.6% | 6070 MB | 6070 MB | +0.0% | ~ |
| `RenderExploded` | 616.4 s | 618.3 s | +0.3% | 6836 MB | 6835 MB | -0.0% | ~ |
| `RenderPhysical` | 279.4 s | 279.3 s | -0.0% | 5854 MB | 5860 MB | +0.1% | ~ |
| `RenderSection` | 362.1 s | 360.5 s | -0.4% | 6758 MB | 6758 MB | -0.0% | ~ |
| `RenderSkies` | 290.0 s | 290.8 s | +0.2% | 6230 MB | 6229 MB | -0.0% | ~ |
| `ShapeFamilies` | 23.5 s | 23.3 s | -0.6% | 642 MB | 642 MB | +0.0% | ~ |
| `Shapes` | 23.4 s | 23.9 s | +2.1% | 655 MB | 656 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.9 s | 9.7 s | -2.2% | 580 MB | 580 MB | +0.0% | ~ |
| `SphereCloudRays` | 206.7 s | 207.5 s | +0.4% | 4162 MB | 4161 MB | -0.0% | ~ |
| `SphereContacts` | 9.2 s | 9.1 s | -1.1% | 580 MB | 580 MB | +0.0% | ~ |
| `SurfaceParts` | 489.1 s | 490.3 s | +0.2% | 4826 MB | 4826 MB | +0.0% | ~ |
| `Tape` | 76.4 s | 75.7 s | -0.9% | 1164 MB | 1164 MB | +0.0% | ~ |
| `TapeBVHUnion` | 52.8 s | 52.5 s | -0.6% | 1105 MB | 1105 MB | -0.0% | ~ |
| `Weld` | 264.1 s | 263.9 s | -0.1% | 4691 MB | 4691 MB | -0.0% | ~ |
| `WeldedUnion` | 194.9 s | 194.5 s | -0.2% | 4059 MB | 4059 MB | +0.0% | ~ |
| **all, in both** | 8858.1 s | 8863.1 s | +0.1% | 7235 MB | 7232 MB | -0.0% | ~ |

Device kernels: 274 in both, 2 changed (2 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `RenderPhysical` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double> >, unsigned int const,…` | 168 → 168 | 21296 → 21360 | 240/272 → 248/300 | **spills** |
| `RenderPhysical` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float> >, unsigned int const, f…` | 168 → 168 | 14896 → 14896 | 172/160 → 180/188 | **spills** |


Flagged after 2 rounds, and judged on 10 (1 cases): MeshCSG/smooth-tape/frame/double/hostdevice

These probes compiled to the same code on both sides and were not run (444 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshBuild (6), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt cuda -->
