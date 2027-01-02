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
base: 0fe1689b
base-fingerprint: c1b9ffeef6a4ef0d6ac06253aa27d2241058a524
head: 79d42f11
head-fingerprint: 7cd07e411a90f7ef6e6712379bd3da84240f1fc5
cases: 46
rounds: 2
reps: 3
date: 2027-01-01
-->

## Host comparison: green

**Accepted:** -

`79d42f11` against `0fe1689b` (0fe1689b6aa9655ce298c0d455abe48c5903c82f), 2027-01-01.

**VERDICT: no regression (0 major, 0 minor across 46 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 46 cases

- base: 0fe1689b (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 79d42f11 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 25.3 ms | 25.2 ms | -0.3% | [-0.4%, -0.1%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.3 ms | 15.4 ms | +1.0% | [+0.5%, +1.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 317 ms | 318 ms | +0.3% | [+0.3%, +0.4%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 230 ms | 231 ms | +0.3% | [+0.2%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.5 ms | 89.6 ms | +0.1% | [-0.3%, +0.6%] | +0.0% | ~ | tape/fused 3.55x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.9 ms | 81.2 ms | +0.3% | [-0.3%, +1.0%] | +0.0% | ~ | tape/fused 2.84x |
| `MeshCSG/union-tape/firstHit/double/host` | 27.6 ms | 28.2 ms | +2.5% | [-0.2%, +5.3%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 16.9 ms | 16.9 ms | -0.2% | [-0.8%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 351 ms | 352 ms | +0.4% | [+0.1%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 246 ms | 245 ms | -0.3% | [-0.4%, -0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 96.0 ms | 95.9 ms | -0.1% | [-1.3%, +1.2%] | +0.0% | ~ | tape/fused 3.67x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.5 ms | 86.4 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ | tape/fused 2.84x |
| `MeshTape/mesh/firstHit/float/host` | 43.0 ms | 43.2 ms | +0.5% | [-0.2%, +1.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 43.1 ms | 43.1 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 17.7 ms | 17.6 ms | -0.6% | [-1.1%, -0.0%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 73.7 ms | 73.6 ms | -0.2% | [-0.6%, +0.3%] | +0.0% | ~ | mesh/tape 0.59x |
| `MeshTape/tape/firstCrossing/float/host` | 45.2 ms | 45.3 ms | +0.2% | [+0.0%, +0.4%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/float/host` | 24.1 ms | 24.6 ms | +1.9% | [-0.7%, +4.6%] | +0.0% | ~ | mesh/tape 0.71x |
| `MeshTape/view/firstHit/float/host` | 77.2 ms | 76.7 ms | -0.6% | [-0.8%, -0.4%] | +0.0% | ~ | mesh/view 0.56x |
| `MeshTape/view/frame/float/host` | 25.3 ms | 25.2 ms | -0.4% | [-2.5%, +1.8%] | +0.0% | ~ | mesh/view 0.70x |
| `MeshTape/mesh/firstHit/double/host` | 48.6 ms | 48.8 ms | +0.4% | [-0.8%, +1.7%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 48.4 ms | 48.7 ms | +0.6% | [+0.0%, +1.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 19.7 ms | 19.8 ms | +0.4% | [-0.9%, +1.7%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 80.9 ms | 81.9 ms | +1.3% | [+0.3%, +2.2%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/double/host` | 50.9 ms | 50.8 ms | -0.2% | [-0.9%, +0.5%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/double/host` | 26.2 ms | 26.4 ms | +0.7% | [-0.1%, +1.4%] | +0.0% | ~ | mesh/tape 0.75x |
| `MeshTape/view/firstHit/double/host` | 83.7 ms | 84.0 ms | +0.3% | [-0.2%, +0.7%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/double/host` | 28.3 ms | 28.6 ms | +1.0% | [+0.8%, +1.3%] | +0.0% | ~ | mesh/view 0.69x |
| `Render/csg/frame/float/host` | 13.2 ms | 13.0 ms | -0.9% | [-1.0%, -0.8%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.1 ms | 13.1 ms | -0.7% | [-1.9%, +0.6%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 17.6 ms | 18.5 ms | +5.0% | [-0.2%, +10.3%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.5 ms | 14.0 ms | -3.6% | [-8.2%, +1.3%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.7 ms | 13.8 ms | +0.6% | [-1.0%, +2.2%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.7 ms | 20.0 ms | +1.8% | [+0.2%, +3.4%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-assembled/float/host` | 68.9 ms | 71.0 ms | +3.1% | [-0.1%, +6.4%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-exploded/float/host` | 29.4 ms | 24.1 ms | -18.0% | [-31.4%, +1.7%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-assembled/double/host` | 68.8 ms | 68.8 ms | -0.1% | [-0.1%, -0.0%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-exploded/double/host` | 26.5 ms | 26.8 ms | +1.1% | [-1.1%, +3.5%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/float/host` | 86.6 ms | 87.0 ms | +0.4% | [+0.3%, +0.5%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/float/host` | 146 ms | 147 ms | +0.9% | [+0.5%, +1.3%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/double/host` | 93.1 ms | 93.5 ms | +0.5% | [+0.3%, +0.7%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/double/host` | 156 ms | 158 ms | +1.3% | [+0.7%, +2.0%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 66.6 ms | 66.7 ms | +0.2% | [-0.0%, +0.3%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 68.9 ms | 68.8 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/float/host` | 17.5 ms | 17.5 ms | -0.4% | [-0.7%, -0.1%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/double/host` | 18.5 ms | 18.7 ms | +1.4% | [+1.3%, +1.5%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1152.7 s → 1153.5 s (+0.1%), the largest peak 1667 MB → 1667 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.8 s | 9.9 s | +0.4% | 652 MB | 652 MB | +0.0% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | -0.2% | 573 MB | 573 MB | +0.1% | ~ |
| `BVHUnion` | 19.9 s | 20.1 s | +0.8% | 988 MB | 988 MB | +0.0% | ~ |
| `BVHUnionMixed` | 7.9 s | 7.9 s | +0.9% | 612 MB | 612 MB | +0.0% | ~ |
| `ClosestPrimitive` | 40.0 s | 39.1 s | -2.2% | 1527 MB | 1527 MB | +0.0% | ~ |
| `ClosestSurface` | 33.0 s | 33.2 s | +0.4% | 1329 MB | 1330 MB | +0.1% | ~ |
| `ConnectedComponents` | 18.4 s | 18.5 s | +0.6% | 979 MB | 979 MB | +0.0% | ~ |
| `Domain` | 21.3 s | 21.1 s | -1.0% | 1128 MB | 1129 MB | +0.0% | ~ |
| `DomainObject` | 19.1 s | 19.0 s | -0.6% | 1027 MB | 1027 MB | +0.0% | ~ |
| `EBGrid` | 15.0 s | 14.8 s | -1.6% | 832 MB | 832 MB | +0.0% | ~ |
| `Fused` | 27.9 s | 27.5 s | -1.5% | 1339 MB | 1339 MB | -0.0% | ~ |
| `LaunchTuning` | 44.1 s | 43.7 s | -0.9% | 1346 MB | 1346 MB | +0.0% | ~ |
| `Mesh` | 16.4 s | 16.5 s | +0.4% | 836 MB | 836 MB | +0.1% | ~ |
| `MeshBuild` | 9.2 s | 9.0 s | -1.8% | 586 MB | 587 MB | +0.1% | ~ |
| `MeshCSG` | 50.9 s | 50.5 s | -0.7% | 1476 MB | 1478 MB | +0.2% | ~ |
| `MeshClosestPoint` | 15.0 s | 14.4 s | -3.4% | 835 MB | 835 MB | +0.0% | ~ |
| `MeshIngest` | 7.4 s | 7.4 s | -1.0% | 588 MB | 588 MB | +0.1% | ~ |
| `MeshReconcile` | 7.1 s | 7.2 s | +0.2% | 589 MB | 589 MB | +0.0% | ~ |
| `MeshTape` | 56.8 s | 57.8 s | +1.8% | 1599 MB | 1603 MB | +0.2% | ~ |
| `PointCloud` | 7.7 s | 7.7 s | -0.2% | 586 MB | 587 MB | +0.2% | ~ |
| `PointCloudBVHBuild` | 4.1 s | 4.0 s | -3.4% | 506 MB | 506 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 3.6 s | 3.4 s | -4.4% | 482 MB | 482 MB | +0.0% | ~ |
| `PointCloudWithin` | 5.8 s | 5.8 s | -1.3% | 593 MB | 594 MB | +0.0% | ~ |
| `Profiles` | 5.0 s | 4.9 s | -2.7% | 564 MB | 564 MB | +0.0% | ~ |
| `QueryOrder` | 11.8 s | 11.6 s | -1.9% | 797 MB | 797 MB | +0.0% | ~ |
| `Ray` | 42.6 s | 42.6 s | +0.1% | 1378 MB | 1378 MB | +0.0% | ~ |
| `RayCSG` | 39.6 s | 39.6 s | +0.1% | 1270 MB | 1270 MB | +0.0% | ~ |
| `RayCrossing` | 54.1 s | 54.5 s | +0.7% | 1657 MB | 1657 MB | -0.0% | ~ |
| `RayParticles` | 57.2 s | 57.7 s | +1.0% | 1629 MB | 1630 MB | +0.0% | ~ |
| `RayShell` | 44.4 s | 44.4 s | +0.0% | 1321 MB | 1322 MB | +0.1% | ~ |
| `Regions` | 35.7 s | 36.3 s | +1.7% | 1285 MB | 1285 MB | +0.0% | ~ |
| `Render` | 48.0 s | 48.4 s | +0.7% | 1374 MB | 1379 MB | +0.4% | ~ |
| `RenderExploded` | 43.3 s | 43.6 s | +0.8% | 1306 MB | 1305 MB | -0.0% | ~ |
| `RenderPhysical` | 37.3 s | 37.0 s | -0.7% | 1284 MB | 1284 MB | +0.0% | ~ |
| `RenderSection` | 37.8 s | 38.8 s | +2.8% | 1275 MB | 1275 MB | -0.0% | ~ |
| `RenderSkies` | 36.6 s | 36.6 s | +0.1% | 1284 MB | 1284 MB | +0.0% | ~ |
| `ShapeFamilies` | 8.9 s | 8.9 s | +0.4% | 586 MB | 586 MB | -0.1% | ~ |
| `Shapes` | 8.9 s | 9.1 s | +1.6% | 600 MB | 600 MB | +0.0% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.1 s | +2.7% | 592 MB | 592 MB | +0.0% | ~ |
| `SphereCloudRays` | 34.2 s | 34.2 s | -0.2% | 1290 MB | 1291 MB | +0.0% | ~ |
| `SphereContacts` | 4.6 s | 4.6 s | -0.5% | 558 MB | 558 MB | +0.1% | ~ |
| `SurfaceParts` | 50.8 s | 50.9 s | +0.1% | 1667 MB | 1667 MB | +0.0% | ~ |
| `Tape` | 20.5 s | 20.5 s | +0.3% | 1088 MB | 1088 MB | +0.0% | ~ |
| `TapeBVHUnion` | 18.1 s | 18.1 s | -0.0% | 956 MB | 957 MB | +0.1% | ~ |
| `Weld` | 33.0 s | 32.7 s | -0.7% | 1286 MB | 1287 MB | +0.1% | ~ |
| `WeldedUnion` | 30.7 s | 30.7 s | +0.1% | 1294 MB | 1294 MB | +0.0% | ~ |
| **all, in both** | 1152.7 s | 1153.5 s | +0.1% | 1667 MB | 1667 MB | +0.0% | ~ |


These probes compiled to the same code on both sides and were not run (366 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshBuild (4), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 0fe1689b
base-fingerprint: c1b9ffeef6a4ef0d6ac06253aa27d2241058a524
head: 79d42f11
head-fingerprint: 7cd07e411a90f7ef6e6712379bd3da84240f1fc5
cases: 52
rounds: 2
reps: 3
date: 2027-01-01
-->

## Device comparison (CUDA): green

**Accepted:** -

`79d42f11` against `0fe1689b` (0fe1689b6aa9655ce298c0d455abe48c5903c82f), 2027-01-01.

**VERDICT: no regression (0 major, 0 minor across 52 cases)**

Performance comparison: 0 major, 0 minor, 1 faster, 0 differ, 0 lost, 52 cases

- base: 0fe1689b (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 79d42f11 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.06 ms | 2.07 ms | +0.4% | [-0.4%, +1.3%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.47 ms | 3.48 ms | +0.5% | [+0.4%, +0.5%] | - | ~ | device 3.0x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.16 ms | 6.16 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 3.8x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.6 ms | 63.3 ms | -0.5% | [-1.8%, +0.8%] | - | ~ | device 3.2x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 93.4 ms | 93.9 ms | +0.6% | [-2.8%, +4.1%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 238 ms | 237 ms | -0.1% | [-1.1%, +1.0%] | - | ~ | device 3.3x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 18.3 ms | 18.3 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 2.6x faster than the host; tape/fused 3.46x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 20.3 ms | 20.4 ms | +0.0% | [-1.2%, +1.3%] | - | ~ | device 2.8x faster than the host; tape/fused 4.61x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 49.3 ms | 49.7 ms | +0.8% | [+0.5%, +1.2%] | - | ~ | device 5.2x faster than the host; tape/fused 4.78x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 20.6 ms | 20.9 ms | +1.4% | [-2.0%, +7.8%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 38.1 ms | 37.8 ms | -0.8% | [-3.6%, +2.1%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 39.7 ms | 40.6 ms | +2.3% | [-0.1%, +4.7%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 546 ms | 543 ms | -0.5% | [-6.0%, +5.1%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 844 ms | 838 ms | -0.7% | [-3.5%, +2.3%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.92 s | 1.95 s | +1.7% | [+1.1%, +2.2%] | - | ~ | device 0.5x faster than the host (was 0.5x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 178 ms | 185 ms | +3.6% | [-1.3%, +8.8%] | - | ~ | device 0.3x faster than the host (was 0.3x); tape/fused 2.94x (was 3.06x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 283 ms | 283 ms | +0.0% | [-5.0%, +5.1%] | - | ~ | device 0.2x faster than the host; tape/fused 2.96x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 505 ms | 500 ms | -1.1% | [-4.2%, +4.2%] | - | ~ | device 0.5x faster than the host; tape/fused 3.90x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.27 ms | 1.26 ms | -0.3% | [-0.8%, +0.2%] | - | ~ | device 9.0x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.26 ms | 1.27 ms | +0.4% | [-0.1%, +0.8%] | - | ~ | device 9.0x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.14 ms | 2.14 ms | +0.1% | [-0.2%, +0.3%] | - | ~ | device 5.4x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.53 ms | 3.53 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 5.7x faster than the host; mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.39 ms | 2.40 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 5.1x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.05 ms | 4.07 ms | +0.5% | [+0.2%, +0.7%] | - | ~ | device 3.8x faster than the host; mesh/tape 0.53x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.78 ms | 3.78 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 5.5x faster than the host; mesh/view 0.33x |
| `MeshTape/view/frame/float/hostdevice` | 5.34 ms | 5.33 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 3.2x faster than the host; mesh/view 0.40x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 27.9 ms | 28.0 ms | +0.3% | [+0.0%, +0.5%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 28.0 ms | 28.1 ms | +0.6% | [+0.2%, +1.0%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 23.9 ms | 23.9 ms | +0.2% | [-0.9%, +1.2%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.1 ms | 40.2 ms | +0.3% | [-0.2%, +0.8%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.3 ms | 28.3 ms | +0.0% | [-0.5%, +0.6%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 30.3 ms | 30.5 ms | +0.7% | [+0.3%, +1.1%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.2 ms | 40.2 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 0.5x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 33.2 ms | 33.1 ms | -0.2% | [-1.0%, +0.6%] | - | ~ | device 0.5x faster than the host; mesh/view 0.72x |
| `Render/csg/frame/float/hostdevice` | 2.59 ms | 2.59 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.58 ms | 2.57 ms | -0.3% | [-0.6%, +0.0%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.13 ms | 2.15 ms | +1.0% | [+0.7%, +1.3%] | - | ~ | device 5.4x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.73 ms | 5.74 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.73 ms | 5.74 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 23.8 ms | 24.0 ms | +0.8% | [-0.2%, +1.8%] | - | ~ | device 0.5x faster than the host |
| `RenderExploded/assembly/frame-assembled/float/hostdevice` | 13.3 ms | 13.3 ms | +0.2% | [-0.2%, +0.5%] | - | ~ | device 2.9x faster than the host |
| `RenderExploded/assembly/frame-exploded/float/hostdevice` | 12.7 ms | 12.7 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 1.1x faster than the host |
| `RenderExploded/assembly/frame-assembled/double/hostdevice` | 28.0 ms | 27.9 ms | -0.4% | [-1.2%, +0.3%] | - | ~ | device 1.5x faster than the host (was 1.8x) |
| `RenderExploded/assembly/frame-exploded/double/hostdevice` | 20.7 ms | 20.7 ms | +0.3% | [-0.1%, +0.6%] | - | ~ | device 0.8x faster than the host |
| `RenderPhysical/csg/frame-metal/float/hostdevice` | 23.8 ms | 23.8 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 2.2x faster than the host |
| `RenderPhysical/csg/frame-clear/float/hostdevice` | 45.4 ms | 45.6 ms | +0.5% | [+0.4%, +0.7%] | - | ~ | device 1.9x faster than the host |
| `RenderPhysical/csg/frame-metal/double/hostdevice` | 52.5 ms | 53.1 ms | +1.2% | [+1.0%, +1.4%] | - | ~ | device 1.1x faster than the host |
| `RenderPhysical/csg/frame-clear/double/hostdevice` | 107 ms | 104 ms | -3.3% | [-4.0%, -2.7%] | - | faster | device 1.0x faster than the host (was 1.2x) |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.4 ms | 16.3 ms | -0.5% | [-0.9%, -0.1%] | - | ~ | device 2.3x faster than the host (was 2.2x) |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.2 ms | 34.3 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 1.1x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/float/hostdevice` | 3.39 ms | 3.39 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 2.9x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/double/hostdevice` | 7.71 ms | 7.74 ms | +0.4% | [-0.0%, +0.9%] | - | ~ | device 1.4x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 8868.4 s → 8884.9 s (+0.2%), the largest peak 7232 MB → 7234 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.3 s | 14.3 s | +0.1% | 674 MB | 674 MB | +0.0% | ~ |
| `BVHRefit` | 7.8 s | 7.6 s | -1.7% | 582 MB | 582 MB | +0.0% | ~ |
| `BVHUnion` | 26.3 s | 26.5 s | +1.0% | 1099 MB | 1099 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.8 s | 12.0 s | +0.9% | 692 MB | 692 MB | +0.1% | ~ |
| `ClosestPrimitive` | 179.6 s | 181.6 s | +1.1% | 1648 MB | 1648 MB | +0.0% | ~ |
| `ClosestSurface` | 202.9 s | 201.9 s | -0.5% | 1759 MB | 1758 MB | -0.0% | ~ |
| `ConnectedComponents` | 24.9 s | 24.5 s | -1.3% | 1119 MB | 1119 MB | -0.0% | ~ |
| `Domain` | 68.9 s | 70.0 s | +1.6% | 1172 MB | 1172 MB | +0.0% | ~ |
| `DomainObject` | 67.4 s | 68.1 s | +1.1% | 1132 MB | 1132 MB | +0.0% | ~ |
| `EBGrid` | 21.2 s | 21.7 s | +2.1% | 824 MB | 824 MB | +0.0% | ~ |
| `Fused` | 63.1 s | 63.5 s | +0.7% | 1350 MB | 1351 MB | +0.0% | ~ |
| `LaunchTuning` | 612.9 s | 613.6 s | +0.1% | 4167 MB | 4167 MB | -0.0% | ~ |
| `Mesh` | 23.1 s | 23.1 s | +0.0% | 881 MB | 881 MB | +0.0% | ~ |
| `MeshBuild` | 14.3 s | 14.1 s | -1.5% | 634 MB | 634 MB | +0.0% | ~ |
| `MeshCSG` | 473.3 s | 473.8 s | +0.1% | 6504 MB | 6500 MB | -0.1% | ~ |
| `MeshClosestPoint` | 20.4 s | 20.2 s | -0.8% | 832 MB | 832 MB | +0.0% | ~ |
| `MeshIngest` | 11.5 s | 11.8 s | +2.6% | 605 MB | 605 MB | +0.0% | ~ |
| `MeshReconcile` | 11.6 s | 11.4 s | -1.9% | 582 MB | 583 MB | +0.1% | ~ |
| `MeshTape` | 967.3 s | 975.5 s | +0.8% | 7232 MB | 7234 MB | +0.0% | ~ |
| `PointCloud` | 14.0 s | 14.0 s | +0.1% | 636 MB | 636 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 8.3 s | 8.4 s | +0.6% | 582 MB | 583 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 7.5 s | 7.7 s | +1.7% | 582 MB | 583 MB | +0.0% | ~ |
| `PointCloudWithin` | 10.6 s | 10.9 s | +2.2% | 583 MB | 583 MB | +0.0% | ~ |
| `Profiles` | 12.0 s | 11.7 s | -2.8% | 583 MB | 583 MB | +0.0% | ~ |
| `QueryOrder` | 17.2 s | 17.3 s | +0.3% | 764 MB | 764 MB | +0.0% | ~ |
| `Ray` | 215.6 s | 214.6 s | -0.5% | 4152 MB | 4152 MB | +0.0% | ~ |
| `RayCSG` | 248.4 s | 246.7 s | -0.7% | 4445 MB | 4444 MB | -0.0% | ~ |
| `RayCrossing` | 507.8 s | 507.2 s | -0.1% | 4390 MB | 4390 MB | +0.0% | ~ |
| `RayParticles` | 874.9 s | 878.3 s | +0.4% | 6034 MB | 6034 MB | +0.0% | ~ |
| `RayShell` | 493.6 s | 494.0 s | +0.1% | 5863 MB | 5863 MB | +0.0% | ~ |
| `Regions` | 427.0 s | 426.5 s | -0.1% | 4626 MB | 4626 MB | +0.0% | ~ |
| `Render` | 310.7 s | 308.3 s | -0.8% | 6069 MB | 6076 MB | +0.1% | ~ |
| `RenderExploded` | 616.7 s | 611.5 s | -0.8% | 6834 MB | 6827 MB | -0.1% | ~ |
| `RenderPhysical` | 284.6 s | 286.0 s | +0.5% | 5888 MB | 6113 MB | +3.8% | ~ |
| `RenderSection` | 359.9 s | 362.1 s | +0.6% | 6753 MB | 6752 MB | -0.0% | ~ |
| `RenderSkies` | 287.7 s | 290.3 s | +0.9% | 6229 MB | 6225 MB | -0.1% | ~ |
| `ShapeFamilies` | 22.9 s | 23.8 s | +4.3% | 642 MB | 643 MB | +0.0% | ~ |
| `Shapes` | 23.5 s | 23.9 s | +1.9% | 656 MB | 656 MB | +0.0% | ~ |
| `SphereCloudBVH` | 10.0 s | 9.9 s | -0.9% | 583 MB | 583 MB | +0.0% | ~ |
| `SphereCloudRays` | 207.9 s | 208.2 s | +0.1% | 4162 MB | 4162 MB | +0.0% | ~ |
| `SphereContacts` | 9.2 s | 9.2 s | -0.0% | 582 MB | 582 MB | +0.0% | ~ |
| `SurfaceParts` | 489.9 s | 491.1 s | +0.2% | 4826 MB | 4826 MB | +0.0% | ~ |
| `Tape` | 75.7 s | 76.3 s | +0.8% | 1164 MB | 1165 MB | +0.1% | ~ |
| `TapeBVHUnion` | 51.9 s | 52.4 s | +1.1% | 1105 MB | 1106 MB | +0.1% | ~ |
| `Weld` | 263.6 s | 264.4 s | +0.3% | 4690 MB | 4691 MB | +0.0% | ~ |
| `WeldedUnion` | 194.7 s | 195.0 s | +0.2% | 4059 MB | 4058 MB | -0.0% | ~ |
| **all, in both** | 8868.4 s | 8884.9 s | +0.2% | 7232 MB | 7234 MB | +0.0% | ~ |

Device kernels: 274 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.


Flagged after 2 rounds, and judged on 10 (2 cases): MeshCSG/union-tape/firstHit-morton/double/hostdevice, MeshCSG/smooth-fused/frame/double/hostdevice

These probes compiled to the same code on both sides and were not run (444 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshBuild (6), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt cuda -->
