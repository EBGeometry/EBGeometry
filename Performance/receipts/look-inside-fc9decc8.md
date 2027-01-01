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
base: 79d42f11
base-fingerprint: 7cd07e411a90f7ef6e6712379bd3da84240f1fc5
head: c01222e8
head-fingerprint: fc9decc8cec6b41c00cdfada313775225426901a
cases: 46
rounds: 2
reps: 3
date: 2027-01-01
-->

## Host comparison: green

**Accepted:** -

`c01222e8` against `79d42f11` (79d42f11c379bbf24f8d8c8c22b74d754f61c742), 2027-01-01.

**VERDICT: no regression (0 major, 0 minor across 46 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 46 cases

- base: 79d42f11 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: c01222e8 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 28.3 ms | 25.7 ms | -9.2% | [-18.4%, +2.1%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.5 ms | 15.4 ms | -0.5% | [-2.4%, +1.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 319 ms | 318 ms | -0.4% | [-1.3%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 231 ms | 230 ms | -0.3% | [-0.5%, -0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.6 ms | 89.4 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ | tape/fused 3.55x |
| `MeshCSG/smooth-fused/frame/float/host` | 81.7 ms | 80.6 ms | -1.3% | [-2.4%, -0.1%] | +0.0% | ~ | tape/fused 2.85x |
| `MeshCSG/union-tape/firstHit/double/host` | 27.5 ms | 27.9 ms | +1.4% | [+0.5%, +2.3%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.0 ms | 16.9 ms | -0.5% | [-0.9%, -0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 354 ms | 354 ms | +0.1% | [+0.1%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 246 ms | 245 ms | -0.3% | [-0.6%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 95.7 ms | 96.0 ms | +0.3% | [-0.0%, +0.7%] | +0.0% | ~ | tape/fused 3.69x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.6 ms | 86.5 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | tape/fused 2.83x |
| `MeshTape/mesh/firstHit/float/host` | 43.0 ms | 43.1 ms | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 43.2 ms | 43.2 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 17.6 ms | 17.6 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 73.7 ms | 73.8 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ | mesh/tape 0.58x |
| `MeshTape/tape/firstCrossing/float/host` | 45.3 ms | 45.6 ms | +0.5% | [-0.6%, +1.6%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/float/host` | 24.2 ms | 24.1 ms | -0.3% | [-0.5%, -0.2%] | +0.0% | ~ | mesh/tape 0.73x |
| `MeshTape/view/firstHit/float/host` | 79.0 ms | 76.8 ms | -2.8% | [-5.7%, +0.3%] | +0.0% | ~ | mesh/view 0.56x (was 0.54x) |
| `MeshTape/view/frame/float/host` | 32.4 ms | 25.1 ms | -22.6% | [-37.5%, +1.2%] | +0.0% | ~ | mesh/view 0.70x (was 0.54x) |
| `MeshTape/mesh/firstHit/double/host` | 48.2 ms | 48.6 ms | +0.8% | [+0.4%, +1.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 48.3 ms | 48.1 ms | -0.4% | [-0.6%, -0.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 19.7 ms | 19.7 ms | -0.4% | [-1.4%, +0.7%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 81.1 ms | 81.2 ms | +0.2% | [-0.2%, +0.5%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/double/host` | 50.7 ms | 50.8 ms | +0.1% | [-1.4%, +1.7%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/double/host` | 26.4 ms | 26.1 ms | -1.4% | [-1.7%, -1.0%] | +0.0% | ~ | mesh/tape 0.76x |
| `MeshTape/view/firstHit/double/host` | 84.0 ms | 84.0 ms | -0.0% | [-0.4%, +0.3%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/double/host` | 28.4 ms | 28.3 ms | -0.5% | [-0.8%, -0.1%] | +0.0% | ~ | mesh/view 0.69x |
| `Render/csg/frame/float/host` | 13.1 ms | 13.5 ms | +2.6% | [+0.0%, +5.2%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.3 ms | 13.1 ms | -1.9% | [-3.9%, +0.2%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 17.7 ms | 17.6 ms | -0.7% | [-1.5%, -0.0%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 13.9 ms | 14.0 ms | +0.9% | [+0.8%, +0.9%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.7 ms | 13.8 ms | +0.9% | [+0.4%, +1.3%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 20.1 ms | 19.6 ms | -2.3% | [-4.9%, +0.5%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-assembled/float/host` | 68.7 ms | 69.3 ms | +0.8% | [+0.6%, +1.0%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-exploded/float/host` | 23.9 ms | 23.8 ms | -0.5% | [-1.3%, +0.3%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-assembled/double/host` | 68.7 ms | 69.1 ms | +0.5% | [+0.4%, +0.7%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-exploded/double/host` | 26.4 ms | 26.4 ms | +0.2% | [-0.6%, +0.9%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/float/host` | 87.3 ms | 87.0 ms | -0.3% | [-0.9%, +0.3%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/float/host` | 147 ms | 147 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/double/host` | 94.7 ms | 93.8 ms | -1.0% | [-2.6%, +0.6%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/double/host` | 161 ms | 157 ms | -2.3% | [-4.4%, +0.0%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 66.7 ms | 66.1 ms | -0.8% | [-1.0%, -0.6%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 69.3 ms | 68.1 ms | -1.7% | [-2.3%, -1.2%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/float/host` | 17.5 ms | 17.4 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/double/host` | 18.8 ms | 18.3 ms | -2.6% | [-3.7%, -1.6%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1141.5 s → 1153.8 s (+1.1%), the largest peak 1667 MB → 1664 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.8 s | 9.7 s | -0.7% | 653 MB | 653 MB | +0.0% | ~ |
| `BVHRefit` | 4.5 s | 4.5 s | -1.8% | 573 MB | 573 MB | +0.0% | ~ |
| `BVHUnion` | 19.4 s | 19.6 s | +1.1% | 988 MB | 988 MB | -0.0% | ~ |
| `BVHUnionMixed` | 8.0 s | 7.9 s | -0.7% | 611 MB | 611 MB | +0.0% | ~ |
| `ClosestPrimitive` | 38.6 s | 38.9 s | +0.9% | 1528 MB | 1527 MB | -0.0% | ~ |
| `ClosestSurface` | 32.2 s | 33.2 s | +3.3% | 1330 MB | 1330 MB | -0.0% | ~ |
| `ConnectedComponents` | 18.0 s | 18.2 s | +1.0% | 979 MB | 979 MB | -0.0% | ~ |
| `Domain` | 20.9 s | 21.0 s | +0.8% | 1128 MB | 1128 MB | +0.0% | ~ |
| `DomainObject` | 18.9 s | 19.1 s | +1.2% | 1027 MB | 1028 MB | +0.0% | ~ |
| `EBGrid` | 14.6 s | 15.2 s | +4.3% | 832 MB | 832 MB | +0.0% | ~ |
| `Fused` | 27.1 s | 28.1 s | +3.8% | 1340 MB | 1340 MB | +0.0% | ~ |
| `LaunchTuning` | 43.1 s | 44.0 s | +2.2% | 1346 MB | 1346 MB | -0.0% | ~ |
| `Mesh` | 15.8 s | 16.2 s | +2.3% | 836 MB | 836 MB | +0.1% | ~ |
| `MeshBuild` | 8.6 s | 8.8 s | +1.9% | 587 MB | 587 MB | -0.0% | ~ |
| `MeshCSG` | 50.3 s | 51.1 s | +1.7% | 1478 MB | 1480 MB | +0.2% | ~ |
| `MeshClosestPoint` | 14.4 s | 14.6 s | +1.3% | 835 MB | 835 MB | +0.0% | ~ |
| `MeshIngest` | 7.2 s | 7.2 s | -0.3% | 587 MB | 588 MB | +0.1% | ~ |
| `MeshReconcile` | 7.0 s | 7.2 s | +2.6% | 590 MB | 590 MB | +0.0% | ~ |
| `MeshTape` | 56.7 s | 57.7 s | +1.8% | 1602 MB | 1606 MB | +0.2% | ~ |
| `PointCloud` | 7.7 s | 7.6 s | -0.4% | 587 MB | 587 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 4.1 s | 4.1 s | +0.7% | 506 MB | 506 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 3.5 s | 3.5 s | -0.4% | 482 MB | 482 MB | +0.0% | ~ |
| `PointCloudWithin` | 5.9 s | 5.8 s | -1.8% | 593 MB | 593 MB | +0.0% | ~ |
| `Profiles` | 4.8 s | 4.9 s | +2.5% | 564 MB | 564 MB | +0.0% | ~ |
| `QueryOrder` | 11.7 s | 11.7 s | +0.1% | 797 MB | 798 MB | +0.1% | ~ |
| `Ray` | 42.8 s | 43.0 s | +0.6% | 1377 MB | 1378 MB | +0.0% | ~ |
| `RayCSG` | 38.8 s | 39.0 s | +0.6% | 1270 MB | 1269 MB | -0.1% | ~ |
| `RayCrossing` | 54.0 s | 53.7 s | -0.5% | 1657 MB | 1657 MB | +0.0% | ~ |
| `RayParticles` | 56.4 s | 57.5 s | +1.9% | 1629 MB | 1626 MB | -0.2% | ~ |
| `RayShell` | 44.3 s | 44.3 s | -0.0% | 1322 MB | 1323 MB | +0.0% | ~ |
| `Regions` | 35.6 s | 35.6 s | +0.1% | 1285 MB | 1285 MB | +0.0% | ~ |
| `Render` | 48.8 s | 48.7 s | -0.2% | 1379 MB | 1380 MB | +0.1% | ~ |
| `RenderExploded` | 43.0 s | 43.9 s | +2.1% | 1305 MB | 1305 MB | -0.0% | ~ |
| `RenderPhysical` | 36.9 s | 37.6 s | +1.9% | 1284 MB | 1283 MB | -0.1% | ~ |
| `RenderSection` | 38.1 s | 38.4 s | +1.0% | 1274 MB | 1275 MB | +0.0% | ~ |
| `RenderSkies` | 36.6 s | 37.0 s | +1.2% | 1284 MB | 1284 MB | +0.0% | ~ |
| `ShapeFamilies` | 8.7 s | 9.0 s | +3.2% | 586 MB | 586 MB | +0.0% | ~ |
| `Shapes` | 9.0 s | 9.1 s | +0.4% | 601 MB | 601 MB | +0.0% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.1 s | +1.7% | 592 MB | 592 MB | +0.0% | ~ |
| `SphereCloudRays` | 33.9 s | 34.6 s | +2.0% | 1291 MB | 1292 MB | +0.1% | ~ |
| `SphereContacts` | 4.6 s | 4.5 s | -1.9% | 558 MB | 558 MB | +0.0% | ~ |
| `SurfaceParts` | 50.7 s | 50.9 s | +0.4% | 1667 MB | 1664 MB | -0.2% | ~ |
| `Tape` | 20.2 s | 20.2 s | -0.1% | 1088 MB | 1088 MB | +0.0% | ~ |
| `TapeBVHUnion` | 17.9 s | 18.1 s | +0.8% | 956 MB | 956 MB | +0.0% | ~ |
| `Weld` | 32.6 s | 32.7 s | +0.3% | 1286 MB | 1287 MB | +0.1% | ~ |
| `WeldedUnion` | 30.7 s | 30.7 s | -0.1% | 1294 MB | 1294 MB | +0.0% | ~ |
| **all, in both** | 1141.5 s | 1153.8 s | +1.1% | 1667 MB | 1664 MB | -0.2% | ~ |


The head's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

These probes compiled to the same code on both sides and were not run (366 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshBuild (4), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 79d42f11
base-fingerprint: 7cd07e411a90f7ef6e6712379bd3da84240f1fc5
head: c01222e8
head-fingerprint: fc9decc8cec6b41c00cdfada313775225426901a
cases: 52
rounds: 2
reps: 3
date: 2027-01-01
-->

## Device comparison (CUDA): green

**Accepted:** -

`c01222e8` against `79d42f11` (79d42f11c379bbf24f8d8c8c22b74d754f61c742), 2027-01-01.

**VERDICT: no regression (0 major, 0 minor across 52 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 52 cases

- base: 79d42f11 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: c01222e8 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.06 ms | 2.06 ms | +0.2% | [-0.4%, +0.9%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.48 ms | 3.47 ms | -0.3% | [-1.1%, +0.5%] | - | ~ | device 3.0x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.18 ms | 6.17 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 3.8x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.7 ms | 63.8 ms | +0.2% | [-1.9%, +2.4%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 94.1 ms | 94.1 ms | -0.1% | [-0.6%, +0.5%] | - | ~ | device 2.4x faster than the host (was 2.3x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 237 ms | 239 ms | +1.0% | [-1.4%, +3.3%] | - | ~ | device 3.5x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 18.3 ms | 18.5 ms | +1.0% | [-0.8%, +2.8%] | - | ~ | device 2.6x faster than the host; tape/fused 3.45x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 20.3 ms | 20.4 ms | +0.4% | [-0.0%, +0.9%] | - | ~ | device 2.8x faster than the host (was 2.9x); tape/fused 4.62x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 49.7 ms | 50.1 ms | +0.8% | [+0.4%, +1.3%] | - | ~ | device 5.0x faster than the host; tape/fused 4.77x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 20.7 ms | 20.7 ms | +0.0% | [-3.3%, +3.3%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 38.9 ms | 38.0 ms | -2.3% | [-3.7%, -1.0%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 40.6 ms | 40.7 ms | +0.3% | [-2.7%, +3.3%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 535 ms | 532 ms | -0.5% | [-2.5%, +1.5%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 839 ms | 847 ms | +1.0% | [-0.3%, +2.3%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.93 s | 1.93 s | +0.3% | [-0.8%, +1.5%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 187 ms | 183 ms | -1.9% | [-4.8%, +2.8%] | - | ~ | device 0.3x faster than the host; tape/fused 2.91x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 286 ms | 278 ms | -2.6% | [-5.0%, -0.2%] | - | ~ | device 0.2x faster than the host; tape/fused 3.05x (was 2.94x) |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 487 ms | 527 ms | +8.2% | [-0.1%, +16.8%] | - | ~ | device 0.5x faster than the host (was 0.5x); tape/fused 3.67x (was 3.95x) |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.26 ms | 1.26 ms | -0.3% | [-0.6%, -0.0%] | - | ~ | device 9.1x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.27 ms | 1.26 ms | -0.6% | [-1.2%, +0.1%] | - | ~ | device 9.1x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.14 ms | 2.13 ms | -0.6% | [-1.4%, +0.1%] | - | ~ | device 5.5x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.53 ms | 3.53 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 5.7x faster than the host; mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.40 ms | 2.40 ms | +0.1% | [-0.3%, +0.4%] | - | ~ | device 5.1x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.07 ms | 4.06 ms | -0.1% | [-0.6%, +0.5%] | - | ~ | device 3.8x faster than the host; mesh/tape 0.52x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.78 ms | 3.78 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 5.5x faster than the host; mesh/view 0.33x |
| `MeshTape/view/frame/float/hostdevice` | 5.33 ms | 5.33 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 3.2x faster than the host; mesh/view 0.40x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 28.1 ms | 28.0 ms | -0.4% | [-1.2%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 27.9 ms | 28.1 ms | +0.6% | [+0.3%, +0.9%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.1 ms | 24.0 ms | -0.5% | [-1.7%, +0.7%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.3 ms | 40.2 ms | -0.3% | [-0.6%, -0.1%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.2 ms | 28.2 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 0.4x faster than the host; mesh/tape 1.00x |
| `MeshTape/tape/frame/double/hostdevice` | 30.4 ms | 30.6 ms | +0.8% | [+0.7%, +0.9%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.3 ms | 40.5 ms | +0.4% | [+0.3%, +0.5%] | - | ~ | device 0.5x faster than the host; mesh/view 0.69x |
| `MeshTape/view/frame/double/hostdevice` | 33.0 ms | 33.4 ms | +1.2% | [+0.9%, +1.6%] | - | ~ | device 0.5x faster than the host; mesh/view 0.72x |
| `Render/csg/frame/float/hostdevice` | 2.59 ms | 2.58 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.57 ms | 2.57 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 2.8x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.14 ms | 2.14 ms | -0.2% | [-1.1%, +0.8%] | - | ~ | device 5.5x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.73 ms | 5.74 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.72 ms | 5.73 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 1.4x faster than the host (was 1.4x) |
| `Render/mesh/frame/double/hostdevice` | 23.8 ms | 23.9 ms | +0.4% | [-0.5%, +1.2%] | - | ~ | device 0.5x faster than the host |
| `RenderExploded/assembly/frame-assembled/float/hostdevice` | 13.3 ms | 13.3 ms | +0.2% | [+0.2%, +0.3%] | - | ~ | device 2.9x faster than the host |
| `RenderExploded/assembly/frame-exploded/float/hostdevice` | 12.8 ms | 12.8 ms | +0.6% | [-0.0%, +1.2%] | - | ~ | device 1.1x faster than the host |
| `RenderExploded/assembly/frame-assembled/double/hostdevice` | 28.0 ms | 28.0 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 1.5x faster than the host |
| `RenderExploded/assembly/frame-exploded/double/hostdevice` | 20.7 ms | 20.7 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 0.8x faster than the host |
| `RenderPhysical/csg/frame-metal/float/hostdevice` | 23.7 ms | 23.9 ms | +0.5% | [+0.1%, +0.8%] | - | ~ | device 2.2x faster than the host |
| `RenderPhysical/csg/frame-clear/float/hostdevice` | 45.6 ms | 46.0 ms | +0.8% | [+0.7%, +0.9%] | - | ~ | device 1.9x faster than the host |
| `RenderPhysical/csg/frame-metal/double/hostdevice` | 52.8 ms | 53.2 ms | +0.6% | [-0.1%, +1.4%] | - | ~ | device 1.1x faster than the host |
| `RenderPhysical/csg/frame-clear/double/hostdevice` | 107 ms | 105 ms | -1.7% | [-3.7%, +0.3%] | - | ~ | device 0.9x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.4 ms | +0.7% | [+0.3%, +1.2%] | - | ~ | device 2.2x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.3 ms | 34.4 ms | +0.4% | [+0.2%, +0.6%] | - | ~ | device 1.1x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/float/hostdevice` | 3.38 ms | 3.39 ms | +0.3% | [+0.2%, +0.5%] | - | ~ | device 2.9x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/double/hostdevice` | 7.77 ms | 7.74 ms | -0.3% | [-0.8%, +0.1%] | - | ~ | device 1.4x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 8868.6 s → 8883.1 s (+0.2%), the largest peak 7234 MB → 7234 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.5 s | 14.3 s | -1.4% | 674 MB | 675 MB | +0.0% | ~ |
| `BVHRefit` | 7.7 s | 7.7 s | -0.4% | 582 MB | 583 MB | +0.0% | ~ |
| `BVHUnion` | 26.8 s | 26.5 s | -1.1% | 1099 MB | 1099 MB | -0.0% | ~ |
| `BVHUnionMixed` | 12.0 s | 11.9 s | -0.1% | 692 MB | 692 MB | +0.0% | ~ |
| `ClosestPrimitive` | 179.9 s | 180.3 s | +0.2% | 1648 MB | 1648 MB | +0.0% | ~ |
| `ClosestSurface` | 201.6 s | 201.6 s | -0.0% | 1759 MB | 1759 MB | -0.0% | ~ |
| `ConnectedComponents` | 24.6 s | 24.7 s | +0.6% | 1119 MB | 1120 MB | +0.0% | ~ |
| `Domain` | 69.9 s | 69.4 s | -0.7% | 1172 MB | 1172 MB | +0.0% | ~ |
| `DomainObject` | 67.3 s | 67.9 s | +1.0% | 1132 MB | 1132 MB | +0.0% | ~ |
| `EBGrid` | 21.2 s | 21.3 s | +0.2% | 824 MB | 824 MB | +0.0% | ~ |
| `Fused` | 62.6 s | 63.9 s | +2.0% | 1351 MB | 1351 MB | +0.0% | ~ |
| `LaunchTuning` | 607.1 s | 611.1 s | +0.7% | 4168 MB | 4167 MB | -0.0% | ~ |
| `Mesh` | 23.1 s | 23.1 s | -0.0% | 881 MB | 882 MB | +0.0% | ~ |
| `MeshBuild` | 14.2 s | 14.3 s | +0.6% | 634 MB | 634 MB | +0.0% | ~ |
| `MeshCSG` | 474.8 s | 473.2 s | -0.3% | 6501 MB | 6501 MB | -0.0% | ~ |
| `MeshClosestPoint` | 20.4 s | 20.2 s | -1.4% | 832 MB | 832 MB | +0.0% | ~ |
| `MeshIngest` | 11.6 s | 11.6 s | -0.4% | 605 MB | 605 MB | +0.0% | ~ |
| `MeshReconcile` | 11.6 s | 11.6 s | +0.1% | 582 MB | 583 MB | +0.1% | ~ |
| `MeshTape` | 969.5 s | 968.3 s | -0.1% | 7234 MB | 7234 MB | +0.0% | ~ |
| `PointCloud` | 13.8 s | 13.8 s | -0.3% | 637 MB | 637 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 8.5 s | 8.2 s | -4.1% | 583 MB | 583 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 7.7 s | 7.5 s | -3.2% | 583 MB | 583 MB | +0.0% | ~ |
| `PointCloudWithin` | 11.0 s | 10.9 s | -0.7% | 583 MB | 583 MB | +0.0% | ~ |
| `Profiles` | 11.9 s | 11.9 s | -0.1% | 583 MB | 583 MB | -0.0% | ~ |
| `QueryOrder` | 17.0 s | 17.0 s | -0.3% | 764 MB | 764 MB | +0.0% | ~ |
| `Ray` | 216.9 s | 216.0 s | -0.4% | 4152 MB | 4152 MB | +0.0% | ~ |
| `RayCSG` | 247.9 s | 248.9 s | +0.4% | 4445 MB | 4445 MB | +0.0% | ~ |
| `RayCrossing` | 505.0 s | 506.6 s | +0.3% | 4390 MB | 4390 MB | -0.0% | ~ |
| `RayParticles` | 875.1 s | 878.3 s | +0.4% | 6034 MB | 6034 MB | -0.0% | ~ |
| `RayShell` | 492.2 s | 491.6 s | -0.1% | 5864 MB | 5863 MB | -0.0% | ~ |
| `Regions` | 429.1 s | 424.0 s | -1.2% | 4626 MB | 4626 MB | -0.0% | ~ |
| `Render` | 311.0 s | 312.6 s | +0.5% | 6077 MB | 6076 MB | -0.0% | ~ |
| `RenderExploded` | 617.8 s | 620.2 s | +0.4% | 6828 MB | 6828 MB | -0.0% | ~ |
| `RenderPhysical` | 280.9 s | 287.6 s | +2.4% | 6113 MB | 5934 MB | -2.9% | ~ |
| `RenderSection` | 358.6 s | 360.9 s | +0.7% | 6752 MB | 6751 MB | -0.0% | ~ |
| `RenderSkies` | 289.1 s | 289.8 s | +0.2% | 6225 MB | 6225 MB | -0.0% | ~ |
| `ShapeFamilies` | 24.0 s | 24.0 s | +0.4% | 643 MB | 643 MB | -0.0% | ~ |
| `Shapes` | 23.5 s | 23.6 s | +0.7% | 656 MB | 657 MB | +0.1% | ~ |
| `SphereCloudBVH` | 9.8 s | 9.8 s | +0.2% | 583 MB | 583 MB | +0.1% | ~ |
| `SphereCloudRays` | 208.5 s | 207.6 s | -0.4% | 4162 MB | 4162 MB | +0.0% | ~ |
| `SphereContacts` | 9.2 s | 9.3 s | +1.7% | 583 MB | 583 MB | +0.0% | ~ |
| `SurfaceParts` | 491.2 s | 492.8 s | +0.3% | 4826 MB | 4826 MB | +0.0% | ~ |
| `Tape` | 77.1 s | 75.9 s | -1.6% | 1165 MB | 1165 MB | +0.0% | ~ |
| `TapeBVHUnion` | 51.4 s | 52.2 s | +1.6% | 1106 MB | 1106 MB | +0.0% | ~ |
| `Weld` | 263.7 s | 265.0 s | +0.5% | 4691 MB | 4691 MB | -0.0% | ~ |
| `WeldedUnion` | 196.3 s | 194.5 s | -0.9% | 4059 MB | 4059 MB | -0.0% | ~ |
| **all, in both** | 8868.6 s | 8883.1 s | +0.2% | 7234 MB | 7234 MB | +0.0% | ~ |

Device kernels: 274 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.


The head's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (1 cases): MeshCSG/smooth-fused/firstHit-morton/double/hostdevice

These probes compiled to the same code on both sides and were not run (444 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshBuild (6), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt cuda -->
