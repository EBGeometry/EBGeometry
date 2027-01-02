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
base: c3e6707c
base-fingerprint: 84999527d3908a9975ef20f7d7bd78c6e6dbe5cd
head: a5e29867
head-fingerprint: 2dc9b98d52447a1c59b0baef3e912eb27ceb68d3
cases: 0
rounds: 2
reps: 3
date: 2027-01-02
-->

## Host comparison: green

**Accepted:** -

`a5e29867` against `c3e6707c` (c3e6707c4416817040311eefaa9176d9c8d9470c), 2027-01-02.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1143.4 s → 1137.7 s (-0.5%), the largest peak 1691 MB → 1688 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.9 s | 9.8 s | -1.4% | 646 MB | 646 MB | +0.1% | ~ |
| `BVHRefit` | 4.5 s | 4.4 s | -1.6% | 570 MB | 571 MB | +0.2% | ~ |
| `BVHUnion` | 19.9 s | 20.0 s | +0.3% | 983 MB | 984 MB | +0.0% | ~ |
| `BVHUnionMixed` | 8.0 s | 7.9 s | -2.1% | 603 MB | 604 MB | +0.2% | ~ |
| `ClosestPrimitive` | 40.2 s | 38.8 s | -3.5% | 1522 MB | 1522 MB | +0.0% | ~ |
| `ClosestSurface` | 33.6 s | 32.9 s | -2.1% | 1337 MB | 1338 MB | +0.1% | ~ |
| `ConnectedComponents` | 18.3 s | 18.1 s | -0.8% | 970 MB | 970 MB | +0.1% | ~ |
| `Domain` | 21.4 s | 21.5 s | +0.2% | 1113 MB | 1113 MB | +0.1% | ~ |
| `DomainObject` | 19.5 s | 18.9 s | -3.1% | 1013 MB | 1012 MB | -0.0% | ~ |
| `EBGrid` | 15.2 s | 14.8 s | -2.5% | 900 MB | 900 MB | +0.0% | ~ |
| `Fused` | 28.1 s | 27.8 s | -1.0% | 1350 MB | 1352 MB | +0.1% | ~ |
| `LaunchTuning` | 44.5 s | 43.8 s | -1.8% | 1344 MB | 1345 MB | +0.0% | ~ |
| `Mesh` | 16.4 s | 16.3 s | -0.9% | 843 MB | 842 MB | -0.0% | ~ |
| `MeshBuild` | 9.1 s | 9.1 s | -0.7% | 591 MB | 591 MB | +0.0% | ~ |
| `MeshCSG` | 50.0 s | 49.3 s | -1.4% | 1447 MB | 1447 MB | +0.0% | ~ |
| `MeshClosestPoint` | 14.9 s | 14.4 s | -3.0% | 841 MB | 841 MB | +0.0% | ~ |
| `MeshIngest` | 7.4 s | 7.4 s | +0.5% | 592 MB | 592 MB | +0.0% | ~ |
| `MeshReconcile` | 7.2 s | 7.1 s | -1.1% | 594 MB | 594 MB | -0.0% | ~ |
| `MeshTape` | 53.0 s | 53.7 s | +1.3% | 1558 MB | 1557 MB | -0.1% | ~ |
| `PointCloud` | 7.7 s | 7.8 s | +1.1% | 591 MB | 592 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 4.0 s | 4.0 s | -1.7% | 504 MB | 504 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 3.6 s | 3.6 s | -0.6% | 480 MB | 480 MB | +0.1% | ~ |
| `PointCloudWithin` | 5.9 s | 5.8 s | -2.8% | 598 MB | 598 MB | -0.1% | ~ |
| `Profiles` | 4.8 s | 4.9 s | +0.4% | 562 MB | 563 MB | +0.1% | ~ |
| `QueryOrder` | 11.7 s | 11.9 s | +1.5% | 795 MB | 795 MB | +0.0% | ~ |
| `Ray` | 42.5 s | 42.5 s | -0.0% | 1371 MB | 1372 MB | +0.1% | ~ |
| `RayCSG` | 38.5 s | 38.3 s | -0.5% | 1275 MB | 1275 MB | -0.0% | ~ |
| `RayCrossing` | 54.5 s | 54.4 s | -0.2% | 1661 MB | 1662 MB | +0.0% | ~ |
| `RayParticles` | 57.5 s | 57.2 s | -0.6% | 1635 MB | 1635 MB | +0.0% | ~ |
| `RayShell` | 44.6 s | 45.2 s | +1.4% | 1331 MB | 1331 MB | +0.0% | ~ |
| `Regions` | 35.8 s | 35.5 s | -0.9% | 1299 MB | 1298 MB | -0.1% | ~ |
| `Render` | 46.1 s | 45.4 s | -1.4% | 1339 MB | 1338 MB | -0.0% | ~ |
| `RenderExploded` | 42.1 s | 41.5 s | -1.4% | 1320 MB | 1320 MB | -0.0% | ~ |
| `RenderPhysical` | 35.5 s | 35.3 s | -0.5% | 1302 MB | 1302 MB | -0.0% | ~ |
| `RenderSection` | 37.0 s | 37.7 s | +1.8% | 1292 MB | 1291 MB | -0.0% | ~ |
| `RenderSkies` | 35.8 s | 35.6 s | -0.5% | 1302 MB | 1302 MB | -0.0% | ~ |
| `ShapeFamilies` | 8.6 s | 8.8 s | +2.4% | 590 MB | 590 MB | +0.0% | ~ |
| `Shapes` | 9.5 s | 9.5 s | -0.1% | 603 MB | 604 MB | +0.0% | ~ |
| `SphereCloudBVH` | 5.1 s | 5.1 s | -0.6% | 590 MB | 590 MB | +0.0% | ~ |
| `SphereCloudRays` | 34.0 s | 34.4 s | +1.1% | 1305 MB | 1306 MB | +0.1% | ~ |
| `SphereContacts` | 4.6 s | 4.6 s | +0.5% | 556 MB | 556 MB | +0.1% | ~ |
| `SurfaceParts` | 50.4 s | 50.7 s | +0.4% | 1691 MB | 1688 MB | -0.2% | ~ |
| `Tape` | 20.6 s | 20.4 s | -0.9% | 1074 MB | 1074 MB | +0.0% | ~ |
| `TapeBVHUnion` | 18.2 s | 18.2 s | -0.0% | 948 MB | 948 MB | -0.0% | ~ |
| `Weld` | 32.7 s | 32.7 s | +0.2% | 1301 MB | 1301 MB | +0.0% | ~ |
| `WeldedUnion` | 30.9 s | 31.1 s | +0.5% | 1295 MB | 1296 MB | +0.0% | ~ |
| **all, in both** | 1143.4 s | 1137.7 s | -0.5% | 1691 MB | 1688 MB | -0.2% | ~ |


These probes compiled to the same code on both sides and were not run (412 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshBuild (4), MeshCSG (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), MeshTape (16), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), Render (6), RenderExploded (4), RenderPhysical (4), RenderSection (2), RenderSkies (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: c3e6707c
base-fingerprint: 84999527d3908a9975ef20f7d7bd78c6e6dbe5cd
head: a5e29867
head-fingerprint: 2dc9b98d52447a1c59b0baef3e912eb27ceb68d3
cases: 0
rounds: 2
reps: 3
date: 2027-01-02
-->

## Device comparison (CUDA): green

**Accepted:** -

`a5e29867` against `c3e6707c` (c3e6707c4416817040311eefaa9176d9c8d9470c), 2027-01-02.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 8811.5 s → 8821.0 s (+0.1%), the largest peak 7026 MB → 7026 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.4 s | 14.2 s | -1.1% | 673 MB | 674 MB | +0.0% | ~ |
| `BVHRefit` | 7.6 s | 7.7 s | +1.9% | 579 MB | 579 MB | +0.1% | ~ |
| `BVHUnion` | 26.9 s | 26.2 s | -2.4% | 1098 MB | 1098 MB | +0.0% | ~ |
| `BVHUnionMixed` | 12.0 s | 11.8 s | -1.7% | 691 MB | 691 MB | +0.0% | ~ |
| `ClosestPrimitive` | 183.1 s | 181.7 s | -0.7% | 1648 MB | 1648 MB | -0.0% | ~ |
| `ClosestSurface` | 204.3 s | 202.8 s | -0.7% | 1759 MB | 1759 MB | +0.0% | ~ |
| `ConnectedComponents` | 24.5 s | 24.5 s | +0.0% | 1118 MB | 1119 MB | +0.0% | ~ |
| `Domain` | 69.1 s | 69.5 s | +0.6% | 1170 MB | 1171 MB | +0.0% | ~ |
| `DomainObject` | 67.6 s | 67.5 s | -0.1% | 1131 MB | 1132 MB | +0.0% | ~ |
| `EBGrid` | 21.1 s | 21.4 s | +1.5% | 823 MB | 822 MB | -0.0% | ~ |
| `Fused` | 62.7 s | 63.2 s | +0.9% | 1350 MB | 1350 MB | +0.0% | ~ |
| `LaunchTuning` | 604.4 s | 610.6 s | +1.0% | 4158 MB | 4158 MB | -0.0% | ~ |
| `Mesh` | 22.7 s | 22.9 s | +0.8% | 880 MB | 880 MB | +0.0% | ~ |
| `MeshBuild` | 14.5 s | 14.3 s | -1.4% | 633 MB | 633 MB | +0.0% | ~ |
| `MeshCSG` | 468.3 s | 472.9 s | +1.0% | 6296 MB | 6296 MB | +0.0% | ~ |
| `MeshClosestPoint` | 20.1 s | 20.0 s | -0.3% | 831 MB | 832 MB | +0.0% | ~ |
| `MeshIngest` | 11.7 s | 11.9 s | +1.3% | 604 MB | 604 MB | +0.0% | ~ |
| `MeshReconcile` | 11.1 s | 11.4 s | +2.1% | 582 MB | 582 MB | +0.0% | ~ |
| `MeshTape` | 959.2 s | 959.3 s | +0.0% | 7026 MB | 7026 MB | -0.0% | ~ |
| `PointCloud` | 13.8 s | 13.9 s | +0.5% | 636 MB | 635 MB | -0.0% | ~ |
| `PointCloudBVHBuild` | 8.5 s | 8.3 s | -1.6% | 579 MB | 580 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 7.5 s | 7.5 s | -0.8% | 579 MB | 580 MB | +0.1% | ~ |
| `PointCloudWithin` | 10.7 s | 10.7 s | +0.6% | 579 MB | 580 MB | +0.1% | ~ |
| `Profiles` | 11.9 s | 11.7 s | -1.4% | 579 MB | 580 MB | +0.1% | ~ |
| `QueryOrder` | 16.9 s | 17.1 s | +1.0% | 763 MB | 764 MB | +0.0% | ~ |
| `Ray` | 212.4 s | 212.4 s | -0.0% | 4060 MB | 4060 MB | -0.0% | ~ |
| `RayCSG` | 246.8 s | 244.8 s | -0.8% | 4346 MB | 4346 MB | +0.0% | ~ |
| `RayCrossing` | 503.8 s | 503.6 s | -0.0% | 4438 MB | 4438 MB | +0.0% | ~ |
| `RayParticles` | 867.8 s | 862.4 s | -0.6% | 6025 MB | 6024 MB | -0.0% | ~ |
| `RayShell` | 489.6 s | 492.2 s | +0.5% | 5855 MB | 5855 MB | -0.0% | ~ |
| `Regions` | 424.0 s | 424.4 s | +0.1% | 4627 MB | 4604 MB | -0.5% | ~ |
| `Render` | 303.0 s | 304.4 s | +0.5% | 6066 MB | 6066 MB | +0.0% | ~ |
| `RenderExploded` | 616.3 s | 613.5 s | -0.4% | 7026 MB | 7020 MB | -0.1% | ~ |
| `RenderPhysical` | 276.2 s | 275.5 s | -0.3% | 6025 MB | 6025 MB | +0.0% | ~ |
| `RenderSection` | 359.0 s | 362.4 s | +1.0% | 6940 MB | 6940 MB | +0.0% | ~ |
| `RenderSkies` | 287.0 s | 289.3 s | +0.8% | 6027 MB | 6027 MB | -0.0% | ~ |
| `ShapeFamilies` | 23.6 s | 23.8 s | +0.6% | 642 MB | 642 MB | +0.0% | ~ |
| `Shapes` | 23.7 s | 23.8 s | +0.1% | 655 MB | 655 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.8 s | 10.2 s | +4.0% | 580 MB | 580 MB | +0.1% | ~ |
| `SphereCloudRays` | 207.7 s | 206.9 s | -0.4% | 4219 MB | 4219 MB | -0.0% | ~ |
| `SphereContacts` | 9.1 s | 9.3 s | +2.0% | 579 MB | 579 MB | +0.1% | ~ |
| `SurfaceParts` | 488.9 s | 489.1 s | +0.0% | 4817 MB | 4818 MB | +0.0% | ~ |
| `Tape` | 75.6 s | 77.2 s | +2.1% | 1164 MB | 1164 MB | +0.0% | ~ |
| `TapeBVHUnion` | 52.5 s | 51.9 s | -1.0% | 1104 MB | 1105 MB | +0.0% | ~ |
| `Weld` | 263.6 s | 263.8 s | +0.1% | 4687 MB | 4686 MB | -0.0% | ~ |
| `WeldedUnion` | 196.7 s | 197.0 s | +0.1% | 4128 MB | 4129 MB | +0.0% | ~ |
| **all, in both** | 8811.5 s | 8821.0 s | +0.1% | 7026 MB | 7026 MB | -0.0% | ~ |

Device kernels: 274 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.


These probes compiled to the same code on both sides and were not run (496 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshBuild (6), MeshCSG (18), MeshClosestPoint (4), MeshReconcile (2), MeshTape (16), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), Render (6), RenderExploded (4), RenderPhysical (4), RenderSection (2), RenderSkies (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt cuda -->
