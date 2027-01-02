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
base: 890749a8
base-fingerprint: e913e9f9fe54f177d7350020671a2b6dba39f807
head: c3e6707c
head-fingerprint: 84999527d3908a9975ef20f7d7bd78c6e6dbe5cd
cases: 46
rounds: 2
reps: 3
date: 2027-01-02
-->

## Host comparison: green

**Accepted:** -

`c3e6707c` against `890749a8` (890749a828c981ef33924b7649b7e8a5797eb1c5), 2027-01-02.

**VERDICT: no regression (0 major, 0 minor across 46 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 46 cases

- base: 890749a8 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: c3e6707c (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 25.4 ms | 25.3 ms | -0.4% | [-0.8%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.3 ms | 15.3 ms | -0.3% | [-0.7%, -0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 317 ms | 316 ms | -0.5% | [-0.5%, -0.4%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 230 ms | 230 ms | -0.1% | [-0.1%, +0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.4 ms | 89.4 ms | -0.0% | [-0.3%, +0.2%] | +0.0% | ~ | tape/fused 3.53x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.4 ms | 80.5 ms | +0.2% | [+0.1%, +0.2%] | +0.0% | ~ | tape/fused 2.86x |
| `MeshCSG/union-tape/firstHit/double/host` | 27.8 ms | 27.8 ms | +0.2% | [-0.3%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.7 ms | 16.9 ms | -4.1% | [-8.1%, +0.4%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 352 ms | 354 ms | +0.5% | [+0.1%, +0.9%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 246 ms | 250 ms | +1.8% | [-0.1%, +3.7%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 95.8 ms | 96.3 ms | +0.5% | [-0.4%, +1.3%] | +0.0% | ~ | tape/fused 3.68x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.4 ms | 86.8 ms | +0.5% | [+0.2%, +0.7%] | +0.0% | ~ | tape/fused 2.88x |
| `MeshTape/mesh/firstHit/float/host` | 43.1 ms | 43.0 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 43.3 ms | 43.2 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 17.9 ms | 18.0 ms | +0.6% | [-0.9%, +2.1%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 74.5 ms | 74.7 ms | +0.2% | [-0.6%, +1.0%] | +0.0% | ~ | mesh/tape 0.58x |
| `MeshTape/tape/firstCrossing/float/host` | 45.7 ms | 45.4 ms | -0.6% | [-1.1%, -0.2%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/float/host` | 24.2 ms | 24.1 ms | -0.2% | [-1.4%, +0.9%] | +0.0% | ~ | mesh/tape 0.75x |
| `MeshTape/view/firstHit/float/host` | 77.2 ms | 77.5 ms | +0.3% | [-0.7%, +1.3%] | +0.0% | ~ | mesh/view 0.55x |
| `MeshTape/view/frame/float/host` | 25.2 ms | 25.2 ms | +0.3% | [-0.1%, +0.7%] | +0.0% | ~ | mesh/view 0.71x |
| `MeshTape/mesh/firstHit/double/host` | 47.8 ms | 48.1 ms | +0.6% | [-0.4%, +1.7%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 47.5 ms | 47.5 ms | +0.1% | [+0.0%, +0.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 19.5 ms | 19.6 ms | +0.9% | [+0.1%, +1.8%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 80.3 ms | 80.3 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/double/host` | 49.8 ms | 50.1 ms | +0.6% | [+0.6%, +0.6%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/double/host` | 26.5 ms | 26.0 ms | -1.9% | [-2.9%, -0.9%] | +0.0% | ~ | mesh/tape 0.76x |
| `MeshTape/view/firstHit/double/host` | 83.5 ms | 84.1 ms | +0.7% | [-0.3%, +1.7%] | +0.0% | ~ | mesh/view 0.57x |
| `MeshTape/view/frame/double/host` | 28.5 ms | 28.4 ms | -0.4% | [-1.9%, +1.1%] | +0.0% | ~ | mesh/view 0.69x |
| `Render/csg/frame/float/host` | 13.2 ms | 13.1 ms | -0.8% | [-1.2%, -0.3%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.2 ms | 13.1 ms | -0.6% | [-1.2%, +0.0%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 17.8 ms | 17.8 ms | -0.2% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.1 ms | 14.0 ms | -0.8% | [-0.9%, -0.8%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.9 ms | 13.8 ms | -0.5% | [-0.9%, -0.1%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.7 ms | 19.5 ms | -0.6% | [-1.0%, -0.2%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-assembled/float/host` | 68.9 ms | 68.9 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-exploded/float/host` | 23.8 ms | 23.7 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-assembled/double/host` | 70.6 ms | 82.6 ms | +16.9% | [-3.7%, +38.2%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-exploded/double/host` | 26.1 ms | 26.3 ms | +0.5% | [-0.3%, +1.4%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/float/host` | 85.4 ms | 86.8 ms | +1.6% | [+1.6%, +1.7%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/float/host` | 144 ms | 146 ms | +1.1% | [+0.2%, +2.0%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/double/host` | 92.2 ms | 93.8 ms | +1.7% | [+1.1%, +2.3%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/double/host` | 156 ms | 157 ms | +0.7% | [+0.6%, +0.7%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 66.6 ms | 66.6 ms | +0.1% | [+0.1%, +0.1%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 69.0 ms | 68.9 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/float/host` | 17.4 ms | 17.4 ms | -0.1% | [-0.2%, -0.0%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/double/host` | 18.5 ms | 18.3 ms | -1.5% | [-2.4%, -0.5%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1131.6 s → 1138.6 s (+0.6%), the largest peak 1693 MB → 1691 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.8 s | 9.7 s | -1.2% | 646 MB | 645 MB | -0.1% | ~ |
| `BVHRefit` | 4.5 s | 4.5 s | +0.4% | 571 MB | 571 MB | -0.0% | ~ |
| `BVHUnion` | 19.9 s | 19.7 s | -0.8% | 984 MB | 983 MB | -0.1% | ~ |
| `BVHUnionMixed` | 7.9 s | 7.9 s | -0.7% | 604 MB | 603 MB | -0.0% | ~ |
| `ClosestPrimitive` | 39.7 s | 39.6 s | -0.3% | 1523 MB | 1523 MB | +0.0% | ~ |
| `ClosestSurface` | 33.1 s | 33.3 s | +0.6% | 1337 MB | 1338 MB | +0.0% | ~ |
| `ConnectedComponents` | 18.4 s | 18.2 s | -0.6% | 970 MB | 969 MB | -0.2% | ~ |
| `Domain` | 21.3 s | 21.1 s | -0.6% | 1113 MB | 1112 MB | -0.1% | ~ |
| `DomainObject` | 19.4 s | 19.3 s | -0.8% | 1013 MB | 1012 MB | -0.0% | ~ |
| `EBGrid` | 15.3 s | 15.0 s | -2.4% | 838 MB | 900 MB | +7.5% | ~ |
| `Fused` | 28.0 s | 27.9 s | -0.2% | 1350 MB | 1351 MB | +0.1% | ~ |
| `LaunchTuning` | 44.4 s | 44.3 s | -0.3% | 1344 MB | 1344 MB | +0.0% | ~ |
| `Mesh` | 16.4 s | 16.2 s | -0.8% | 842 MB | 842 MB | +0.1% | ~ |
| `MeshBuild` | 9.2 s | 8.9 s | -3.3% | 591 MB | 591 MB | +0.1% | ~ |
| `MeshCSG` | 48.2 s | 49.3 s | +2.4% | 1435 MB | 1446 MB | +0.8% | ~ |
| `MeshClosestPoint` | 14.9 s | 15.1 s | +1.0% | 840 MB | 841 MB | +0.1% | ~ |
| `MeshIngest` | 7.5 s | 7.5 s | -0.3% | 592 MB | 592 MB | +0.1% | ~ |
| `MeshReconcile` | 7.3 s | 7.3 s | +0.0% | 594 MB | 594 MB | +0.0% | ~ |
| `MeshTape` | 51.1 s | 53.0 s | +3.8% | 1479 MB | 1558 MB | +5.3% | ~ |
| `PointCloud` | 7.7 s | 7.7 s | -0.1% | 591 MB | 591 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 4.1 s | 4.1 s | -0.2% | 504 MB | 504 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 3.6 s | 3.6 s | +0.9% | 480 MB | 480 MB | +0.1% | ~ |
| `PointCloudWithin` | 5.8 s | 5.9 s | +0.7% | 597 MB | 598 MB | +0.2% | ~ |
| `Profiles` | 5.0 s | 4.9 s | -1.2% | 562 MB | 563 MB | +0.1% | ~ |
| `QueryOrder` | 11.8 s | 11.9 s | +0.6% | 794 MB | 795 MB | +0.1% | ~ |
| `Ray` | 42.5 s | 43.3 s | +1.9% | 1371 MB | 1371 MB | +0.0% | ~ |
| `RayCSG` | 38.2 s | 38.5 s | +0.6% | 1274 MB | 1276 MB | +0.2% | ~ |
| `RayCrossing` | 53.8 s | 54.6 s | +1.6% | 1661 MB | 1660 MB | -0.0% | ~ |
| `RayParticles` | 56.9 s | 56.7 s | -0.4% | 1635 MB | 1635 MB | -0.0% | ~ |
| `RayShell` | 44.5 s | 44.2 s | -0.6% | 1330 MB | 1330 MB | +0.1% | ~ |
| `Regions` | 36.3 s | 35.8 s | -1.4% | 1297 MB | 1299 MB | +0.2% | ~ |
| `Render` | 44.0 s | 45.2 s | +2.7% | 1331 MB | 1338 MB | +0.6% | ~ |
| `RenderExploded` | 39.6 s | 41.5 s | +4.8% | 1320 MB | 1320 MB | -0.0% | ~ |
| `RenderPhysical` | 35.4 s | 35.7 s | +0.8% | 1303 MB | 1301 MB | -0.1% | ~ |
| `RenderSection` | 36.5 s | 37.4 s | +2.4% | 1291 MB | 1291 MB | -0.0% | ~ |
| `RenderSkies` | 35.1 s | 36.1 s | +2.8% | 1302 MB | 1302 MB | -0.0% | ~ |
| `ShapeFamilies` | 8.7 s | 8.7 s | -0.7% | 590 MB | 590 MB | +0.1% | ~ |
| `Shapes` | 9.4 s | 9.6 s | +2.7% | 603 MB | 603 MB | +0.0% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.0 s | -0.0% | 590 MB | 590 MB | +0.1% | ~ |
| `SphereCloudRays` | 33.9 s | 34.0 s | +0.1% | 1304 MB | 1306 MB | +0.1% | ~ |
| `SphereContacts` | 4.7 s | 4.5 s | -3.0% | 556 MB | 556 MB | +0.1% | ~ |
| `SurfaceParts` | 50.3 s | 50.5 s | +0.4% | 1693 MB | 1691 MB | -0.1% | ~ |
| `Tape` | 20.6 s | 20.2 s | -2.3% | 1075 MB | 1074 MB | -0.0% | ~ |
| `TapeBVHUnion` | 18.1 s | 18.0 s | -0.5% | 948 MB | 947 MB | -0.1% | ~ |
| `Weld` | 32.7 s | 32.6 s | -0.5% | 1300 MB | 1300 MB | +0.1% | ~ |
| `WeldedUnion` | 31.0 s | 30.8 s | -0.9% | 1296 MB | 1296 MB | +0.0% | ~ |
| **all, in both** | 1131.6 s | 1138.6 s | +0.6% | 1693 MB | 1691 MB | -0.1% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

These probes compiled to the same code on both sides and were not run (366 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshBuild (4), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 890749a8
base-fingerprint: e913e9f9fe54f177d7350020671a2b6dba39f807
head: c3e6707c
head-fingerprint: 84999527d3908a9975ef20f7d7bd78c6e6dbe5cd
cases: 52
rounds: 2
reps: 3
date: 2027-01-02
-->

## Device comparison (CUDA): green

**Accepted:** -

`c3e6707c` against `890749a8` (890749a828c981ef33924b7649b7e8a5797eb1c5), 2027-01-02.

**VERDICT: no regression (0 major, 0 minor across 52 cases)**

Performance comparison: 0 major, 0 minor, 3 faster, 0 differ, 0 lost, 52 cases

- base: 890749a8 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: c3e6707c (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.05 ms | 2.04 ms | -0.5% | [-1.4%, +0.4%] | - | ~ | device 4.2x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.44 ms | 3.43 ms | -0.1% | [-0.7%, +0.5%] | - | ~ | device 3.0x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.06 ms | 6.06 ms | -0.1% | [-0.1%, -0.1%] | - | ~ | device 3.9x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.1 ms | 63.7 ms | +0.9% | [+0.3%, +1.5%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 93.6 ms | 93.4 ms | -0.2% | [-0.6%, +0.3%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 239 ms | 237 ms | -0.7% | [-2.6%, +1.3%] | - | ~ | device 3.7x faster than the host (was 3.5x) |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 18.2 ms | 18.5 ms | +2.0% | [+1.3%, +2.8%] | - | ~ | device 2.9x faster than the host (was 2.7x); tape/fused 3.43x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 20.1 ms | 20.4 ms | +1.3% | [-0.3%, +2.8%] | - | ~ | device 2.8x faster than the host; tape/fused 4.58x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 49.5 ms | 49.7 ms | +0.6% | [-0.5%, +1.7%] | - | ~ | device 5.0x faster than the host; tape/fused 4.77x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 20.4 ms | 20.5 ms | +0.4% | [-4.8%, +6.2%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 39.0 ms | 37.7 ms | -3.2% | [-4.6%, -1.7%] | - | faster | device 0.3x faster than the host (was 0.3x) |
| `MeshCSG/union-tape/frame/double/hostdevice` | 39.9 ms | 39.9 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 539 ms | 526 ms | -2.4% | [-5.0%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 845 ms | 826 ms | -2.3% | [-2.8%, -1.8%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.97 s | 1.98 s | +0.9% | [-1.7%, +3.6%] | - | ~ | device 0.5x faster than the host (was 0.4x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 182 ms | 181 ms | -0.5% | [-2.3%, +1.4%] | - | ~ | device 0.3x faster than the host; tape/fused 2.91x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 276 ms | 286 ms | +3.6% | [-0.1%, +7.4%] | - | ~ | device 0.2x faster than the host (was 0.2x); tape/fused 2.89x (was 3.06x) |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 495 ms | 497 ms | +0.3% | [-3.6%, +4.4%] | - | ~ | device 0.5x faster than the host; tape/fused 3.99x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.27 ms | 1.26 ms | -0.8% | [-1.4%, -0.1%] | - | ~ | device 8.8x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.26 ms | 1.27 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 8.8x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.11 ms | 2.12 ms | +0.4% | [+0.0%, +0.7%] | - | ~ | device 5.4x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.49 ms | 3.49 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 5.6x faster than the host; mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.38 ms | 2.38 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.07 ms | 4.07 ms | +0.0% | [-0.5%, +0.6%] | - | ~ | device 3.7x faster than the host; mesh/tape 0.52x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.73 ms | 3.73 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 5.4x faster than the host; mesh/view 0.34x |
| `MeshTape/view/frame/float/hostdevice` | 5.34 ms | 5.35 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 3.1x faster than the host; mesh/view 0.40x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 28.0 ms | 28.0 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 28.0 ms | 27.9 ms | -0.3% | [-1.0%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.2 ms | 24.3 ms | +0.3% | [-0.6%, +1.2%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.0 ms | 40.3 ms | +0.6% | [+0.2%, +1.0%] | - | ~ | device 0.5x faster than the host (was 0.6x); mesh/tape 0.69x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.3 ms | 28.2 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 30.9 ms | 31.0 ms | +0.2% | [-0.2%, +0.5%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.2 ms | 40.4 ms | +0.4% | [-0.0%, +0.9%] | - | ~ | device 0.5x faster than the host; mesh/view 0.69x |
| `MeshTape/view/frame/double/hostdevice` | 33.7 ms | 34.1 ms | +1.1% | [+0.6%, +1.7%] | - | ~ | device 0.5x faster than the host; mesh/view 0.71x |
| `Render/csg/frame/float/hostdevice` | 2.59 ms | 2.59 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.58 ms | 2.58 ms | +0.1% | [-0.4%, +0.5%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.11 ms | 2.12 ms | +0.4% | [-0.0%, +0.8%] | - | ~ | device 5.4x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.74 ms | 5.73 ms | -0.2% | [-0.2%, -0.2%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.73 ms | 5.73 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 24.2 ms | 24.3 ms | +0.2% | [-0.3%, +0.7%] | - | ~ | device 0.5x faster than the host |
| `RenderExploded/assembly/frame-assembled/float/hostdevice` | 13.3 ms | 13.3 ms | +0.1% | [-0.8%, +1.1%] | - | ~ | device 2.9x faster than the host |
| `RenderExploded/assembly/frame-exploded/float/hostdevice` | 12.8 ms | 12.8 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.1x faster than the host |
| `RenderExploded/assembly/frame-assembled/double/hostdevice` | 28.0 ms | 28.0 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 1.5x faster than the host |
| `RenderExploded/assembly/frame-exploded/double/hostdevice` | 20.8 ms | 20.7 ms | -0.2% | [-0.3%, -0.0%] | - | ~ | device 0.8x faster than the host |
| `RenderPhysical/csg/frame-metal/float/hostdevice` | 25.0 ms | 23.6 ms | -5.8% | [-6.2%, -5.4%] | - | faster | device 2.3x faster than the host (was 2.2x) |
| `RenderPhysical/csg/frame-clear/float/hostdevice` | 45.0 ms | 45.1 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 1.9x faster than the host (was 2.1x) |
| `RenderPhysical/csg/frame-metal/double/hostdevice` | 54.6 ms | 52.8 ms | -3.4% | [-4.5%, -2.3%] | - | faster | device 1.2x faster than the host (was 1.0x) |
| `RenderPhysical/csg/frame-clear/double/hostdevice` | 105 ms | 102 ms | -2.7% | [-4.0%, -1.5%] | - | ~ | device 1.0x faster than the host (was 0.9x) |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.4 ms | +0.9% | [+0.4%, +1.3%] | - | ~ | device 2.2x faster than the host (was 2.4x) |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.4 ms | 34.5 ms | +0.3% | [+0.2%, +0.4%] | - | ~ | device 1.1x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/float/hostdevice` | 3.38 ms | 3.37 ms | -0.3% | [-0.3%, -0.3%] | - | ~ | device 2.9x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/double/hostdevice` | 7.76 ms | 7.74 ms | -0.3% | [-0.4%, -0.1%] | - | ~ | device 1.4x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 8802.9 s → 8821.2 s (+0.2%), the largest peak 7025 MB → 7026 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.2 s | 14.2 s | +0.0% | 673 MB | 674 MB | +0.1% | ~ |
| `BVHRefit` | 7.7 s | 7.7 s | +0.2% | 578 MB | 579 MB | +0.2% | ~ |
| `BVHUnion` | 26.7 s | 26.8 s | +0.4% | 1097 MB | 1098 MB | +0.1% | ~ |
| `BVHUnionMixed` | 11.8 s | 11.9 s | +0.7% | 690 MB | 691 MB | +0.1% | ~ |
| `ClosestPrimitive` | 180.5 s | 180.8 s | +0.2% | 1648 MB | 1648 MB | +0.0% | ~ |
| `ClosestSurface` | 203.7 s | 203.4 s | -0.1% | 1759 MB | 1758 MB | -0.0% | ~ |
| `ConnectedComponents` | 24.4 s | 24.6 s | +0.8% | 1118 MB | 1119 MB | +0.1% | ~ |
| `Domain` | 68.8 s | 69.3 s | +0.8% | 1170 MB | 1171 MB | +0.1% | ~ |
| `DomainObject` | 68.3 s | 68.3 s | +0.0% | 1131 MB | 1132 MB | +0.1% | ~ |
| `EBGrid` | 21.1 s | 21.3 s | +0.8% | 822 MB | 823 MB | +0.1% | ~ |
| `Fused` | 63.1 s | 63.0 s | -0.2% | 1349 MB | 1350 MB | +0.1% | ~ |
| `LaunchTuning` | 603.9 s | 604.9 s | +0.2% | 4158 MB | 4157 MB | -0.0% | ~ |
| `Mesh` | 22.9 s | 23.1 s | +1.1% | 880 MB | 880 MB | +0.0% | ~ |
| `MeshBuild` | 14.3 s | 14.2 s | -0.8% | 632 MB | 633 MB | +0.1% | ~ |
| `MeshCSG` | 464.9 s | 467.0 s | +0.5% | 6293 MB | 6296 MB | +0.0% | ~ |
| `MeshClosestPoint` | 20.3 s | 20.1 s | -1.2% | 830 MB | 831 MB | +0.1% | ~ |
| `MeshIngest` | 11.5 s | 11.6 s | +1.0% | 604 MB | 604 MB | +0.1% | ~ |
| `MeshReconcile` | 11.5 s | 11.5 s | +0.1% | 581 MB | 581 MB | +0.1% | ~ |
| `MeshTape` | 964.5 s | 960.2 s | -0.4% | 7025 MB | 7026 MB | +0.0% | ~ |
| `PointCloud` | 13.9 s | 13.9 s | -0.5% | 634 MB | 636 MB | +0.2% | ~ |
| `PointCloudBVHBuild` | 8.2 s | 8.1 s | -1.2% | 578 MB | 579 MB | +0.2% | ~ |
| `PointCloudHashGridBuild` | 7.4 s | 7.5 s | +2.3% | 578 MB | 579 MB | +0.2% | ~ |
| `PointCloudWithin` | 10.7 s | 10.6 s | -0.2% | 578 MB | 579 MB | +0.2% | ~ |
| `Profiles` | 11.9 s | 11.7 s | -1.3% | 578 MB | 579 MB | +0.2% | ~ |
| `QueryOrder` | 17.1 s | 17.4 s | +1.6% | 763 MB | 763 MB | +0.1% | ~ |
| `Ray` | 212.7 s | 215.2 s | +1.2% | 4060 MB | 4060 MB | +0.0% | ~ |
| `RayCSG` | 246.3 s | 244.5 s | -0.7% | 4346 MB | 4346 MB | +0.0% | ~ |
| `RayCrossing` | 504.3 s | 512.3 s | +1.6% | 4438 MB | 4438 MB | +0.0% | ~ |
| `RayParticles` | 863.8 s | 864.8 s | +0.1% | 6025 MB | 6025 MB | -0.0% | ~ |
| `RayShell` | 495.7 s | 489.6 s | -1.2% | 5855 MB | 5855 MB | +0.0% | ~ |
| `Regions` | 426.1 s | 430.7 s | +1.1% | 4604 MB | 4604 MB | +0.0% | ~ |
| `Render` | 303.1 s | 303.2 s | +0.0% | 6061 MB | 6066 MB | +0.1% | ~ |
| `RenderExploded` | 614.3 s | 610.7 s | -0.6% | 7021 MB | 7020 MB | -0.0% | ~ |
| `RenderPhysical` | 264.1 s | 285.2 s | +8.0% | 5725 MB | 6025 MB | +5.2% | ~ |
| `RenderSection` | 358.7 s | 361.4 s | +0.8% | 6940 MB | 6940 MB | +0.0% | ~ |
| `RenderSkies` | 287.3 s | 286.4 s | -0.3% | 6029 MB | 6027 MB | -0.0% | ~ |
| `ShapeFamilies` | 24.1 s | 23.6 s | -2.3% | 641 MB | 642 MB | +0.1% | ~ |
| `Shapes` | 24.4 s | 24.2 s | -1.0% | 654 MB | 655 MB | +0.1% | ~ |
| `SphereCloudBVH` | 9.9 s | 9.7 s | -1.9% | 578 MB | 580 MB | +0.2% | ~ |
| `SphereCloudRays` | 207.9 s | 207.6 s | -0.2% | 4219 MB | 4218 MB | -0.0% | ~ |
| `SphereContacts` | 9.0 s | 9.0 s | -0.2% | 578 MB | 579 MB | +0.2% | ~ |
| `SurfaceParts` | 488.9 s | 486.6 s | -0.5% | 4817 MB | 4817 MB | -0.0% | ~ |
| `Tape` | 77.1 s | 75.9 s | -1.5% | 1163 MB | 1163 MB | -0.0% | ~ |
| `TapeBVHUnion` | 52.4 s | 52.7 s | +0.6% | 1104 MB | 1104 MB | +0.0% | ~ |
| `Weld` | 262.7 s | 263.1 s | +0.1% | 4687 MB | 4687 MB | -0.0% | ~ |
| `WeldedUnion` | 197.1 s | 191.9 s | -2.7% | 4129 MB | 4128 MB | -0.0% | ~ |
| **all, in both** | 8802.9 s | 8821.2 s | +0.2% | 7025 MB | 7026 MB | +0.0% | ~ |

Device kernels: 274 in both, 2 changed (2 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `RenderPhysical` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double> >, unsigned int const,…` | 168 → 168 | 20528 → 21296 | 240/236 → 240/272 | **spills** |
| `RenderPhysical` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float> >, unsigned int const, f…` | 168 → 168 | 14384 → 14896 | 172/144 → 172/160 | **spills** |


These probes compiled to the same code on both sides and were not run (444 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshBuild (6), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt cuda -->
