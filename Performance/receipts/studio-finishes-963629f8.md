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
head: a053da37
head-fingerprint: 963629f8476be05b6e18636e20e92a1162edc203
cases: 42
rounds: 2
reps: 3
date: 2026-12-28
-->

## Host comparison: green

**Accepted:** -

`a053da37` against `71a5aa61` (71a5aa61ab9fd158e6a53dc905b2b0671206989b), 2026-12-28.

**VERDICT: no regression (0 major, 0 minor across 42 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 42 cases

- base: 71a5aa61 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: a053da37 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 25.3 ms | 25.2 ms | -0.3% | [-0.5%, -0.2%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.4 ms | 15.4 ms | +0.0% | [-0.8%, +0.8%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 318 ms | 318 ms | +0.0% | [-0.5%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 230 ms | 230 ms | -0.1% | [-0.1%, -0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.5 ms | 89.6 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ | tape/fused 3.55x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.5 ms | 80.6 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ | tape/fused 2.86x |
| `MeshCSG/union-tape/firstHit/double/host` | 27.8 ms | 28.2 ms | +1.4% | [+0.6%, +2.1%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 16.9 ms | 16.9 ms | -0.1% | [-0.8%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 352 ms | 353 ms | +0.3% | [-0.2%, +0.7%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 245 ms | 250 ms | +2.1% | [-0.4%, +4.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 96.3 ms | 96.6 ms | +0.4% | [-1.1%, +1.9%] | +0.0% | ~ | tape/fused 3.65x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.8 ms | 86.8 ms | +0.0% | [-0.7%, +0.8%] | +0.0% | ~ | tape/fused 2.89x |
| `MeshTape/mesh/firstHit/float/host` | 43.0 ms | 43.0 ms | +0.2% | [-0.6%, +0.9%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 42.9 ms | 43.0 ms | +0.4% | [+0.1%, +0.6%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 17.8 ms | 18.1 ms | +1.8% | [+0.7%, +3.0%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 74.2 ms | 74.2 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ | mesh/tape 0.58x |
| `MeshTape/tape/firstCrossing/float/host` | 45.4 ms | 45.3 ms | -0.2% | [-0.7%, +0.3%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/float/host` | 24.1 ms | 24.1 ms | -0.1% | [-0.6%, +0.3%] | +0.0% | ~ | mesh/tape 0.75x |
| `MeshTape/view/firstHit/float/host` | 76.9 ms | 76.8 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | mesh/view 0.56x |
| `MeshTape/view/frame/float/host` | 25.7 ms | 25.4 ms | -1.4% | [-5.1%, +2.6%] | +0.0% | ~ | mesh/view 0.71x (was 0.69x) |
| `MeshTape/mesh/firstHit/double/host` | 48.0 ms | 48.0 ms | -0.0% | [-0.5%, +0.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 48.0 ms | 48.2 ms | +0.3% | [-0.1%, +0.6%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 19.8 ms | 19.5 ms | -1.5% | [-1.8%, -1.2%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 80.8 ms | 80.6 ms | -0.3% | [-0.7%, +0.0%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/double/host` | 50.4 ms | 53.4 ms | +5.8% | [-1.7%, +13.5%] | +0.0% | ~ | mesh/tape 0.90x (was 0.95x) |
| `MeshTape/tape/frame/double/host` | 26.1 ms | 26.0 ms | -0.4% | [-1.3%, +0.5%] | +0.0% | ~ | mesh/tape 0.75x |
| `MeshTape/view/firstHit/double/host` | 83.5 ms | 83.7 ms | +0.3% | [-0.1%, +0.7%] | +0.0% | ~ | mesh/view 0.57x |
| `MeshTape/view/frame/double/host` | 28.3 ms | 28.5 ms | +0.5% | [+0.3%, +0.8%] | +0.0% | ~ | mesh/view 0.68x |
| `Render/csg/frame/float/host` | 13.3 ms | 13.2 ms | -0.9% | [-1.9%, +0.2%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.3 ms | 13.2 ms | -1.1% | [-2.3%, +0.2%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 17.9 ms | 17.9 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.2 ms | 14.0 ms | -1.1% | [-1.6%, -0.6%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.8 ms | 13.8 ms | -0.2% | [-0.7%, +0.3%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.7 ms | 19.6 ms | -0.4% | [-1.4%, +0.7%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/float/host` | 85.5 ms | 86.2 ms | +0.9% | [+0.6%, +1.2%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/float/host` | 146 ms | 144 ms | -1.1% | [-2.4%, +0.3%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/double/host` | 92.8 ms | 92.8 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/double/host` | 157 ms | 157 ms | +0.2% | [-0.0%, +0.4%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 68.1 ms | 67.8 ms | -0.3% | [-0.7%, -0.0%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 70.2 ms | 70.3 ms | +0.2% | [-0.0%, +1.2%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/float/host` | 17.4 ms | 17.7 ms | +1.5% | [-0.3%, +3.4%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/double/host` | 18.4 ms | 18.5 ms | +0.4% | [-0.2%, +1.1%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1082.6 s → 1075.7 s (-0.6%), the largest peak 1696 MB → 1697 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.8 s | 9.7 s | -0.6% | 644 MB | 645 MB | +0.2% | ~ |
| `BVHRefit` | 4.5 s | 4.5 s | -0.7% | 569 MB | 571 MB | +0.3% | ~ |
| `BVHUnion` | 19.5 s | 19.5 s | -0.2% | 981 MB | 983 MB | +0.2% | ~ |
| `BVHUnionMixed` | 7.9 s | 7.9 s | -0.8% | 602 MB | 603 MB | +0.2% | ~ |
| `ClosestPrimitive` | 38.8 s | 38.4 s | -1.0% | 1520 MB | 1522 MB | +0.1% | ~ |
| `ClosestSurface` | 32.9 s | 32.1 s | -2.3% | 1331 MB | 1336 MB | +0.4% | ~ |
| `ConnectedComponents` | 18.0 s | 17.9 s | -0.9% | 971 MB | 971 MB | +0.0% | ~ |
| `Domain` | 20.9 s | 20.8 s | -0.6% | 1114 MB | 1114 MB | -0.0% | ~ |
| `DomainObject` | 18.7 s | 18.7 s | -0.1% | 1013 MB | 1014 MB | +0.0% | ~ |
| `EBGrid` | 14.6 s | 14.5 s | -0.7% | 834 MB | 836 MB | +0.3% | ~ |
| `Fused` | 27.4 s | 27.2 s | -0.9% | 1345 MB | 1349 MB | +0.3% | ~ |
| `LaunchTuning` | 44.6 s | 43.2 s | -3.2% | 1338 MB | 1342 MB | +0.2% | ~ |
| `Mesh` | 16.1 s | 15.9 s | -1.5% | 838 MB | 840 MB | +0.3% | ~ |
| `MeshBuild` | 8.9 s | 8.7 s | -2.4% | 588 MB | 590 MB | +0.3% | ~ |
| `MeshCSG` | 47.5 s | 47.0 s | -1.1% | 1435 MB | 1437 MB | +0.1% | ~ |
| `MeshClosestPoint` | 14.7 s | 14.5 s | -1.0% | 836 MB | 839 MB | +0.3% | ~ |
| `MeshIngest` | 7.3 s | 7.2 s | -1.1% | 589 MB | 591 MB | +0.3% | ~ |
| `MeshReconcile` | 7.2 s | 7.2 s | -0.7% | 591 MB | 593 MB | +0.3% | ~ |
| `MeshTape` | 51.2 s | 50.6 s | -1.3% | 1476 MB | 1480 MB | +0.3% | ~ |
| `PointCloud` | 7.8 s | 7.8 s | +0.3% | 588 MB | 590 MB | +0.3% | ~ |
| `PointCloudBVHBuild` | 4.0 s | 4.0 s | -0.4% | 502 MB | 503 MB | +0.3% | ~ |
| `PointCloudHashGridBuild` | 3.5 s | 3.5 s | -0.2% | 478 MB | 479 MB | +0.2% | ~ |
| `PointCloudWithin` | 5.7 s | 5.8 s | +0.3% | 594 MB | 596 MB | +0.3% | ~ |
| `Profiles` | 4.9 s | 4.8 s | -0.6% | 560 MB | 562 MB | +0.3% | ~ |
| `QueryOrder` | 11.5 s | 11.5 s | +0.0% | 793 MB | 794 MB | +0.2% | ~ |
| `Ray` | 42.4 s | 42.3 s | -0.2% | 1369 MB | 1370 MB | +0.1% | ~ |
| `RayCSG` | 37.7 s | 38.4 s | +1.9% | 1267 MB | 1271 MB | +0.4% | ~ |
| `RayCrossing` | 53.8 s | 53.6 s | -0.3% | 1653 MB | 1660 MB | +0.4% | ~ |
| `RayParticles` | 57.2 s | 56.5 s | -1.3% | 1628 MB | 1633 MB | +0.3% | ~ |
| `RayShell` | 43.9 s | 44.3 s | +0.9% | 1324 MB | 1327 MB | +0.2% | ~ |
| `Regions` | 36.2 s | 35.2 s | -2.6% | 1290 MB | 1295 MB | +0.4% | ~ |
| `Render` | 44.0 s | 43.8 s | -0.5% | 1325 MB | 1329 MB | +0.3% | ~ |
| `RenderPhysical` | 34.9 s | 35.4 s | +1.6% | 1297 MB | 1300 MB | +0.3% | ~ |
| `RenderSection` | 36.5 s | 36.2 s | -0.6% | 1286 MB | 1290 MB | +0.3% | ~ |
| `RenderSkies` | 34.9 s | 35.2 s | +1.0% | 1296 MB | 1300 MB | +0.3% | ~ |
| `ShapeFamilies` | 8.5 s | 8.5 s | +0.0% | 587 MB | 588 MB | +0.3% | ~ |
| `Shapes` | 9.6 s | 9.5 s | -1.0% | 601 MB | 603 MB | +0.3% | ~ |
| `SphereCloudBVH` | 5.1 s | 5.0 s | -1.8% | 588 MB | 589 MB | +0.3% | ~ |
| `SphereCloudRays` | 33.9 s | 33.8 s | -0.3% | 1298 MB | 1301 MB | +0.3% | ~ |
| `SphereContacts` | 4.6 s | 4.5 s | -2.1% | 553 MB | 555 MB | +0.4% | ~ |
| `SurfaceParts` | 49.6 s | 49.5 s | -0.2% | 1696 MB | 1697 MB | +0.0% | ~ |
| `Tape` | 20.1 s | 20.0 s | -0.1% | 1074 MB | 1075 MB | +0.1% | ~ |
| `TapeBVHUnion` | 18.4 s | 18.1 s | -1.5% | 948 MB | 948 MB | +0.0% | ~ |
| `Weld` | 32.5 s | 32.3 s | -0.6% | 1294 MB | 1297 MB | +0.3% | ~ |
| `WeldedUnion` | 30.8 s | 30.5 s | -0.9% | 1293 MB | 1296 MB | +0.2% | ~ |
| **all, in both** | 1082.6 s | 1075.7 s | -0.6% | 1696 MB | 1697 MB | +0.0% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (1 cases): RenderSection/assembly/frame-section/double/host

These probes compiled to the same code on both sides and were not run (366 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshBuild (4), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 71a5aa61
base-fingerprint: 0297ef5105f6aa5b5ac968287284f9a155cce6d2
head: 06bd3941
head-fingerprint: 963629f8476be05b6e18636e20e92a1162edc203
cases: 48
rounds: 2
reps: 3
date: 2026-12-28
-->

## Device comparison (CUDA): green

**Accepted:** -

`06bd3941` against `71a5aa61` (71a5aa61ab9fd158e6a53dc905b2b0671206989b), 2026-12-28.

**VERDICT: no regression (0 major, 0 minor across 48 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 48 cases

- base: 71a5aa61 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 06bd3941 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.05 ms | 2.04 ms | -0.3% | [-0.8%, +0.2%] | - | ~ | device 4.2x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.45 ms | 3.47 ms | +0.5% | [-0.2%, +1.1%] | - | ~ | device 3.0x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.09 ms | 6.07 ms | -0.3% | [-0.7%, +0.0%] | - | ~ | device 3.9x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.5 ms | 64.0 ms | +0.8% | [+0.4%, +1.1%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 94.2 ms | 92.8 ms | -1.4% | [-3.6%, +0.7%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 239 ms | 237 ms | -1.0% | [-1.4%, -0.5%] | - | ~ | device 3.5x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 18.4 ms | 18.3 ms | -0.8% | [-1.5%, -0.1%] | - | ~ | device 2.6x faster than the host; tape/fused 3.50x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 20.2 ms | 20.3 ms | +0.7% | [-1.2%, +2.5%] | - | ~ | device 2.8x faster than the host; tape/fused 4.57x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 50.2 ms | 49.7 ms | -1.1% | [-2.5%, +0.4%] | - | ~ | device 5.0x faster than the host; tape/fused 4.76x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 20.5 ms | 20.6 ms | +0.5% | [-1.2%, +2.3%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 37.6 ms | 38.4 ms | +2.1% | [+0.0%, +4.3%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 40.8 ms | 41.0 ms | +0.5% | [-3.2%, +4.5%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 528 ms | 514 ms | -2.7% | [-3.2%, -2.2%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 855 ms | 840 ms | -1.7% | [-2.2%, -1.3%] | - | ~ | device 0.3x faster than the host (was 0.3x) |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.95 s | 1.96 s | +0.6% | [-0.0%, +1.1%] | - | ~ | device 0.5x faster than the host (was 0.4x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 181 ms | 182 ms | +0.4% | [-2.0%, +2.7%] | - | ~ | device 0.3x faster than the host; tape/fused 2.83x (was 2.92x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 285 ms | 285 ms | +0.1% | [-5.6%, +5.7%] | - | ~ | device 0.2x faster than the host; tape/fused 2.95x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 486 ms | 486 ms | +0.0% | [-4.3%, +3.9%] | - | ~ | device 0.5x faster than the host; tape/fused 4.03x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.27 ms | 1.27 ms | +0.1% | [-0.7%, +0.8%] | - | ~ | device 8.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.27 ms | 1.27 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 8.7x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.11 ms | 2.11 ms | +0.2% | [-0.5%, +0.9%] | - | ~ | device 5.4x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.50 ms | 3.50 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 5.6x faster than the host; mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.38 ms | 2.38 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.09 ms | 4.06 ms | -0.8% | [-0.9%, -0.7%] | - | ~ | device 3.7x faster than the host; mesh/tape 0.52x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.73 ms | 3.74 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 5.3x faster than the host; mesh/view 0.34x |
| `MeshTape/view/frame/float/hostdevice` | 5.33 ms | 5.31 ms | -0.3% | [-0.7%, +0.1%] | - | ~ | device 3.1x faster than the host; mesh/view 0.40x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 28.1 ms | 28.0 ms | -0.5% | [-1.4%, +0.5%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 28.1 ms | 27.9 ms | -0.8% | [-1.2%, -0.3%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.2 ms | 24.1 ms | -0.3% | [-0.7%, +0.0%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.2 ms | 40.2 ms | -0.0% | [-0.6%, +0.5%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.2 ms | 28.3 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 30.9 ms | 31.0 ms | +0.5% | [-0.5%, +1.5%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.4 ms | 40.4 ms | +0.1% | [-0.4%, +0.5%] | - | ~ | device 0.5x faster than the host; mesh/view 0.69x |
| `MeshTape/view/frame/double/hostdevice` | 33.5 ms | 33.7 ms | +0.6% | [+0.4%, +0.8%] | - | ~ | device 0.5x faster than the host; mesh/view 0.71x |
| `Render/csg/frame/float/hostdevice` | 2.59 ms | 2.59 ms | +0.2% | [+0.1%, +0.4%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.57 ms | 2.58 ms | +0.2% | [-0.2%, +0.6%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.12 ms | 2.11 ms | -0.7% | [-1.1%, -0.2%] | - | ~ | device 5.4x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.74 ms | 5.75 ms | +0.2% | [+0.2%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.74 ms | 5.74 ms | -0.1% | [-0.4%, +0.1%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 24.1 ms | 24.3 ms | +0.8% | [+0.5%, +1.1%] | - | ~ | device 0.5x faster than the host |
| `RenderPhysical/csg/frame-metal/float/hostdevice` | 25.0 ms | 24.9 ms | -0.3% | [-0.5%, -0.2%] | - | ~ | device 2.1x faster than the host |
| `RenderPhysical/csg/frame-clear/float/hostdevice` | 45.0 ms | 45.1 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 1.9x faster than the host |
| `RenderPhysical/csg/frame-metal/double/hostdevice` | 54.5 ms | 54.8 ms | +0.7% | [+0.1%, +1.3%] | - | ~ | device 1.0x faster than the host |
| `RenderPhysical/csg/frame-clear/double/hostdevice` | 105 ms | 104 ms | -1.5% | [-2.6%, -0.5%] | - | ~ | device 0.9x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.4 ms | +0.4% | [+0.1%, +0.7%] | - | ~ | device 2.2x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.5 ms | 34.4 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 1.1x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/float/hostdevice` | 3.39 ms | 3.39 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 2.9x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/double/hostdevice` | 7.73 ms | 7.74 ms | +0.1% | [-0.6%, +0.8%] | - | ~ | device 1.4x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 8203.4 s → 8171.6 s (-0.4%), the largest peak 7025 MB → 7026 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.3 s | 14.2 s | -1.1% | 665 MB | 672 MB | +1.1% | ~ |
| `BVHRefit` | 7.8 s | 7.7 s | -0.1% | 573 MB | 576 MB | +0.6% | ~ |
| `BVHUnion` | 26.7 s | 26.4 s | -0.8% | 1090 MB | 1096 MB | +0.6% | ~ |
| `BVHUnionMixed` | 12.1 s | 11.9 s | -1.3% | 682 MB | 689 MB | +1.0% | ~ |
| `ClosestPrimitive` | 181.7 s | 181.3 s | -0.2% | 1648 MB | 1648 MB | +0.0% | ~ |
| `ClosestSurface` | 202.4 s | 202.3 s | -0.0% | 1759 MB | 1759 MB | +0.0% | ~ |
| `ConnectedComponents` | 24.5 s | 24.8 s | +1.0% | 1110 MB | 1117 MB | +0.6% | ~ |
| `Domain` | 70.4 s | 69.3 s | -1.5% | 1163 MB | 1169 MB | +0.6% | ~ |
| `DomainObject` | 68.3 s | 68.8 s | +0.7% | 1123 MB | 1130 MB | +0.6% | ~ |
| `EBGrid` | 21.7 s | 21.4 s | -1.0% | 814 MB | 821 MB | +0.9% | ~ |
| `Fused` | 63.8 s | 62.7 s | -1.8% | 1341 MB | 1348 MB | +0.5% | ~ |
| `LaunchTuning` | 609.9 s | 609.1 s | -0.1% | 4157 MB | 4157 MB | +0.0% | ~ |
| `Mesh` | 23.5 s | 22.8 s | -2.8% | 872 MB | 879 MB | +0.8% | ~ |
| `MeshBuild` | 14.4 s | 14.5 s | +0.9% | 624 MB | 631 MB | +1.1% | ~ |
| `MeshCSG` | 472.3 s | 468.8 s | -0.8% | 6294 MB | 6293 MB | -0.0% | ~ |
| `MeshClosestPoint` | 20.3 s | 20.4 s | +0.6% | 823 MB | 829 MB | +0.8% | ~ |
| `MeshIngest` | 11.6 s | 11.7 s | +1.2% | 596 MB | 603 MB | +1.2% | ~ |
| `MeshReconcile` | 11.6 s | 11.5 s | -0.8% | 573 MB | 580 MB | +1.2% | ~ |
| `MeshTape` | 957.0 s | 955.5 s | -0.2% | 7025 MB | 7026 MB | +0.0% | ~ |
| `PointCloud` | 14.1 s | 13.8 s | -1.9% | 627 MB | 634 MB | +1.1% | ~ |
| `PointCloudBVHBuild` | 8.2 s | 8.4 s | +1.5% | 573 MB | 577 MB | +0.6% | ~ |
| `PointCloudHashGridBuild` | 7.4 s | 7.5 s | +2.1% | 573 MB | 577 MB | +0.6% | ~ |
| `PointCloudWithin` | 10.7 s | 10.6 s | -1.0% | 573 MB | 577 MB | +0.6% | ~ |
| `Profiles` | 11.8 s | 11.7 s | -0.9% | 573 MB | 577 MB | +0.6% | ~ |
| `QueryOrder` | 17.2 s | 17.4 s | +1.2% | 755 MB | 762 MB | +0.9% | ~ |
| `Ray` | 214.4 s | 212.6 s | -0.8% | 4060 MB | 4060 MB | +0.0% | ~ |
| `RayCSG` | 246.7 s | 243.7 s | -1.2% | 4346 MB | 4345 MB | -0.0% | ~ |
| `RayCrossing` | 512.5 s | 505.5 s | -1.4% | 4438 MB | 4438 MB | +0.0% | ~ |
| `RayParticles` | 855.1 s | 854.2 s | -0.1% | 6024 MB | 6024 MB | -0.0% | ~ |
| `RayShell` | 494.4 s | 491.8 s | -0.5% | 5855 MB | 5855 MB | +0.0% | ~ |
| `Regions` | 431.8 s | 426.8 s | -1.2% | 4604 MB | 4626 MB | +0.5% | ~ |
| `Render` | 307.4 s | 299.9 s | -2.4% | 6061 MB | 6061 MB | +0.0% | ~ |
| `RenderPhysical` | 272.7 s | 272.0 s | -0.3% | 5678 MB | 5678 MB | +0.0% | ~ |
| `RenderSection` | 354.3 s | 356.2 s | +0.6% | 6943 MB | 6943 MB | +0.0% | ~ |
| `RenderSkies` | 281.5 s | 279.9 s | -0.6% | 6028 MB | 6027 MB | -0.0% | ~ |
| `ShapeFamilies` | 22.8 s | 23.4 s | +2.7% | 633 MB | 640 MB | +1.2% | ~ |
| `Shapes` | 22.2 s | 23.0 s | +3.4% | 647 MB | 653 MB | +1.0% | ~ |
| `SphereCloudBVH` | 9.7 s | 9.7 s | -0.3% | 573 MB | 577 MB | +0.6% | ~ |
| `SphereCloudRays` | 203.6 s | 205.4 s | +0.9% | 4219 MB | 4218 MB | -0.0% | ~ |
| `SphereContacts` | 9.2 s | 9.2 s | -0.2% | 573 MB | 576 MB | +0.6% | ~ |
| `SurfaceParts` | 471.0 s | 471.2 s | +0.0% | 4817 MB | 4818 MB | +0.0% | ~ |
| `Tape` | 75.8 s | 74.8 s | -1.3% | 1156 MB | 1162 MB | +0.6% | ~ |
| `TapeBVHUnion` | 55.4 s | 54.9 s | -0.8% | 1096 MB | 1103 MB | +0.7% | ~ |
| `Weld` | 275.4 s | 277.9 s | +0.9% | 4687 MB | 4687 MB | -0.0% | ~ |
| `WeldedUnion` | 203.9 s | 204.7 s | +0.4% | 4129 MB | 4128 MB | -0.0% | ~ |
| **all, in both** | 8203.4 s | 8171.6 s | -0.4% | 7025 MB | 7026 MB | +0.0% | ~ |

Device kernels: 270 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

The head's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (1 cases): MeshCSG/smooth-fused/frame/double/hostdevice

These probes compiled to the same code on both sides and were not run (444 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshBuild (6), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), PointCloudWithin (12), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt cuda -->
