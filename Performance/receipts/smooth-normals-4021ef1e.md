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
verdict: yellow
base: a5e29867
base-fingerprint: 2dc9b98d52447a1c59b0baef3e912eb27ceb68d3
head: e1212935
head-fingerprint: 4021ef1e3f2116e0914e3f439071e223cabdaf85
cases: 204
rounds: 2
reps: 3
date: 2027-01-02
-->

## Host comparison: yellow

**Accepted:** Accept them as a feature side effect

`e1212935` against `a5e29867` (a5e298677d63dbdfcef82c27378cf64e1b00a9bc), 2027-01-02.

**VERDICT: 2 minor regressions; look at them before accepting (see Flagged above)**

Performance comparison: 0 major, 2 minor, 7 faster, 0 differ, 0 lost, 204 cases

- base: a5e29867 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: e1212935 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 25.5 ms | 25.3 ms | -0.5% | [-1.8%, +0.8%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.2 ms | 15.2 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ | checksum differs (13446.22519 -> 13449.31455) |
| `MeshCSG/smooth-tape/firstHit/float/host` | 316 ms | 317 ms | +0.5% | [+0.2%, +0.7%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 229 ms | 230 ms | +0.3% | [+0.2%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 90.1 ms | 89.1 ms | -1.0% | [-2.0%, -0.1%] | +0.0% | ~ | tape/fused 3.56x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.5 ms | 80.5 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ | tape/fused 2.86x |
| `MeshCSG/union-tape/firstHit/double/host` | 27.9 ms | 27.8 ms | -0.5% | [-2.0%, +1.1%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.0 ms | 16.9 ms | -0.7% | [-1.8%, +0.6%] | +0.0% | ~ | checksum differs (13446.23666 -> 13449.31053) |
| `MeshCSG/smooth-tape/firstHit/double/host` | 354 ms | 355 ms | +0.4% | [-1.3%, +2.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 246 ms | 246 ms | -0.1% | [-0.6%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 95.6 ms | 96.0 ms | +0.4% | [+0.0%, +0.8%] | +0.0% | ~ | tape/fused 3.70x |
| `MeshCSG/smooth-fused/frame/double/host` | 87.1 ms | 87.0 ms | -0.0% | [-0.8%, +0.7%] | +0.0% | ~ | tape/fused 2.82x |
| `MeshTape/mesh/firstHit/float/host` | 43.0 ms | 43.2 ms | +0.6% | [+0.5%, +0.7%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 43.1 ms | 43.0 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 17.8 ms | 17.6 ms | -1.0% | [-1.4%, -0.5%] | +0.0% | ~ | checksum differs (30644.64379 -> 30649.85829) |
| `MeshTape/tape/firstHit/float/host` | 74.3 ms | 74.1 ms | -0.3% | [-0.6%, +0.0%] | +0.0% | ~ | mesh/tape 0.58x |
| `MeshTape/tape/firstCrossing/float/host` | 45.4 ms | 45.8 ms | +0.8% | [-0.1%, +1.7%] | +0.0% | ~ | mesh/tape 0.94x |
| `MeshTape/tape/frame/float/host` | 24.3 ms | 24.2 ms | -0.7% | [-1.8%, +0.5%] | +0.0% | ~ | mesh/tape 0.73x; checksum differs (30644.64379 -> 30649.85829) |
| `MeshTape/view/firstHit/float/host` | 77.5 ms | 77.4 ms | -0.1% | [-1.0%, +0.8%] | +0.0% | ~ | mesh/view 0.56x |
| `MeshTape/view/frame/float/host` | 25.3 ms | 25.4 ms | +0.4% | [-0.9%, +1.7%] | +0.0% | ~ | mesh/view 0.69x; checksum differs (30644.64379 -> 30649.85829) |
| `MeshTape/mesh/firstHit/double/host` | 48.1 ms | 48.5 ms | +0.9% | [+0.1%, +1.7%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 48.1 ms | 49.0 ms | +1.8% | [-0.4%, +4.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 19.6 ms | 19.6 ms | -0.1% | [-0.6%, +0.5%] | +0.0% | ~ | checksum differs (30644.63076 -> 30649.85014) |
| `MeshTape/tape/firstHit/double/host` | 80.1 ms | 80.8 ms | +0.8% | [+0.1%, +1.6%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/double/host` | 49.9 ms | 50.4 ms | +1.1% | [+0.5%, +1.7%] | +0.0% | ~ | mesh/tape 0.97x |
| `MeshTape/tape/frame/double/host` | 26.3 ms | 26.1 ms | -0.5% | [-0.9%, -0.1%] | +0.0% | ~ | mesh/tape 0.75x; checksum differs (30644.63076 -> 30649.85014) |
| `MeshTape/view/firstHit/double/host` | 82.9 ms | 84.5 ms | +2.0% | [+1.3%, +2.7%] | +0.0% | ~ | mesh/view 0.57x |
| `MeshTape/view/frame/double/host` | 28.3 ms | 28.1 ms | -0.4% | [-0.8%, -0.0%] | +0.0% | ~ | mesh/view 0.70x; checksum differs (30644.63076 -> 30649.85014) |
| `Profiles/nozzle-turned/signedDistance/float/host` | 53.4 ms | 53.5 ms | +0.1% | [-0.0%, +0.3%] | - | ~ |  |
| `Profiles/nozzle-turned/firstHit/float/host` | 18.2 ms | 18.2 ms | -0.2% | [-1.1%, +0.7%] | - | ~ |  |
| `Profiles/nozzle-extruded/signedDistance/float/host` | 54.3 ms | 54.4 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `Profiles/nozzle-extruded/firstHit/float/host` | 20.1 ms | 20.0 ms | -0.3% | [-0.8%, +0.1%] | - | ~ |  |
| `Profiles/nozzle-turned/signedDistance/double/host` | 58.9 ms | 58.8 ms | -0.1% | [-0.2%, -0.0%] | - | ~ |  |
| `Profiles/nozzle-turned/firstHit/double/host` | 25.1 ms | 24.8 ms | -0.9% | [-1.5%, -0.2%] | - | ~ |  |
| `Profiles/nozzle-extruded/signedDistance/double/host` | 59.8 ms | 60.0 ms | +0.3% | [+0.0%, +0.5%] | - | ~ |  |
| `Profiles/nozzle-extruded/firstHit/double/host` | 21.2 ms | 21.3 ms | +0.5% | [+0.3%, +0.7%] | - | ~ |  |
| `Ray/mesh/firstHit/float/host` | 42.9 ms | 43.2 ms | +0.7% | [+0.3%, +1.1%] | +0.0% | ~ | hand/api 1.00x |
| `Ray/mesh/firstHit-handrolled/float/host` | 43.0 ms | 43.3 ms | +0.7% | [+0.6%, +0.8%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 36.3 ms | 36.6 ms | +0.6% | [+0.3%, +0.9%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 72.6 ms | 72.8 ms | +0.3% | [+0.0%, +0.5%] | +0.0% | ~ | triangles/polygons 0.59x |
| `Ray/mesh-polygons/intersects/float/host` | 59.9 ms | 59.7 ms | -0.4% | [-0.7%, -0.1%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 5.21 ms | 5.17 ms | -0.9% | [-1.8%, +0.1%] | - | ~ | tape/fused 1.49x |
| `Ray/csg-tape/firstHit/float/host` | 7.61 ms | 7.68 ms | +1.0% | [+0.6%, +1.3%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 48.0 ms | 48.6 ms | +1.2% | [+0.9%, +1.5%] | +0.0% | ~ | hand/api 0.96x |
| `Ray/mesh/firstHit-handrolled/double/host` | 46.9 ms | 46.6 ms | -0.7% | [-0.9%, -0.5%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 40.5 ms | 40.2 ms | -0.7% | [-1.4%, -0.0%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 81.8 ms | 81.8 ms | -0.0% | [-0.7%, +0.7%] | +0.0% | ~ | triangles/polygons 0.59x |
| `Ray/mesh-polygons/intersects/double/host` | 67.2 ms | 67.1 ms | -0.1% | [-1.0%, +0.8%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.43 ms | 5.45 ms | +0.3% | [+0.0%, +0.6%] | - | ~ | tape/fused 1.45x |
| `Ray/csg-tape/firstHit/double/host` | 7.88 ms | 7.92 ms | +0.4% | [+0.1%, +0.8%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 17.6 ms | 17.1 ms | -2.7% | [-3.2%, -2.3%] | - | ~ | marched/traced 6.89x (was 6.65x) |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 117 ms | 118 ms | +0.8% | [+0.7%, +1.0%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 19.1 ms | 19.0 ms | -1.0% | [-2.0%, +0.1%] | +0.0% | ~ | marched/traced 7.80x |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 148 ms | 148 ms | -0.0% | [-0.0%, +0.0%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 32.4 ms | 32.4 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 19.7 ms | 18.9 ms | -4.0% | [-4.4%, -3.6%] | - | faster | marched/traced 6.63x (was 6.28x) |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 124 ms | 125 ms | +1.5% | [+1.3%, +1.6%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 19.9 ms | 19.8 ms | -0.2% | [-1.2%, +0.8%] | +0.0% | ~ | marched/traced 7.80x |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 155 ms | 155 ms | -0.2% | [-0.3%, +0.0%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 33.8 ms | 33.7 ms | -0.4% | [-0.6%, -0.2%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 43.0 ms | 43.1 ms | +0.2% | [-0.2%, +0.7%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 43.1 ms | 43.1 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.68 ms | 7.74 ms | +0.7% | [+0.4%, +1.0%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.21 ms | 6.15 ms | -0.9% | [-1.7%, -0.1%] | +0.0% | ~ | hit/crossing 1.26x |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 181 ms | 166 ms | -8.2% | [-15.0%, -0.4%] | +0.0% | faster |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 147 ms | 146 ms | -0.7% | [-0.9%, -0.4%] | +0.0% | ~ | hit/crossing 1.14x (was 1.23x) |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 68.5 ms | 68.4 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 56.2 ms | 56.2 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ | hit/crossing 1.22x |
| `RayCrossing/mesh/firstHit/double/host` | 47.6 ms | 48.5 ms | +1.8% | [+1.4%, +2.2%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 47.6 ms | 47.9 ms | +0.5% | [-0.5%, +1.6%] | +0.0% | ~ | hit/crossing 1.01x |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.95 ms | 7.94 ms | -0.0% | [-2.1%, +2.0%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.26 ms | 6.28 ms | +0.4% | [-0.5%, +1.2%] | +0.0% | ~ | hit/crossing 1.27x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 188 ms | 187 ms | -0.6% | [-1.1%, +0.0%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 165 ms | 166 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 76.6 ms | 77.0 ms | +0.5% | [-0.1%, +1.1%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 63.7 ms | 63.5 ms | -0.4% | [-0.9%, +0.2%] | +0.0% | ~ | hit/crossing 1.21x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 9.53 ms | 9.60 ms | +0.8% | [-0.3%, +1.8%] | +0.0% | ~ | marched/traced 5.37x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 51.4 ms | 51.6 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 6.47 ms | 6.43 ms | -0.7% | [-0.8%, -0.5%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 1.76 ms | 1.74 ms | -0.8% | [-1.2%, -0.4%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.78 ms | 6.80 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 9.65 ms | 9.62 ms | -0.3% | [-0.9%, +0.4%] | +0.0% | ~ | marched/traced 6.22x |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 60.1 ms | 59.9 ms | -0.3% | [-0.8%, +0.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 6.60 ms | 6.62 ms | +0.3% | [-0.6%, +1.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 1.86 ms | 1.79 ms | -3.8% | [-4.3%, -3.4%] | +0.0% | faster |  |
| `RayParticles/box-shell-tape/step/double/host` | 6.94 ms | 7.05 ms | +1.5% | [+0.7%, +2.3%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 215 ms | 216 ms | +0.7% | [-0.4%, +1.7%] | +0.0% | ~ | marched/traced 1.51x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 326 ms | 326 ms | -0.1% | [-0.2%, -0.1%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 214 ms | 213 ms | -0.6% | [-0.8%, -0.5%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 222 ms | 221 ms | -0.2% | [-0.2%, -0.1%] | +0.0% | ~ | marched/traced 1.65x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 364 ms | 365 ms | +0.3% | [+0.1%, +0.4%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 220 ms | 220 ms | +0.1% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.21 ms | 7.23 ms | +0.3% | [-0.6%, +1.2%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.9 ms | 12.0 ms | +0.8% | [+0.1%, +1.5%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 273 ms | 272 ms | -0.3% | [-0.4%, -0.2%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/host` | 12.3 ms | 12.6 ms | +2.0% | [+0.1%, +3.9%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 27.8 ms | 28.0 ms | +0.9% | [+0.7%, +1.0%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 20.0 ms | 19.9 ms | -0.3% | [-1.6%, +1.0%] | +0.0% | ~ | regions/hit 1.41x |
| `Regions/particles/region/double/host` | 7.74 ms | 7.74 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.2 ms | 12.2 ms | -0.2% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 280 ms | 281 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 13.0 ms | 12.9 ms | -0.9% | [-1.8%, -0.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 29.9 ms | 29.9 ms | +0.2% | [-0.4%, +0.9%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 20.9 ms | 21.0 ms | +0.7% | [-0.8%, +2.1%] | +0.0% | ~ | regions/hit 1.42x |
| `Render/csg/frame/float/host` | 13.1 ms | 13.1 ms | +0.2% | [-0.3%, +0.8%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.1 ms | 13.0 ms | -0.4% | [-1.0%, +0.3%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 17.8 ms | 17.6 ms | -0.9% | [-1.4%, -0.4%] | +0.0% | ~ | checksum differs (30644.64379 -> 30649.85829) |
| `Render/csg/frame/double/host` | 14.1 ms | 13.9 ms | -0.9% | [-3.6%, +1.8%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 14.1 ms | 13.8 ms | -2.1% | [-4.5%, +0.4%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.6 ms | 19.7 ms | +0.8% | [+0.6%, +1.1%] | +0.0% | ~ | checksum differs (30644.63076 -> 30649.85014) |
| `RenderExploded/assembly/frame-assembled/float/host` | 68.8 ms | 68.8 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-exploded/float/host` | 23.8 ms | 23.9 ms | +0.5% | [-0.4%, +1.5%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-assembled/double/host` | 68.9 ms | 68.9 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-exploded/double/host` | 26.3 ms | 26.2 ms | -0.3% | [-1.2%, +0.7%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/float/host` | 87.5 ms | 86.5 ms | -1.2% | [-2.2%, -0.2%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/float/host` | 145 ms | 145 ms | -0.2% | [-0.3%, -0.2%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/double/host` | 93.6 ms | 93.7 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/double/host` | 157 ms | 156 ms | -0.5% | [-0.8%, -0.1%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 66.6 ms | 66.4 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 69.0 ms | 69.2 ms | +0.3% | [-0.4%, +1.0%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/float/host` | 17.2 ms | 17.5 ms | +1.9% | [+0.0%, +3.9%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/double/host` | 18.3 ms | 18.4 ms | +0.3% | [-0.3%, +0.9%] | +0.0% | ~ |  |
| `ShapeFamilies/icosahedron/signedDistance/float/host` | 16.6 ms | 16.5 ms | -0.3% | [-1.0%, +0.5%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/float/host` | 12.0 ms | 12.0 ms | -0.0% | [-0.2%, +0.1%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/float/host` | 3.40 ms | 3.41 ms | +0.5% | [-0.2%, +1.2%] | - | ~ |  |
| `ShapeFamilies/hyperboloid/signedDistance/float/host` | 17.0 ms | 17.0 ms | +0.1% | [+0.1%, +0.2%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/host` | 17.4 ms | 17.4 ms | +0.2% | [+0.1%, +0.3%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/float/host` | 10.4 ms | 10.5 ms | +0.7% | [-0.2%, +1.6%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/float/host` | 10.1 ms | 10.1 ms | -0.0% | [-0.1%, +0.1%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/float/host` | 986 µs | 977 µs | -1.0% | [-1.8%, -0.1%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/float/host` | 2.01 ms | 2.01 ms | -0.0% | [-0.5%, +0.4%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/float/host` | 27.1 ms | 27.1 ms | +0.2% | [-0.0%, +0.5%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/float/host` | 5.12 ms | 5.08 ms | -0.8% | [-1.4%, -0.1%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/float/host` | 36.4 ms | 36.4 ms | +0.1% | [-0.6%, +0.9%] | - | ~ |  |
| `ShapeFamilies/icosahedron/signedDistance/double/host` | 16.7 ms | 16.9 ms | +0.9% | [-0.0%, +1.8%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/double/host` | 12.2 ms | 12.2 ms | +0.1% | [+0.0%, +0.1%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/double/host` | 3.28 ms | 3.55 ms | +8.4% | [+6.8%, +8.9%] | - | minor |  |
| `ShapeFamilies/hyperboloid/signedDistance/double/host` | 27.6 ms | 27.6 ms | +0.0% | [-0.3%, +0.4%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/host` | 29.0 ms | 28.9 ms | -0.3% | [-0.5%, -0.1%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/double/host` | 12.7 ms | 12.7 ms | -0.3% | [-0.8%, +0.2%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/double/host` | 16.4 ms | 16.3 ms | -0.5% | [-1.0%, +0.1%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/double/host` | 1.15 ms | 1.14 ms | -1.1% | [-1.9%, -0.3%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/double/host` | 2.50 ms | 2.48 ms | -0.9% | [-2.5%, +0.8%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/double/host` | 33.7 ms | 33.7 ms | -0.1% | [-0.2%, +0.1%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/double/host` | 10.9 ms | 10.9 ms | +0.0% | [-0.1%, +0.2%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/double/host` | 40.5 ms | 40.1 ms | -1.0% | [-1.4%, -0.5%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/float/host` | 33.0 ms | 32.9 ms | -0.2% | [-0.3%, -0.1%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/float/host` | 4.98 ms | 5.00 ms | +0.4% | [-0.7%, +1.6%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/float/host` | 4.18 ms | 4.17 ms | -0.0% | [-0.6%, +0.5%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/float/host` | 17.3 ms | 17.4 ms | +0.2% | [-0.0%, +0.4%] | - | ~ |  |
| `Shapes/tube/signedDistance/float/host` | 4.30 ms | 4.31 ms | +0.2% | [-0.4%, +0.8%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/float/host` | 4.19 ms | 4.10 ms | -2.0% | [-2.3%, -1.6%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/float/host` | 2.21 ms | 2.21 ms | +0.1% | [-0.6%, +0.8%] | - | ~ |  |
| `Shapes/cut-hollow-sphere/signedDistance/float/host` | 1.46 ms | 1.45 ms | -0.7% | [-2.1%, +0.7%] | - | ~ |  |
| `Shapes/wedge/signedDistance/float/host` | 2.09 ms | 2.08 ms | -0.6% | [-2.1%, +1.0%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/float/host` | 26.2 ms | 25.5 ms | -2.8% | [-3.8%, -1.7%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/double/host` | 46.1 ms | 46.1 ms | -0.1% | [-0.2%, -0.1%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/double/host` | 5.43 ms | 5.43 ms | -0.0% | [-0.9%, +0.9%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/double/host` | 4.48 ms | 4.48 ms | -0.1% | [-1.0%, +0.9%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/double/host` | 22.5 ms | 22.5 ms | -0.0% | [-1.1%, +1.1%] | - | ~ |  |
| `Shapes/tube/signedDistance/double/host` | 5.79 ms | 4.52 ms | -21.9% | [-35.6%, -1.0%] | - | faster |  |
| `Shapes/capped-torus/signedDistance/double/host` | 6.20 ms | 5.45 ms | -12.1% | [-26.1%, +6.8%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/double/host` | 2.60 ms | 2.50 ms | -3.9% | [-7.0%, -0.7%] | - | faster |  |
| `Shapes/cut-hollow-sphere/signedDistance/double/host` | 1.78 ms | 1.77 ms | -0.3% | [-0.6%, +0.0%] | - | ~ |  |
| `Shapes/wedge/signedDistance/double/host` | 2.07 ms | 2.07 ms | -0.3% | [-1.8%, +1.3%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/double/host` | 30.5 ms | 30.2 ms | -0.9% | [-1.9%, +0.1%] | - | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 72.8 ms | 72.8 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 288 ms | 289 ms | +0.2% | [-0.0%, +0.4%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 291 ms | 291 ms | +0.1% | [-0.4%, +0.5%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 83.7 ms | 83.9 ms | +0.3% | [-0.1%, +0.6%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 337 ms | 337 ms | +0.1% | [-0.3%, +0.4%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 343 ms | 342 ms | -0.4% | [-1.0%, +0.2%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 143 ms | 143 ms | -0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 89.6 ms | 89.5 ms | -0.0% | [-0.3%, +0.2%] | +0.0% | ~ | surface/leaf 1.60x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 149 ms | 130 ms | -12.8% | [-22.5%, -0.3%] | +0.0% | faster |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 72.7 ms | 72.7 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ | surface/leaf 1.79x (was 2.05x) |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 59.3 ms | 59.5 ms | +0.4% | [+0.3%, +0.5%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 31.9 ms | 31.9 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ | surface/hit 1.87x |
| `SurfaceParts/boxes/closestSurface/double/host` | 145 ms | 144 ms | -0.3% | [-0.6%, -0.0%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 90.7 ms | 91.0 ms | +0.3% | [+0.1%, +0.4%] | +0.0% | ~ | surface/leaf 1.59x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 143 ms | 143 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 80.7 ms | 80.2 ms | -0.5% | [-1.1%, +0.1%] | +0.0% | ~ | surface/leaf 1.78x |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 65.8 ms | 65.8 ms | +0.0% | [-0.6%, +0.6%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 35.7 ms | 35.9 ms | +0.7% | [-0.1%, +1.5%] | +0.0% | ~ | surface/hit 1.83x |
| `Weld/particles/region/float/host` | 7.75 ms | 7.75 ms | +0.0% | [-0.5%, +0.6%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.1 ms | 12.1 ms | -0.2% | [-0.7%, +0.4%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 418 µs | 439 µs | +4.9% | [+3.6%, +6.1%] | +0.0% | minor |  |
| `Weld/blocks/closestSurface/float/host` | 916 µs | 925 µs | +1.0% | [-0.1%, +2.1%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.80 ms | 3.89 ms | +2.3% | [+0.8%, +3.4%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.26 ms | 8.25 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.8 ms | 13.1 ms | -5.2% | [-5.6%, -4.8%] | +0.0% | faster |  |
| `Weld/blocks/region/double/host` | 420 µs | 420 µs | -0.1% | [-2.4%, +2.3%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 970 µs | 951 µs | -1.9% | [-3.5%, -0.3%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.09 ms | 4.10 ms | +0.1% | [-1.7%, +1.9%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/host` | 5.84 ms | 5.79 ms | -1.0% | [-1.5%, -0.5%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/host` | 2.06 ms | 2.06 ms | -0.2% | [-0.7%, +0.2%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/host` | 3.94 ms | 3.93 ms | -0.1% | [-2.0%, +1.8%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/host` | 1.34 ms | 1.33 ms | -1.0% | [-3.4%, +1.5%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/float/host` | 7.67 ms | 7.58 ms | -1.2% | [-2.3%, -0.1%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/host` | 5.97 ms | 5.91 ms | -1.0% | [-2.1%, +0.1%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/host` | 2.20 ms | 2.19 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/host` | 4.10 ms | 4.11 ms | +0.2% | [-0.1%, +0.6%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/host` | 1.36 ms | 1.38 ms | +1.2% | [-0.4%, +2.8%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/double/host` | 8.94 ms | 8.91 ms | -0.3% | [-2.0%, +1.4%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1144.4 s → 1139.1 s (-0.5%), the largest peak 1688 MB → 1688 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.9 s | 9.8 s | -0.8% | 646 MB | 646 MB | +0.0% | ~ |
| `BVHRefit` | 4.5 s | 4.4 s | -1.5% | 571 MB | 572 MB | +0.1% | ~ |
| `BVHUnion` | 19.9 s | 20.0 s | +0.5% | 984 MB | 984 MB | +0.1% | ~ |
| `BVHUnionMixed` | 8.1 s | 7.9 s | -3.0% | 603 MB | 604 MB | +0.1% | ~ |
| `ClosestPrimitive` | 39.8 s | 39.3 s | -1.2% | 1522 MB | 1522 MB | +0.1% | ~ |
| `ClosestSurface` | 33.6 s | 32.7 s | -2.6% | 1337 MB | 1338 MB | +0.1% | ~ |
| `ConnectedComponents` | 18.4 s | 18.2 s | -0.9% | 970 MB | 970 MB | -0.0% | ~ |
| `Domain` | 21.5 s | 21.6 s | +0.1% | 1113 MB | 1114 MB | +0.0% | ~ |
| `DomainObject` | 19.5 s | 19.1 s | -1.9% | 1012 MB | 1012 MB | -0.0% | ~ |
| `EBGrid` | 15.2 s | 14.8 s | -2.7% | 900 MB | 899 MB | -0.2% | ~ |
| `Fused` | 27.9 s | 27.4 s | -1.9% | 1352 MB | 1352 MB | +0.0% | ~ |
| `LaunchTuning` | 45.1 s | 44.1 s | -2.2% | 1345 MB | 1345 MB | -0.0% | ~ |
| `Mesh` | 16.4 s | 16.3 s | -0.8% | 842 MB | 843 MB | +0.0% | ~ |
| `MeshBuild` | 9.0 s | 9.0 s | +0.5% | 591 MB | 591 MB | +0.0% | ~ |
| `MeshCSG` | 49.5 s | 48.8 s | -1.4% | 1446 MB | 1445 MB | -0.1% | ~ |
| `MeshClosestPoint` | 15.0 s | 14.6 s | -2.8% | 840 MB | 841 MB | +0.0% | ~ |
| `MeshIngest` | 7.4 s | 7.4 s | -0.5% | 592 MB | 592 MB | +0.1% | ~ |
| `MeshReconcile` | 7.3 s | 7.2 s | -1.3% | 594 MB | 594 MB | +0.0% | ~ |
| `MeshTape` | 53.6 s | 54.1 s | +1.0% | 1557 MB | 1567 MB | +0.7% | ~ |
| `PointCloud` | 7.8 s | 7.7 s | -2.1% | 590 MB | 590 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 4.1 s | 4.0 s | -2.2% | 503 MB | 503 MB | -0.0% | ~ |
| `PointCloudHashGridBuild` | 3.6 s | 3.5 s | -2.5% | 480 MB | 480 MB | -0.0% | ~ |
| `PointCloudWithin` | 5.8 s | 5.7 s | -1.6% | 597 MB | 598 MB | +0.1% | ~ |
| `Profiles` | 5.0 s | 4.8 s | -3.5% | 563 MB | 563 MB | -0.0% | ~ |
| `QueryOrder` | 11.6 s | 11.5 s | -0.6% | 796 MB | 795 MB | -0.1% | ~ |
| `Ray` | 43.2 s | 43.0 s | -0.5% | 1372 MB | 1373 MB | +0.1% | ~ |
| `RayCSG` | 38.3 s | 40.0 s | +4.4% | 1275 MB | 1278 MB | +0.2% | ~ |
| `RayCrossing` | 54.7 s | 53.8 s | -1.5% | 1661 MB | 1660 MB | -0.1% | ~ |
| `RayParticles` | 57.7 s | 57.1 s | -1.1% | 1635 MB | 1636 MB | +0.1% | ~ |
| `RayShell` | 44.3 s | 44.4 s | +0.3% | 1331 MB | 1331 MB | +0.0% | ~ |
| `Regions` | 35.8 s | 36.1 s | +0.6% | 1298 MB | 1299 MB | +0.0% | ~ |
| `Render` | 45.7 s | 45.3 s | -0.8% | 1339 MB | 1340 MB | +0.1% | ~ |
| `RenderExploded` | 41.2 s | 41.2 s | +0.1% | 1320 MB | 1320 MB | -0.0% | ~ |
| `RenderPhysical` | 36.0 s | 36.2 s | +0.5% | 1301 MB | 1302 MB | +0.1% | ~ |
| `RenderSection` | 37.3 s | 37.6 s | +0.7% | 1292 MB | 1292 MB | +0.0% | ~ |
| `RenderSkies` | 35.6 s | 36.0 s | +1.0% | 1302 MB | 1300 MB | -0.1% | ~ |
| `ShapeFamilies` | 8.6 s | 9.0 s | +4.2% | 590 MB | 590 MB | +0.1% | ~ |
| `Shapes` | 9.5 s | 9.0 s | -5.0% | 604 MB | 594 MB | -1.7% | ~ |
| `SphereCloudBVH` | 5.1 s | 5.0 s | -1.4% | 590 MB | 591 MB | +0.0% | ~ |
| `SphereCloudRays` | 34.2 s | 34.1 s | -0.3% | 1306 MB | 1305 MB | -0.0% | ~ |
| `SphereContacts` | 4.7 s | 4.6 s | -1.6% | 556 MB | 556 MB | +0.1% | ~ |
| `SurfaceParts` | 50.4 s | 50.3 s | -0.2% | 1688 MB | 1688 MB | +0.0% | ~ |
| `Tape` | 20.7 s | 20.5 s | -0.9% | 1074 MB | 1074 MB | +0.0% | ~ |
| `TapeBVHUnion` | 18.1 s | 18.1 s | -0.4% | 947 MB | 947 MB | +0.0% | ~ |
| `Weld` | 32.5 s | 32.8 s | +0.9% | 1301 MB | 1301 MB | +0.0% | ~ |
| `WeldedUnion` | 30.9 s | 30.7 s | -0.5% | 1296 MB | 1296 MB | +0.0% | ~ |
| **all, in both** | 1144.4 s | 1139.1 s | -0.5% | 1688 MB | 1688 MB | +0.0% | ~ |


Flagged after 2 rounds, and judged on 10 (3 cases): ShapeFamilies/box-frame/signedDistance/double/host, Weld/blocks/region/float/host, Weld/blocks/regionChanges/float/host

These probes compiled to the same code on both sides and were not run (208 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshBuild (4), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), PointCloudWithin (12), QueryOrder (6), SphereCloudBVH (6), SphereContacts (2), Tape (20), TapeBVHUnion (4)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: yellow
base: a5e29867
base-fingerprint: 2dc9b98d52447a1c59b0baef3e912eb27ceb68d3
head: e1212935
head-fingerprint: 4021ef1e3f2116e0914e3f439071e223cabdaf85
cases: 296
rounds: 2
reps: 3
date: 2027-01-02
-->

## Device comparison (CUDA): yellow

**Accepted:** -

`e1212935` against `a5e29867` (a5e298677d63dbdfcef82c27378cf64e1b00a9bc), 2027-01-02.

**VERDICT: 1 minor regression; look at it before accepting (see Flagged above)**

Performance comparison: 0 major, 1 minor, 1 faster, 0 differ, 0 lost, 296 cases

- base: a5e29867 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: e1212935 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 6.05 ms | 6.01 ms | -0.7% | [-1.7%, +0.3%] | +0.0% | ~ | device 14.7x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 6.05 ms | 6.03 ms | -0.3% | [-0.9%, +0.3%] | +0.0% | ~ | device 14.6x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 6.02 ms | 6.05 ms | +0.5% | [-1.4%, +2.5%] | +0.0% | ~ | device 14.6x faster than the host; default/this 0.99x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 6.06 ms | 6.06 ms | -0.0% | [-0.5%, +0.5%] | +0.0% | ~ | device 14.7x faster than the host; default/this 0.99x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 732 µs | 728 µs | -0.6% | [-0.8%, -0.4%] | +0.0% | ~ | device 3.5x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.83 ms | 1.87 ms | +2.1% | [+1.8%, +2.4%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.39x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.09 ms | 1.10 ms | +0.8% | [-0.1%, +1.7%] | +0.0% | ~ | device 2.4x faster than the host; default/this 0.66x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 854 µs | 855 µs | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ | device 3.0x faster than the host; default/this 0.85x |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 728 µs | 727 µs | -0.1% | [-0.6%, +0.4%] | +0.0% | ~ | device 12.2x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 817 µs | 817 µs | -0.0% | [-0.8%, +0.7%] | +0.0% | ~ | device 10.9x faster than the host; default/this 0.89x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 725 µs | 728 µs | +0.4% | [+0.2%, +0.5%] | +0.0% | ~ | device 12.2x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 715 µs | 713 µs | -0.3% | [-0.5%, -0.0%] | +0.0% | ~ | device 12.3x faster than the host; default/this 1.02x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 147 ms | 146 ms | -0.9% | [-2.2%, +0.4%] | +0.0% | ~ | device 0.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 149 ms | 147 ms | -1.6% | [-3.4%, +0.3%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.99x |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 150 ms | 148 ms | -1.5% | [-3.2%, +0.1%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.99x |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 146 ms | 149 ms | +1.9% | [-0.1%, +4.0%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.98x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.41 ms | 1.41 ms | -0.1% | [-0.6%, +0.4%] | +0.0% | ~ | device 1.9x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 2.82 ms | 2.82 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | device 1.0x faster than the host; default/this 0.50x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.96 ms | 2.00 ms | +2.0% | [+1.8%, +2.2%] | +0.0% | ~ | device 1.3x faster than the host; default/this 0.70x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.60 ms | 1.58 ms | -1.2% | [-1.6%, -0.8%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.89x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.24 ms | 7.24 ms | -0.1% | [-0.8%, +0.6%] | +0.0% | ~ | device 1.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.27 ms | 7.29 ms | +0.3% | [-0.7%, +1.3%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.23 ms | 7.21 ms | -0.2% | [-0.6%, +0.1%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.32 ms | 7.31 ms | -0.2% | [-1.5%, +1.2%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.06 ms | 2.07 ms | +0.6% | [-0.2%, +1.4%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.44 ms | 3.46 ms | +0.6% | [-0.0%, +1.2%] | - | ~ | device 3.0x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.05 ms | 6.13 ms | +1.4% | [+1.2%, +1.7%] | - | ~ | device 3.8x faster than the host; checksum differs (215184.6871 -> 215209.5542) |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 64.1 ms | 63.7 ms | -0.7% | [-1.6%, +0.1%] | - | ~ | device 3.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 93.8 ms | 94.7 ms | +0.9% | [-0.4%, +2.2%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 240 ms | 237 ms | -1.4% | [-2.6%, -0.1%] | - | ~ | device 3.6x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 18.4 ms | 18.3 ms | -0.4% | [-2.0%, +1.2%] | - | ~ | device 2.6x faster than the host; tape/fused 3.48x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 20.2 ms | 20.3 ms | +0.4% | [-0.8%, +1.5%] | - | ~ | device 2.8x faster than the host; tape/fused 4.66x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 49.2 ms | 49.7 ms | +1.0% | [-0.1%, +2.1%] | - | ~ | device 5.3x faster than the host (was 5.1x); tape/fused 4.77x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 20.5 ms | 20.8 ms | +1.7% | [-5.5%, +9.3%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 38.2 ms | 38.2 ms | -0.0% | [-0.6%, +0.6%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 40.1 ms | 40.1 ms | -0.0% | [-2.2%, +2.2%] | - | ~ | device 0.7x faster than the host (was 0.6x); checksum differs (215182.686 -> 215207.8922) |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 575 ms | 542 ms | -5.9% | [-13.3%, +2.2%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 852 ms | 844 ms | -0.9% | [-3.2%, +1.4%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.97 s | 1.97 s | -0.3% | [-3.5%, +3.1%] | - | ~ | device 0.5x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 184 ms | 179 ms | -2.9% | [-3.8%, -2.1%] | - | ~ | device 0.3x faster than the host; tape/fused 3.03x (was 3.13x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 282 ms | 286 ms | +1.4% | [-3.1%, +6.2%] | - | ~ | device 0.2x faster than the host; tape/fused 2.95x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 499 ms | 511 ms | +2.4% | [-3.3%, +8.2%] | - | ~ | device 0.5x faster than the host; tape/fused 3.85x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.27 ms | 1.27 ms | +0.3% | [-0.5%, +1.0%] | - | ~ | device 8.8x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.27 ms | 1.26 ms | -0.6% | [-1.1%, -0.1%] | - | ~ | device 8.9x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.11 ms | 2.15 ms | +1.6% | [+0.6%, +2.5%] | - | ~ | device 5.3x faster than the host; checksum differs (217922.1373 -> 217965.3365) |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.49 ms | 3.53 ms | +1.2% | [+1.1%, +1.3%] | - | ~ | device 5.5x faster than the host; mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.38 ms | 2.39 ms | +0.5% | [+0.3%, +0.8%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.07 ms | 4.07 ms | -0.2% | [-0.3%, +0.0%] | - | ~ | device 3.7x faster than the host; mesh/tape 0.53x; checksum differs (217922.1373 -> 217965.3365) |
| `MeshTape/view/firstHit/float/hostdevice` | 3.74 ms | 3.78 ms | +1.2% | [+1.0%, +1.3%] | - | ~ | device 5.3x faster than the host; mesh/view 0.34x |
| `MeshTape/view/frame/float/hostdevice` | 5.33 ms | 5.33 ms | -0.0% | [-0.5%, +0.4%] | - | ~ | device 3.1x faster than the host; mesh/view 0.40x; checksum differs (217922.1373 -> 217965.3365) |
| `MeshTape/mesh/firstHit/double/hostdevice` | 27.9 ms | 28.1 ms | +0.5% | [+0.4%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 27.9 ms | 27.9 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.3 ms | 23.8 ms | -2.0% | [-2.3%, -1.7%] | - | ~ | device 0.5x faster than the host; checksum differs (217922.1769 -> 217965.9812) |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.1 ms | 40.4 ms | +0.8% | [+0.3%, +1.2%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.2 ms | 28.2 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 31.0 ms | 30.4 ms | -1.7% | [-2.0%, -1.3%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.78x; checksum differs (217922.1769 -> 217965.9812) |
| `MeshTape/view/firstHit/double/hostdevice` | 40.4 ms | 40.2 ms | -0.6% | [-1.0%, -0.1%] | - | ~ | device 0.5x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 33.7 ms | 33.2 ms | -1.4% | [-1.8%, -0.9%] | - | ~ | device 0.5x faster than the host; mesh/view 0.72x; checksum differs (217922.1769 -> 217965.9812) |
| `Profiles/nozzle-turned/signedDistance/float/hostdevice` | 360 µs | 361 µs | +0.1% | [-0.1%, +0.4%] | - | ~ | device 51.3x faster than the host |
| `Profiles/nozzle-turned/firstHit/float/hostdevice` | 1.64 ms | 1.64 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 1.9x faster than the host |
| `Profiles/nozzle-extruded/signedDistance/float/hostdevice` | 418 µs | 418 µs | -0.0% | [-0.1%, +0.1%] | - | ~ | device 46.0x faster than the host |
| `Profiles/nozzle-extruded/firstHit/float/hostdevice` | 648 µs | 646 µs | -0.3% | [-0.4%, -0.3%] | - | ~ | device 5.8x faster than the host |
| `Profiles/nozzle-turned/signedDistance/double/hostdevice` | 11.7 ms | 11.7 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 1.7x faster than the host |
| `Profiles/nozzle-turned/firstHit/double/hostdevice` | 37.7 ms | 37.7 ms | +0.1% | [-0.3%, +0.6%] | - | ~ | device 0.1x faster than the host |
| `Profiles/nozzle-extruded/signedDistance/double/hostdevice` | 13.8 ms | 13.8 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 1.5x faster than the host |
| `Profiles/nozzle-extruded/firstHit/double/hostdevice` | 14.5 ms | 14.6 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 0.3x faster than the host |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 657 µs | 657 µs | +0.0% | [-0.8%, +0.9%] | - | ~ | device 12.2x faster than the host; hand/api 0.93x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.27 ms | 1.26 ms | -0.5% | [-0.9%, -0.1%] | - | ~ | device 8.7x faster than the host; hand/api 0.94x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 614 µs | 614 µs | +0.0% | [-2.1%, +2.2%] | - | ~ | device 11.9x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.19 ms | 1.19 ms | -0.0% | [-1.3%, +1.3%] | - | ~ | device 8.4x faster than the host |
| `Ray/mesh/intersects-morton/float/hostdevice` | 568 µs | 576 µs | +1.3% | [+0.6%, +2.0%] | - | ~ | device 10.5x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.08 ms | 1.08 ms | +0.2% | [-0.0%, +0.4%] | - | ~ | device 7.6x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.16 ms | 1.16 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 7.4x faster than the host; triangles/polygons 0.57x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.45 ms | 2.45 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 5.4x faster than the host; triangles/polygons 0.52x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.04 ms | 1.04 ms | +0.4% | [+0.1%, +0.7%] | - | ~ | device 7.7x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.15 ms | 2.15 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 5.7x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 612 µs | 612 µs | +0.0% | [-5.1%, +5.5%] | - | ~ | device 2.4x faster than the host; tape/fused 1.19x |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 695 µs | 662 µs | -4.8% | [-9.3%, +0.1%] | - | ~ | device 2.7x faster than the host (was 2.6x); tape/fused 1.33x (was 1.27x) |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 733 µs | 727 µs | -0.9% | [-0.9%, -0.8%] | - | ~ | device 3.4x faster than the host |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 882 µs | 883 µs | +0.2% | [-0.2%, +0.5%] | - | ~ | device 3.3x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 17.3 ms | 17.3 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 0.5x faster than the host; hand/api 0.97x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 27.8 ms | 27.9 ms | +0.3% | [+0.0%, +0.6%] | - | ~ | device 0.4x faster than the host; hand/api 0.97x |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 16.9 ms | 16.8 ms | -1.0% | [-2.3%, +0.3%] | - | ~ | device 0.5x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 27.2 ms | 27.2 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh/intersects-morton/double/hostdevice` | 14.7 ms | 14.6 ms | -1.0% | [-2.6%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 24.0 ms | 23.8 ms | -0.7% | [-0.9%, -0.5%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 15.2 ms | 15.2 ms | +0.0% | [-0.7%, +0.8%] | - | ~ | device 0.6x faster than the host; triangles/polygons 1.13x |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 22.5 ms | 22.5 ms | +0.1% | [-0.5%, +0.7%] | - | ~ | device 0.6x faster than the host; triangles/polygons 1.24x |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 13.1 ms | 13.3 ms | +1.4% | [-0.2%, +3.1%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 20.1 ms | 20.3 ms | +0.8% | [+0.7%, +0.9%] | - | ~ | device 0.6x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.25 ms | 1.25 ms | +0.5% | [-0.1%, +1.0%] | - | ~ | device 1.4x faster than the host (was 1.3x); tape/fused 1.13x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.36 ms | 2.37 ms | +0.4% | [-0.3%, +1.0%] | - | ~ | device 0.9x faster than the host (was 0.8x); tape/fused 1.06x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.40 ms | 1.41 ms | +0.9% | [+0.7%, +1.0%] | - | ~ | device 1.9x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.50 ms | 2.52 ms | +0.6% | [+0.2%, +1.1%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.56 ms | 2.56 ms | +0.3% | [+0.2%, +0.4%] | - | ~ | device 2.8x faster than the host (was 2.5x); marched/traced 3.52x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.99 ms | 2.99 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 2.6x faster than the host (was 2.3x); marched/traced 4.65x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 9.01 ms | 9.02 ms | +0.1% | [-0.3%, +0.4%] | - | ~ | device 4.2x faster than the host (was 4.8x) |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.9 ms | 13.9 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 3.1x faster than the host (was 3.6x) |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.42 ms | 2.41 ms | -0.2% | [-0.6%, +0.1%] | - | ~ | device 2.6x faster than the host; marched/traced 12.34x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 6.11 ms | 6.09 ms | -0.4% | [-0.6%, -0.1%] | - | ~ | device 1.3x faster than the host; marched/traced 9.30x |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 29.8 ms | 29.8 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 2.7x faster than the host (was 2.4x) |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 56.4 ms | 56.6 ms | +0.4% | [-0.0%, +0.8%] | - | ~ | device 2.0x faster than the host (was 2.1x) |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.77 ms | 5.77 ms | -0.0% | [-0.0%, -0.0%] | - | ~ | device 1.5x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 9.74 ms | 9.77 ms | +0.3% | [+0.2%, +0.5%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 6.13 ms | 6.18 ms | +0.7% | [+0.3%, +1.2%] | - | ~ | device 1.1x faster than the host (was 1.2x); marched/traced 26.13x |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.5 ms | 10.6 ms | +0.4% | [+0.1%, +0.8%] | - | ~ | device 0.7x faster than the host (was 0.7x); marched/traced 24.43x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 158 ms | 161 ms | +2.2% | [+0.1%, +4.3%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 258 ms | 259 ms | +0.3% | [-0.2%, +0.8%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.78 ms | 4.76 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 1.4x faster than the host; marched/traced 23.37x (was 22.66x) |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.3 ms | 12.4 ms | +0.3% | [-0.1%, +0.6%] | - | ~ | device 0.7x faster than the host; marched/traced 17.57x |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 108 ms | 111 ms | +2.8% | [-0.7%, +6.4%] | - | ~ | device 0.7x faster than the host (was 0.6x) |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 217 ms | 217 ms | +0.3% | [-1.5%, +2.1%] | - | ~ | device 0.5x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 17.0 ms | 16.7 ms | -1.5% | [-1.8%, -1.2%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 23.4 ms | 23.5 ms | +0.5% | [+0.2%, +0.7%] | - | ~ | device 0.6x faster than the host |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 661 µs | 657 µs | -0.6% | [-0.9%, -0.2%] | - | ~ | device 12.3x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.27 ms | 1.27 ms | -0.6% | [-1.4%, +0.2%] | - | ~ | device 8.8x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 667 µs | 663 µs | -0.5% | [-2.0%, +0.9%] | - | ~ | device 12.2x faster than the host; hit/crossing 0.99x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.27 ms | 1.26 ms | -0.3% | [-0.7%, +0.0%] | - | ~ | device 8.8x faster than the host; hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 701 µs | 701 µs | +0.1% | [-0.7%, +0.9%] | - | ~ | device 3.7x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 882 µs | 884 µs | +0.2% | [-0.5%, +0.9%] | - | ~ | device 3.4x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 594 µs | 606 µs | +2.0% | [+1.7%, +2.4%] | - | ~ | device 3.3x faster than the host; hit/crossing 1.16x |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 620 µs | 625 µs | +0.8% | [+0.8%, +0.9%] | - | ~ | device 3.8x faster than the host; hit/crossing 1.41x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.68 ms | 4.71 ms | +0.5% | [+0.4%, +0.7%] | - | ~ | device 6.9x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.2 ms | 10.2 ms | +0.6% | [+0.5%, +0.7%] | - | ~ | device 4.0x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.09 ms | 4.08 ms | -0.3% | [-0.3%, -0.2%] | - | ~ | device 6.9x faster than the host; hit/crossing 1.15x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 8.90 ms | 8.91 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 4.1x faster than the host; hit/crossing 1.15x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 57.3 ms | 57.7 ms | +0.7% | [-1.3%, +2.8%] | - | ~ | device 3.0x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 83.4 ms | 83.3 ms | -0.0% | [-0.4%, +0.3%] | - | ~ | device 2.5x faster than the host (was 2.3x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 47.6 ms | 47.6 ms | +0.0% | [-0.8%, +0.8%] | - | ~ | device 3.0x faster than the host; hit/crossing 1.21x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 62.9 ms | 62.9 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 2.5x faster than the host (was 2.7x); hit/crossing 1.32x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 17.3 ms | 17.3 ms | -0.4% | [-1.0%, +0.1%] | - | ~ | device 0.5x faster than the host |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 27.9 ms | 27.9 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 17.4 ms | 17.3 ms | -0.4% | [-0.8%, -0.0%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.00x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 28.0 ms | 28.0 ms | +0.0% | [-0.5%, +0.6%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.41 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 1.9x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.50 ms | -0.5% | [-1.5%, +0.5%] | - | ~ | device 1.3x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.13 ms | 1.11 ms | -1.6% | [-2.0%, -1.2%] | - | ~ | device 1.9x faster than the host; hit/crossing 1.27x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.18 ms | 1.17 ms | -0.7% | [-1.6%, +0.3%] | - | ~ | device 2.1x faster than the host; hit/crossing 2.14x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 64.1 ms | 63.9 ms | -0.3% | [-0.3%, -0.3%] | - | ~ | device 0.5x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 121 ms | 121 ms | -0.2% | [-2.5%, +2.1%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 57.7 ms | 57.9 ms | +0.4% | [-0.2%, +1.1%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.10x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 110 ms | 110 ms | +0.3% | [-1.2%, +1.8%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.10x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 483 ms | 479 ms | -0.9% | [-12.0%, +12.2%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 712 ms | 704 ms | -1.1% | [-2.5%, +0.4%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 389 ms | 390 ms | +0.2% | [-3.9%, +4.8%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.23x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 533 ms | 527 ms | -1.2% | [-2.2%, -0.1%] | - | ~ | device 0.3x faster than the host; hit/crossing 1.34x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.60 ms | 3.60 ms | -0.1% | [-2.9%, +2.7%] | - | ~ | device 0.9x faster than the host; marched/traced 3.36x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.78 ms | 4.78 ms | +0.1% | [-0.3%, +0.4%] | - | ~ | device 0.7x faster than the host; marched/traced 5.58x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.1 ms | 12.1 ms | -0.2% | [-1.1%, +0.7%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.7 ms | 26.7 ms | -0.2% | [-0.3%, -0.2%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.26 ms | 1.24 ms | -1.6% | [-5.0%, +1.8%] | - | ~ | device 1.7x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.83 ms | 1.83 ms | +0.3% | [-0.6%, +1.2%] | - | ~ | device 1.2x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 93.6 µs | 94.3 µs | +0.7% | [-1.2%, +2.6%] | - | ~ | device 7.9x faster than the host (was 8.2x) |
| `RayParticles/armadillo/step-random/float/hostdevice` | 143 µs | 146 µs | +1.8% | [+0.9%, +2.6%] | - | ~ | device 6.2x faster than the host |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 822 µs | 822 µs | +0.0% | [-0.3%, +0.4%] | - | ~ | device 2.9x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 963 µs | 963 µs | +0.0% | [-0.0%, +0.1%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 35.9 ms | 35.2 ms | -2.1% | [-5.4%, +1.4%] | - | ~ | device 0.1x faster than the host; marched/traced 3.43x |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 36.1 ms | 36.2 ms | +0.1% | [-0.9%, +1.1%] | - | ~ | device 0.1x faster than the host; marched/traced 6.45x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 121 ms | 121 ms | -0.2% | [-3.2%, +2.8%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 230 ms | 233 ms | +1.2% | [-0.7%, +3.2%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 16.7 ms | 16.1 ms | -3.9% | [-6.9%, -0.9%] | - | faster | device 0.1x faster than the host (was 0.1x) |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 21.2 ms | 21.3 ms | +0.3% | [-2.0%, +2.8%] | - | ~ | device 0.1x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.03 ms | 1.02 ms | -0.7% | [-2.8%, +1.6%] | - | ~ | device 0.8x faster than the host (was 0.8x) |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.19 ms | 2.21 ms | +0.7% | [+0.2%, +1.2%] | - | ~ | device 0.5x faster than the host (was 0.4x) |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 5.97 ms | 5.98 ms | +0.1% | [-0.4%, +0.7%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.70 ms | 6.73 ms | +0.5% | [+0.4%, +0.5%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 23.0 ms | 23.0 ms | -0.3% | [-0.8%, +0.3%] | - | ~ | device 2.0x faster than the host; marched/traced 2.74x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.1 ms | 28.3 ms | +0.7% | [+0.2%, +1.1%] | - | ~ | device 1.8x faster than the host; marched/traced 3.73x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 63.1 ms | 62.8 ms | -0.4% | [-0.9%, +0.1%] | - | ~ | device 3.5x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 106 ms | 106 ms | -0.1% | [-1.6%, +1.5%] | - | ~ | device 2.3x faster than the host (was 2.2x) |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 13.7 ms | 13.9 ms | +1.2% | [+0.8%, +1.6%] | - | ~ | device 3.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.3 ms | 17.6 ms | +1.3% | [+0.6%, +2.0%] | - | ~ | device 2.8x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 301 ms | 305 ms | +1.4% | [-1.5%, +4.4%] | - | ~ | device 0.2x faster than the host; marched/traced 1.88x |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 346 ms | 346 ms | +0.0% | [-4.5%, +4.7%] | - | ~ | device 0.2x faster than the host; marched/traced 2.85x |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 570 ms | 572 ms | +0.4% | [-1.5%, +2.4%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 999 ms | 985 ms | -1.5% | [-2.0%, -0.9%] | - | ~ | device 0.3x faster than the host (was 0.2x) |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 185 ms | 188 ms | +1.9% | [-2.3%, +6.1%] | - | ~ | device 0.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 236 ms | 236 ms | -0.1% | [-2.5%, +3.5%] | - | ~ | device 0.2x faster than the host |
| `Regions/particles/region/float/hostdevice` | 2.74 ms | 2.75 ms | +0.2% | [-0.3%, +0.7%] | - | ~ | device 2.7x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.66 ms | 3.68 ms | +0.6% | [+0.4%, +0.8%] | - | ~ | device 3.5x faster than the host |
| `Regions/particles/regionByRegion/float/hostdevice` | 92.1 ms | 92.0 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 4.1x faster than the host (was 3.3x); one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/hostdevice` | 3.73 ms | 3.72 ms | -0.2% | [-0.7%, +0.2%] | - | ~ | device 3.6x faster than the host |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 7.53 ms | 7.51 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 2.0x faster than the host |
| `Regions/assembly/firstHit/float/hostdevice` | 5.98 ms | 5.98 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.3x faster than the host; regions/hit 1.26x |
| `Regions/particles/region/double/hostdevice` | 3.89 ms | 3.91 ms | +0.6% | [+0.3%, +1.0%] | - | ~ | device 1.9x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.79 ms | 5.78 ms | -0.2% | [-0.5%, +0.2%] | - | ~ | device 2.2x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 122 ms | 121 ms | -0.2% | [-1.1%, +0.7%] | - | ~ | device 2.4x faster than the host; one-pass/each 0.05x |
| `Regions/particles/domainLabels/double/hostdevice` | 5.82 ms | 5.87 ms | +0.8% | [+0.2%, +1.3%] | - | ~ | device 2.3x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 14.9 ms | 14.9 ms | -0.2% | [-0.8%, +0.4%] | - | ~ | device 1.0x faster than the host |
| `Regions/assembly/firstHit/double/hostdevice` | 12.1 ms | 12.1 ms | +0.1% | [-0.3%, +0.6%] | - | ~ | device 0.7x faster than the host; regions/hit 1.23x |
| `Render/csg/frame/float/hostdevice` | 2.59 ms | 2.59 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.58 ms | 2.59 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.11 ms | 2.15 ms | +1.5% | [+0.8%, +2.3%] | - | ~ | device 5.3x faster than the host; checksum differs (217922.1373 -> 217965.3365) |
| `Render/csg/frame/double/hostdevice` | 5.73 ms | 5.73 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.72 ms | 5.72 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 24.3 ms | 23.9 ms | -1.9% | [-2.5%, -1.4%] | - | ~ | device 0.5x faster than the host; checksum differs (217922.1769 -> 217965.9812) |
| `RenderExploded/assembly/frame-assembled/float/hostdevice` | 13.3 ms | 13.1 ms | -1.5% | [-1.6%, -1.4%] | - | ~ | device 2.9x faster than the host (was 3.5x) |
| `RenderExploded/assembly/frame-exploded/float/hostdevice` | 12.7 ms | 12.8 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 1.2x faster than the host (was 1.3x) |
| `RenderExploded/assembly/frame-assembled/double/hostdevice` | 28.0 ms | 27.9 ms | -0.4% | [-1.3%, +0.5%] | - | ~ | device 1.5x faster than the host |
| `RenderExploded/assembly/frame-exploded/double/hostdevice` | 20.7 ms | 20.7 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 0.8x faster than the host |
| `RenderPhysical/csg/frame-metal/float/hostdevice` | 23.6 ms | 23.5 ms | -0.2% | [-0.2%, -0.1%] | - | ~ | device 2.3x faster than the host |
| `RenderPhysical/csg/frame-clear/float/hostdevice` | 45.1 ms | 45.1 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 1.9x faster than the host |
| `RenderPhysical/csg/frame-metal/double/hostdevice` | 52.7 ms | 53.0 ms | +0.6% | [-0.1%, +1.2%] | - | ~ | device 1.1x faster than the host |
| `RenderPhysical/csg/frame-clear/double/hostdevice` | 104 ms | 104 ms | +0.3% | [-4.1%, +5.0%] | - | ~ | device 0.9x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.3 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 2.4x faster than the host (was 2.2x) |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.4 ms | 34.3 ms | -0.1% | [-0.3%, +0.2%] | - | ~ | device 1.1x faster than the host (was 1.3x) |
| `RenderSkies/csg/frame-clouds-mirror/float/hostdevice` | 3.37 ms | 3.39 ms | +0.4% | [+0.2%, +0.5%] | - | ~ | device 2.9x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/double/hostdevice` | 7.77 ms | 7.75 ms | -0.3% | [-1.1%, +0.5%] | - | ~ | device 1.4x faster than the host |
| `ShapeFamilies/icosahedron/signedDistance/float/hostdevice` | 393 µs | 392 µs | -0.0% | [-0.4%, +0.3%] | - | ~ | device 17.2x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/float/hostdevice` | 206 µs | 207 µs | +0.1% | [+0.1%, +0.2%] | - | ~ | device 22.7x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/float/hostdevice` | 47.9 µs | 48.1 µs | +0.4% | [-0.2%, +0.9%] | - | ~ | device 25.0x faster than the host |
| `ShapeFamilies/hyperboloid/signedDistance/float/hostdevice` | 270 µs | 270 µs | -0.1% | [-0.2%, +0.0%] | - | ~ | device 18.6x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/hostdevice` | 277 µs | 277 µs | -0.1% | [-0.4%, +0.3%] | - | ~ | device 17.6x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/float/hostdevice` | 48.5 µs | 48.2 µs | -0.6% | [-0.9%, -0.4%] | - | ~ | device 66.3x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/float/hostdevice` | 90.7 µs | 90.7 µs | +0.0% | [-0.2%, +0.2%] | - | ~ | device 40.6x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/float/hostdevice` | 47.7 µs | 48.1 µs | +0.9% | [-0.3%, +2.1%] | - | ~ | device 9.4x faster than the host |
| `ShapeFamilies/vesica/signedDistance/float/hostdevice` | 48.1 µs | 48.2 µs | +0.2% | [+0.0%, +0.4%] | - | ~ | device 17.7x faster than the host |
| `ShapeFamilies/helix/signedDistance/float/hostdevice` | 297 µs | 297 µs | -0.1% | [-0.2%, +0.0%] | - | ~ | device 31.6x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/float/hostdevice` | 48.0 µs | 48.2 µs | +0.4% | [+0.1%, +0.7%] | - | ~ | device 38.3x faster than the host (was 36.8x) |
| `ShapeFamilies/ray-forms/firstHit/float/hostdevice` | 2.27 ms | 2.25 ms | -0.7% | [-0.8%, -0.6%] | - | ~ | device 3.7x faster than the host |
| `ShapeFamilies/icosahedron/signedDistance/double/hostdevice` | 8.51 ms | 8.51 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/double/hostdevice` | 4.46 ms | 4.46 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.1x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/double/hostdevice` | 908 µs | 908 µs | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.4x faster than the host |
| `ShapeFamilies/hyperboloid/signedDistance/double/hostdevice` | 25.0 ms | 25.0 ms | +0.0% | [+0.0%, +0.1%] | - | ~ | device 0.3x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/hostdevice` | 25.2 ms | 25.2 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 0.3x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/double/hostdevice` | 1.77 ms | 1.77 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 2.2x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/double/hostdevice` | 5.00 ms | 5.00 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.2x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/double/hostdevice` | 380 µs | 380 µs | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.6x faster than the host (was 1.6x) |
| `ShapeFamilies/vesica/signedDistance/double/hostdevice` | 885 µs | 885 µs | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.2x faster than the host |
| `ShapeFamilies/helix/signedDistance/double/hostdevice` | 14.6 ms | 14.6 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 0.8x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/double/hostdevice` | 1.13 ms | 1.13 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 3.5x faster than the host |
| `ShapeFamilies/ray-forms/firstHit/double/hostdevice` | 10.5 ms | 10.4 ms | -0.2% | [-0.6%, +0.2%] | - | ~ | device 0.8x faster than the host |
| `Shapes/ellipsoid/signedDistance/float/hostdevice` | 155 µs | 155 µs | +0.2% | [-0.1%, +0.5%] | - | ~ | device 33.1x faster than the host |
| `Shapes/capped-cone/signedDistance/float/hostdevice` | 47.5 µs | 47.5 µs | -0.0% | [-0.2%, +0.1%] | - | ~ | device 18.7x faster than the host |
| `Shapes/round-cone/signedDistance/float/hostdevice` | 47.7 µs | 48.0 µs | +0.7% | [+0.3%, +1.0%] | - | ~ | device 15.7x faster than the host |
| `Shapes/polygon-prism/signedDistance/float/hostdevice` | 48.5 µs | 48.3 µs | -0.4% | [-1.0%, +0.2%] | - | ~ | device 64.7x faster than the host |
| `Shapes/tube/signedDistance/float/hostdevice` | 47.8 µs | 48.0 µs | +0.4% | [+0.2%, +0.7%] | - | ~ | device 15.7x faster than the host |
| `Shapes/capped-torus/signedDistance/float/hostdevice` | 47.9 µs | 48.1 µs | +0.4% | [+0.0%, +0.8%] | - | ~ | device 18.3x faster than the host (was 17.3x) |
| `Shapes/cut-sphere/signedDistance/float/hostdevice` | 47.7 µs | 47.9 µs | +0.3% | [+0.2%, +0.5%] | - | ~ | device 9.9x faster than the host (was 9.4x) |
| `Shapes/cut-hollow-sphere/signedDistance/float/hostdevice` | 47.7 µs | 47.7 µs | -0.1% | [-0.5%, +0.3%] | - | ~ | device 7.8x faster than the host (was 7.5x) |
| `Shapes/wedge/signedDistance/float/hostdevice` | 47.4 µs | 47.5 µs | +0.1% | [-0.0%, +0.3%] | - | ~ | device 8.8x faster than the host (was 8.2x) |
| `Shapes/ray-forms/firstHit/float/hostdevice` | 561 µs | 561 µs | -0.1% | [-0.3%, +0.2%] | - | ~ | device 8.2x faster than the host |
| `Shapes/ellipsoid/signedDistance/double/hostdevice` | 7.24 ms | 7.23 ms | -0.1% | [-0.1%, +0.0%] | - | ~ | device 1.0x faster than the host |
| `Shapes/capped-cone/signedDistance/double/hostdevice` | 492 µs | 492 µs | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.0x faster than the host (was 2.1x) |
| `Shapes/round-cone/signedDistance/double/hostdevice` | 421 µs | 421 µs | -0.0% | [-0.1%, +0.1%] | - | ~ | device 1.9x faster than the host |
| `Shapes/polygon-prism/signedDistance/double/hostdevice` | 1.69 ms | 1.69 ms | -0.0% | [-0.0%, -0.0%] | - | ~ | device 2.4x faster than the host |
| `Shapes/tube/signedDistance/double/hostdevice` | 358 µs | 358 µs | +0.0% | [+0.0%, +0.0%] | - | ~ | device 2.3x faster than the host (was 2.4x) |
| `Shapes/capped-torus/signedDistance/double/hostdevice` | 669 µs | 669 µs | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.7x faster than the host (was 1.6x) |
| `Shapes/cut-sphere/signedDistance/double/hostdevice` | 419 µs | 414 µs | -1.3% | [-2.6%, +0.1%] | - | ~ | device 1.4x faster than the host (was 1.3x) |
| `Shapes/cut-hollow-sphere/signedDistance/double/hostdevice` | 339 µs | 339 µs | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.3x faster than the host |
| `Shapes/wedge/signedDistance/double/hostdevice` | 154 µs | 154 µs | -0.0% | [-0.1%, +0.1%] | - | ~ | device 2.9x faster than the host |
| `Shapes/ray-forms/firstHit/double/hostdevice` | 7.98 ms | 8.04 ms | +0.7% | [+0.4%, +1.1%] | - | ~ | device 0.7x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 2.95 ms | 2.93 ms | -0.7% | [-1.3%, -0.1%] | +0.0% | ~ | device 4.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.73 ms | 4.74 ms | +0.2% | [-0.1%, +0.6%] | +0.0% | ~ | device 3.1x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.6 ms | 16.6 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | device 3.4x faster than the host; tape/fused 1.37x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.1 ms | 24.1 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ | device 3.1x faster than the host (was 2.5x); tape/fused 1.26x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 22.8 ms | 22.8 ms | -0.0% | [-0.0%, +0.0%] | +0.0% | ~ | device 2.5x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.4 ms | 30.4 ms | -0.2% | [-0.3%, -0.0%] | +0.0% | ~ | device 2.0x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 41.3 ms | 41.5 ms | +0.4% | [+0.1%, +0.6%] | +0.0% | ~ | device 0.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 42.8 ms | 42.8 ms | +0.1% | [-0.6%, +0.8%] | +0.0% | ~ | device 0.4x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 114 ms | 119 ms | +4.4% | [+0.9%, +5.1%] | +0.0% | minor | device 0.5x faster than the host (was 0.5x); tape/fused 1.02x (was 1.05x) |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 120 ms | 120 ms | +0.6% | [-2.6%, +3.9%] | +0.0% | ~ | device 0.6x faster than the host; tape/fused 1.04x |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 120 ms | 121 ms | +0.7% | [-3.7%, +5.3%] | +0.0% | ~ | device 0.5x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 125 ms | 125 ms | -0.0% | [-3.5%, +3.5%] | +0.0% | ~ | device 0.6x faster than the host |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 9.30 ms | 9.29 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 11.3x faster than the host |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.90 ms | 5.90 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 10.1x faster than the host; surface/leaf 1.58x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 97.7 ms | 97.4 ms | -0.4% | [-0.9%, +0.2%] | - | ~ | device 3.5x faster than the host |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 63.7 ms | 63.5 ms | -0.2% | [-0.3%, -0.2%] | - | ~ | device 3.2x faster than the host (was 3.5x); surface/leaf 1.53x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 29.4 ms | 29.5 ms | +0.4% | [+0.3%, +0.5%] | - | ~ | device 4.9x faster than the host (was 4.5x) |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 9.90 ms | 9.95 ms | +0.5% | [+0.3%, +0.6%] | - | ~ | device 4.1x faster than the host; surface/hit 2.97x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.0 ms | 59.1 ms | +0.1% | [+0.0%, +0.3%] | - | ~ | device 1.8x faster than the host |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 38.9 ms | 38.9 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.5x faster than the host; surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 785 ms | 784 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 0.4x faster than the host (was 0.7x) |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 529 ms | 529 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.48x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 307 ms | 311 ms | +1.2% | [-0.8%, +3.2%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 119 ms | 119 ms | -0.0% | [-0.6%, +0.6%] | - | ~ | device 0.4x faster than the host; surface/hit 2.61x |
| `Weld/particles/region/float/hostdevice` | 3.48 ms | 3.48 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 2.3x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 4.32 ms | 4.34 ms | +0.6% | [+0.3%, +0.9%] | - | ~ | device 3.1x faster than the host |
| `Weld/blocks/region/float/hostdevice` | 205 µs | 207 µs | +1.1% | [+0.2%, +2.0%] | - | ~ | device 1.8x faster than the host |
| `Weld/blocks/closestSurface/float/hostdevice` | 843 µs | 841 µs | -0.3% | [-0.7%, +0.1%] | - | ~ | device 1.0x faster than the host |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.19 ms | 2.20 ms | +0.3% | [+0.2%, +0.5%] | - | ~ | device 1.8x faster than the host |
| `Weld/particles/region/double/hostdevice` | 5.12 ms | 5.09 ms | -0.6% | [-1.2%, -0.1%] | - | ~ | device 1.6x faster than the host |
| `Weld/particles/regionDistances/double/hostdevice` | 6.91 ms | 6.91 ms | +0.0% | [-2.2%, +2.4%] | - | ~ | device 2.0x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 266 µs | 266 µs | +0.1% | [-0.2%, +0.5%] | - | ~ | device 1.5x faster than the host (was 1.6x) |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.21 ms | 1.20 ms | -0.3% | [-0.7%, +0.1%] | - | ~ | device 0.7x faster than the host |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.51 ms | 3.48 ms | -0.7% | [-0.8%, -0.6%] | - | ~ | device 1.2x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/hostdevice` | 989 µs | 989 µs | -0.0% | [-0.5%, +0.4%] | - | ~ | device 7.2x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/hostdevice` | 517 µs | 517 µs | +0.1% | [-0.2%, +0.3%] | - | ~ | device 5.2x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/hostdevice` | 619 µs | 619 µs | +0.0% | [-0.3%, +0.4%] | - | ~ | device 6.2x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/hostdevice` | 259 µs | 259 µs | -0.1% | [-0.4%, +0.1%] | - | ~ | device 5.9x faster than the host |
| `WeldedUnion/blocks-bvh/firstHit/float/hostdevice` | 23.8 ms | 23.7 ms | -0.3% | [-0.5%, -0.2%] | - | ~ | device 0.5x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/hostdevice` | 3.60 ms | 3.61 ms | +0.1% | [-0.5%, +0.7%] | - | ~ | device 1.9x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/hostdevice` | 1.61 ms | 1.61 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 1.7x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/hostdevice` | 2.17 ms | 2.17 ms | -0.2% | [-0.4%, +0.0%] | - | ~ | device 1.8x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/hostdevice` | 3.72 ms | 3.72 ms | +0.0% | [-0.4%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `WeldedUnion/blocks-bvh/firstHit/double/hostdevice` | 72.1 ms | 70.5 ms | -2.3% | [-4.1%, -0.4%] | - | ~ | device 0.2x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 8833.9 s → 8852.8 s (+0.2%), the largest peak 7026 MB → 7232 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.3 s | 14.5 s | +1.5% | 673 MB | 674 MB | +0.1% | ~ |
| `BVHRefit` | 7.7 s | 7.8 s | +0.9% | 579 MB | 579 MB | +0.0% | ~ |
| `BVHUnion` | 26.4 s | 26.9 s | +1.6% | 1098 MB | 1098 MB | -0.0% | ~ |
| `BVHUnionMixed` | 12.0 s | 12.2 s | +1.4% | 691 MB | 691 MB | +0.0% | ~ |
| `ClosestPrimitive` | 181.5 s | 182.4 s | +0.5% | 1648 MB | 1648 MB | -0.0% | ~ |
| `ClosestSurface` | 202.5 s | 202.6 s | +0.0% | 1759 MB | 1759 MB | +0.0% | ~ |
| `ConnectedComponents` | 24.6 s | 25.0 s | +1.8% | 1119 MB | 1119 MB | +0.0% | ~ |
| `Domain` | 69.4 s | 69.4 s | +0.1% | 1171 MB | 1171 MB | -0.0% | ~ |
| `DomainObject` | 67.3 s | 68.3 s | +1.5% | 1131 MB | 1132 MB | +0.1% | ~ |
| `EBGrid` | 21.7 s | 21.3 s | -1.5% | 823 MB | 823 MB | +0.0% | ~ |
| `Fused` | 63.2 s | 62.8 s | -0.5% | 1350 MB | 1350 MB | +0.0% | ~ |
| `LaunchTuning` | 605.1 s | 607.5 s | +0.4% | 4157 MB | 4167 MB | +0.2% | ~ |
| `Mesh` | 23.1 s | 23.0 s | -0.1% | 880 MB | 881 MB | +0.0% | ~ |
| `MeshBuild` | 14.5 s | 14.4 s | -1.1% | 633 MB | 633 MB | -0.0% | ~ |
| `MeshCSG` | 466.1 s | 470.6 s | +1.0% | 6295 MB | 6505 MB | +3.3% | ~ |
| `MeshClosestPoint` | 20.3 s | 20.4 s | +0.3% | 831 MB | 832 MB | +0.0% | ~ |
| `MeshIngest` | 11.8 s | 11.7 s | -1.1% | 604 MB | 604 MB | -0.0% | ~ |
| `MeshReconcile` | 11.5 s | 11.6 s | +0.7% | 582 MB | 582 MB | +0.0% | ~ |
| `MeshTape` | 966.7 s | 960.7 s | -0.6% | 7026 MB | 7232 MB | +2.9% | ~ |
| `PointCloud` | 13.8 s | 14.0 s | +1.2% | 636 MB | 636 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 8.5 s | 8.3 s | -2.2% | 580 MB | 580 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 7.5 s | 7.6 s | +1.0% | 580 MB | 580 MB | +0.0% | ~ |
| `PointCloudWithin` | 10.6 s | 10.6 s | -0.1% | 580 MB | 580 MB | +0.0% | ~ |
| `Profiles` | 11.9 s | 11.8 s | -1.3% | 580 MB | 580 MB | +0.0% | ~ |
| `QueryOrder` | 17.1 s | 17.1 s | +0.0% | 763 MB | 764 MB | +0.0% | ~ |
| `Ray` | 213.4 s | 215.5 s | +1.0% | 4060 MB | 4152 MB | +2.3% | ~ |
| `RayCSG` | 248.3 s | 248.0 s | -0.1% | 4346 MB | 4445 MB | +2.3% | ~ |
| `RayCrossing` | 507.4 s | 507.9 s | +0.1% | 4438 MB | 4390 MB | -1.1% | ~ |
| `RayParticles` | 870.8 s | 875.5 s | +0.5% | 6024 MB | 6034 MB | +0.2% | ~ |
| `RayShell` | 490.2 s | 491.0 s | +0.2% | 5855 MB | 5864 MB | +0.1% | ~ |
| `Regions` | 423.8 s | 424.4 s | +0.1% | 4604 MB | 4626 MB | +0.5% | ~ |
| `Render` | 307.1 s | 307.6 s | +0.1% | 6066 MB | 6070 MB | +0.1% | ~ |
| `RenderExploded` | 613.4 s | 618.0 s | +0.7% | 7026 MB | 6836 MB | -2.7% | ~ |
| `RenderPhysical` | 277.4 s | 277.9 s | +0.2% | 6025 MB | 5854 MB | -2.8% | ~ |
| `RenderSection` | 361.2 s | 362.1 s | +0.3% | 6940 MB | 6758 MB | -2.6% | ~ |
| `RenderSkies` | 289.1 s | 289.4 s | +0.1% | 6027 MB | 6229 MB | +3.3% | ~ |
| `ShapeFamilies` | 24.4 s | 23.5 s | -3.7% | 642 MB | 642 MB | +0.0% | ~ |
| `Shapes` | 23.2 s | 23.6 s | +1.8% | 655 MB | 656 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.9 s | 10.0 s | +1.0% | 580 MB | 580 MB | +0.0% | ~ |
| `SphereCloudRays` | 207.4 s | 207.2 s | -0.1% | 4219 MB | 4162 MB | -1.3% | ~ |
| `SphereContacts` | 9.1 s | 9.2 s | +1.0% | 579 MB | 580 MB | +0.0% | ~ |
| `SurfaceParts` | 489.5 s | 490.2 s | +0.1% | 4817 MB | 4826 MB | +0.2% | ~ |
| `Tape` | 76.3 s | 75.8 s | -0.6% | 1164 MB | 1164 MB | +0.0% | ~ |
| `TapeBVHUnion` | 52.6 s | 52.2 s | -0.8% | 1104 MB | 1105 MB | +0.1% | ~ |
| `Weld` | 264.9 s | 265.4 s | +0.2% | 4687 MB | 4691 MB | +0.1% | ~ |
| `WeldedUnion` | 195.5 s | 195.9 s | +0.2% | 4135 MB | 4059 MB | -1.9% | ~ |
| **all, in both** | 8833.9 s | 8852.8 s | +0.2% | 7026 MB | 7232 MB | +2.9% | ~ |

Device kernels: 274 in both, 53 changed (7 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, TriMeshSDF<double, 4ul, 4ul…` | 90 → 96 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, TriMeshSDF<double, 4ul, 4ul> >, …` | 90 → 96 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, TriMeshSDF<float, 4ul, 4ul> >, unsig…` | 168 → 168 | 1392 → 1456 | 100/108 → 108/116 | **spills** |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, TriMeshSDF<double, 4ul, 4ul> >, …` | 90 → 96 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, TriMeshSDF<double, 4ul, 4ul…` | 90 → 96 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, TriMeshSDF<double, 4ul, 4ul> >, …` | 90 → 96 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, TriMeshSDF<float, 4ul, 4ul> >, unsig…` | 168 → 168 | 1392 → 1456 | 100/108 → 108/116 | **spills** |
| `LaunchTuning` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17696 → 17712 | 206/244 → 206/244 | ~ |
| `LaunchTuning` | `void parallelForKernel<128u, 768u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 80 → 80 | 18080 → 18096 | 322/524 → 322/524 | ~ |
| `LaunchTuning` | `void parallelForKernel<128u, 768u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 80 → 80 | 13024 → 13008 | 146/148 → 146/148 | ~ |
| `LaunchTuning` | `void parallelForKernel<256u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 128 → 128 | 17904 → 17920 | 206/244 → 206/244 | ~ |
| `LaunchTuning` | `void parallelForKernelFree<128u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> cons…` | 40 → 40 | 18352 → 18368 | 686/1056 → 686/1056 | ~ |
| `LaunchTuning` | `void parallelForKernelFree<128u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const, …` | 40 → 40 | 13248 → 13232 | 266/420 → 266/420 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Fused::Node<Fused::SmoothCombine…` | 168 → 168 | 2864 → 2944 | 224/332 → 224/332 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17792 → 17824 | 210/244 → 210/244 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Fused::Node<Fused::SmoothCombineO…` | 122 → 122 | 1872 → 1912 | 0/0 → 0/0 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Fused::Node<Fused::SmoothCombineOp<…` | 168 → 168 | 5424 → 5488 | 1236/1020 → 1236/1020 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double, TriMeshSDF<double, 4ul…` | 168 → 168 | 20528 → 20592 | 1696/1440 → 1696/1440 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, Tape<double, TriMeshSDF<dou…` | 168 → 168 | 16944 → 16960 | 48/36 → 48/36 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, RegionView<Tape<double, TriMeshS…` | 168 → 168 | 17840 → 17856 | 8/8 → 8/8 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17792 → 17824 | 210/244 → 210/244 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double, TriMeshSDF<…` | 168 → 168 | 21552 → 21616 | 3004/2620 → 3004/2620 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double, TriMeshSDF<double, 4ul…` | 168 → 168 | 20528 → 20592 | 1696/1440 → 1696/1440 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, TriMeshSDF<double, 4ul, 4ul> >, uns…` | 168 → 168 | 2224 → 2288 | 1000/904 → 1000/904 | ~ |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17696 → 17712 | 206/244 → 206/244 | ~ |
| `RayCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17600 → 17616 | 200/176 → 200/176 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, Tape<double, TriMeshSDF<dou…` | 168 → 168 | 16944 → 16960 | 48/36 → 48/36 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, Tape<double> >, Vec3T<doubl…` | 168 → 168 | 16864 → 16880 | 48/36 → 48/36 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<float, Tape<float> >, Vec3T<float> …` | 168 → 168 | 12064 → 12032 | 40/28 → 40/28 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17792 → 17824 | 210/244 → 210/244 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17696 → 17712 | 206/244 → 206/244 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12656 → 12672 | 130/148 → 130/148 | ~ |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<double, Fused::Node<Fused::ShiftOp<double…` | 168 → 168 | 3096 → 3176 | 8/8 → 8/8 | ~ |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<float, Fused::Node<Fused::ShiftOp<float, …` | 168 → 168 | 2184 → 2224 | 0/0 → 0/0 | ~ |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<float, Tape<float, TapeFeature::ExactOffs…` | 168 → 168 | 13968 → 13952 | 194/176 → 194/176 | ~ |
| `RayShell` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Fused::Node<Fused::CombineOp<fal…` | 168 → 168 | 4360 → 4440 | 216/320 → 216/320 | ~ |
| `RayShell` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TapeFeature::ExactO…` | 168 → 168 | 19648 → 19616 | 252/248 → 252/248 | ~ |
| `RayShell` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Fused::Node<Fused::CombineOp<fals…` | 168 → 168 | 3128 → 3168 | 28/24 → 28/24 | ~ |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, false>, Vec3T<double> const, Reg…` | 168 → 168 | 17712 → 17728 | 206/220 → 206/220 | ~ |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, true>, Vec3T<double> const, Regi…` | 168 → 168 | 17648 → 17664 | 8/8 → 8/8 | ~ |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double> >, unsigned int const,…` | 168 → 168 | 20464 → 20528 | 1744/1444 → 1744/1444 | ~ |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, TriMeshSDF<double, 4ul, 4ul> >, uns…` | 168 → 168 | 2224 → 2288 | 1000/904 → 1000/904 | ~ |
| `RenderExploded` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double> > >, unsign…` | 168 → 168 | 21488 → 21552 | 2980/2596 → 2980/2596 | ~ |
| `RenderSection` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double> > >, unsign…` | 168 → 168 | 21488 → 21552 | 2980/2596 → 2980/2596 | ~ |
| `RenderSkies` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double> >, unsigned int const,…` | 168 → 168 | 20464 → 20528 | 1744/1444 → 1744/1444 | ~ |
| `SphereCloudRays` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, SphereCloudBVH<doub…` | 168 → 168 | 17616 → 17632 | 158/128 → 158/128 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17792 → 17824 | 210/220 → 210/220 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17728 → 17760 | 330/356 → 330/356 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12672 → 12688 | 130/136 → 130/136 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12592 → 12576 | 214/232 → 214/232 | ~ |
| `Weld` | `void parallelForKernel<128u, 384u, Apply<Query<double, (Operation)3>, Vec3T<double> const,…` | 168 → 168 | 17760 → 17792 | 424/340 → 424/340 | ~ |
| `Weld` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)3>, Vec3T<float> const, A…` | 168 → 168 | 12752 → 12768 | 356/272 → 356/272 | ~ |
| `WeldedUnion` | `void parallelForKernel<128u, 384u, Apply<Crossing<double>, Vec3T<double> const, double> >(…` | 168 → 168 | 17680 → 17696 | 152/140 → 152/140 | ~ |


Flagged after 2 rounds, and judged on 10 (4 cases): Ray/csg-fused/firstHit-morton/float/hostdevice, RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice, RayShell/armadillo-fused/firstHit-random/double/hostdevice, SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice

These probes compiled to the same code on both sides and were not run (200 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (8), MeshBuild (6), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), PointCloudWithin (12), QueryOrder (6), SphereCloudBVH (8), SphereContacts (2), Tape (20), TapeBVHUnion (4)

<!-- END receipt cuda -->
