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
base: dc796df5
base-fingerprint: 409c224f11af8ac50894aa074e281da3babf9b7c
head: fdf1aa43
head-fingerprint: f5e1e1978f30922ec747f22f153607bb7a161388
cases: 0
rounds: 2
reps: 3
date: 2026-12-23
-->

## Host comparison: green

**Accepted:** -

`fdf1aa43` against `dc796df5` (dc796df5), 2026-12-23.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 999.3 s → 997.1 s (-0.2%), the largest peak 1672 MB → 1671 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 10.1 s | 9.9 s | -2.0% | 641 MB | 640 MB | -0.0% | ~ |
| `BVHRefit` | 4.5 s | 4.4 s | -3.3% | 533 MB | 533 MB | -0.0% | ~ |
| `BVHUnion` | 20.1 s | 19.6 s | -2.2% | 975 MB | 975 MB | +0.0% | ~ |
| `BVHUnionMixed` | 8.0 s | 7.9 s | -2.0% | 597 MB | 597 MB | -0.0% | ~ |
| `ClosestPrimitive` | 39.8 s | 40.1 s | +0.8% | 1516 MB | 1516 MB | +0.0% | ~ |
| `ClosestSurface` | 33.5 s | 33.6 s | +0.1% | 1326 MB | 1325 MB | -0.0% | ~ |
| `ConnectedComponents` | 18.9 s | 18.2 s | -3.9% | 969 MB | 969 MB | -0.0% | ~ |
| `Domain` | 21.7 s | 21.5 s | -0.8% | 1109 MB | 1109 MB | +0.0% | ~ |
| `DomainObject` | 19.4 s | 19.0 s | -1.9% | 1002 MB | 1003 MB | +0.1% | ~ |
| `EBGrid` | 15.2 s | 15.0 s | -1.6% | 830 MB | 830 MB | +0.0% | ~ |
| `Fused` | 28.2 s | 28.2 s | -0.3% | 1340 MB | 1338 MB | -0.2% | ~ |
| `LaunchTuning` | 44.9 s | 44.2 s | -1.6% | 1333 MB | 1333 MB | +0.0% | ~ |
| `Mesh` | 16.2 s | 16.3 s | +0.8% | 834 MB | 834 MB | +0.0% | ~ |
| `MeshCSG` | 46.3 s | 46.0 s | -0.7% | 1393 MB | 1393 MB | +0.0% | ~ |
| `MeshClosestPoint` | 14.7 s | 14.5 s | -1.1% | 833 MB | 832 MB | -0.0% | ~ |
| `MeshIngest` | 7.4 s | 7.3 s | -1.3% | 586 MB | 586 MB | -0.0% | ~ |
| `MeshReconcile` | 7.2 s | 7.1 s | -0.9% | 589 MB | 589 MB | +0.1% | ~ |
| `MeshTape` | 48.7 s | 49.0 s | +0.6% | 1428 MB | 1428 MB | +0.0% | ~ |
| `PointCloud` | 7.7 s | 7.8 s | +1.6% | 586 MB | 586 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 4.0 s | +1.0% | 496 MB | 496 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.5 s | +1.9% | 474 MB | 474 MB | +0.1% | ~ |
| `Profiles` | 4.9 s | 4.9 s | +0.2% | 525 MB | 526 MB | +0.2% | ~ |
| `QueryOrder` | 11.5 s | 11.7 s | +2.0% | 758 MB | 758 MB | +0.0% | ~ |
| `Ray` | 42.4 s | 42.5 s | +0.3% | 1363 MB | 1363 MB | +0.0% | ~ |
| `RayCSG` | 38.7 s | 38.6 s | -0.2% | 1262 MB | 1262 MB | -0.0% | ~ |
| `RayCrossing` | 54.3 s | 53.9 s | -0.7% | 1649 MB | 1650 MB | +0.0% | ~ |
| `RayParticles` | 56.7 s | 56.9 s | +0.4% | 1620 MB | 1620 MB | +0.0% | ~ |
| `RayShell` | 44.1 s | 44.9 s | +1.7% | 1319 MB | 1319 MB | -0.0% | ~ |
| `Regions` | 36.0 s | 35.6 s | -1.0% | 1285 MB | 1285 MB | -0.0% | ~ |
| `Render` | 43.3 s | 43.5 s | +0.3% | 1318 MB | 1319 MB | +0.0% | ~ |
| `RenderSection` | 35.5 s | 35.6 s | +0.2% | 1285 MB | 1286 MB | +0.0% | ~ |
| `ShapeFamilies` | 8.8 s | 8.7 s | -1.1% | 584 MB | 584 MB | -0.0% | ~ |
| `Shapes` | 8.7 s | 8.7 s | -0.2% | 585 MB | 585 MB | +0.0% | ~ |
| `SphereCloudBVH` | 5.1 s | 5.1 s | +0.8% | 581 MB | 581 MB | -0.0% | ~ |
| `SphereCloudRays` | 33.3 s | 33.3 s | +0.1% | 1293 MB | 1293 MB | +0.0% | ~ |
| `SphereContacts` | 4.4 s | 4.4 s | +1.3% | 515 MB | 515 MB | +0.0% | ~ |
| `SurfaceParts` | 49.0 s | 49.5 s | +0.9% | 1672 MB | 1671 MB | -0.0% | ~ |
| `Tape` | 20.1 s | 20.1 s | -0.2% | 1070 MB | 1070 MB | +0.0% | ~ |
| `TapeBVHUnion` | 17.8 s | 18.0 s | +1.4% | 938 MB | 939 MB | +0.0% | ~ |
| `Weld` | 33.2 s | 32.8 s | -1.1% | 1288 MB | 1288 MB | -0.0% | ~ |
| `WeldedUnion` | 31.7 s | 31.3 s | -1.3% | 1285 MB | 1285 MB | +0.0% | ~ |
| **all, in both** | 999.3 s | 997.1 s | -0.2% | 1672 MB | 1671 MB | -0.0% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

These probes compiled to the same code on both sides and were not run (386 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshCSG (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), MeshTape (16), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: dc796df5
base-fingerprint: 409c224f11af8ac50894aa074e281da3babf9b7c
head: fdf1aa43
head-fingerprint: f5e1e1978f30922ec747f22f153607bb7a161388
cases: 138
rounds: 2
reps: 3
date: 2026-12-23
-->

## Device comparison (CUDA): green

**Accepted:** -

`fdf1aa43` against `dc796df5` (dc796df5), 2026-12-23.

**VERDICT: no regression (0 major, 0 minor across 138 cases)**

Performance comparison: 0 major, 0 minor, 33 faster, 0 differ, 0 lost, 138 cases

- base: dc796df5 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: fdf1aa43 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/hostdevice` | 361 µs | 360 µs | -0.1% | [-0.5%, +0.3%] | - | ~ | device 10.1x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/float/hostdevice` | 1.51 ms | 1.50 ms | -0.5% | [-0.6%, -0.4%] | - | ~ | device 5.2x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/hostdevice` | 59.0 ms | 51.2 ms | -13.2% | [-13.2%, -13.1%] | - | faster | device 3.8x faster than the host (was 3.3x) |
| `ClosestPrimitive/csg/closestPrimitive/double/hostdevice` | 1.31 ms | 1.31 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 2.9x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/double/hostdevice` | 5.45 ms | 5.45 ms | -0.1% | [-0.3%, +0.0%] | - | ~ | device 1.5x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/hostdevice` | 520 ms | 499 ms | -3.9% | [-5.0%, -2.8%] | - | faster | device 0.4x faster than the host (was 0.4x) |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/hostdevice` | 10.4 ms | 7.99 ms | -23.5% | [-23.9%, -23.0%] | +0.0% | faster | device 13.0x faster than the host (was 10.0x) |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/hostdevice` | 10.2 ms | 7.51 ms | -26.4% | [-26.6%, -26.1%] | +0.0% | faster | device 12.8x faster than the host (was 9.4x); grid/morton 1.06x (was 1.02x) |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/hostdevice` | 17.5 ms | 12.3 ms | -29.7% | [-30.4%, -29.0%] | +0.0% | faster | device 11.1x faster than the host (was 7.2x); grid/shuffled 0.65x (was 0.59x) |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/hostdevice` | 224 ms | 205 ms | -8.5% | [-9.6%, -7.4%] | +0.0% | faster | device 0.5x faster than the host (was 0.5x) |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/hostdevice` | 162 ms | 152 ms | -5.7% | [-6.4%, -5.1%] | +0.0% | faster | device 0.6x faster than the host (was 0.6x); grid/morton 1.35x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/hostdevice` | 291 ms | 263 ms | -9.5% | [-10.5%, -8.4%] | +0.0% | faster | device 0.5x faster than the host (was 0.4x); grid/shuffled 0.78x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/hostdevice` | 27.1 ms | 26.9 ms | -0.7% | [-1.0%, -0.3%] | +0.0% | ~ | device 4.0x faster than the host |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/hostdevice` | 28.8 ms | 29.1 ms | +1.1% | [+0.9%, +1.3%] | +0.0% | ~ | device 3.4x faster than the host; grid/morton 0.93x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/hostdevice` | 61.4 ms | 61.2 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ | device 2.4x faster than the host; grid/shuffled 0.44x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/hostdevice` | 202 ms | 204 ms | +1.2% | [-1.9%, +4.5%] | +0.0% | ~ | device 0.5x faster than the host |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/hostdevice` | 162 ms | 159 ms | -1.9% | [-2.5%, -1.3%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.29x (was 1.25x) |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/hostdevice` | 252 ms | 250 ms | -0.6% | [-2.5%, +1.3%] | +0.0% | ~ | device 0.6x faster than the host; grid/shuffled 0.82x |
| `Fused/csg/signedDistance/float/hostdevice` | 48.0 µs | 48.0 µs | -0.0% | [-0.4%, +0.3%] | - | ~ | device 23.6x faster than the host |
| `Fused/smooth/signedDistance/float/hostdevice` | 50.0 µs | 49.7 µs | -0.5% | [-0.9%, -0.0%] | - | ~ | device 43.8x faster than the host |
| `Fused/chain16/signedDistance/float/hostdevice` | 47.9 µs | 47.9 µs | +0.0% | [-0.4%, +0.5%] | - | ~ | device 9.3x faster than the host |
| `Fused/drilled-mesh/signedDistance/float/hostdevice` | 17.4 ms | 12.3 ms | -29.3% | [-29.6%, -29.0%] | - | faster | device 9.5x faster than the host (was 6.7x); tape/fused 2.54x (was 1.80x) |
| `Fused/drilled-mesh-tape/signedDistance/float/hostdevice` | 31.2 ms | 31.2 ms | +0.0% | [-0.2%, +0.3%] | - | ~ | device 4.6x faster than the host (was 3.8x) |
| `Fused/csg/signedDistance/double/hostdevice` | 810 µs | 810 µs | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.5x faster than the host |
| `Fused/smooth/signedDistance/double/hostdevice` | 1.55 ms | 1.55 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.5x faster than the host |
| `Fused/chain16/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 0.6x faster than the host |
| `Fused/drilled-mesh/signedDistance/double/hostdevice` | 288 ms | 265 ms | -8.1% | [-9.2%, -7.0%] | - | faster | device 0.5x faster than the host (was 0.4x); tape/fused 1.08x (was 0.98x) |
| `Fused/drilled-mesh-tape/signedDistance/double/hostdevice` | 283 ms | 286 ms | +0.8% | [-0.6%, +2.3%] | - | ~ | device 0.4x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 8.27 ms | 6.04 ms | -26.9% | [-27.5%, -26.4%] | +0.0% | faster | device 14.6x faster than the host (was 10.7x) |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 8.34 ms | 6.01 ms | -27.9% | [-29.1%, -26.7%] | +0.0% | faster | device 14.7x faster than the host (was 10.6x); default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 8.31 ms | 5.97 ms | -28.2% | [-29.1%, -27.2%] | +0.0% | faster | device 14.8x faster than the host (was 11.8x); default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 8.26 ms | 6.10 ms | -26.2% | [-26.7%, -25.6%] | +0.0% | faster | device 14.6x faster than the host (was 10.7x); default/this 0.99x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 705 µs | 708 µs | +0.5% | [-0.1%, +1.0%] | +0.0% | ~ | device 3.6x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.85 ms | 1.85 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.38x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.08 ms | 1.09 ms | +0.8% | [+0.3%, +1.3%] | +0.0% | ~ | device 2.3x faster than the host; default/this 0.65x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 852 µs | 854 µs | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ | device 3.0x faster than the host; default/this 0.83x |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 732 µs | 728 µs | -0.5% | [-1.5%, +0.4%] | +0.0% | ~ | device 12.2x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 815 µs | 821 µs | +0.8% | [+0.6%, +1.0%] | +0.0% | ~ | device 10.8x faster than the host; default/this 0.89x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 727 µs | 727 µs | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ | device 12.2x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 723 µs | 722 µs | -0.2% | [-0.4%, +0.1%] | +0.0% | ~ | device 12.1x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 158 ms | 147 ms | -7.0% | [-7.7%, -6.3%] | +0.0% | faster | device 0.6x faster than the host (was 0.6x) |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 162 ms | 145 ms | -10.4% | [-11.9%, -8.8%] | +0.0% | faster | device 0.6x faster than the host (was 0.5x); default/this 1.01x (was 0.97x) |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 159 ms | 149 ms | -6.6% | [-8.1%, -5.1%] | +0.0% | faster | device 0.6x faster than the host (was 0.6x); default/this 0.99x |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 159 ms | 148 ms | -6.8% | [-7.9%, -5.7%] | +0.0% | faster | device 0.6x faster than the host (was 0.6x); default/this 0.99x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.41 ms | 1.41 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ | device 1.9x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 2.82 ms | 2.82 ms | -0.2% | [-0.6%, +0.3%] | +0.0% | ~ | device 1.0x faster than the host; default/this 0.50x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.99 ms | 1.99 ms | +0.2% | [-0.0%, +0.5%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.70x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.60 ms | 1.60 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.88x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.25 ms | 7.25 ms | +0.0% | [-0.6%, +0.7%] | +0.0% | ~ | device 1.2x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.29 ms | 7.36 ms | +0.9% | [+0.4%, +1.5%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.23 ms | 7.22 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.29 ms | 7.34 ms | +0.7% | [+0.6%, +0.8%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `TriMeshSDF/w4/query-morton/float/hostdevice` | 8.41 ms | 6.18 ms | -26.5% | [-27.0%, -25.9%] | - | faster | device 15.2x faster than the host (was 11.2x) |
| `TriMeshSDF/w4/query-random/float/hostdevice` | 16.6 ms | 11.8 ms | -28.8% | [-28.8%, -28.8%] | - | faster | device 10.6x faster than the host (was 7.1x) |
| `TriMeshSDF/w4/query-morton/double/hostdevice` | 167 ms | 153 ms | -7.9% | [-10.7%, -5.0%] | - | faster | device 0.6x faster than the host (was 0.6x) |
| `TriMeshSDF/w4/query-random/double/hostdevice` | 283 ms | 260 ms | -8.2% | [-10.4%, -5.8%] | - | faster | device 0.5x faster than the host (was 0.4x) |
| `MeshSDF/query-morton/float/hostdevice` | 24.6 ms | 24.7 ms | +0.5% | [+0.1%, +1.0%] | - | ~ | device 4.0x faster than the host |
| `MeshSDF/query-random/float/hostdevice` | 58.7 ms | 58.8 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 2.5x faster than the host |
| `MeshSDF/query-morton/double/hostdevice` | 163 ms | 160 ms | -2.1% | [-5.4%, +1.4%] | - | ~ | device 0.6x faster than the host |
| `MeshSDF/query-random/double/hostdevice` | 238 ms | 240 ms | +0.8% | [-0.6%, +2.3%] | - | ~ | device 0.7x faster than the host |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.06 ms | 2.04 ms | -0.8% | [-1.5%, -0.1%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.45 ms | 3.44 ms | -0.2% | [-0.9%, +0.4%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.04 ms | 6.06 ms | +0.3% | [+0.2%, +0.3%] | - | ~ | device 3.9x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.5 ms | 63.0 ms | -0.7% | [-1.2%, -0.2%] | - | ~ | device 3.2x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 93.5 ms | 93.4 ms | -0.1% | [-2.3%, +2.1%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 237 ms | 239 ms | +0.8% | [-0.8%, +2.3%] | - | ~ | device 3.7x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 24.7 ms | 18.3 ms | -25.7% | [-25.9%, -25.4%] | - | faster | device 2.6x faster than the host (was 2.0x); tape/fused 3.43x (was 2.57x) |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 26.5 ms | 20.3 ms | -23.5% | [-24.2%, -22.8%] | - | faster | device 3.1x faster than the host (was 2.1x); tape/fused 4.61x (was 3.53x) |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 65.1 ms | 49.2 ms | -24.3% | [-25.0%, -23.6%] | - | faster | device 5.1x faster than the host (was 3.8x); tape/fused 4.85x (was 3.65x) |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 19.8 ms | 20.6 ms | +3.6% | [-1.7%, +9.0%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 38.2 ms | 38.6 ms | +1.3% | [+0.8%, +1.7%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 40.5 ms | 41.6 ms | +2.6% | [-0.6%, +5.9%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 551 ms | 533 ms | -3.3% | [-6.0%, -0.5%] | - | faster | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 847 ms | 861 ms | +1.6% | [+1.3%, +2.0%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.94 s | 1.98 s | +2.1% | [+0.2%, +4.0%] | - | ~ | device 0.5x faster than the host (was 0.4x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 208 ms | 188 ms | -9.4% | [-13.8%, -4.9%] | - | faster | device 0.3x faster than the host (was 0.2x); tape/fused 2.83x (was 2.65x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 309 ms | 286 ms | -7.5% | [-9.9%, -5.1%] | - | faster | device 0.2x faster than the host (was 0.2x); tape/fused 3.01x (was 2.74x) |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 530 ms | 484 ms | -8.8% | [-12.2%, -5.3%] | - | faster | device 0.5x faster than the host (was 0.5x); tape/fused 4.09x (was 3.66x) |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.27 ms | 1.27 ms | -0.2% | [-0.7%, +0.2%] | - | ~ | device 8.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.27 ms | 1.27 ms | -0.2% | [-0.2%, -0.1%] | - | ~ | device 8.8x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.09 ms | 2.11 ms | +1.0% | [+0.7%, +1.2%] | - | ~ | device 5.4x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.49 ms | 3.50 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 5.6x faster than the host; mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.38 ms | 2.38 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.07 ms | 4.07 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 3.7x faster than the host; mesh/tape 0.52x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.73 ms | 3.73 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 5.3x faster than the host; mesh/view 0.34x |
| `MeshTape/view/frame/float/hostdevice` | 5.33 ms | 5.35 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 3.1x faster than the host; mesh/view 0.39x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 27.9 ms | 28.0 ms | +0.2% | [-0.4%, +0.9%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 27.9 ms | 28.1 ms | +0.6% | [+0.2%, +0.9%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.2 ms | 24.3 ms | +0.7% | [+0.1%, +1.3%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.2 ms | 40.2 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.3 ms | 28.2 ms | -0.4% | [-0.9%, +0.1%] | - | ~ | device 0.4x faster than the host; mesh/tape 1.00x |
| `MeshTape/tape/frame/double/hostdevice` | 31.0 ms | 31.0 ms | -0.1% | [-0.6%, +0.3%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.79x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.3 ms | 40.4 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 0.5x faster than the host; mesh/view 0.69x |
| `MeshTape/view/frame/double/hostdevice` | 33.8 ms | 33.9 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 0.5x faster than the host; mesh/view 0.72x |
| `QueryOrder/random/mortonOrder/float/hostdevice` | 11.3 ms | 11.3 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 5.2x faster than the host |
| `QueryOrder/armadillo/distance-arrived/float/hostdevice` | 9.11 ms | 5.78 ms | -36.6% | [-36.8%, -36.4%] | +0.0% | faster | device 7.9x faster than the host (was 5.0x) |
| `QueryOrder/armadillo/distance-ordered/float/hostdevice` | 7.23 ms | 5.07 ms | -29.9% | [-30.3%, -29.4%] | +0.0% | faster | device 7.8x faster than the host (was 5.5x); arrived/ordered 1.14x (was 1.26x) |
| `QueryOrder/random/mortonOrder/double/hostdevice` | 11.9 ms | 11.9 ms | +0.1% | [+0.1%, +0.2%] | - | ~ | device 5.0x faster than the host |
| `QueryOrder/armadillo/distance-arrived/double/hostdevice` | 113 ms | 102 ms | -9.2% | [-9.9%, -8.5%] | +0.0% | faster | device 0.5x faster than the host (was 0.4x) |
| `QueryOrder/armadillo/distance-ordered/double/hostdevice` | 78.5 ms | 71.8 ms | -8.5% | [-11.7%, -5.2%] | +0.0% | faster | device 0.6x faster than the host (was 0.5x); arrived/ordered 1.43x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 4.09 ms | 3.54 ms | -13.4% | [-26.1%, +4.0%] | - | ~ | device 0.9x faster than the host (was 0.8x); marched/traced 3.41x (was 2.94x) |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.76 ms | 4.75 ms | -0.2% | [-0.8%, +0.3%] | - | ~ | device 0.7x faster than the host; marched/traced 5.60x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.0 ms | 12.1 ms | +0.3% | [+0.2%, +0.5%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.7 ms | 26.6 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.24 ms | 1.24 ms | +0.5% | [+0.4%, +0.5%] | - | ~ | device 1.8x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.84 ms | 1.83 ms | -0.3% | [-0.8%, +0.1%] | - | ~ | device 1.3x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 95.6 µs | 94.9 µs | -0.7% | [-3.8%, +2.4%] | - | ~ | device 8.1x faster than the host (was 7.5x) |
| `RayParticles/armadillo/step-random/float/hostdevice` | 145 µs | 144 µs | -0.6% | [-2.0%, +0.9%] | - | ~ | device 6.4x faster than the host (was 6.1x) |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 820 µs | 824 µs | +0.5% | [-0.0%, +1.0%] | - | ~ | device 2.8x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 961 µs | 962 µs | +0.1% | [+0.0%, +0.2%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 35.8 ms | 35.7 ms | -0.3% | [-2.3%, +1.7%] | - | ~ | device 0.1x faster than the host; marched/traced 3.36x |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 35.9 ms | 35.6 ms | -0.9% | [-1.5%, -0.3%] | - | ~ | device 0.1x faster than the host; marched/traced 6.49x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 119 ms | 120 ms | +0.5% | [-2.2%, +3.4%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 231 ms | 231 ms | +0.1% | [-2.5%, +2.8%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 16.0 ms | 15.8 ms | -0.8% | [-2.2%, +0.6%] | - | ~ | device 0.1x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 21.1 ms | 21.2 ms | +0.5% | [-0.7%, +1.8%] | - | ~ | device 0.1x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.09 ms | 1.03 ms | -5.7% | [-11.0%, +0.2%] | - | ~ | device 0.8x faster than the host |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.22 ms | 2.19 ms | -1.2% | [-3.0%, +0.7%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 6.00 ms | 5.98 ms | -0.3% | [-0.6%, -0.1%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.74 ms | 6.71 ms | -0.4% | [-0.6%, -0.2%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 22.9 ms | 23.0 ms | +0.4% | [+0.1%, +0.8%] | - | ~ | device 2.0x faster than the host; marched/traced 2.74x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.4 ms | 28.0 ms | -1.2% | [-1.9%, -0.4%] | - | ~ | device 1.8x faster than the host; marched/traced 3.68x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 63.0 ms | 63.0 ms | +0.0% | [-0.9%, +1.0%] | - | ~ | device 3.5x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 106 ms | 103 ms | -2.9% | [-3.0%, -2.8%] | - | ~ | device 2.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 13.8 ms | 13.9 ms | +1.2% | [+0.8%, +1.7%] | - | ~ | device 3.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.4 ms | 17.5 ms | +0.5% | [+0.1%, +0.9%] | - | ~ | device 2.8x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 309 ms | 306 ms | -0.8% | [-4.4%, +3.0%] | - | ~ | device 0.2x faster than the host; marched/traced 1.84x |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 346 ms | 355 ms | +2.6% | [+0.7%, +4.5%] | - | ~ | device 0.1x faster than the host; marched/traced 2.75x (was 2.88x) |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 562 ms | 564 ms | +0.3% | [-0.2%, +0.8%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 995 ms | 976 ms | -2.0% | [-2.4%, -1.6%] | - | ~ | device 0.3x faster than the host (was 0.3x) |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 188 ms | 187 ms | -0.9% | [-2.0%, +0.2%] | - | ~ | device 0.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 239 ms | 237 ms | -0.7% | [-2.1%, +0.7%] | - | ~ | device 0.2x faster than the host |
| `Render/csg/frame/float/hostdevice` | 2.60 ms | 2.60 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.58 ms | 2.58 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.09 ms | 2.12 ms | +1.4% | [+1.1%, +1.8%] | - | ~ | device 5.4x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.73 ms | 5.72 ms | -0.1% | [-0.3%, +0.0%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.73 ms | 5.73 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 24.3 ms | 24.1 ms | -0.8% | [-1.3%, -0.2%] | - | ~ | device 0.5x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 7506.4 s → 7539.7 s (+0.4%), the largest peak 7150 MB → 7162 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.1 s | 14.4 s | +2.3% | 661 MB | 661 MB | +0.0% | ~ |
| `BVHRefit` | 7.6 s | 7.6 s | +0.1% | 569 MB | 569 MB | -0.0% | ~ |
| `BVHUnion` | 25.9 s | 26.1 s | +0.7% | 1084 MB | 1084 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.8 s | 11.9 s | +0.9% | 679 MB | 679 MB | +0.0% | ~ |
| `ClosestPrimitive` | 181.4 s | 182.8 s | +0.8% | 1642 MB | 1648 MB | +0.3% | ~ |
| `ClosestSurface` | 203.8 s | 204.1 s | +0.1% | 1758 MB | 1758 MB | +0.0% | ~ |
| `ConnectedComponents` | 24.5 s | 25.1 s | +2.2% | 1106 MB | 1106 MB | +0.0% | ~ |
| `Domain` | 69.3 s | 69.0 s | -0.4% | 1155 MB | 1156 MB | +0.0% | ~ |
| `DomainObject` | 67.3 s | 67.8 s | +0.8% | 1115 MB | 1116 MB | +0.1% | ~ |
| `EBGrid` | 20.8 s | 20.8 s | +0.3% | 809 MB | 810 MB | +0.1% | ~ |
| `Fused` | 61.9 s | 63.3 s | +2.3% | 1335 MB | 1337 MB | +0.1% | ~ |
| `LaunchTuning` | 607.4 s | 613.4 s | +1.0% | 4158 MB | 4160 MB | +0.1% | ~ |
| `Mesh` | 22.4 s | 22.8 s | +1.9% | 866 MB | 867 MB | +0.2% | ~ |
| `MeshCSG` | 462.7 s | 465.5 s | +0.6% | 6423 MB | 6436 MB | +0.2% | ~ |
| `MeshClosestPoint` | 19.6 s | 19.7 s | +0.8% | 818 MB | 818 MB | +0.0% | ~ |
| `MeshIngest` | 11.3 s | 11.4 s | +0.7% | 593 MB | 593 MB | +0.0% | ~ |
| `MeshReconcile` | 11.5 s | 11.3 s | -2.0% | 570 MB | 570 MB | +0.0% | ~ |
| `MeshTape` | 926.7 s | 931.9 s | +0.6% | 7150 MB | 7162 MB | +0.2% | ~ |
| `PointCloud` | 13.2 s | 13.7 s | +3.8% | 623 MB | 623 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 8.0 s | 7.8 s | -2.2% | 569 MB | 569 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 7.4 s | 7.0 s | -4.6% | 569 MB | 569 MB | -0.0% | ~ |
| `Profiles` | 11.7 s | 11.9 s | +2.0% | 569 MB | 569 MB | +0.0% | ~ |
| `QueryOrder` | 16.9 s | 17.1 s | +1.2% | 750 MB | 751 MB | +0.1% | ~ |
| `Ray` | 212.9 s | 215.1 s | +1.0% | 4061 MB | 4061 MB | +0.0% | ~ |
| `RayCSG` | 243.1 s | 246.3 s | +1.3% | 4342 MB | 4342 MB | -0.0% | ~ |
| `RayCrossing` | 507.7 s | 510.1 s | +0.5% | 4438 MB | 4438 MB | -0.0% | ~ |
| `RayParticles` | 839.1 s | 837.6 s | -0.2% | 6024 MB | 6024 MB | +0.0% | ~ |
| `RayShell` | 488.1 s | 489.8 s | +0.3% | 5853 MB | 5855 MB | +0.0% | ~ |
| `Regions` | 425.8 s | 425.7 s | -0.0% | 4604 MB | 4603 MB | -0.0% | ~ |
| `Render` | 298.1 s | 299.0 s | +0.3% | 6011 MB | 6013 MB | +0.0% | ~ |
| `RenderSection` | 348.9 s | 345.5 s | -1.0% | 6691 MB | 6691 MB | -0.0% | ~ |
| `ShapeFamilies` | 23.0 s | 22.5 s | -2.2% | 630 MB | 630 MB | +0.0% | ~ |
| `Shapes` | 22.1 s | 22.9 s | +3.6% | 644 MB | 644 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.2 s | 8.9 s | -4.0% | 569 MB | 569 MB | +0.0% | ~ |
| `SphereCloudRays` | 194.3 s | 198.0 s | +1.9% | 4213 MB | 4213 MB | -0.0% | ~ |
| `SphereContacts` | 8.8 s | 8.6 s | -1.3% | 569 MB | 569 MB | +0.0% | ~ |
| `SurfaceParts` | 464.1 s | 466.1 s | +0.4% | 4817 MB | 4817 MB | +0.0% | ~ |
| `Tape` | 71.3 s | 73.4 s | +2.9% | 1148 MB | 1149 MB | +0.1% | ~ |
| `TapeBVHUnion` | 52.6 s | 52.4 s | -0.3% | 1088 MB | 1089 MB | +0.0% | ~ |
| `Weld` | 281.7 s | 282.6 s | +0.3% | 4687 MB | 4687 MB | +0.0% | ~ |
| `WeldedUnion` | 208.4 s | 208.8 s | +0.2% | 4128 MB | 4129 MB | +0.0% | ~ |
| **all, in both** | 7506.4 s | 7539.7 s | +0.4% | 7150 MB | 7162 MB | +0.2% | ~ |

Device kernels: 274 in both, 21 changed (17 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<double, Tape<double, TriMeshSDF<double, 4ul,…` | 168 → 168 | 8368 → 8368 | 24/36 → 36/112 | **spills** |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<float, Tape<float, TriMeshSDF<float, 4ul, 4u…` | 168 → 168 | 5552 → 5552 | 4/20 → 16/92 | **spills** |
| `EBGrid` | `void parallelForKernel<128u, 384u, Apply<Perf::SignedDistance<TriMeshSDF<double, 4ul, 4ul>…` | 96 → 87 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `EBGrid` | `void parallelForKernel<128u, 384u, Apply<Perf::SignedDistance<TriMeshSDF<float, 4ul, 4ul>,…` | 59 → 57 | 272 → 272 | 0/0 → 0/0 | **registers** |
| `Fused` | `void parallelForKernel<128u, 384u, Apply<Distance<double, Fused::Node<Fused::CombineOp<fal…` | 96 → 87 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `LaunchTuning` | `void parallelForKernel<128u, 384u, Apply<Perf::SignedDistance<TriMeshSDF<double, 4ul, 4ul>…` | 96 → 87 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `LaunchTuning` | `void parallelForKernel<128u, 384u, Apply<Perf::SignedDistance<TriMeshSDF<float, 4ul, 4ul>,…` | 59 → 57 | 272 → 272 | 0/0 → 0/0 | **registers** |
| `LaunchTuning` | `void parallelForKernel<256u, 384u, Apply<Perf::SignedDistance<TriMeshSDF<double, 4ul, 4ul>…` | 96 → 88 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `LaunchTuning` | `void parallelForKernel<256u, 384u, Apply<Perf::SignedDistance<TriMeshSDF<float, 4ul, 4ul>,…` | 59 → 57 | 272 → 272 | 0/0 → 0/0 | **registers** |
| `LaunchTuning` | `void parallelForKernelFree<128u, Apply<Perf::SignedDistance<TriMeshSDF<double, 4ul, 4ul>, …` | 94 → 89 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `Mesh` | `void parallelForKernel<128u, 384u, Apply<Perf::SignedDistance<TriMeshSDF<double, 4ul, 4ul>…` | 96 → 87 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `Mesh` | `void parallelForKernel<128u, 384u, Apply<Perf::SignedDistance<TriMeshSDF<float, 4ul, 4ul>,…` | 59 → 57 | 272 → 272 | 0/0 → 0/0 | **registers** |
| `Mesh` | `void parallelForKernel<128u, 384u, Apply<Perf::SignedDistance<TriMeshSDF<float, 4ul, 8ul>,…` | 59 → 57 | 272 → 272 | 0/0 → 0/0 | **registers** |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Fused::Node<Fused::SmoothCombineO…` | 120 → 122 | 1872 → 1872 | 0/0 → 0/0 | **registers** |
| `QueryOrder` | `void parallelForKernel<128u, 384u, Apply<Perf::SignedDistance<TriMeshSDF<double, 4ul, 4ul>…` | 96 → 87 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `QueryOrder` | `void parallelForKernel<128u, 384u, Apply<Perf::SignedDistance<TriMeshSDF<float, 4ul, 4ul>,…` | 59 → 57 | 272 → 272 | 0/0 → 0/0 | **registers** |
| `QueryOrder` | `void parallelForKernel<128u, 384u, Ordered<Apply<Perf::SignedDistance<TriMeshSDF<double, 4…` | 96 → 88 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `LaunchTuning` | `void parallelForKernel<128u, 768u, Apply<Perf::SignedDistance<TriMeshSDF<double, 4ul, 4ul>…` | 80 → 80 | 328 → 304 | 100/108 → 20/20 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Fused::Node<Fused::SmoothCombine…` | 168 → 168 | 2880 → 2864 | 256/380 → 224/332 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, TriMeshSDF<float, 4ul, 4ul> >, unsig…` | 168 → 168 | 1392 → 1392 | 116/124 → 108/116 | ~ |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, TriMeshSDF<float, 4ul, 4ul> >, unsig…` | 168 → 168 | 1392 → 1392 | 116/124 → 108/116 | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

These probes compiled to the same code on both sides and were not run (330 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestSurface (8), Domain (6), DomainObject (8), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), Profiles (8), Ray (28), RayCSG (20), RayCrossing (32), Regions (12), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

<!-- END receipt cuda -->
