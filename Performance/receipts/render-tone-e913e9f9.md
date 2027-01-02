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
base: 676d6174
base-fingerprint: dc6ae624ed77e620fb55b4eafbfb7a24c2506d43
head: 890749a8
head-fingerprint: e913e9f9fe54f177d7350020671a2b6dba39f807
cases: 46
rounds: 2
reps: 3
date: 2027-01-01
-->

## Host comparison: green

**Accepted:** -

`890749a8` against `676d6174` (676d6174d9cbd037107336f1c9e36838e0c54b67), 2027-01-01.

**VERDICT: no regression (0 major, 0 minor across 46 cases)**

Performance comparison: 0 major, 0 minor, 1 faster, 0 differ, 0 lost, 46 cases

- base: 676d6174 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 890749a8 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 25.7 ms | 25.5 ms | -0.7% | [-1.3%, -0.1%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.4 ms | 15.4 ms | +0.5% | [-0.8%, +1.8%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 324 ms | 321 ms | -1.1% | [-2.9%, +0.8%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 231 ms | 231 ms | -0.1% | [-0.6%, +0.4%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.7 ms | 90.1 ms | +0.4% | [-0.3%, +1.2%] | +0.0% | ~ | tape/fused 3.56x |
| `MeshCSG/smooth-fused/frame/float/host` | 81.0 ms | 81.2 ms | +0.3% | [-0.8%, +1.4%] | +0.0% | ~ | tape/fused 2.84x |
| `MeshCSG/union-tape/firstHit/double/host` | 27.9 ms | 28.0 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 16.8 ms | 16.8 ms | -0.0% | [-0.6%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 354 ms | 358 ms | +0.9% | [-0.2%, +1.9%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 246 ms | 247 ms | +0.3% | [-0.0%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 96.1 ms | 95.8 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ | tape/fused 3.73x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.8 ms | 86.6 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ | tape/fused 2.85x |
| `MeshTape/mesh/firstHit/float/host` | 43.0 ms | 43.2 ms | +0.5% | [-0.1%, +1.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 42.8 ms | 43.2 ms | +0.7% | [+0.3%, +1.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 17.8 ms | 17.7 ms | -0.4% | [-0.5%, -0.4%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 75.0 ms | 74.4 ms | -0.7% | [-1.7%, +0.3%] | +0.0% | ~ | mesh/tape 0.58x |
| `MeshTape/tape/firstCrossing/float/host` | 45.6 ms | 46.2 ms | +1.5% | [-0.9%, +3.8%] | +0.0% | ~ | mesh/tape 0.93x |
| `MeshTape/tape/frame/float/host` | 24.0 ms | 24.2 ms | +0.6% | [-0.3%, +1.6%] | +0.0% | ~ | mesh/tape 0.73x |
| `MeshTape/view/firstHit/float/host` | 76.9 ms | 77.5 ms | +0.7% | [+0.3%, +1.2%] | +0.0% | ~ | mesh/view 0.56x |
| `MeshTape/view/frame/float/host` | 25.1 ms | 25.2 ms | +0.3% | [-0.1%, +0.8%] | +0.0% | ~ | mesh/view 0.70x |
| `MeshTape/mesh/firstHit/double/host` | 48.2 ms | 47.6 ms | -1.3% | [-2.0%, -0.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 47.7 ms | 47.5 ms | -0.5% | [-0.7%, -0.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 19.5 ms | 19.6 ms | +0.2% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 80.8 ms | 80.9 ms | +0.2% | [-0.3%, +0.7%] | +0.0% | ~ | mesh/tape 0.59x |
| `MeshTape/tape/firstCrossing/double/host` | 50.3 ms | 50.2 ms | -0.1% | [-1.1%, +0.8%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/double/host` | 25.8 ms | 26.0 ms | +0.8% | [+0.4%, +1.1%] | +0.0% | ~ | mesh/tape 0.75x |
| `MeshTape/view/firstHit/double/host` | 84.8 ms | 83.2 ms | -1.9% | [-4.0%, +0.2%] | +0.0% | ~ | mesh/view 0.57x |
| `MeshTape/view/frame/double/host` | 28.7 ms | 28.3 ms | -1.3% | [-3.0%, +0.5%] | +0.0% | ~ | mesh/view 0.69x |
| `Render/csg/frame/float/host` | 13.2 ms | 13.4 ms | +1.5% | [+0.0%, +3.0%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.2 ms | 13.2 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 17.8 ms | 17.8 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.0 ms | 14.1 ms | +0.3% | [-0.1%, +0.7%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.8 ms | 13.8 ms | -0.4% | [-1.1%, +0.4%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.5 ms | 19.5 ms | -0.0% | [-0.3%, +0.2%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-assembled/float/host` | 69.3 ms | 68.9 ms | -0.6% | [-0.9%, -0.3%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-exploded/float/host` | 23.7 ms | 24.0 ms | +1.2% | [+0.7%, +1.7%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-assembled/double/host` | 69.3 ms | 69.4 ms | +0.2% | [+0.0%, +0.4%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-exploded/double/host` | 26.5 ms | 26.2 ms | -1.1% | [-1.9%, -0.3%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/float/host` | 85.5 ms | 85.4 ms | -0.1% | [-0.1%, -0.0%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/float/host` | 144 ms | 144 ms | -0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/double/host` | 92.7 ms | 92.2 ms | -0.6% | [-1.4%, +0.2%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/double/host` | 157 ms | 156 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 70.9 ms | 66.4 ms | -6.3% | [-10.1%, -2.3%] | +0.0% | faster |  |
| `RenderSection/assembly/frame-section/double/host` | 70.2 ms | 69.2 ms | -1.4% | [-1.5%, -1.3%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/float/host` | 17.4 ms | 17.4 ms | -0.2% | [-0.7%, +0.3%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/double/host` | 18.5 ms | 18.6 ms | +0.5% | [-0.8%, +1.9%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1128.5 s → 1122.6 s (-0.5%), the largest peak 1694 MB → 1693 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.9 s | 9.8 s | -0.3% | 645 MB | 646 MB | +0.1% | ~ |
| `BVHRefit` | 4.4 s | 4.6 s | +2.6% | 571 MB | 571 MB | +0.0% | ~ |
| `BVHUnion` | 19.5 s | 19.8 s | +1.4% | 983 MB | 984 MB | +0.1% | ~ |
| `BVHUnionMixed` | 7.9 s | 8.0 s | +1.0% | 604 MB | 604 MB | +0.0% | ~ |
| `ClosestPrimitive` | 38.9 s | 38.8 s | -0.3% | 1522 MB | 1523 MB | +0.0% | ~ |
| `ClosestSurface` | 32.6 s | 33.1 s | +1.4% | 1337 MB | 1337 MB | +0.0% | ~ |
| `ConnectedComponents` | 18.1 s | 18.1 s | +0.1% | 970 MB | 971 MB | +0.1% | ~ |
| `Domain` | 20.8 s | 21.1 s | +1.4% | 1113 MB | 1114 MB | +0.0% | ~ |
| `DomainObject` | 18.6 s | 18.9 s | +1.3% | 1013 MB | 1012 MB | -0.1% | ~ |
| `EBGrid` | 14.6 s | 14.8 s | +1.3% | 838 MB | 837 MB | -0.0% | ~ |
| `Fused` | 27.4 s | 28.0 s | +2.2% | 1349 MB | 1349 MB | +0.0% | ~ |
| `LaunchTuning` | 44.3 s | 43.8 s | -1.1% | 1344 MB | 1344 MB | +0.0% | ~ |
| `Mesh` | 16.4 s | 16.1 s | -1.5% | 841 MB | 842 MB | +0.0% | ~ |
| `MeshBuild` | 8.9 s | 8.8 s | -0.7% | 590 MB | 591 MB | +0.1% | ~ |
| `MeshCSG` | 47.4 s | 47.4 s | -0.1% | 1437 MB | 1435 MB | -0.1% | ~ |
| `MeshClosestPoint` | 14.6 s | 14.7 s | +0.7% | 840 MB | 840 MB | +0.0% | ~ |
| `MeshIngest` | 7.2 s | 7.2 s | -0.7% | 592 MB | 591 MB | -0.0% | ~ |
| `MeshReconcile` | 7.1 s | 7.2 s | +1.5% | 594 MB | 594 MB | +0.0% | ~ |
| `MeshTape` | 51.8 s | 50.8 s | -2.0% | 1479 MB | 1480 MB | +0.0% | ~ |
| `PointCloud` | 7.6 s | 7.6 s | +0.6% | 591 MB | 591 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 4.0 s | 4.0 s | -0.7% | 504 MB | 503 MB | -0.0% | ~ |
| `PointCloudHashGridBuild` | 3.5 s | 3.5 s | +0.2% | 479 MB | 480 MB | +0.1% | ~ |
| `PointCloudWithin` | 5.8 s | 5.8 s | -0.1% | 597 MB | 597 MB | +0.0% | ~ |
| `Profiles` | 4.9 s | 4.9 s | +0.7% | 562 MB | 562 MB | -0.0% | ~ |
| `QueryOrder` | 11.9 s | 11.7 s | -1.6% | 795 MB | 795 MB | -0.0% | ~ |
| `Ray` | 42.8 s | 42.3 s | -1.2% | 1371 MB | 1371 MB | -0.0% | ~ |
| `RayCSG` | 38.3 s | 38.0 s | -0.8% | 1273 MB | 1273 MB | +0.0% | ~ |
| `RayCrossing` | 54.6 s | 54.0 s | -1.1% | 1661 MB | 1660 MB | -0.0% | ~ |
| `RayParticles` | 57.0 s | 57.4 s | +0.7% | 1634 MB | 1635 MB | +0.1% | ~ |
| `RayShell` | 45.0 s | 44.5 s | -1.2% | 1329 MB | 1329 MB | +0.0% | ~ |
| `Regions` | 36.4 s | 35.5 s | -2.4% | 1296 MB | 1297 MB | +0.1% | ~ |
| `Render` | 44.6 s | 43.8 s | -1.8% | 1331 MB | 1331 MB | +0.0% | ~ |
| `RenderExploded` | 40.1 s | 39.4 s | -1.6% | 1320 MB | 1320 MB | +0.0% | ~ |
| `RenderPhysical` | 35.0 s | 34.9 s | -0.4% | 1302 MB | 1302 MB | -0.0% | ~ |
| `RenderSection` | 36.5 s | 36.2 s | -0.9% | 1291 MB | 1292 MB | +0.0% | ~ |
| `RenderSkies` | 34.8 s | 34.8 s | +0.1% | 1302 MB | 1302 MB | +0.0% | ~ |
| `ShapeFamilies` | 8.8 s | 8.7 s | -1.1% | 589 MB | 589 MB | +0.0% | ~ |
| `Shapes` | 9.6 s | 9.5 s | -0.6% | 604 MB | 603 MB | -0.1% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.1 s | +1.4% | 590 MB | 590 MB | -0.0% | ~ |
| `SphereCloudRays` | 34.0 s | 33.8 s | -0.6% | 1304 MB | 1304 MB | +0.0% | ~ |
| `SphereContacts` | 4.6 s | 4.6 s | +1.0% | 556 MB | 556 MB | -0.0% | ~ |
| `SurfaceParts` | 50.6 s | 50.0 s | -1.2% | 1694 MB | 1693 MB | -0.1% | ~ |
| `Tape` | 20.5 s | 20.5 s | -0.3% | 1075 MB | 1075 MB | -0.0% | ~ |
| `TapeBVHUnion` | 18.4 s | 18.0 s | -2.7% | 947 MB | 948 MB | +0.0% | ~ |
| `Weld` | 32.7 s | 32.4 s | -0.9% | 1299 MB | 1300 MB | +0.0% | ~ |
| `WeldedUnion` | 31.0 s | 30.8 s | -0.5% | 1296 MB | 1295 MB | -0.1% | ~ |
| **all, in both** | 1128.5 s | 1122.6 s | -0.5% | 1694 MB | 1693 MB | -0.1% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

The head's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

These probes compiled to the same code on both sides and were not run (366 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshBuild (4), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: yellow
base: 676d6174
base-fingerprint: dc6ae624ed77e620fb55b4eafbfb7a24c2506d43
head: 890749a8
head-fingerprint: e913e9f9fe54f177d7350020671a2b6dba39f807
cases: 52
rounds: 2
reps: 3
date: 2027-01-01
-->

## Device comparison (CUDA): yellow

**Accepted:** -

`890749a8` against `676d6174` (676d6174d9cbd037107336f1c9e36838e0c54b67), 2027-01-01.

**VERDICT: 1 minor regression; look at it before accepting (see Flagged above)**

Performance comparison: 0 major, 1 minor, 2 faster, 0 differ, 0 lost, 52 cases

- base: 676d6174 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 890749a8 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.04 ms | 2.04 ms | +0.3% | [+0.0%, +0.7%] | - | ~ | device 4.2x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.45 ms | 3.42 ms | -1.0% | [-1.3%, -0.6%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.09 ms | 6.08 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 3.9x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.3 ms | 63.7 ms | +0.7% | [-0.4%, +1.8%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 94.9 ms | 95.0 ms | +0.1% | [-0.5%, +0.7%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 239 ms | 238 ms | -0.3% | [-2.7%, +2.1%] | - | ~ | device 3.7x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 18.2 ms | 18.4 ms | +0.8% | [+0.3%, +1.3%] | - | ~ | device 2.6x faster than the host; tape/fused 3.47x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 20.3 ms | 20.4 ms | +0.4% | [-0.7%, +1.6%] | - | ~ | device 2.8x faster than the host; tape/fused 4.66x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 49.9 ms | 49.6 ms | -0.5% | [-1.5%, +0.5%] | - | ~ | device 5.8x faster than the host; tape/fused 4.81x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 20.4 ms | 21.5 ms | +5.6% | [+0.6%, +9.9%] | - | minor | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 37.7 ms | 37.6 ms | -0.2% | [-1.7%, +1.4%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 40.3 ms | 40.5 ms | +0.6% | [-1.9%, +3.2%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 538 ms | 555 ms | +3.0% | [-6.2%, +12.9%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 854 ms | 837 ms | -2.0% | [-5.2%, +1.4%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 2.00 s | 1.96 s | -2.4% | [-4.1%, -0.6%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 191 ms | 178 ms | -6.9% | [-9.8%, -4.0%] | - | faster | device 0.3x faster than the host (was 0.2x); tape/fused 3.12x (was 2.82x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 280 ms | 278 ms | -0.7% | [-3.7%, +2.4%] | - | ~ | device 0.2x faster than the host; tape/fused 3.01x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 507 ms | 482 ms | -5.0% | [-6.5%, -3.5%] | - | faster | device 0.5x faster than the host (was 0.5x); tape/fused 4.06x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.27 ms | 1.27 ms | +0.5% | [-0.5%, +1.5%] | - | ~ | device 8.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.27 ms | 1.27 ms | -0.3% | [-0.7%, +0.1%] | - | ~ | device 8.8x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.13 ms | 2.11 ms | -0.8% | [-1.5%, +0.0%] | - | ~ | device 5.4x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.49 ms | 3.49 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 5.6x faster than the host; mesh/tape 0.37x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.38 ms | 2.38 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.06 ms | 4.07 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 3.7x faster than the host; mesh/tape 0.52x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.73 ms | 3.73 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 5.4x faster than the host; mesh/view 0.34x |
| `MeshTape/view/frame/float/hostdevice` | 5.33 ms | 5.34 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 3.1x faster than the host; mesh/view 0.40x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 28.0 ms | 28.0 ms | +0.0% | [-0.6%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 27.9 ms | 27.9 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.1 ms | 24.3 ms | +1.1% | [+0.7%, +1.5%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.3 ms | 40.2 ms | -0.3% | [-0.7%, +0.0%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.1 ms | 28.3 ms | +0.6% | [+0.1%, +1.2%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 30.9 ms | 30.9 ms | +0.2% | [-0.3%, +0.7%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.79x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.3 ms | 40.3 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 0.5x faster than the host; mesh/view 0.69x |
| `MeshTape/view/frame/double/hostdevice` | 33.7 ms | 33.8 ms | +0.2% | [-0.6%, +1.0%] | - | ~ | device 0.5x faster than the host; mesh/view 0.72x |
| `Render/csg/frame/float/hostdevice` | 2.59 ms | 2.59 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.58 ms | 2.59 ms | +0.4% | [+0.3%, +0.5%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.11 ms | 2.11 ms | +0.1% | [-0.5%, +0.8%] | - | ~ | device 5.4x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.74 ms | 5.75 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.74 ms | 5.72 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 24.3 ms | 24.2 ms | -0.2% | [-0.4%, -0.1%] | - | ~ | device 0.5x faster than the host |
| `RenderExploded/assembly/frame-assembled/float/hostdevice` | 13.4 ms | 13.4 ms | -0.1% | [-1.0%, +0.8%] | - | ~ | device 2.9x faster than the host |
| `RenderExploded/assembly/frame-exploded/float/hostdevice` | 12.7 ms | 12.8 ms | +0.1% | [-0.4%, +0.7%] | - | ~ | device 1.1x faster than the host |
| `RenderExploded/assembly/frame-assembled/double/hostdevice` | 28.0 ms | 28.1 ms | +0.3% | [-0.1%, +0.6%] | - | ~ | device 1.9x faster than the host (was 1.6x) |
| `RenderExploded/assembly/frame-exploded/double/hostdevice` | 20.8 ms | 20.8 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 0.8x faster than the host |
| `RenderPhysical/csg/frame-metal/float/hostdevice` | 24.9 ms | 25.0 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 2.5x faster than the host |
| `RenderPhysical/csg/frame-clear/float/hostdevice` | 45.1 ms | 45.0 ms | -0.1% | [-0.4%, +0.1%] | - | ~ | device 1.9x faster than the host (was 2.0x) |
| `RenderPhysical/csg/frame-metal/double/hostdevice` | 54.9 ms | 54.8 ms | -0.3% | [-0.9%, +0.2%] | - | ~ | device 1.0x faster than the host |
| `RenderPhysical/csg/frame-clear/double/hostdevice` | 103 ms | 104 ms | +0.4% | [-2.0%, +2.8%] | - | ~ | device 0.9x faster than the host (was 1.0x) |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.4 ms | +0.3% | [-0.3%, +0.9%] | - | ~ | device 2.6x faster than the host (was 2.5x) |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.4 ms | 34.4 ms | -0.2% | [-0.7%, +0.3%] | - | ~ | device 1.1x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/float/hostdevice` | 3.38 ms | 3.38 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 2.9x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/double/hostdevice` | 7.74 ms | 7.74 ms | +0.1% | [-0.7%, +0.8%] | - | ~ | device 1.4x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 8797.7 s → 8806.7 s (+0.1%), the largest peak 7026 MB → 7023 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.2 s | 14.3 s | +0.8% | 673 MB | 673 MB | +0.0% | ~ |
| `BVHRefit` | 7.7 s | 7.7 s | -0.0% | 578 MB | 578 MB | -0.0% | ~ |
| `BVHUnion` | 26.1 s | 26.5 s | +1.5% | 1097 MB | 1097 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.9 s | 11.9 s | +0.2% | 690 MB | 690 MB | +0.0% | ~ |
| `ClosestPrimitive` | 179.8 s | 181.5 s | +1.0% | 1648 MB | 1648 MB | -0.0% | ~ |
| `ClosestSurface` | 200.7 s | 203.4 s | +1.3% | 1759 MB | 1759 MB | -0.0% | ~ |
| `ConnectedComponents` | 24.3 s | 24.8 s | +2.2% | 1118 MB | 1118 MB | +0.0% | ~ |
| `Domain` | 68.7 s | 69.3 s | +1.0% | 1170 MB | 1170 MB | +0.0% | ~ |
| `DomainObject` | 67.6 s | 67.4 s | -0.2% | 1130 MB | 1131 MB | +0.0% | ~ |
| `EBGrid` | 20.8 s | 21.5 s | +3.3% | 822 MB | 822 MB | +0.0% | ~ |
| `Fused` | 62.0 s | 63.0 s | +1.6% | 1349 MB | 1348 MB | -0.0% | ~ |
| `LaunchTuning` | 605.3 s | 605.9 s | +0.1% | 4157 MB | 4157 MB | -0.0% | ~ |
| `Mesh` | 22.1 s | 22.9 s | +3.6% | 880 MB | 880 MB | +0.0% | ~ |
| `MeshBuild` | 14.0 s | 14.4 s | +2.5% | 632 MB | 632 MB | +0.1% | ~ |
| `MeshCSG` | 466.8 s | 467.5 s | +0.1% | 6294 MB | 6293 MB | -0.0% | ~ |
| `MeshClosestPoint` | 20.1 s | 20.1 s | -0.3% | 831 MB | 830 MB | -0.0% | ~ |
| `MeshIngest` | 11.6 s | 11.5 s | -0.9% | 603 MB | 603 MB | +0.0% | ~ |
| `MeshReconcile` | 11.2 s | 11.4 s | +1.9% | 581 MB | 581 MB | +0.0% | ~ |
| `MeshTape` | 962.9 s | 968.6 s | +0.6% | 7026 MB | 7023 MB | -0.0% | ~ |
| `PointCloud` | 13.7 s | 14.0 s | +1.9% | 634 MB | 634 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 8.2 s | 8.3 s | +1.6% | 578 MB | 578 MB | -0.1% | ~ |
| `PointCloudHashGridBuild` | 7.5 s | 7.6 s | +2.3% | 578 MB | 578 MB | -0.1% | ~ |
| `PointCloudWithin` | 10.6 s | 10.9 s | +2.2% | 578 MB | 578 MB | +0.0% | ~ |
| `Profiles` | 11.5 s | 11.6 s | +0.6% | 578 MB | 578 MB | +0.0% | ~ |
| `QueryOrder` | 17.0 s | 17.0 s | +0.0% | 763 MB | 763 MB | +0.0% | ~ |
| `Ray` | 213.7 s | 213.7 s | -0.0% | 4060 MB | 4060 MB | +0.0% | ~ |
| `RayCSG` | 243.9 s | 244.5 s | +0.3% | 4345 MB | 4346 MB | +0.0% | ~ |
| `RayCrossing` | 508.5 s | 505.1 s | -0.7% | 4438 MB | 4438 MB | +0.0% | ~ |
| `RayParticles` | 863.3 s | 864.1 s | +0.1% | 6024 MB | 6024 MB | +0.0% | ~ |
| `RayShell` | 490.0 s | 490.5 s | +0.1% | 5855 MB | 5855 MB | +0.0% | ~ |
| `Regions` | 429.1 s | 427.1 s | -0.5% | 4626 MB | 4603 MB | -0.5% | ~ |
| `Render` | 302.2 s | 301.4 s | -0.3% | 6061 MB | 6061 MB | -0.0% | ~ |
| `RenderExploded` | 614.0 s | 613.6 s | -0.1% | 7021 MB | 7021 MB | -0.0% | ~ |
| `RenderPhysical` | 264.0 s | 266.0 s | +0.7% | 5678 MB | 5724 MB | +0.8% | ~ |
| `RenderSection` | 361.7 s | 358.3 s | -0.9% | 6943 MB | 6940 MB | -0.0% | ~ |
| `RenderSkies` | 288.8 s | 287.3 s | -0.5% | 6028 MB | 6029 MB | +0.0% | ~ |
| `ShapeFamilies` | 23.8 s | 23.3 s | -1.8% | 641 MB | 641 MB | +0.0% | ~ |
| `Shapes` | 23.8 s | 24.1 s | +1.3% | 654 MB | 654 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.9 s | 9.8 s | -0.5% | 578 MB | 578 MB | +0.0% | ~ |
| `SphereCloudRays` | 207.3 s | 206.2 s | -0.5% | 4219 MB | 4219 MB | -0.0% | ~ |
| `SphereContacts` | 8.6 s | 8.9 s | +3.7% | 578 MB | 578 MB | -0.0% | ~ |
| `SurfaceParts` | 488.6 s | 487.7 s | -0.2% | 4818 MB | 4817 MB | -0.0% | ~ |
| `Tape` | 76.3 s | 76.9 s | +0.8% | 1163 MB | 1163 MB | +0.0% | ~ |
| `TapeBVHUnion` | 52.4 s | 52.5 s | +0.3% | 1104 MB | 1103 MB | -0.0% | ~ |
| `Weld` | 264.2 s | 264.9 s | +0.3% | 4686 MB | 4686 MB | +0.0% | ~ |
| `WeldedUnion` | 197.2 s | 197.6 s | +0.2% | 4129 MB | 4129 MB | +0.0% | ~ |
| **all, in both** | 8797.7 s | 8806.7 s | +0.1% | 7026 MB | 7023 MB | -0.0% | ~ |

Device kernels: 274 in both, 3 changed (1 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float, TriMeshSDF<fl…` | 168 → 168 | 15728 → 15728 | 3384/2376 → 3408/2384 | **spills** |
| `RenderExploded` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float> > >, unsigned…` | 168 → 168 | 15664 → 15664 | 3468/2392 → 3444/2384 | ~ |
| `RenderSection` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float> > >, unsigned…` | 168 → 168 | 15664 → 15664 | 3468/2392 → 3444/2384 | ~ |


Flagged after 2 rounds, and judged on 10 (1 cases): MeshCSG/union-tape/firstHit-morton/double/hostdevice

These probes compiled to the same code on both sides and were not run (444 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshBuild (6), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt cuda -->
