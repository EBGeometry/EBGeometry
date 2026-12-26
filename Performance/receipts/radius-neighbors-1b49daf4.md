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
base: 72080d04
base-fingerprint: 53a12547d4486d6bbf6e4e05e299ca1f89457555
head: 755fe628
head-fingerprint: 1b49daf44943ca091bee2b232c7eda70c89902e1
cases: 54
rounds: 2
reps: 3
date: 2026-12-25
-->

## Host comparison: green

**Accepted:** -

`755fe628` against `72080d04` (72080d04b6015b442db0b99c3d6fd413f22cae3c), 2026-12-25.

**VERDICT: no regression (0 major, 0 minor across 54 cases)**

Performance comparison: 0 major, 0 minor, 1 faster, 0 differ, 0 lost, 54 cases

- base: 72080d04 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 755fe628 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `PointCloudBVH/uniform/build/float/host` | 41.3 ms | 41.0 ms | -0.5% | [-0.7%, -0.3%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/float/host` | 142 ms | 142 ms | +0.0% | [-0.2%, +0.3%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/float/host` | 361 ms | 362 ms | +0.3% | [+0.2%, +0.5%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/float/host` | 80.2 ms | 80.4 ms | +0.3% | [-0.1%, +0.6%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/float/host` | 6.86 ms | 6.74 ms | -1.7% | [-2.6%, -0.7%] | - | ~ |  |
| `PointCloudBVH/uniform/build/double/host` | 48.8 ms | 48.5 ms | -0.5% | [-1.0%, -0.1%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/double/host` | 155 ms | 156 ms | +0.4% | [-0.1%, +0.8%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/double/host` | 391 ms | 393 ms | +0.6% | [+0.4%, +0.8%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/double/host` | 87.1 ms | 86.8 ms | -0.4% | [-1.4%, +0.5%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/double/host` | 7.00 ms | 6.91 ms | -1.3% | [-1.6%, -0.9%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/float/host` | 10.6 ms | 11.2 ms | +5.7% | [-4.6%, +30.9%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/float/host` | 117 ms | 117 ms | +0.2% | [-0.0%, +0.4%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/float/host` | 472 ms | 474 ms | +0.3% | [+0.2%, +0.4%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/float/host` | 141 ms | 142 ms | +0.7% | [+0.6%, +0.7%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/float/host` | 799 ms | 800 ms | +0.1% | [-0.1%, +0.4%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/double/host` | 13.1 ms | 13.4 ms | +2.3% | [-2.1%, +6.7%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/double/host` | 121 ms | 120 ms | -0.9% | [-1.2%, -0.6%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/double/host` | 490 ms | 491 ms | +0.3% | [+0.2%, +0.5%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/double/host` | 144 ms | 161 ms | +11.8% | [-0.2%, +23.9%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/double/host` | 795 ms | 787 ms | -1.0% | [-1.3%, -0.7%] | - | ~ |  |
| `PointCloudBVH/sphere/build/float/host` | 42.5 ms | 42.4 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/float/host` | 128 ms | 128 ms | -0.2% | [-0.3%, -0.1%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/float/host` | 269 ms | 269 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/float/host` | 148 ms | 149 ms | +0.3% | [+0.2%, +0.4%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/float/host` | 134 ms | 134 ms | +0.2% | [-0.0%, +0.4%] | - | ~ |  |
| `PointCloudBVH/sphere/build/double/host` | 50.1 ms | 50.3 ms | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/double/host` | 139 ms | 139 ms | +0.1% | [-0.0%, +0.3%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/double/host` | 296 ms | 298 ms | +0.4% | [+0.2%, +0.6%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/double/host` | 162 ms | 161 ms | -1.1% | [-1.6%, -0.5%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/double/host` | 148 ms | 147 ms | -0.6% | [-0.9%, -0.3%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/float/host` | 12.2 ms | 8.74 ms | -28.1% | [-43.8%, -0.4%] | +0.0% | faster |  |
| `PointCloudHashGrid/sphere/all1nn/float/host` | 114 ms | 114 ms | -0.5% | [-0.6%, -0.3%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/float/host` | 317 ms | 316 ms | -0.2% | [-1.4%, +1.0%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/float/host` | 162 ms | 157 ms | -2.8% | [-8.2%, +3.1%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/float/host` | 320 ms | 321 ms | +0.4% | [-0.2%, +0.9%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/double/host` | 11.8 ms | 11.6 ms | -1.9% | [-3.9%, +0.3%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/double/host` | 115 ms | 115 ms | +0.2% | [-0.3%, +0.6%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/double/host` | 347 ms | 346 ms | -0.2% | [-0.5%, +0.0%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/double/host` | 164 ms | 164 ms | -0.1% | [-0.5%, +0.3%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/double/host` | 308 ms | 310 ms | +0.8% | [+0.1%, +1.4%] | - | ~ |  |
| `PointCloudHashGridBuild/uniform/rebuild/float/host` | 8.54 ms | 9.06 ms | +6.0% | [-3.2%, +9.8%] | +0.0% | ~ |  |
| `PointCloudHashGridBuild/uniform/rebuild/double/host` | 9.49 ms | 9.40 ms | -1.0% | [-1.8%, -0.2%] | +0.0% | ~ |  |
| `PointCloudWithin/grid-cutoff/uniform/density-morton/float/host` | - | - | - | - | - | new | grid/grid-cutoff 1.05x |
| `PointCloudWithin/grid/uniform/density-morton/float/host` | - | - | - | - | - | new |  |
| `PointCloudWithin/bvh/uniform/density-morton/float/host` | - | - | - | - | - | new | grid-cutoff/bvh 0.77x |
| `PointCloudWithin/grid-cutoff/uniform/density-morton/double/host` | - | - | - | - | - | new | grid/grid-cutoff 0.98x |
| `PointCloudWithin/grid/uniform/density-morton/double/host` | - | - | - | - | - | new |  |
| `PointCloudWithin/bvh/uniform/density-morton/double/host` | - | - | - | - | - | new | grid-cutoff/bvh 0.78x |
| `PointCloudWithin/grid-cutoff/clustered/density-morton/float/host` | - | - | - | - | - | new | grid/grid-cutoff 2.06x |
| `PointCloudWithin/grid/clustered/density-morton/float/host` | - | - | - | - | - | new |  |
| `PointCloudWithin/bvh/clustered/density-morton/float/host` | - | - | - | - | - | new | grid-cutoff/bvh 1.16x |
| `PointCloudWithin/grid-cutoff/clustered/density-morton/double/host` | - | - | - | - | - | new | grid/grid-cutoff 2.09x |
| `PointCloudWithin/grid/clustered/density-morton/double/host` | - | - | - | - | - | new |  |
| `PointCloudWithin/bvh/clustered/density-morton/double/host` | - | - | - | - | - | new | grid-cutoff/bvh 1.11x |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 995.7 s → 999.5 s (+0.4%), the largest peak 1674 MB → 1674 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.9 s | 9.7 s | -1.6% | 643 MB | 644 MB | +0.1% | ~ |
| `BVHRefit` | 4.4 s | 4.5 s | +0.2% | 567 MB | 568 MB | +0.0% | ~ |
| `BVHUnion` | 19.4 s | 19.3 s | -0.3% | 981 MB | 981 MB | +0.0% | ~ |
| `BVHUnionMixed` | 7.9 s | 7.9 s | -0.5% | 601 MB | 601 MB | -0.0% | ~ |
| `ClosestPrimitive` | 38.4 s | 38.8 s | +1.1% | 1519 MB | 1519 MB | +0.0% | ~ |
| `ClosestSurface` | 32.1 s | 32.3 s | +0.6% | 1329 MB | 1330 MB | +0.1% | ~ |
| `ConnectedComponents` | 17.9 s | 17.8 s | -0.4% | 971 MB | 971 MB | +0.0% | ~ |
| `Domain` | 20.7 s | 20.8 s | +0.3% | 1116 MB | 1115 MB | -0.1% | ~ |
| `DomainObject` | 18.6 s | 18.7 s | +0.6% | 1016 MB | 1015 MB | -0.1% | ~ |
| `EBGrid` | 14.6 s | 14.5 s | -0.3% | 832 MB | 832 MB | +0.1% | ~ |
| `Fused` | 27.2 s | 27.5 s | +0.9% | 1342 MB | 1342 MB | +0.1% | ~ |
| `LaunchTuning` | 43.4 s | 43.8 s | +0.9% | 1338 MB | 1337 MB | -0.1% | ~ |
| `Mesh` | 16.0 s | 16.2 s | +1.4% | 835 MB | 836 MB | +0.1% | ~ |
| `MeshBuild` | 8.6 s | 8.9 s | +3.6% | 586 MB | 586 MB | +0.1% | ~ |
| `MeshCSG` | 45.5 s | 45.8 s | +0.8% | 1398 MB | 1398 MB | -0.0% | ~ |
| `MeshClosestPoint` | 14.4 s | 14.7 s | +2.2% | 833 MB | 834 MB | +0.1% | ~ |
| `MeshIngest` | 7.2 s | 7.2 s | -0.7% | 587 MB | 588 MB | +0.2% | ~ |
| `MeshReconcile` | 7.1 s | 7.2 s | +1.9% | 590 MB | 590 MB | +0.0% | ~ |
| `MeshTape` | 48.4 s | 48.3 s | -0.2% | 1430 MB | 1430 MB | +0.1% | ~ |
| `PointCloud` | 7.5 s | 7.6 s | +0.6% | 586 MB | 587 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 4.0 s | 3.9 s | -1.7% | 499 MB | 499 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.5 s | +2.6% | 475 MB | 476 MB | +0.1% | ~ |
| `PointCloudWithin` | - | 5.8 s | | - | 593 MB | | new |
| `Profiles` | 4.8 s | 4.9 s | +3.9% | 559 MB | 559 MB | +0.1% | ~ |
| `QueryOrder` | 11.7 s | 11.5 s | -1.2% | 792 MB | 792 MB | +0.1% | ~ |
| `Ray` | 42.1 s | 42.7 s | +1.3% | 1369 MB | 1369 MB | -0.0% | ~ |
| `RayCSG` | 38.8 s | 37.9 s | -2.3% | 1257 MB | 1264 MB | +0.5% | ~ |
| `RayCrossing` | 53.6 s | 54.4 s | +1.5% | 1651 MB | 1651 MB | +0.0% | ~ |
| `RayParticles` | 56.9 s | 56.9 s | -0.1% | 1624 MB | 1626 MB | +0.1% | ~ |
| `RayShell` | 44.5 s | 44.0 s | -1.1% | 1320 MB | 1322 MB | +0.1% | ~ |
| `Regions` | 35.7 s | 35.7 s | -0.1% | 1286 MB | 1288 MB | +0.1% | ~ |
| `Render` | 43.4 s | 43.1 s | -0.6% | 1320 MB | 1321 MB | +0.1% | ~ |
| `RenderSection` | 35.1 s | 35.2 s | +0.3% | 1286 MB | 1288 MB | +0.1% | ~ |
| `ShapeFamilies` | 8.6 s | 8.7 s | +1.8% | 585 MB | 585 MB | +0.1% | ~ |
| `Shapes` | 9.7 s | 9.7 s | -0.1% | 601 MB | 601 MB | +0.0% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.1 s | +2.7% | 584 MB | 584 MB | +0.1% | ~ |
| `SphereCloudRays` | 33.6 s | 34.0 s | +1.1% | 1293 MB | 1295 MB | +0.1% | ~ |
| `SphereContacts` | 4.5 s | 4.5 s | -0.6% | 550 MB | 550 MB | +0.0% | ~ |
| `SurfaceParts` | 48.8 s | 49.3 s | +1.0% | 1674 MB | 1674 MB | +0.0% | ~ |
| `Tape` | 20.0 s | 20.1 s | +0.4% | 1076 MB | 1075 MB | -0.1% | ~ |
| `TapeBVHUnion` | 18.1 s | 18.1 s | -0.2% | 947 MB | 947 MB | -0.0% | ~ |
| `Weld` | 32.7 s | 33.2 s | +1.4% | 1288 MB | 1290 MB | +0.1% | ~ |
| `WeldedUnion` | 31.6 s | 31.7 s | +0.2% | 1293 MB | 1293 MB | +0.0% | ~ |
| **all, in both** | 995.7 s | 999.5 s | +0.4% | 1674 MB | 1674 MB | +0.0% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (2 cases): PointCloudHashGrid/uniform/build/float/host, PointCloudHashGridBuild/uniform/rebuild/float/host

These probes compiled to the same code on both sides and were not run (348 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshBuild (4), MeshCSG (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), MeshTape (16), PointCloudBVHBuild (2), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

The probes differ between the sides (each side ran its own): Performance/PointCloudWithin/main.cpp, Performance/Common/Inputs.hpp

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 72080d04
base-fingerprint: 53a12547d4486d6bbf6e4e05e299ca1f89457555
head: 755fe628
head-fingerprint: 1b49daf44943ca091bee2b232c7eda70c89902e1
cases: 56
rounds: 2
reps: 3
date: 2026-12-25
-->

## Device comparison (CUDA): green

**Accepted:** -

`755fe628` against `72080d04` (72080d04b6015b442db0b99c3d6fd413f22cae3c), 2026-12-25.

**VERDICT: no regression (0 major, 0 minor across 56 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 56 cases

- base: 72080d04 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 755fe628 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `PointCloudBVH/uniform/closest-morton/float/hostdevice` | 674 µs | 677 µs | +0.5% | [-0.1%, +1.0%] | - | ~ | device 11.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/float/hostdevice` | 1.82 ms | 1.81 ms | -0.3% | [-0.6%, +0.0%] | - | ~ | device 5.7x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/float/hostdevice` | 994 µs | 990 µs | -0.4% | [-0.6%, -0.1%] | - | ~ | device 9.4x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/float/hostdevice` | 4.61 ms | 4.61 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/float/hostdevice` | 2.97 ms | 2.96 ms | -0.1% | [-0.3%, +0.0%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/uniform/closest-morton/double/hostdevice` | 7.09 ms | 7.09 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 1.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/double/hostdevice` | 7.80 ms | 7.78 ms | -0.3% | [-1.1%, +0.6%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/double/hostdevice` | 13.3 ms | 13.4 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 0.8x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/double/hostdevice` | 20.9 ms | 20.9 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 1.3x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/double/hostdevice` | 11.9 ms | 11.9 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 1.4x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/float/hostdevice` | 1.48 ms | 1.47 ms | -0.4% | [-3.0%, +2.2%] | - | ~ | device 6.4x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/float/hostdevice` | 3.88 ms | 3.89 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 3.3x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/float/hostdevice` | 524 µs | 527 µs | +0.5% | [-0.0%, +1.1%] | - | ~ | device 15.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/float/hostdevice` | 4.59 ms | 4.59 ms | +0.0% | [-1.5%, +1.6%] | - | ~ | device 6.5x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/float/hostdevice` | 4.26 ms | 4.29 ms | +0.8% | [-1.1%, +2.8%] | - | ~ | device 5.2x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/double/hostdevice` | 8.12 ms | 8.00 ms | -1.5% | [-2.0%, -1.0%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/double/hostdevice` | 15.8 ms | 15.7 ms | -0.6% | [-1.6%, +0.4%] | - | ~ | device 0.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/double/hostdevice` | 4.01 ms | 4.02 ms | +0.3% | [+0.0%, +0.5%] | - | ~ | device 2.1x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/double/hostdevice` | 17.5 ms | 17.5 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 1.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/double/hostdevice` | 14.8 ms | 14.9 ms | +0.6% | [+0.1%, +1.1%] | - | ~ | device 1.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/float/hostdevice` | 1.59 ms | 1.56 ms | -1.5% | [-2.6%, -0.3%] | - | ~ | device 10.5x faster than the host |
| `PointCloudBVH/sphere/closest-random/float/hostdevice` | 4.64 ms | 4.64 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/float/hostdevice` | 832 µs | 831 µs | -0.1% | [-0.7%, +0.4%] | - | ~ | device 10.3x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/float/hostdevice` | 2.86 ms | 2.86 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 6.9x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/float/hostdevice` | 4.14 ms | 4.13 ms | -0.4% | [-0.6%, -0.2%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/double/hostdevice` | 16.5 ms | 16.5 ms | -0.0% | [-1.1%, +1.0%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/closest-random/double/hostdevice` | 21.0 ms | 21.0 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 1.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/double/hostdevice` | 8.94 ms | 8.97 ms | +0.4% | [-0.1%, +0.8%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/double/hostdevice` | 14.6 ms | 14.5 ms | -0.4% | [-0.8%, -0.0%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/double/hostdevice` | 20.2 ms | 20.2 ms | -0.1% | [-0.6%, +0.3%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/float/hostdevice` | 2.71 ms | 2.79 ms | +2.7% | [+1.7%, +3.7%] | - | ~ | device 4.5x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/float/hostdevice` | 6.73 ms | 6.71 ms | -0.3% | [-0.4%, -0.1%] | - | ~ | device 2.3x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/float/hostdevice` | 1.38 ms | 1.38 ms | +0.4% | [+0.1%, +0.7%] | - | ~ | device 6.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/float/hostdevice` | 2.72 ms | 2.72 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 7.9x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/float/hostdevice` | 6.37 ms | 6.45 ms | +1.3% | [+0.7%, +2.0%] | - | ~ | device 3.0x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/double/hostdevice` | 34.1 ms | 33.6 ms | -1.4% | [-2.0%, -0.8%] | - | ~ | device 0.4x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/double/hostdevice` | 68.3 ms | 68.3 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 0.2x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/double/hostdevice` | 18.4 ms | 18.3 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 0.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/double/hostdevice` | 20.8 ms | 20.9 ms | +0.6% | [-0.0%, +1.2%] | - | ~ | device 1.0x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/double/hostdevice` | 38.3 ms | 38.4 ms | +0.3% | [-1.5%, +2.2%] | - | ~ | device 0.5x faster than the host |
| `PointCloudHashGridBuild/uniform/build/float/hostdevice` | 2.32 ms | 2.33 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ | device 3.9x faster than the host |
| `PointCloudHashGridBuild/uniform/rebuild/float/hostdevice` | 1.51 ms | 1.51 ms | -0.5% | [-0.8%, -0.2%] | +0.0% | ~ | device 6.1x faster than the host |
| `PointCloudHashGridBuild/uniform/build/double/hostdevice` | 2.95 ms | 2.95 ms | +0.1% | [+0.1%, +0.2%] | +0.0% | ~ | device 3.4x faster than the host |
| `PointCloudHashGridBuild/uniform/rebuild/double/hostdevice` | 1.97 ms | 1.97 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | device 5.2x faster than the host |
| `PointCloudWithin/grid-cutoff/uniform/density-morton/float/hostdevice` | - | - | - | - | - | new |  |
| `PointCloudWithin/grid/uniform/density-morton/float/hostdevice` | - | - | - | - | - | new |  |
| `PointCloudWithin/bvh/uniform/density-morton/float/hostdevice` | - | - | - | - | - | new |  |
| `PointCloudWithin/grid-cutoff/uniform/density-morton/double/hostdevice` | - | - | - | - | - | new |  |
| `PointCloudWithin/grid/uniform/density-morton/double/hostdevice` | - | - | - | - | - | new |  |
| `PointCloudWithin/bvh/uniform/density-morton/double/hostdevice` | - | - | - | - | - | new |  |
| `PointCloudWithin/grid-cutoff/clustered/density-morton/float/hostdevice` | - | - | - | - | - | new |  |
| `PointCloudWithin/grid/clustered/density-morton/float/hostdevice` | - | - | - | - | - | new |  |
| `PointCloudWithin/bvh/clustered/density-morton/float/hostdevice` | - | - | - | - | - | new |  |
| `PointCloudWithin/grid-cutoff/clustered/density-morton/double/hostdevice` | - | - | - | - | - | new |  |
| `PointCloudWithin/grid/clustered/density-morton/double/hostdevice` | - | - | - | - | - | new |  |
| `PointCloudWithin/bvh/clustered/density-morton/double/hostdevice` | - | - | - | - | - | new |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 7974.3 s → 7529.2 s (-5.6%), the largest peak 7162 MB → 7162 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.3 s | 14.2 s | -0.6% | 663 MB | 664 MB | +0.1% | ~ |
| `BVHRefit` | 7.7 s | 7.6 s | -1.3% | 570 MB | 570 MB | +0.1% | ~ |
| `BVHUnion` | 26.6 s | 26.5 s | -0.3% | 1088 MB | 1088 MB | +0.1% | ~ |
| `BVHUnionMixed` | 11.9 s | 11.8 s | -0.7% | 680 MB | 681 MB | +0.1% | ~ |
| `ClosestPrimitive` | 182.4 s | 180.4 s | -1.1% | 1648 MB | 1648 MB | -0.0% | ~ |
| `ClosestSurface` | 205.1 s | 202.2 s | -1.4% | 1759 MB | 1758 MB | -0.0% | ~ |
| `ConnectedComponents` | 24.4 s | 24.3 s | -0.4% | 1108 MB | 1109 MB | +0.1% | ~ |
| `Domain` | 69.7 s | 68.9 s | -1.2% | 1161 MB | 1161 MB | +0.0% | ~ |
| `DomainObject` | 68.0 s | 67.8 s | -0.4% | 1121 MB | 1121 MB | +0.0% | ~ |
| `EBGrid` | 21.1 s | 20.8 s | -1.4% | 812 MB | 813 MB | +0.1% | ~ |
| `Fused` | 63.7 s | 63.8 s | +0.2% | 1339 MB | 1339 MB | +0.0% | ~ |
| `LaunchTuning` | 659.2 s | 603.2 s | -8.5% | 4161 MB | 4162 MB | +0.0% | ~ |
| `Mesh` | 22.9 s | 23.1 s | +0.7% | 869 MB | 871 MB | +0.1% | ~ |
| `MeshBuild` | 14.0 s | 13.9 s | -0.5% | 622 MB | 622 MB | +0.0% | ~ |
| `MeshCSG` | 513.7 s | 462.0 s | -10.1% | 6438 MB | 6437 MB | -0.0% | ~ |
| `MeshClosestPoint` | 20.2 s | 20.1 s | -0.4% | 821 MB | 821 MB | +0.1% | ~ |
| `MeshIngest` | 11.7 s | 11.4 s | -3.0% | 594 MB | 594 MB | +0.1% | ~ |
| `MeshReconcile` | 11.6 s | 11.4 s | -1.6% | 571 MB | 572 MB | +0.1% | ~ |
| `MeshTape` | 991.9 s | 929.6 s | -6.3% | 7162 MB | 7162 MB | +0.0% | ~ |
| `PointCloud` | 13.4 s | 14.0 s | +4.5% | 624 MB | 625 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 8.2 s | 8.1 s | -1.1% | 570 MB | 571 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 7.5 s | 7.2 s | -3.1% | 570 MB | 571 MB | +0.2% | ~ |
| `PointCloudWithin` | - | 10.6 s | | - | 571 MB | | new |
| `Profiles` | 11.8 s | 11.9 s | +1.0% | 570 MB | 571 MB | +0.1% | ~ |
| `QueryOrder` | 17.4 s | 17.3 s | -0.6% | 753 MB | 753 MB | +0.1% | ~ |
| `Ray` | 215.9 s | 212.7 s | -1.5% | 4060 MB | 4060 MB | +0.0% | ~ |
| `RayCSG` | 250.4 s | 245.1 s | -2.1% | 4346 MB | 4345 MB | -0.0% | ~ |
| `RayCrossing` | 553.5 s | 511.3 s | -7.6% | 4438 MB | 4438 MB | +0.0% | ~ |
| `RayParticles` | 886.9 s | 839.4 s | -5.4% | 6024 MB | 6024 MB | +0.0% | ~ |
| `RayShell` | 532.9 s | 488.2 s | -8.4% | 5855 MB | 5855 MB | +0.0% | ~ |
| `Regions` | 472.5 s | 421.1 s | -10.9% | 4603 MB | 4626 MB | +0.5% | ~ |
| `Render` | 334.1 s | 300.1 s | -10.2% | 6014 MB | 6014 MB | -0.0% | ~ |
| `RenderSection` | 364.5 s | 347.1 s | -4.8% | 6690 MB | 6691 MB | +0.0% | ~ |
| `ShapeFamilies` | 29.1 s | 22.6 s | -22.2% | 631 MB | 632 MB | +0.1% | ~ |
| `Shapes` | 24.9 s | 22.9 s | -8.4% | 645 MB | 645 MB | +0.1% | ~ |
| `SphereCloudBVH` | 9.8 s | 9.3 s | -5.2% | 570 MB | 571 MB | +0.2% | ~ |
| `SphereCloudRays` | 202.1 s | 197.6 s | -2.3% | 4218 MB | 4218 MB | -0.0% | ~ |
| `SphereContacts` | 9.4 s | 8.5 s | -10.0% | 570 MB | 570 MB | +0.2% | ~ |
| `SurfaceParts` | 468.2 s | 466.4 s | -0.4% | 4818 MB | 4817 MB | -0.0% | ~ |
| `Tape` | 75.9 s | 72.8 s | -4.0% | 1153 MB | 1154 MB | +0.1% | ~ |
| `TapeBVHUnion` | 51.8 s | 52.3 s | +0.9% | 1094 MB | 1095 MB | +0.1% | ~ |
| `Weld` | 284.5 s | 281.9 s | -0.9% | 4687 MB | 4687 MB | -0.0% | ~ |
| `WeldedUnion` | 209.4 s | 208.3 s | -0.6% | 4129 MB | 4129 MB | +0.0% | ~ |
| **all, in both** | 7974.3 s | 7529.2 s | -5.6% | 7162 MB | 7162 MB | +0.0% | ~ |

Device kernels: 254 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 4 new, 0 gone. Spills are bytes stored/loaded per thread.


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

These probes compiled to the same code on both sides and were not run (430 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshBuild (6), MeshCSG (18), MeshClosestPoint (4), MeshReconcile (2), MeshTape (16), PointCloudBVHBuild (4), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10), WeldedUnion (10)

The probes differ between the sides (each side ran its own): Performance/PointCloudWithin/main.cpp, Performance/Common/Inputs.hpp

<!-- END receipt cuda -->
