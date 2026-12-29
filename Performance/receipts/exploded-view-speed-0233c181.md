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
base: 71a5aa61
base-fingerprint: 0297ef5105f6aa5b5ac968287284f9a155cce6d2
head: d02aba80
head-fingerprint: 0233c181d177da6b975f4f436c07753273c14e8a
cases: 4
rounds: 2
reps: 3
date: 2026-12-29
-->

## Host comparison: green

**Accepted:** -

`d02aba80` against `71a5aa61` (71a5aa61ab9fd158e6a53dc905b2b0671206989b), 2026-12-29.

**VERDICT: no regression (0 major, 0 minor across 4 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 4 cases

- base: ? (?, simd ?, gpu ?, allocator ?)
- head: d02aba80 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `RenderExploded/assembly/frame-assembled/float/host` | - | - | - | - | - | new |  |
| `RenderExploded/assembly/frame-exploded/float/host` | - | - | - | - | - | new |  |
| `RenderExploded/assembly/frame-assembled/double/host` | - | - | - | - | - | new |  |
| `RenderExploded/assembly/frame-exploded/double/host` | - | - | - | - | - | new |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1085.4 s → 1086.5 s (+0.1%), the largest peak 1695 MB → 1692 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.9 s | 9.8 s | -1.1% | 644 MB | 644 MB | -0.0% | ~ |
| `BVHRefit` | 4.6 s | 4.5 s | -2.2% | 569 MB | 569 MB | +0.0% | ~ |
| `BVHUnion` | 19.6 s | 19.6 s | +0.1% | 981 MB | 982 MB | +0.1% | ~ |
| `BVHUnionMixed` | 8.0 s | 7.9 s | -1.2% | 602 MB | 602 MB | +0.0% | ~ |
| `ClosestPrimitive` | 39.1 s | 39.1 s | +0.1% | 1521 MB | 1520 MB | -0.0% | ~ |
| `ClosestSurface` | 32.4 s | 32.8 s | +1.4% | 1331 MB | 1332 MB | +0.1% | ~ |
| `ConnectedComponents` | 18.1 s | 18.2 s | +0.7% | 971 MB | 970 MB | -0.1% | ~ |
| `Domain` | 21.0 s | 21.2 s | +0.6% | 1114 MB | 1113 MB | -0.1% | ~ |
| `DomainObject` | 18.9 s | 19.2 s | +1.6% | 1013 MB | 1012 MB | -0.1% | ~ |
| `EBGrid` | 14.6 s | 14.9 s | +1.5% | 834 MB | 898 MB | +7.7% | ~ |
| `Fused` | 27.2 s | 27.8 s | +2.1% | 1343 MB | 1346 MB | +0.2% | ~ |
| `LaunchTuning` | 43.3 s | 43.8 s | +1.1% | 1338 MB | 1339 MB | +0.1% | ~ |
| `Mesh` | 16.2 s | 16.2 s | +0.2% | 838 MB | 839 MB | +0.1% | ~ |
| `MeshBuild` | 8.7 s | 9.1 s | +5.0% | 588 MB | 588 MB | +0.1% | ~ |
| `MeshCSG` | 47.5 s | 48.2 s | +1.5% | 1436 MB | 1435 MB | -0.0% | ~ |
| `MeshClosestPoint` | 14.5 s | 14.9 s | +3.1% | 836 MB | 838 MB | +0.2% | ~ |
| `MeshIngest` | 7.2 s | 7.5 s | +3.3% | 589 MB | 590 MB | +0.1% | ~ |
| `MeshReconcile` | 7.2 s | 7.1 s | -0.5% | 591 MB | 592 MB | +0.1% | ~ |
| `MeshTape` | 51.7 s | 51.1 s | -1.2% | 1476 MB | 1476 MB | +0.0% | ~ |
| `PointCloud` | 7.7 s | 7.7 s | +0.5% | 588 MB | 589 MB | +0.2% | ~ |
| `PointCloudBVHBuild` | 4.0 s | 4.1 s | +1.1% | 502 MB | 502 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 3.5 s | 3.5 s | -0.7% | 478 MB | 478 MB | +0.0% | ~ |
| `PointCloudWithin` | 5.8 s | 5.7 s | -1.9% | 594 MB | 596 MB | +0.3% | ~ |
| `Profiles` | 4.8 s | 4.8 s | +0.1% | 560 MB | 560 MB | +0.1% | ~ |
| `QueryOrder` | 11.4 s | 11.9 s | +4.0% | 793 MB | 793 MB | +0.1% | ~ |
| `Ray` | 42.6 s | 42.4 s | -0.6% | 1369 MB | 1369 MB | +0.0% | ~ |
| `RayCSG` | 38.1 s | 38.0 s | -0.2% | 1266 MB | 1268 MB | +0.1% | ~ |
| `RayCrossing` | 54.5 s | 53.9 s | -1.0% | 1653 MB | 1653 MB | +0.0% | ~ |
| `RayParticles` | 58.4 s | 56.7 s | -2.9% | 1628 MB | 1630 MB | +0.1% | ~ |
| `RayShell` | 44.3 s | 44.6 s | +0.7% | 1324 MB | 1325 MB | +0.1% | ~ |
| `Regions` | 35.5 s | 35.7 s | +0.6% | 1291 MB | 1294 MB | +0.2% | ~ |
| `Render` | 44.2 s | 44.0 s | -0.5% | 1325 MB | 1327 MB | +0.1% | ~ |
| `RenderExploded` | - | 39.6 s | | - | 1317 MB | | new |
| `RenderPhysical` | 34.9 s | 34.9 s | -0.2% | 1296 MB | 1298 MB | +0.1% | ~ |
| `RenderSection` | 36.8 s | 37.1 s | +0.8% | 1286 MB | 1288 MB | +0.1% | ~ |
| `RenderSkies` | 35.6 s | 35.3 s | -1.0% | 1297 MB | 1298 MB | +0.1% | ~ |
| `ShapeFamilies` | 8.6 s | 8.6 s | +0.6% | 587 MB | 588 MB | +0.2% | ~ |
| `Shapes` | 9.4 s | 9.5 s | +0.9% | 601 MB | 602 MB | +0.1% | ~ |
| `SphereCloudBVH` | 5.1 s | 5.1 s | +0.8% | 588 MB | 588 MB | +0.1% | ~ |
| `SphereCloudRays` | 33.9 s | 33.7 s | -0.6% | 1298 MB | 1299 MB | +0.1% | ~ |
| `SphereContacts` | 4.5 s | 4.6 s | +2.3% | 553 MB | 553 MB | -0.0% | ~ |
| `SurfaceParts` | 50.0 s | 50.3 s | +0.5% | 1695 MB | 1692 MB | -0.2% | ~ |
| `Tape` | 20.3 s | 20.1 s | -1.0% | 1075 MB | 1073 MB | -0.1% | ~ |
| `TapeBVHUnion` | 18.2 s | 18.3 s | +0.3% | 947 MB | 948 MB | +0.1% | ~ |
| `Weld` | 32.6 s | 32.5 s | -0.5% | 1293 MB | 1295 MB | +0.1% | ~ |
| `WeldedUnion` | 31.0 s | 30.9 s | -0.4% | 1293 MB | 1294 MB | +0.0% | ~ |
| **all, in both** | 1085.4 s | 1086.5 s | +0.1% | 1695 MB | 1692 MB | -0.2% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

These probes compiled to the same code on both sides and were not run (408 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshBuild (4), MeshCSG (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), MeshTape (16), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), Render (6), RenderPhysical (4), RenderSection (2), RenderSkies (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

The probes differ between the sides (each side ran its own): Performance/RenderExploded/main.cpp

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 71a5aa61
base-fingerprint: 0297ef5105f6aa5b5ac968287284f9a155cce6d2
head: d02aba80
head-fingerprint: 0233c181d177da6b975f4f436c07753273c14e8a
cases: 4
rounds: 2
reps: 3
date: 2026-12-29
-->

## Device comparison (CUDA): green

**Accepted:** -

`d02aba80` against `71a5aa61` (71a5aa61ab9fd158e6a53dc905b2b0671206989b), 2026-12-29.

**VERDICT: no regression (0 major, 0 minor across 4 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 4 cases

- base: ? (?, simd ?, gpu ?, allocator ?)
- head: d02aba80 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `RenderExploded/assembly/frame-assembled/float/hostdevice` | - | - | - | - | - | new |  |
| `RenderExploded/assembly/frame-exploded/float/hostdevice` | - | - | - | - | - | new |  |
| `RenderExploded/assembly/frame-assembled/double/hostdevice` | - | - | - | - | - | new |  |
| `RenderExploded/assembly/frame-exploded/double/hostdevice` | - | - | - | - | - | new |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 8175.8 s → 8178.2 s (+0.0%), the largest peak 7024 MB → 7025 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.2 s | 14.1 s | -0.6% | 665 MB | 665 MB | +0.1% | ~ |
| `BVHRefit` | 7.6 s | 7.6 s | +0.3% | 573 MB | 574 MB | +0.2% | ~ |
| `BVHUnion` | 25.8 s | 26.4 s | +2.2% | 1090 MB | 1090 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.9 s | 11.9 s | -0.1% | 683 MB | 683 MB | +0.0% | ~ |
| `ClosestPrimitive` | 183.1 s | 180.1 s | -1.6% | 1648 MB | 1648 MB | +0.0% | ~ |
| `ClosestSurface` | 202.4 s | 205.7 s | +1.6% | 1759 MB | 1759 MB | +0.0% | ~ |
| `ConnectedComponents` | 24.1 s | 24.3 s | +0.8% | 1110 MB | 1111 MB | +0.1% | ~ |
| `Domain` | 69.0 s | 69.1 s | +0.2% | 1163 MB | 1163 MB | +0.1% | ~ |
| `DomainObject` | 67.3 s | 67.3 s | +0.0% | 1123 MB | 1123 MB | +0.0% | ~ |
| `EBGrid` | 20.8 s | 21.3 s | +2.2% | 814 MB | 815 MB | +0.0% | ~ |
| `Fused` | 62.7 s | 62.4 s | -0.4% | 1341 MB | 1342 MB | +0.1% | ~ |
| `LaunchTuning` | 611.8 s | 601.0 s | -1.8% | 4157 MB | 4157 MB | +0.0% | ~ |
| `Mesh` | 22.6 s | 23.0 s | +1.6% | 872 MB | 873 MB | +0.1% | ~ |
| `MeshBuild` | 13.9 s | 14.2 s | +1.9% | 624 MB | 625 MB | +0.1% | ~ |
| `MeshCSG` | 465.2 s | 469.0 s | +0.8% | 6294 MB | 6294 MB | +0.0% | ~ |
| `MeshClosestPoint` | 19.7 s | 20.1 s | +1.9% | 823 MB | 823 MB | +0.1% | ~ |
| `MeshIngest` | 11.3 s | 11.7 s | +3.8% | 596 MB | 596 MB | +0.1% | ~ |
| `MeshReconcile` | 11.3 s | 11.0 s | -2.0% | 573 MB | 574 MB | +0.2% | ~ |
| `MeshTape` | 953.9 s | 960.3 s | +0.7% | 7024 MB | 7025 MB | +0.0% | ~ |
| `PointCloud` | 13.9 s | 13.5 s | -3.5% | 627 MB | 628 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 8.0 s | 8.1 s | +1.2% | 573 MB | 574 MB | +0.2% | ~ |
| `PointCloudHashGridBuild` | 7.2 s | 7.3 s | +2.0% | 573 MB | 574 MB | +0.2% | ~ |
| `PointCloudWithin` | 10.6 s | 10.7 s | +1.4% | 573 MB | 574 MB | +0.2% | ~ |
| `Profiles` | 11.7 s | 11.6 s | -0.8% | 573 MB | 574 MB | +0.2% | ~ |
| `QueryOrder` | 17.3 s | 16.9 s | -1.9% | 755 MB | 755 MB | +0.1% | ~ |
| `Ray` | 213.2 s | 215.3 s | +1.0% | 4060 MB | 4060 MB | -0.0% | ~ |
| `RayCSG` | 246.1 s | 244.2 s | -0.8% | 4346 MB | 4346 MB | -0.0% | ~ |
| `RayCrossing` | 509.9 s | 506.1 s | -0.8% | 4437 MB | 4438 MB | +0.0% | ~ |
| `RayParticles` | 857.1 s | 864.2 s | +0.8% | 6024 MB | 6024 MB | +0.0% | ~ |
| `RayShell` | 492.6 s | 494.5 s | +0.4% | 5855 MB | 5855 MB | +0.0% | ~ |
| `Regions` | 426.5 s | 426.2 s | -0.1% | 4603 MB | 4626 MB | +0.5% | ~ |
| `Render` | 303.7 s | 300.5 s | -1.0% | 6061 MB | 6062 MB | +0.0% | ~ |
| `RenderExploded` | - | 614.2 s | | - | 7021 MB | | new |
| `RenderPhysical` | 272.9 s | 264.9 s | -2.9% | 5678 MB | 5678 MB | +0.0% | ~ |
| `RenderSection` | 351.2 s | 361.0 s | +2.8% | 6943 MB | 6943 MB | -0.0% | ~ |
| `RenderSkies` | 284.2 s | 285.4 s | +0.4% | 6028 MB | 6028 MB | +0.0% | ~ |
| `ShapeFamilies` | 22.5 s | 24.1 s | +7.4% | 633 MB | 634 MB | +0.1% | ~ |
| `Shapes` | 22.8 s | 24.4 s | +6.9% | 647 MB | 647 MB | +0.1% | ~ |
| `SphereCloudBVH` | 9.9 s | 9.7 s | -2.6% | 573 MB | 574 MB | +0.2% | ~ |
| `SphereCloudRays` | 203.3 s | 206.6 s | +1.6% | 4218 MB | 4218 MB | +0.0% | ~ |
| `SphereContacts` | 9.5 s | 8.9 s | -6.4% | 573 MB | 574 MB | +0.2% | ~ |
| `SurfaceParts` | 468.9 s | 485.9 s | +3.6% | 4818 MB | 4818 MB | -0.0% | ~ |
| `Tape` | 74.3 s | 76.5 s | +2.9% | 1156 MB | 1156 MB | +0.1% | ~ |
| `TapeBVHUnion` | 55.4 s | 52.5 s | -5.2% | 1096 MB | 1097 MB | +0.1% | ~ |
| `Weld` | 278.5 s | 261.8 s | -6.0% | 4687 MB | 4686 MB | -0.0% | ~ |
| `WeldedUnion` | 205.8 s | 196.8 s | -4.4% | 4129 MB | 4129 MB | -0.0% | ~ |
| **all, in both** | 8175.8 s | 8178.2 s | +0.0% | 7024 MB | 7025 MB | +0.0% | ~ |

Device kernels: 270 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 4 new, 0 gone. Spills are bytes stored/loaded per thread.


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

These probes compiled to the same code on both sides and were not run (492 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshBuild (6), MeshCSG (18), MeshClosestPoint (4), MeshReconcile (2), MeshTape (16), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), Render (6), RenderPhysical (4), RenderSection (2), RenderSkies (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

The probes differ between the sides (each side ran its own): Performance/RenderExploded/main.cpp

<!-- END receipt cuda -->
