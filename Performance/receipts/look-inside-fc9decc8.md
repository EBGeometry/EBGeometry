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
base: 676d6174
base-fingerprint: dc6ae624ed77e620fb55b4eafbfb7a24c2506d43
head: 2b810bc6
head-fingerprint: fc9decc8cec6b41c00cdfada313775225426901a
cases: 204
rounds: 2
reps: 3
date: 2027-01-01
-->

## Host comparison: yellow

**Accepted:** Accept them as a feature side effect

`2b810bc6` against `676d6174` (676d6174d9cbd037107336f1c9e36838e0c54b67), 2027-01-01.

**VERDICT: 2 minor regressions; look at them before accepting (see Flagged above)**

Performance comparison: 0 major, 2 minor, 4 faster, 0 differ, 0 lost, 204 cases

- base: 676d6174 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 2b810bc6 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 25.3 ms | 25.4 ms | +0.2% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.3 ms | 15.5 ms | +1.3% | [+0.2%, +2.5%] | +0.0% | ~ | checksum differs (13446.22519 -> 13449.31455) |
| `MeshCSG/smooth-tape/firstHit/float/host` | 318 ms | 316 ms | -0.4% | [-0.5%, -0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 230 ms | 230 ms | -0.4% | [-0.4%, -0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.8 ms | 89.3 ms | -0.5% | [-0.7%, -0.4%] | +0.0% | ~ | tape/fused 3.54x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.8 ms | 80.6 ms | -0.3% | [-0.7%, +0.1%] | +0.0% | ~ | tape/fused 2.85x |
| `MeshCSG/union-tape/firstHit/double/host` | 27.8 ms | 27.7 ms | -0.4% | [-0.7%, -0.0%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.1 ms | 16.9 ms | -1.1% | [-2.3%, +0.1%] | +0.0% | ~ | checksum differs (13446.23666 -> 13449.31053) |
| `MeshCSG/smooth-tape/firstHit/double/host` | 354 ms | 353 ms | -0.4% | [-0.6%, -0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 246 ms | 246 ms | +0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 96.0 ms | 96.0 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ | tape/fused 3.67x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.3 ms | 87.3 ms | +1.2% | [+0.7%, +1.8%] | +0.0% | ~ | tape/fused 2.82x |
| `MeshTape/mesh/firstHit/float/host` | 42.8 ms | 43.2 ms | +0.9% | [+0.4%, +1.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 43.0 ms | 43.1 ms | +0.3% | [-0.2%, +0.8%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 17.8 ms | 17.6 ms | -1.2% | [-1.2%, -1.1%] | +0.0% | ~ | checksum differs (30644.64379 -> 30649.85829) |
| `MeshTape/tape/firstHit/float/host` | 74.2 ms | 73.8 ms | -0.6% | [-0.7%, -0.4%] | +0.0% | ~ | mesh/tape 0.59x |
| `MeshTape/tape/firstCrossing/float/host` | 45.4 ms | 45.2 ms | -0.5% | [-1.1%, +0.1%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/float/host` | 24.1 ms | 24.1 ms | +0.3% | [-0.0%, +0.7%] | +0.0% | ~ | mesh/tape 0.73x; checksum differs (30644.64379 -> 30649.85829) |
| `MeshTape/view/firstHit/float/host` | 76.9 ms | 76.7 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ | mesh/view 0.56x |
| `MeshTape/view/frame/float/host` | 25.1 ms | 25.2 ms | +0.7% | [-0.5%, +1.8%] | +0.0% | ~ | mesh/view 0.70x; checksum differs (30644.64379 -> 30649.85829) |
| `MeshTape/mesh/firstHit/double/host` | 48.1 ms | 51.8 ms | +7.6% | [-0.2%, +15.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 47.8 ms | 48.3 ms | +1.1% | [+0.8%, +1.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 19.7 ms | 19.6 ms | -0.5% | [-1.6%, +0.6%] | +0.0% | ~ | checksum differs (30644.63076 -> 30649.85014) |
| `MeshTape/tape/firstHit/double/host` | 81.4 ms | 80.8 ms | -0.7% | [-0.9%, -0.4%] | +0.0% | ~ | mesh/tape 0.64x (was 0.59x) |
| `MeshTape/tape/firstCrossing/double/host` | 50.6 ms | 50.6 ms | -0.1% | [-1.7%, +1.6%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/double/host` | 27.0 ms | 26.4 ms | -2.3% | [-7.8%, +3.8%] | +0.0% | ~ | mesh/tape 0.74x; checksum differs (30644.63076 -> 30649.85014) |
| `MeshTape/view/firstHit/double/host` | 83.8 ms | 84.1 ms | +0.3% | [-0.4%, +1.1%] | +0.0% | ~ | mesh/view 0.62x (was 0.57x) |
| `MeshTape/view/frame/double/host` | 28.3 ms | 28.5 ms | +0.9% | [-0.2%, +2.0%] | +0.0% | ~ | mesh/view 0.69x; checksum differs (30644.63076 -> 30649.85014) |
| `Profiles/nozzle-turned/signedDistance/float/host` | 53.3 ms | 53.4 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `Profiles/nozzle-turned/firstHit/float/host` | 18.3 ms | 18.3 ms | -0.1% | [-1.3%, +1.1%] | - | ~ |  |
| `Profiles/nozzle-extruded/signedDistance/float/host` | 54.2 ms | 54.3 ms | +0.2% | [-0.0%, +0.4%] | - | ~ |  |
| `Profiles/nozzle-extruded/firstHit/float/host` | 20.0 ms | 20.0 ms | -0.0% | [-1.6%, +1.6%] | - | ~ |  |
| `Profiles/nozzle-turned/signedDistance/double/host` | 58.9 ms | 58.9 ms | -0.1% | [-0.2%, +0.0%] | - | ~ |  |
| `Profiles/nozzle-turned/firstHit/double/host` | 24.9 ms | 24.9 ms | +0.1% | [+0.0%, +0.1%] | - | ~ |  |
| `Profiles/nozzle-extruded/signedDistance/double/host` | 59.9 ms | 59.8 ms | -0.1% | [-0.3%, -0.0%] | - | ~ |  |
| `Profiles/nozzle-extruded/firstHit/double/host` | 21.5 ms | 21.3 ms | -1.1% | [-1.3%, -0.8%] | - | ~ |  |
| `Ray/mesh/firstHit/float/host` | 42.9 ms | 43.2 ms | +0.6% | [+0.4%, +0.8%] | +0.0% | ~ | hand/api 1.01x |
| `Ray/mesh/firstHit-handrolled/float/host` | 43.0 ms | 43.5 ms | +1.3% | [+0.7%, +1.9%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 36.4 ms | 36.6 ms | +0.7% | [+0.6%, +0.7%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 72.7 ms | 73.0 ms | +0.4% | [+0.2%, +0.5%] | +0.0% | ~ | triangles/polygons 0.59x |
| `Ray/mesh-polygons/intersects/float/host` | 59.7 ms | 59.9 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 5.21 ms | 5.19 ms | -0.3% | [-1.2%, +0.6%] | - | ~ | tape/fused 1.47x |
| `Ray/csg-tape/firstHit/float/host` | 7.61 ms | 7.65 ms | +0.5% | [-0.0%, +1.1%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 47.7 ms | 48.0 ms | +0.6% | [+0.3%, +0.8%] | +0.0% | ~ | hand/api 0.97x |
| `Ray/mesh/firstHit-handrolled/double/host` | 47.0 ms | 46.8 ms | -0.6% | [-1.0%, -0.1%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 40.2 ms | 40.4 ms | +0.7% | [+0.1%, +1.3%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 81.5 ms | 81.3 ms | -0.3% | [-0.6%, -0.1%] | +0.0% | ~ | triangles/polygons 0.59x |
| `Ray/mesh-polygons/intersects/double/host` | 66.4 ms | 66.8 ms | +0.6% | [-0.4%, +1.7%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.47 ms | 5.48 ms | +0.2% | [-0.5%, +0.8%] | - | ~ | tape/fused 1.44x |
| `Ray/csg-tape/firstHit/double/host` | 7.88 ms | 7.90 ms | +0.2% | [-0.3%, +0.7%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 17.4 ms | 17.1 ms | -1.5% | [-2.1%, -0.9%] | - | ~ | marched/traced 6.89x |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 117 ms | 118 ms | +0.8% | [+0.8%, +0.8%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 19.1 ms | 19.0 ms | -0.1% | [-1.0%, +0.7%] | +0.0% | ~ | marched/traced 7.77x |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 148 ms | 148 ms | -0.3% | [-0.9%, +0.3%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 32.5 ms | 32.4 ms | -0.2% | [-0.4%, -0.0%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 19.8 ms | 18.9 ms | -4.4% | [-5.0%, -3.7%] | - | faster | marched/traced 6.63x (was 6.27x) |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 124 ms | 125 ms | +1.2% | [+0.8%, +1.5%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 20.2 ms | 19.9 ms | -1.5% | [-2.9%, -0.1%] | +0.0% | ~ | marched/traced 7.76x |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 156 ms | 155 ms | -1.0% | [-2.0%, +0.0%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 34.0 ms | 33.9 ms | -0.5% | [-1.0%, +0.1%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 42.9 ms | 43.1 ms | +0.5% | [+0.4%, +0.6%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 42.9 ms | 43.2 ms | +0.7% | [+0.4%, +1.0%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.70 ms | 7.70 ms | -0.0% | [-0.6%, +0.6%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.20 ms | 6.19 ms | -0.3% | [-1.6%, +1.1%] | +0.0% | ~ | hit/crossing 1.24x |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 166 ms | 166 ms | -0.5% | [-0.8%, -0.1%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 146 ms | 146 ms | -0.5% | [-0.8%, -0.2%] | +0.0% | ~ | hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 68.6 ms | 68.6 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 56.3 ms | 56.7 ms | +0.7% | [+0.3%, +1.1%] | +0.0% | ~ | hit/crossing 1.21x |
| `RayCrossing/mesh/firstHit/double/host` | 48.1 ms | 48.2 ms | +0.1% | [-1.4%, +1.7%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 48.2 ms | 48.1 ms | -0.2% | [-0.6%, +0.3%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.91 ms | 7.80 ms | -1.3% | [-2.0%, -0.6%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.29 ms | 6.26 ms | -0.5% | [-0.8%, -0.2%] | +0.0% | ~ | hit/crossing 1.25x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 190 ms | 188 ms | -1.1% | [-3.1%, +0.9%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 166 ms | 166 ms | -0.3% | [-0.8%, +0.3%] | +0.0% | ~ | hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 76.4 ms | 76.8 ms | +0.5% | [+0.2%, +0.7%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 64.0 ms | 64.1 ms | +0.3% | [-0.2%, +0.7%] | +0.0% | ~ | hit/crossing 1.20x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 9.88 ms | 9.64 ms | -2.4% | [-3.8%, -1.0%] | +0.0% | ~ | marched/traced 5.35x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 51.4 ms | 51.6 ms | +0.3% | [-0.1%, +0.7%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 6.57 ms | 6.43 ms | -2.1% | [-4.0%, -0.3%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 1.75 ms | 1.73 ms | -1.2% | [-1.8%, -0.5%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.78 ms | 6.78 ms | +0.1% | [-0.5%, +0.6%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 9.78 ms | 9.76 ms | -0.2% | [-2.7%, +2.2%] | +0.0% | ~ | marched/traced 6.20x |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 60.3 ms | 60.5 ms | +0.4% | [-0.6%, +1.5%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 6.64 ms | 6.62 ms | -0.4% | [-0.8%, +0.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 1.88 ms | 1.80 ms | -4.5% | [-6.5%, -2.5%] | +0.0% | faster |  |
| `RayParticles/box-shell-tape/step/double/host` | 7.02 ms | 7.23 ms | +3.0% | [+1.3%, +4.7%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 215 ms | 214 ms | -0.4% | [-0.6%, -0.2%] | +0.0% | ~ | marched/traced 1.52x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 326 ms | 326 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 213 ms | 214 ms | +0.2% | [+0.2%, +0.3%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 222 ms | 221 ms | -0.3% | [-0.4%, -0.3%] | +0.0% | ~ | marched/traced 1.66x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 365 ms | 366 ms | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 220 ms | 220 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.23 ms | 7.24 ms | +0.1% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.9 ms | 11.9 ms | +0.3% | [+0.0%, +0.6%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 274 ms | 273 ms | -0.4% | [-0.5%, -0.3%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/host` | 12.6 ms | 12.4 ms | -1.9% | [-3.6%, -0.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 27.9 ms | 28.1 ms | +0.7% | [+0.4%, +1.0%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 20.1 ms | 20.0 ms | -0.8% | [-1.5%, -0.2%] | +0.0% | ~ | regions/hit 1.41x |
| `Regions/particles/region/double/host` | 7.75 ms | 7.70 ms | -0.7% | [-1.2%, -0.2%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.2 ms | 12.2 ms | +0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 280 ms | 281 ms | +0.4% | [+0.3%, +0.4%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 13.0 ms | 13.0 ms | -0.1% | [-0.5%, +0.2%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 30.1 ms | 30.0 ms | -0.1% | [-1.1%, +0.8%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 21.1 ms | 21.3 ms | +1.0% | [+0.1%, +1.9%] | +0.0% | ~ | regions/hit 1.41x |
| `Render/csg/frame/float/host` | 13.3 ms | 13.1 ms | -1.1% | [-2.1%, -0.1%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.2 ms | 13.2 ms | +0.1% | [-0.6%, +0.8%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 18.1 ms | 17.6 ms | -2.8% | [-4.1%, -1.5%] | +0.0% | ~ | checksum differs (30644.64379 -> 30649.85829) |
| `Render/csg/frame/double/host` | 14.0 ms | 14.3 ms | +2.5% | [-0.3%, +5.3%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.8 ms | 13.8 ms | -0.0% | [-0.5%, +0.4%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.6 ms | 19.8 ms | +0.8% | [-0.2%, +1.9%] | +0.0% | ~ | checksum differs (30644.63076 -> 30649.85014) |
| `RenderExploded/assembly/frame-assembled/float/host` | 69.3 ms | 69.5 ms | +0.2% | [-0.4%, +0.8%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-exploded/float/host` | 23.8 ms | 23.8 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-assembled/double/host` | 71.1 ms | 69.3 ms | -2.5% | [-4.4%, -0.5%] | +0.0% | ~ |  |
| `RenderExploded/assembly/frame-exploded/double/host` | 26.4 ms | 26.3 ms | -0.5% | [-1.2%, +0.2%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/float/host` | 85.8 ms | 87.1 ms | +1.6% | [+1.1%, +2.0%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/float/host` | 144 ms | 147 ms | +1.8% | [+1.3%, +2.2%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-metal/double/host` | 92.7 ms | 93.4 ms | +0.7% | [+0.4%, +0.9%] | +0.0% | ~ |  |
| `RenderPhysical/csg/frame-clear/double/host` | 157 ms | 158 ms | +0.9% | [-0.1%, +1.8%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 68.1 ms | 66.0 ms | -2.9% | [-3.3%, -2.6%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 70.2 ms | 68.3 ms | -2.7% | [-2.9%, -2.4%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/float/host` | 17.3 ms | 17.4 ms | +0.2% | [-1.9%, +2.5%] | +0.0% | ~ |  |
| `RenderSkies/csg/frame-clouds-mirror/double/host` | 18.4 ms | 18.4 ms | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ |  |
| `ShapeFamilies/icosahedron/signedDistance/float/host` | 16.6 ms | 16.4 ms | -1.2% | [-2.3%, -0.2%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/float/host` | 12.0 ms | 12.0 ms | -0.1% | [-0.4%, +0.2%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/float/host` | 3.37 ms | 3.41 ms | +1.1% | [+0.3%, +1.8%] | - | ~ |  |
| `ShapeFamilies/hyperboloid/signedDistance/float/host` | 17.0 ms | 17.0 ms | -0.1% | [-0.3%, +0.1%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/host` | 17.0 ms | 17.2 ms | +1.2% | [+0.2%, +2.2%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/float/host` | 10.4 ms | 10.3 ms | -0.6% | [-1.7%, +0.5%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/float/host` | 10.1 ms | 10.1 ms | +0.1% | [+0.1%, +0.1%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/float/host` | 981 µs | 976 µs | -0.5% | [-1.4%, +0.5%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/float/host` | 2.04 ms | 2.04 ms | -0.2% | [-1.7%, +1.3%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/float/host` | 27.0 ms | 27.0 ms | -0.1% | [-0.2%, -0.0%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/float/host` | 5.12 ms | 5.11 ms | -0.3% | [-0.5%, -0.0%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/float/host` | 36.3 ms | 36.3 ms | +0.2% | [-0.5%, +0.9%] | - | ~ |  |
| `ShapeFamilies/icosahedron/signedDistance/double/host` | 16.8 ms | 16.8 ms | -0.0% | [-0.6%, +0.5%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/double/host` | 12.2 ms | 12.2 ms | +0.0% | [-0.1%, +0.1%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/double/host` | 3.28 ms | 3.53 ms | +7.8% | [+5.1%, +9.4%] | - | minor |  |
| `ShapeFamilies/hyperboloid/signedDistance/double/host` | 27.6 ms | 27.6 ms | -0.0% | [-0.2%, +0.1%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/host` | 28.9 ms | 29.1 ms | +0.8% | [+0.1%, +1.4%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/double/host` | 12.7 ms | 12.7 ms | +0.2% | [-0.1%, +0.6%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/double/host` | 16.5 ms | 16.4 ms | -0.3% | [-0.4%, -0.1%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/double/host` | 1.15 ms | 1.14 ms | -0.5% | [-2.1%, +1.2%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/double/host` | 2.52 ms | 2.50 ms | -0.8% | [-2.4%, +0.7%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/double/host` | 33.7 ms | 33.6 ms | -0.4% | [-0.5%, -0.3%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/double/host` | 10.9 ms | 10.9 ms | +0.1% | [+0.0%, +0.1%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/double/host` | 40.6 ms | 40.2 ms | -1.0% | [-1.5%, -0.5%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/float/host` | 33.0 ms | 33.0 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/float/host` | 4.98 ms | 5.00 ms | +0.5% | [-0.0%, +0.9%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/float/host` | 4.19 ms | 4.23 ms | +1.0% | [-0.1%, +2.1%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/float/host` | 17.2 ms | 17.4 ms | +0.8% | [+0.0%, +1.5%] | - | ~ |  |
| `Shapes/tube/signedDistance/float/host` | 4.30 ms | 4.34 ms | +0.9% | [-0.4%, +2.2%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/float/host` | 4.14 ms | 4.15 ms | +0.3% | [-1.9%, +2.6%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/float/host` | 2.22 ms | 2.28 ms | +2.6% | [+1.1%, +4.1%] | - | ~ |  |
| `Shapes/cut-hollow-sphere/signedDistance/float/host` | 1.47 ms | 1.47 ms | +0.1% | [-0.4%, +0.7%] | - | ~ |  |
| `Shapes/wedge/signedDistance/float/host` | 2.08 ms | 2.09 ms | +0.8% | [-0.1%, +1.7%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/float/host` | 26.0 ms | 25.9 ms | -0.7% | [-2.0%, +0.7%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/double/host` | 46.1 ms | 46.3 ms | +0.3% | [+0.1%, +0.6%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/double/host` | 5.44 ms | 5.39 ms | -0.9% | [-2.3%, +0.5%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/double/host` | 4.47 ms | 4.47 ms | -0.1% | [-0.7%, +0.4%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/double/host` | 22.3 ms | 22.4 ms | +0.8% | [+0.3%, +1.2%] | - | ~ |  |
| `Shapes/tube/signedDistance/double/host` | 4.52 ms | 4.52 ms | -0.0% | [-0.5%, +0.4%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/double/host` | 5.25 ms | 5.26 ms | +0.2% | [-0.3%, +2.2%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/double/host` | 2.61 ms | 2.48 ms | -4.9% | [-6.3%, -3.6%] | - | faster |  |
| `Shapes/cut-hollow-sphere/signedDistance/double/host` | 1.78 ms | 1.77 ms | -0.1% | [-0.3%, -0.0%] | - | ~ |  |
| `Shapes/wedge/signedDistance/double/host` | 2.08 ms | 2.10 ms | +0.7% | [+0.0%, +1.5%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/double/host` | 30.6 ms | 30.2 ms | -1.5% | [-2.2%, -0.8%] | - | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 73.1 ms | 72.8 ms | -0.4% | [-0.5%, -0.2%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 290 ms | 290 ms | +0.2% | [-0.2%, +0.7%] | +0.0% | ~ | tape/fused 1.00x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 290 ms | 291 ms | +0.2% | [-0.0%, +0.5%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 84.1 ms | 83.9 ms | -0.3% | [-1.0%, +0.4%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 339 ms | 340 ms | +0.3% | [-0.5%, +1.0%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 344 ms | 343 ms | -0.3% | [-0.6%, -0.1%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 143 ms | 143 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 89.5 ms | 89.6 ms | +0.2% | [-0.1%, +0.4%] | +0.0% | ~ | surface/leaf 1.60x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 130 ms | 130 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 72.8 ms | 72.8 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ | surface/leaf 1.79x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 59.3 ms | 59.1 ms | -0.3% | [-0.7%, +0.1%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 31.9 ms | 31.9 ms | +0.3% | [-0.1%, +0.6%] | +0.0% | ~ | surface/hit 1.85x |
| `SurfaceParts/boxes/closestSurface/double/host` | 145 ms | 145 ms | +0.2% | [-0.3%, +0.7%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 90.4 ms | 91.1 ms | +0.8% | [+0.7%, +0.9%] | +0.0% | ~ | surface/leaf 1.59x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 143 ms | 143 ms | -0.1% | [-0.6%, +0.4%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 80.5 ms | 80.4 ms | -0.2% | [-0.6%, +0.3%] | +0.0% | ~ | surface/leaf 1.78x |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 65.4 ms | 65.6 ms | +0.4% | [-0.2%, +0.9%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 36.1 ms | 36.2 ms | +0.0% | [-1.8%, +1.9%] | +0.0% | ~ | surface/hit 1.81x |
| `Weld/particles/region/float/host` | 7.74 ms | 7.78 ms | +0.5% | [+0.4%, +0.6%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.1 ms | 11.9 ms | -1.6% | [-2.1%, -1.2%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 417 µs | 439 µs | +5.3% | [+4.3%, +6.1%] | +0.0% | minor |  |
| `Weld/blocks/closestSurface/float/host` | 920 µs | 914 µs | -0.6% | [-1.2%, -0.1%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.82 ms | 3.81 ms | -0.1% | [-2.2%, +2.0%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.34 ms | 8.36 ms | +0.2% | [-0.3%, +0.8%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.8 ms | 13.1 ms | -4.9% | [-5.0%, -4.7%] | +0.0% | faster |  |
| `Weld/blocks/region/double/host` | 431 µs | 429 µs | -0.3% | [-2.8%, +2.2%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 967 µs | 961 µs | -0.7% | [-2.5%, +1.2%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.13 ms | 4.14 ms | +0.3% | [-0.3%, +0.9%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/host` | 5.87 ms | 5.79 ms | -1.4% | [-1.9%, -0.9%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/host` | 2.06 ms | 2.06 ms | +0.3% | [-0.7%, +1.2%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/host` | 3.90 ms | 3.92 ms | +0.3% | [-0.6%, +1.3%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/host` | 1.33 ms | 1.32 ms | -0.3% | [-2.1%, +1.5%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/float/host` | 7.60 ms | 7.62 ms | +0.3% | [-0.6%, +1.2%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/host` | 5.96 ms | 6.07 ms | +1.8% | [-0.3%, +3.8%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/host` | 2.20 ms | 2.18 ms | -0.8% | [-1.8%, +0.1%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/host` | 4.14 ms | 4.12 ms | -0.3% | [-1.9%, +1.3%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/host` | 1.35 ms | 1.37 ms | +1.4% | [+0.8%, +2.0%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/double/host` | 8.85 ms | 8.87 ms | +0.2% | [+0.2%, +0.3%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1126.2 s → 1153.8 s (+2.5%), the largest peak 1694 MB → 1664 MB; 3 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.8 s | 9.7 s | -0.3% | 646 MB | 653 MB | +1.1% | ~ |
| `BVHRefit` | 4.5 s | 4.5 s | -0.0% | 572 MB | 573 MB | +0.3% | ~ |
| `BVHUnion` | 19.6 s | 19.6 s | +0.3% | 983 MB | 988 MB | +0.4% | ~ |
| `BVHUnionMixed` | 7.9 s | 7.9 s | +0.1% | 604 MB | 611 MB | +1.2% | ~ |
| `ClosestPrimitive` | 39.7 s | 38.9 s | -1.8% | 1523 MB | 1527 MB | +0.3% | ~ |
| `ClosestSurface` | 33.0 s | 33.2 s | +0.6% | 1337 MB | 1330 MB | -0.5% | ~ |
| `ConnectedComponents` | 18.0 s | 18.2 s | +0.9% | 970 MB | 979 MB | +0.9% | ~ |
| `Domain` | 21.1 s | 21.0 s | -0.3% | 1113 MB | 1128 MB | +1.3% | ~ |
| `DomainObject` | 18.8 s | 19.1 s | +1.6% | 1013 MB | 1028 MB | +1.5% | ~ |
| `EBGrid` | 14.8 s | 15.2 s | +2.6% | 838 MB | 832 MB | -0.6% | ~ |
| `Fused` | 27.6 s | 28.1 s | +1.7% | 1350 MB | 1340 MB | -0.8% | ~ |
| `LaunchTuning` | 43.7 s | 44.0 s | +0.7% | 1344 MB | 1346 MB | +0.2% | ~ |
| `Mesh` | 16.1 s | 16.2 s | +0.3% | 841 MB | 836 MB | -0.6% | ~ |
| `MeshBuild` | 9.1 s | 8.8 s | -2.9% | 590 MB | 587 MB | -0.6% | ~ |
| `MeshCSG` | 47.9 s | 51.1 s | +6.8% | 1436 MB | 1480 MB | +3.1% | ~ |
| `MeshClosestPoint` | 14.5 s | 14.6 s | +1.0% | 840 MB | 835 MB | -0.6% | ~ |
| `MeshIngest` | 7.3 s | 7.2 s | -2.2% | 592 MB | 588 MB | -0.6% | ~ |
| `MeshReconcile` | 7.2 s | 7.2 s | -0.4% | 594 MB | 590 MB | -0.7% | ~ |
| `MeshTape` | 50.7 s | 57.7 s | +13.9% | 1479 MB | 1606 MB | +8.6% | **minor** |
| `PointCloud` | 7.7 s | 7.6 s | -1.1% | 591 MB | 587 MB | -0.6% | ~ |
| `PointCloudBVHBuild` | 4.1 s | 4.1 s | -0.8% | 504 MB | 506 MB | +0.5% | ~ |
| `PointCloudHashGridBuild` | 3.5 s | 3.5 s | -0.9% | 480 MB | 482 MB | +0.6% | ~ |
| `PointCloudWithin` | 5.9 s | 5.8 s | -3.1% | 597 MB | 593 MB | -0.6% | ~ |
| `Profiles` | 4.9 s | 4.9 s | -1.0% | 562 MB | 564 MB | +0.4% | ~ |
| `QueryOrder` | 11.6 s | 11.7 s | +0.9% | 795 MB | 798 MB | +0.4% | ~ |
| `Ray` | 42.4 s | 43.0 s | +1.4% | 1372 MB | 1378 MB | +0.5% | ~ |
| `RayCSG` | 38.9 s | 39.0 s | +0.4% | 1274 MB | 1269 MB | -0.4% | ~ |
| `RayCrossing` | 54.5 s | 53.7 s | -1.5% | 1661 MB | 1657 MB | -0.3% | ~ |
| `RayParticles` | 57.7 s | 57.5 s | -0.3% | 1635 MB | 1626 MB | -0.5% | ~ |
| `RayShell` | 44.3 s | 44.3 s | -0.1% | 1329 MB | 1323 MB | -0.5% | ~ |
| `Regions` | 35.3 s | 35.6 s | +0.9% | 1297 MB | 1285 MB | -0.9% | ~ |
| `Render` | 43.9 s | 48.7 s | +10.8% | 1330 MB | 1380 MB | +3.7% | **minor** |
| `RenderExploded` | 39.6 s | 43.9 s | +10.9% | 1320 MB | 1305 MB | -1.2% | **minor** |
| `RenderPhysical` | 35.0 s | 37.6 s | +7.5% | 1303 MB | 1283 MB | -1.5% | ~ |
| `RenderSection` | 36.6 s | 38.4 s | +4.9% | 1291 MB | 1275 MB | -1.3% | ~ |
| `RenderSkies` | 34.9 s | 37.0 s | +6.1% | 1302 MB | 1284 MB | -1.4% | ~ |
| `ShapeFamilies` | 8.6 s | 9.0 s | +5.2% | 589 MB | 586 MB | -0.6% | ~ |
| `Shapes` | 9.6 s | 9.1 s | -5.5% | 603 MB | 601 MB | -0.4% | ~ |
| `SphereCloudBVH` | 5.1 s | 5.1 s | -0.3% | 590 MB | 592 MB | +0.4% | ~ |
| `SphereCloudRays` | 33.6 s | 34.6 s | +3.0% | 1304 MB | 1292 MB | -0.9% | ~ |
| `SphereContacts` | 4.6 s | 4.5 s | -2.8% | 555 MB | 558 MB | +0.5% | ~ |
| `SurfaceParts` | 50.3 s | 50.9 s | +1.2% | 1694 MB | 1664 MB | -1.8% | ~ |
| `Tape` | 20.5 s | 20.2 s | -1.3% | 1075 MB | 1088 MB | +1.2% | ~ |
| `TapeBVHUnion` | 18.1 s | 18.1 s | +0.1% | 947 MB | 956 MB | +1.0% | ~ |
| `Weld` | 32.6 s | 32.7 s | +0.2% | 1298 MB | 1287 MB | -0.9% | ~ |
| `WeldedUnion` | 30.8 s | 30.7 s | -0.4% | 1296 MB | 1294 MB | -0.1% | ~ |
| **all, in both** | 1126.2 s | 1153.8 s | +2.5% | 1694 MB | 1664 MB | -1.8% | ~ |


Flagged after 2 rounds, and judged on 10 (4 cases): RenderPhysical/csg/frame-metal/float/host, ShapeFamilies/box-frame/signedDistance/double/host, Shapes/capped-torus/signedDistance/double/host, Weld/blocks/region/float/host

These probes compiled to the same code on both sides and were not run (208 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshBuild (4), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), PointCloudWithin (12), QueryOrder (6), SphereCloudBVH (6), SphereContacts (2), Tape (20), TapeBVHUnion (4)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: yellow
base: 676d6174
base-fingerprint: dc6ae624ed77e620fb55b4eafbfb7a24c2506d43
head: 2b810bc6
head-fingerprint: fc9decc8cec6b41c00cdfada313775225426901a
cases: 296
rounds: 2
reps: 3
date: 2027-01-01
-->

## Device comparison (CUDA): yellow

**Accepted:** Accept them as a feature side effect

`2b810bc6` against `676d6174` (676d6174d9cbd037107336f1c9e36838e0c54b67), 2027-01-01.

**VERDICT: no regression, but 10 checksums changed: check those answers (see Flagged above)**

Performance comparison: 0 major, 0 minor, 6 faster, 0 differ, 0 lost, 296 cases

- base: 676d6174 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 2b810bc6 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 6.11 ms | 6.01 ms | -1.5% | [-2.5%, -0.6%] | +0.0% | ~ | device 14.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 6.06 ms | 6.02 ms | -0.6% | [-0.7%, -0.4%] | +0.0% | ~ | device 14.7x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 6.00 ms | 6.04 ms | +0.7% | [-0.8%, +2.2%] | +0.0% | ~ | device 14.6x faster than the host (was 16.3x); default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 5.94 ms | 6.02 ms | +1.4% | [+0.1%, +2.6%] | +0.0% | ~ | device 14.8x faster than the host; default/this 1.00x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 732 µs | 726 µs | -0.8% | [-0.9%, -0.7%] | +0.0% | ~ | device 3.5x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.83 ms | 1.86 ms | +2.0% | [+1.7%, +2.3%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.39x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.08 ms | 1.09 ms | +1.1% | [+1.0%, +1.3%] | +0.0% | ~ | device 2.4x faster than the host; default/this 0.66x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 852 µs | 850 µs | -0.3% | [-0.4%, -0.1%] | +0.0% | ~ | device 3.0x faster than the host; default/this 0.85x |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 728 µs | 723 µs | -0.7% | [-1.2%, -0.2%] | +0.0% | ~ | device 12.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 818 µs | 819 µs | +0.1% | [-0.9%, +1.2%] | +0.0% | ~ | device 10.8x faster than the host; default/this 0.88x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 726 µs | 731 µs | +0.8% | [+0.1%, +1.4%] | +0.0% | ~ | device 12.1x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 717 µs | 728 µs | +1.5% | [+1.3%, +1.7%] | +0.0% | ~ | device 12.0x faster than the host; default/this 0.99x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 147 ms | 146 ms | -1.1% | [-2.2%, -0.1%] | +0.0% | ~ | device 0.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 148 ms | 148 ms | +0.3% | [-1.3%, +2.0%] | +0.0% | ~ | device 0.6x faster than the host (was 0.7x); default/this 0.98x |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 148 ms | 148 ms | +0.3% | [-1.7%, +2.3%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.98x |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 146 ms | 146 ms | +0.0% | [-1.5%, +1.5%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.00x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.41 ms | 1.41 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ | device 1.9x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 2.82 ms | 2.82 ms | +0.2% | [+0.1%, +0.2%] | +0.0% | ~ | device 1.0x faster than the host (was 1.0x); default/this 0.50x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.96 ms | 2.00 ms | +2.2% | [+2.0%, +2.3%] | +0.0% | ~ | device 1.3x faster than the host; default/this 0.70x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.59 ms | 1.58 ms | -1.0% | [-1.6%, -0.4%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.89x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.25 ms | 7.26 ms | +0.1% | [-0.5%, +0.7%] | +0.0% | ~ | device 1.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.28 ms | 7.32 ms | +0.6% | [+0.5%, +0.7%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.22 ms | 7.23 ms | +0.2% | [-0.3%, +0.7%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.29 ms | 7.29 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | device 1.2x faster than the host; default/this 1.00x |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.04 ms | 2.07 ms | +1.3% | [+0.7%, +1.8%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.42 ms | 3.48 ms | +1.6% | [+1.0%, +2.2%] | - | ~ | device 3.0x faster than the host (was 3.1x) |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.07 ms | 6.16 ms | +1.6% | [+0.7%, +2.6%] | - | ~ | device 3.8x faster than the host; checksum differs (215184.6871 -> 215209.5542) |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.5 ms | 63.8 ms | +0.5% | [-1.1%, +2.1%] | - | ~ | device 3.1x faster than the host (was 3.5x) |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 94.3 ms | 94.4 ms | +0.2% | [-0.8%, +1.2%] | - | ~ | device 2.3x faster than the host (was 2.4x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 235 ms | 238 ms | +1.5% | [+0.4%, +2.6%] | - | ~ | device 3.5x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 18.3 ms | 18.4 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 2.6x faster than the host; tape/fused 3.47x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 20.4 ms | 20.2 ms | -0.6% | [-1.4%, +0.2%] | - | ~ | device 3.0x faster than the host (was 2.8x); tape/fused 4.66x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 49.8 ms | 50.2 ms | +0.8% | [-1.1%, +2.8%] | - | ~ | device 5.0x faster than the host; tape/fused 4.74x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 21.7 ms | 20.8 ms | -4.3% | [-7.5%, -1.0%] | - | faster | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 37.8 ms | 38.2 ms | +1.0% | [-0.2%, +2.1%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 40.2 ms | 40.2 ms | -0.0% | [-2.6%, +2.6%] | - | ~ | device 0.6x faster than the host; checksum differs (215182.686 -> 215207.8922) |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 544 ms | 544 ms | -0.1% | [-3.1%, +3.0%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 858 ms | 848 ms | -1.1% | [-3.7%, +1.6%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.94 s | 1.96 s | +1.1% | [-0.2%, +2.5%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 188 ms | 173 ms | -8.1% | [-12.5%, -3.4%] | - | faster | device 0.3x faster than the host (was 0.3x); tape/fused 3.14x (was 2.89x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 281 ms | 286 ms | +1.7% | [-1.7%, +4.9%] | - | ~ | device 0.2x faster than the host; tape/fused 2.97x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 495 ms | 496 ms | +0.2% | [-3.9%, +4.7%] | - | ~ | device 0.5x faster than the host; tape/fused 3.96x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.26 ms | 1.26 ms | -0.0% | [-0.7%, +0.7%] | - | ~ | device 9.1x faster than the host (was 8.8x) |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.27 ms | 1.27 ms | +0.2% | [-0.5%, +0.9%] | - | ~ | device 9.0x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.11 ms | 2.14 ms | +1.3% | [+0.5%, +2.0%] | - | ~ | device 5.5x faster than the host; checksum differs (217922.1373 -> 217965.3365) |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.49 ms | 3.53 ms | +1.2% | [+1.0%, +1.3%] | - | ~ | device 5.7x faster than the host; mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.38 ms | 2.39 ms | +0.7% | [+0.5%, +0.8%] | - | ~ | device 5.1x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.07 ms | 4.06 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 3.8x faster than the host (was 3.7x); mesh/tape 0.53x; checksum differs (217922.1373 -> 217965.3365) |
| `MeshTape/view/firstHit/float/hostdevice` | 3.73 ms | 3.78 ms | +1.2% | [+0.9%, +1.6%] | - | ~ | device 5.5x faster than the host; mesh/view 0.33x |
| `MeshTape/view/frame/float/hostdevice` | 5.31 ms | 5.33 ms | +0.4% | [+0.2%, +0.6%] | - | ~ | device 3.2x faster than the host (was 3.1x); mesh/view 0.40x; checksum differs (217922.1373 -> 217965.3365) |
| `MeshTape/mesh/firstHit/double/hostdevice` | 27.9 ms | 28.0 ms | +0.3% | [-0.1%, +0.8%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 27.9 ms | 28.0 ms | +0.4% | [+0.1%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.2 ms | 23.7 ms | -2.0% | [-3.1%, -0.9%] | - | ~ | device 0.5x faster than the host; checksum differs (217922.1769 -> 217965.9812) |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.2 ms | 40.3 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.3 ms | 28.2 ms | -0.3% | [-1.3%, +0.6%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 31.0 ms | 30.3 ms | -2.3% | [-3.5%, -1.2%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.78x; checksum differs (217922.1769 -> 217965.9812) |
| `MeshTape/view/firstHit/double/hostdevice` | 40.4 ms | 40.3 ms | -0.3% | [-1.1%, +0.4%] | - | ~ | device 0.5x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 33.6 ms | 33.3 ms | -0.7% | [-1.3%, -0.2%] | - | ~ | device 0.5x faster than the host; mesh/view 0.71x; checksum differs (217922.1769 -> 217965.9812) |
| `Profiles/nozzle-turned/signedDistance/float/hostdevice` | 360 µs | 361 µs | +0.1% | [+0.0%, +0.2%] | - | ~ | device 51.3x faster than the host |
| `Profiles/nozzle-turned/firstHit/float/hostdevice` | 1.64 ms | 1.64 ms | -0.3% | [-0.4%, -0.3%] | - | ~ | device 1.9x faster than the host |
| `Profiles/nozzle-extruded/signedDistance/float/hostdevice` | 418 µs | 418 µs | -0.0% | [-0.2%, +0.1%] | - | ~ | device 46.0x faster than the host |
| `Profiles/nozzle-extruded/firstHit/float/hostdevice` | 646 µs | 646 µs | -0.0% | [-0.2%, +0.1%] | - | ~ | device 5.8x faster than the host |
| `Profiles/nozzle-turned/signedDistance/double/hostdevice` | 11.7 ms | 11.7 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.7x faster than the host |
| `Profiles/nozzle-turned/firstHit/double/hostdevice` | 37.5 ms | 37.6 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 0.1x faster than the host |
| `Profiles/nozzle-extruded/signedDistance/double/hostdevice` | 13.8 ms | 13.8 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.5x faster than the host |
| `Profiles/nozzle-extruded/firstHit/double/hostdevice` | 14.6 ms | 14.6 ms | +0.2% | [-0.2%, +0.6%] | - | ~ | device 0.3x faster than the host |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 660 µs | 650 µs | -1.6% | [-2.5%, -0.7%] | - | ~ | device 12.3x faster than the host; hand/api 0.94x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.27 ms | 1.27 ms | +0.0% | [-0.4%, +0.4%] | - | ~ | device 8.7x faster than the host; hand/api 0.94x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 615 µs | 612 µs | -0.5% | [-2.1%, +1.2%] | - | ~ | device 12.0x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.19 ms | 1.19 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 8.4x faster than the host |
| `Ray/mesh/intersects-morton/float/hostdevice` | 581 µs | 575 µs | -1.2% | [-1.7%, -0.7%] | - | ~ | device 10.5x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.08 ms | 1.08 ms | +0.2% | [-0.4%, +0.7%] | - | ~ | device 7.7x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.16 ms | 1.16 ms | -0.3% | [-0.6%, +0.1%] | - | ~ | device 7.5x faster than the host; triangles/polygons 0.56x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.45 ms | 2.45 ms | -0.0% | [-0.4%, +0.4%] | - | ~ | device 5.4x faster than the host; triangles/polygons 0.52x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.04 ms | 1.04 ms | +0.2% | [-1.1%, +1.4%] | - | ~ | device 7.7x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.14 ms | 2.14 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 5.8x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 611 µs | 595 µs | -2.7% | [-5.9%, +0.7%] | - | ~ | device 2.5x faster than the host; tape/fused 1.22x |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 726 µs | 694 µs | -4.4% | [-9.1%, +0.4%] | - | ~ | device 2.6x faster than the host (was 2.5x); tape/fused 1.27x (was 1.22x) |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 732 µs | 728 µs | -0.7% | [-1.0%, -0.3%] | - | ~ | device 3.4x faster than the host |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 884 µs | 881 µs | -0.3% | [-0.4%, -0.3%] | - | ~ | device 3.4x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 17.2 ms | 17.3 ms | +0.3% | [-0.5%, +1.2%] | - | ~ | device 0.5x faster than the host; hand/api 0.98x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 27.9 ms | 28.1 ms | +0.7% | [+0.6%, +0.8%] | - | ~ | device 0.4x faster than the host; hand/api 0.97x |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 16.9 ms | 16.9 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 0.5x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 27.2 ms | 27.2 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh/intersects-morton/double/hostdevice` | 14.8 ms | 14.7 ms | -0.6% | [-1.4%, +0.1%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 24.0 ms | 24.0 ms | +0.0% | [-0.4%, +0.5%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 15.1 ms | 15.2 ms | +0.1% | [-0.7%, +0.9%] | - | ~ | device 0.6x faster than the host; triangles/polygons 1.14x |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 22.5 ms | 22.5 ms | -0.3% | [-1.0%, +0.4%] | - | ~ | device 0.6x faster than the host; triangles/polygons 1.25x |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 13.2 ms | 13.3 ms | +1.4% | [+1.1%, +1.7%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 20.1 ms | 20.1 ms | +0.2% | [-0.5%, +0.9%] | - | ~ | device 0.6x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.24 ms | 1.25 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 1.4x faster than the host (was 1.3x); tape/fused 1.13x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.37 ms | 2.37 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 0.9x faster than the host (was 0.8x); tape/fused 1.06x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.41 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 1.9x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.50 ms | 2.50 ms | +0.0% | [-0.2%, +0.3%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.56 ms | 2.56 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 2.8x faster than the host (was 2.5x); marched/traced 3.53x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.99 ms | 2.99 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 2.6x faster than the host (was 2.3x); marched/traced 4.63x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 8.99 ms | 9.03 ms | +0.4% | [+0.2%, +0.7%] | - | ~ | device 4.2x faster than the host (was 4.9x) |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.9 ms | 13.8 ms | -0.1% | [-0.2%, -0.1%] | - | ~ | device 3.1x faster than the host (was 3.6x) |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.42 ms | 2.41 ms | -0.6% | [-0.8%, -0.4%] | - | ~ | device 2.6x faster than the host; marched/traced 12.44x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 6.11 ms | 6.09 ms | -0.4% | [-0.7%, -0.1%] | - | ~ | device 1.3x faster than the host; marched/traced 9.29x |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 29.7 ms | 30.0 ms | +0.8% | [+0.8%, +0.9%] | - | ~ | device 2.3x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 56.4 ms | 56.6 ms | +0.3% | [+0.0%, +0.5%] | - | ~ | device 2.0x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.76 ms | 5.78 ms | +0.5% | [+0.2%, +0.7%] | - | ~ | device 1.5x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 9.73 ms | 9.74 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 6.17 ms | 6.20 ms | +0.4% | [-0.0%, +0.8%] | - | ~ | device 1.1x faster than the host (was 1.2x); marched/traced 25.85x |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.6 ms | 10.5 ms | -0.4% | [-0.9%, +0.1%] | - | ~ | device 0.7x faster than the host (was 0.7x); marched/traced 24.57x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 160 ms | 160 ms | +0.4% | [-2.0%, +2.2%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 258 ms | 259 ms | +0.4% | [-0.8%, +1.6%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.78 ms | 4.78 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 1.4x faster than the host; marched/traced 22.33x (was 23.54x) |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.4 ms | 12.4 ms | +0.2% | [-0.1%, +0.6%] | - | ~ | device 0.7x faster than the host; marched/traced 17.51x |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 112 ms | 107 ms | -5.2% | [-6.2%, -4.1%] | - | faster | device 0.7x faster than the host (was 0.6x) |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 218 ms | 217 ms | -0.5% | [-3.3%, +2.3%] | - | ~ | device 0.5x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 16.6 ms | 16.7 ms | +0.7% | [+0.2%, +1.2%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 23.6 ms | 23.4 ms | -0.9% | [-1.3%, -0.6%] | - | ~ | device 0.6x faster than the host |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 663 µs | 654 µs | -1.4% | [-3.1%, +0.3%] | - | ~ | device 12.3x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.27 ms | 1.27 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 8.7x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 664 µs | 663 µs | -0.2% | [-1.1%, +0.7%] | - | ~ | device 12.1x faster than the host; hit/crossing 0.99x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.27 ms | 1.27 ms | +0.0% | [-0.6%, +0.7%] | - | ~ | device 8.7x faster than the host; hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 701 µs | 699 µs | -0.3% | [-0.3%, -0.2%] | - | ~ | device 3.7x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 879 µs | 882 µs | +0.4% | [-0.2%, +1.0%] | - | ~ | device 3.4x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 594 µs | 608 µs | +2.3% | [+2.0%, +2.5%] | - | ~ | device 3.2x faster than the host (was 3.4x); hit/crossing 1.15x |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 618 µs | 626 µs | +1.4% | [+0.9%, +1.9%] | - | ~ | device 3.7x faster than the host; hit/crossing 1.41x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.68 ms | 4.70 ms | +0.4% | [+0.2%, +0.6%] | - | ~ | device 6.9x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.2 ms | 10.2 ms | +0.4% | [+0.4%, +0.5%] | - | ~ | device 4.0x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.10 ms | 4.08 ms | -0.3% | [-0.3%, -0.2%] | - | ~ | device 6.9x faster than the host; hit/crossing 1.15x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 8.90 ms | 8.89 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 4.1x faster than the host; hit/crossing 1.15x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 57.3 ms | 58.5 ms | +2.1% | [+1.3%, +2.8%] | - | ~ | device 3.0x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 83.1 ms | 83.9 ms | +1.0% | [-0.4%, +2.4%] | - | ~ | device 2.2x faster than the host (was 2.7x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 47.6 ms | 47.6 ms | +0.0% | [-0.7%, +0.7%] | - | ~ | device 3.0x faster than the host; hit/crossing 1.23x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 62.2 ms | 62.8 ms | +0.9% | [+0.1%, +1.8%] | - | ~ | device 3.0x faster than the host (was 2.5x); hit/crossing 1.34x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 17.4 ms | 17.3 ms | -0.8% | [-1.6%, +0.1%] | - | ~ | device 0.5x faster than the host |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 28.0 ms | 28.0 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 17.3 ms | 17.4 ms | +0.7% | [+0.0%, +1.3%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.00x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 28.0 ms | 28.0 ms | +0.0% | [-0.4%, +0.5%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.41 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 1.9x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.51 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 1.3x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.13 ms | 1.11 ms | -1.2% | [-1.7%, -0.6%] | - | ~ | device 1.9x faster than the host; hit/crossing 1.26x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.17 ms | 1.17 ms | -0.6% | [-1.2%, -0.1%] | - | ~ | device 2.1x faster than the host; hit/crossing 2.15x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 63.8 ms | 63.8 ms | +0.1% | [-0.6%, +0.7%] | - | ~ | device 0.5x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 121 ms | 121 ms | -0.2% | [-2.1%, +1.8%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 57.7 ms | 57.6 ms | -0.1% | [-0.9%, +0.7%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.11x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 110 ms | 111 ms | +0.4% | [-1.6%, +2.5%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.09x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 501 ms | 458 ms | -8.7% | [-10.4%, -7.0%] | - | faster | device 0.4x faster than the host (was 0.4x) |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 710 ms | 707 ms | -0.4% | [-1.9%, +1.1%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 383 ms | 385 ms | +0.5% | [-4.5%, +5.6%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.19x (was 1.31x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 521 ms | 530 ms | +1.7% | [-1.1%, +4.6%] | - | ~ | device 0.3x faster than the host (was 0.3x); hit/crossing 1.33x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.58 ms | 3.64 ms | +1.8% | [-0.5%, +4.1%] | - | ~ | device 0.9x faster than the host; marched/traced 3.31x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.78 ms | 4.78 ms | +0.0% | [-1.1%, +1.1%] | - | ~ | device 0.7x faster than the host; marched/traced 5.58x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.2 ms | 12.1 ms | -0.8% | [-1.6%, -0.1%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.7 ms | 26.7 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.23 ms | 1.23 ms | -0.4% | [-2.4%, +1.7%] | - | ~ | device 1.8x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.84 ms | 1.83 ms | -0.7% | [-1.1%, -0.3%] | - | ~ | device 1.3x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 93.5 µs | 93.0 µs | -0.5% | [-2.9%, +1.9%] | - | ~ | device 8.3x faster than the host (was 8.0x) |
| `RayParticles/armadillo/step-random/float/hostdevice` | 145 µs | 144 µs | -0.5% | [-1.7%, +0.7%] | - | ~ | device 6.2x faster than the host |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 822 µs | 824 µs | +0.2% | [+0.1%, +0.3%] | - | ~ | device 2.9x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 961 µs | 962 µs | +0.1% | [+0.0%, +0.2%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 35.4 ms | 33.9 ms | -4.1% | [-7.5%, -0.4%] | - | faster | device 0.1x faster than the host (was 0.1x); marched/traced 3.48x |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 35.7 ms | 35.9 ms | +0.5% | [-0.9%, +1.9%] | - | ~ | device 0.1x faster than the host; marched/traced 6.51x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 121 ms | 118 ms | -2.7% | [-4.3%, -1.0%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 235 ms | 234 ms | -0.4% | [-5.0%, +4.4%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 16.6 ms | 17.5 ms | +5.5% | [-1.9%, +13.2%] | - | ~ | device 0.1x faster than the host (was 0.1x) |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 21.0 ms | 21.3 ms | +1.3% | [+1.0%, +1.6%] | - | ~ | device 0.1x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.06 ms | 1.03 ms | -2.1% | [-5.8%, +1.7%] | - | ~ | device 0.8x faster than the host (was 0.8x) |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.21 ms | 2.24 ms | +1.0% | [-1.0%, +3.2%] | - | ~ | device 0.5x faster than the host |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 5.98 ms | 6.02 ms | +0.7% | [+0.6%, +0.8%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.73 ms | 6.72 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 23.2 ms | 23.1 ms | -0.3% | [-0.9%, +0.3%] | - | ~ | device 2.0x faster than the host; marched/traced 2.73x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.2 ms | 28.4 ms | +0.6% | [-0.5%, +1.8%] | - | ~ | device 1.7x faster than the host; marched/traced 3.69x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 62.5 ms | 63.1 ms | +0.8% | [+0.1%, +1.6%] | - | ~ | device 3.5x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 105 ms | 105 ms | -0.4% | [-1.5%, +0.6%] | - | ~ | device 2.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 14.0 ms | 13.8 ms | -1.2% | [-2.2%, -0.2%] | - | ~ | device 3.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.5 ms | 17.5 ms | +0.2% | [-0.6%, +1.1%] | - | ~ | device 2.8x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 297 ms | 307 ms | +3.3% | [-2.5%, +9.4%] | - | ~ | device 0.2x faster than the host (was 0.2x); marched/traced 1.85x (was 1.91x) |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 348 ms | 343 ms | -1.5% | [-3.8%, +0.9%] | - | ~ | device 0.2x faster than the host; marched/traced 2.90x |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 567 ms | 568 ms | +0.1% | [-2.3%, +2.6%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 990 ms | 995 ms | +0.5% | [-1.8%, +2.8%] | - | ~ | device 0.2x faster than the host (was 0.3x) |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 180 ms | 185 ms | +2.3% | [-0.7%, +5.5%] | - | ~ | device 0.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 244 ms | 243 ms | -0.4% | [-3.8%, +3.1%] | - | ~ | device 0.2x faster than the host |
| `Regions/particles/region/float/hostdevice` | 2.75 ms | 2.75 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 2.7x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.67 ms | 3.68 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 3.5x faster than the host |
| `Regions/particles/regionByRegion/float/hostdevice` | 91.6 ms | 91.8 ms | +0.3% | [-0.7%, +1.2%] | - | ~ | device 3.5x faster than the host (was 3.2x); one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/hostdevice` | 3.72 ms | 3.73 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 3.6x faster than the host (was 3.9x) |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 7.54 ms | 7.52 ms | -0.2% | [-0.4%, -0.1%] | - | ~ | device 2.0x faster than the host |
| `Regions/assembly/firstHit/float/hostdevice` | 5.98 ms | 5.99 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 1.3x faster than the host; regions/hit 1.26x |
| `Regions/particles/region/double/hostdevice` | 3.90 ms | 3.91 ms | +0.4% | [+0.0%, +0.8%] | - | ~ | device 1.9x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.77 ms | 5.77 ms | +0.0% | [-0.6%, +0.6%] | - | ~ | device 2.2x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 120 ms | 121 ms | +0.6% | [+0.4%, +0.9%] | - | ~ | device 2.8x faster than the host (was 2.6x); one-pass/each 0.05x |
| `Regions/particles/domainLabels/double/hostdevice` | 5.87 ms | 5.86 ms | -0.2% | [-0.4%, +0.0%] | - | ~ | device 2.3x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 14.9 ms | 14.9 ms | +0.2% | [+0.2%, +0.3%] | - | ~ | device 1.0x faster than the host |
| `Regions/assembly/firstHit/double/hostdevice` | 12.1 ms | 12.1 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 0.7x faster than the host; regions/hit 1.23x |
| `Render/csg/frame/float/hostdevice` | 2.59 ms | 2.58 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.57 ms | 2.57 ms | -0.1% | [-0.4%, +0.1%] | - | ~ | device 2.8x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.11 ms | 2.13 ms | +0.8% | [+0.6%, +0.9%] | - | ~ | device 5.5x faster than the host; checksum differs (217922.1373 -> 217965.3365) |
| `Render/csg/frame/double/hostdevice` | 5.74 ms | 5.74 ms | +0.0% | [-0.2%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.75 ms | 5.74 ms | -0.2% | [-0.2%, -0.1%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 24.2 ms | 23.8 ms | -2.0% | [-2.5%, -1.4%] | - | ~ | device 0.5x faster than the host; checksum differs (217922.1769 -> 217965.9812) |
| `RenderExploded/assembly/frame-assembled/float/hostdevice` | 13.5 ms | 13.3 ms | -1.6% | [-2.7%, -0.5%] | - | ~ | device 2.9x faster than the host |
| `RenderExploded/assembly/frame-exploded/float/hostdevice` | 12.7 ms | 12.8 ms | +0.3% | [+0.2%, +0.5%] | - | ~ | device 1.1x faster than the host |
| `RenderExploded/assembly/frame-assembled/double/hostdevice` | 28.0 ms | 28.0 ms | +0.2% | [+0.1%, +0.4%] | - | ~ | device 1.5x faster than the host (was 1.8x) |
| `RenderExploded/assembly/frame-exploded/double/hostdevice` | 20.7 ms | 20.7 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 0.8x faster than the host |
| `RenderPhysical/csg/frame-metal/float/hostdevice` | 24.9 ms | 23.9 ms | -4.2% | [-4.6%, -3.7%] | - | faster | device 3.3x faster than the host (was 2.2x) |
| `RenderPhysical/csg/frame-clear/float/hostdevice` | 45.1 ms | 46.0 ms | +2.1% | [+1.9%, +2.2%] | - | ~ | device 1.9x faster than the host |
| `RenderPhysical/csg/frame-metal/double/hostdevice` | 54.3 ms | 53.1 ms | -2.2% | [-2.8%, -1.5%] | - | ~ | device 1.1x faster than the host (was 1.0x) |
| `RenderPhysical/csg/frame-clear/double/hostdevice` | 102 ms | 103 ms | +0.3% | [-2.9%, +3.6%] | - | ~ | device 1.0x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.5 ms | 16.4 ms | -0.7% | [-1.1%, -0.2%] | - | ~ | device 2.5x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.4 ms | 34.3 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 1.1x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/float/hostdevice` | 3.38 ms | 3.39 ms | +0.2% | [-0.0%, +0.5%] | - | ~ | device 2.9x faster than the host |
| `RenderSkies/csg/frame-clouds-mirror/double/hostdevice` | 7.77 ms | 7.79 ms | +0.2% | [-0.6%, +0.9%] | - | ~ | device 1.4x faster than the host |
| `ShapeFamilies/icosahedron/signedDistance/float/hostdevice` | 393 µs | 392 µs | -0.2% | [-0.4%, +0.1%] | - | ~ | device 17.1x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/float/hostdevice` | 207 µs | 207 µs | +0.2% | [-0.0%, +0.5%] | - | ~ | device 22.9x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/float/hostdevice` | 48.0 µs | 49.0 µs | +2.1% | [+1.6%, +2.5%] | - | ~ | device 25.1x faster than the host |
| `ShapeFamilies/hyperboloid/signedDistance/float/hostdevice` | 270 µs | 270 µs | +0.1% | [-0.1%, +0.3%] | - | ~ | device 18.6x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/hostdevice` | 277 µs | 277 µs | -0.2% | [-0.3%, -0.1%] | - | ~ | device 17.8x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/float/hostdevice` | 48.4 µs | 48.5 µs | +0.2% | [-0.4%, +0.9%] | - | ~ | device 65.2x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/float/hostdevice` | 90.6 µs | 90.9 µs | +0.3% | [+0.0%, +0.6%] | - | ~ | device 40.4x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/float/hostdevice` | 47.8 µs | 47.8 µs | +0.0% | [-0.1%, +0.1%] | - | ~ | device 10.2x faster than the host (was 9.5x) |
| `ShapeFamilies/vesica/signedDistance/float/hostdevice` | 48.2 µs | 48.0 µs | -0.3% | [-0.6%, -0.0%] | - | ~ | device 17.4x faster than the host |
| `ShapeFamilies/helix/signedDistance/float/hostdevice` | 297 µs | 297 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 31.7x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/float/hostdevice` | 48.1 µs | 48.0 µs | -0.0% | [-0.2%, +0.1%] | - | ~ | device 38.5x faster than the host |
| `ShapeFamilies/ray-forms/firstHit/float/hostdevice` | 2.26 ms | 2.25 ms | -0.5% | [-0.7%, -0.3%] | - | ~ | device 3.7x faster than the host |
| `ShapeFamilies/icosahedron/signedDistance/double/hostdevice` | 8.51 ms | 8.51 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/double/hostdevice` | 4.46 ms | 4.46 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 1.0x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/double/hostdevice` | 909 µs | 906 µs | -0.2% | [-0.4%, -0.1%] | - | ~ | device 1.5x faster than the host |
| `ShapeFamilies/hyperboloid/signedDistance/double/hostdevice` | 25.0 ms | 25.0 ms | +0.1% | [+0.1%, +0.1%] | - | ~ | device 0.4x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/hostdevice` | 25.2 ms | 25.2 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 0.3x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/double/hostdevice` | 1.77 ms | 1.77 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 2.2x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/double/hostdevice` | 5.00 ms | 5.00 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.1x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/double/hostdevice` | 381 µs | 380 µs | -0.1% | [-0.2%, -0.1%] | - | ~ | device 1.6x faster than the host (was 1.7x) |
| `ShapeFamilies/vesica/signedDistance/double/hostdevice` | 885 µs | 885 µs | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.1x faster than the host |
| `ShapeFamilies/helix/signedDistance/double/hostdevice` | 14.6 ms | 14.6 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 0.8x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/double/hostdevice` | 1.13 ms | 1.13 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 3.5x faster than the host |
| `ShapeFamilies/ray-forms/firstHit/double/hostdevice` | 10.5 ms | 10.5 ms | +0.1% | [-0.3%, +0.6%] | - | ~ | device 0.8x faster than the host |
| `Shapes/ellipsoid/signedDistance/float/hostdevice` | 156 µs | 155 µs | -0.4% | [-0.8%, +0.0%] | - | ~ | device 33.1x faster than the host |
| `Shapes/capped-cone/signedDistance/float/hostdevice` | 47.6 µs | 47.5 µs | -0.1% | [-0.7%, +0.5%] | - | ~ | device 18.7x faster than the host |
| `Shapes/round-cone/signedDistance/float/hostdevice` | 48.1 µs | 48.2 µs | +0.2% | [-0.2%, +0.6%] | - | ~ | device 14.9x faster than the host |
| `Shapes/polygon-prism/signedDistance/float/hostdevice` | 48.4 µs | 48.5 µs | +0.2% | [-1.1%, +1.7%] | - | ~ | device 64.6x faster than the host |
| `Shapes/tube/signedDistance/float/hostdevice` | 47.9 µs | 48.1 µs | +0.5% | [-0.6%, +1.6%] | - | ~ | device 15.8x faster than the host |
| `Shapes/capped-torus/signedDistance/float/hostdevice` | 47.9 µs | 48.0 µs | +0.1% | [-0.3%, +0.5%] | - | ~ | device 16.5x faster than the host |
| `Shapes/cut-sphere/signedDistance/float/hostdevice` | 47.8 µs | 47.8 µs | +0.0% | [-0.1%, +0.2%] | - | ~ | device 10.0x faster than the host |
| `Shapes/cut-hollow-sphere/signedDistance/float/hostdevice` | 47.6 µs | 47.6 µs | -0.0% | [-0.3%, +0.3%] | - | ~ | device 7.5x faster than the host (was 7.8x) |
| `Shapes/wedge/signedDistance/float/hostdevice` | 47.6 µs | 47.4 µs | -0.4% | [-0.6%, -0.2%] | - | ~ | device 8.8x faster than the host |
| `Shapes/ray-forms/firstHit/float/hostdevice` | 562 µs | 556 µs | -1.0% | [-1.9%, -0.1%] | - | ~ | device 8.3x faster than the host |
| `Shapes/ellipsoid/signedDistance/double/hostdevice` | 7.23 ms | 7.23 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.0x faster than the host |
| `Shapes/capped-cone/signedDistance/double/hostdevice` | 492 µs | 492 µs | +0.0% | [+0.0%, +0.0%] | - | ~ | device 2.0x faster than the host |
| `Shapes/round-cone/signedDistance/double/hostdevice` | 421 µs | 421 µs | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.8x faster than the host |
| `Shapes/polygon-prism/signedDistance/double/hostdevice` | 1.69 ms | 1.69 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Shapes/tube/signedDistance/double/hostdevice` | 358 µs | 358 µs | +0.1% | [-0.1%, +0.4%] | - | ~ | device 2.3x faster than the host |
| `Shapes/capped-torus/signedDistance/double/hostdevice` | 669 µs | 669 µs | +0.0% | [+0.0%, +0.0%] | - | ~ | device 1.6x faster than the host |
| `Shapes/cut-sphere/signedDistance/double/hostdevice` | 413 µs | 413 µs | +0.0% | [+0.0%, +0.0%] | - | ~ | device 1.4x faster than the host |
| `Shapes/cut-hollow-sphere/signedDistance/double/hostdevice` | 339 µs | 339 µs | -0.2% | [-0.5%, +0.0%] | - | ~ | device 1.3x faster than the host (was 1.3x) |
| `Shapes/wedge/signedDistance/double/hostdevice` | 154 µs | 155 µs | +0.1% | [+0.0%, +0.3%] | - | ~ | device 2.9x faster than the host (was 3.0x) |
| `Shapes/ray-forms/firstHit/double/hostdevice` | 8.00 ms | 8.03 ms | +0.4% | [+0.3%, +0.6%] | - | ~ | device 0.7x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 2.94 ms | 2.95 ms | +0.2% | [+0.0%, +0.4%] | +0.0% | ~ | device 4.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.72 ms | 4.71 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ | device 3.1x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.6 ms | 16.6 ms | -0.0% | [-0.1%, +0.1%] | +0.0% | ~ | device 3.4x faster than the host; tape/fused 1.37x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.1 ms | 24.1 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ | device 2.5x faster than the host; tape/fused 1.26x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 22.9 ms | 22.8 ms | -0.2% | [-0.3%, -0.2%] | +0.0% | ~ | device 2.5x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.4 ms | 30.4 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | device 2.0x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 41.3 ms | 41.4 ms | +0.2% | [+0.1%, +0.4%] | +0.0% | ~ | device 0.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 42.9 ms | 42.5 ms | -0.8% | [-1.2%, -0.5%] | +0.0% | ~ | device 0.4x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 116 ms | 119 ms | +1.8% | [+0.4%, +3.3%] | +0.0% | ~ | device 0.5x faster than the host; tape/fused 1.02x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 120 ms | 121 ms | +0.3% | [-2.0%, +2.7%] | +0.0% | ~ | device 0.6x faster than the host; tape/fused 1.04x |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 120 ms | 121 ms | +0.4% | [-4.8%, +5.9%] | +0.0% | ~ | device 0.5x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 125 ms | 125 ms | +0.3% | [-0.5%, +1.0%] | +0.0% | ~ | device 0.6x faster than the host (was 0.6x) |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 9.30 ms | 9.30 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 12.0x faster than the host |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.90 ms | 5.90 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 10.1x faster than the host; surface/leaf 1.58x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 96.2 ms | 96.6 ms | +0.4% | [-2.2%, +3.1%] | - | ~ | device 3.6x faster than the host (was 3.8x) |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 63.5 ms | 63.5 ms | +0.0% | [-0.2%, +0.3%] | - | ~ | device 3.4x faster than the host (was 3.2x); surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 29.4 ms | 29.5 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 5.8x faster than the host (was 4.4x) |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 9.89 ms | 9.96 ms | +0.7% | [+0.5%, +0.9%] | - | ~ | device 4.0x faster than the host; surface/hit 2.96x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.1 ms | 59.1 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.8x faster than the host |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 38.9 ms | 38.9 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 1.5x faster than the host; surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 785 ms | 785 ms | -0.1% | [-0.7%, +0.5%] | - | ~ | device 0.4x faster than the host |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 528 ms | 529 ms | +0.1% | [-0.6%, +0.9%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.48x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 309 ms | 313 ms | +1.3% | [-0.6%, +3.4%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 117 ms | 117 ms | -0.1% | [-0.7%, +0.6%] | - | ~ | device 0.4x faster than the host; surface/hit 2.67x |
| `Weld/particles/region/float/hostdevice` | 3.47 ms | 3.47 ms | +0.0% | [-0.6%, +0.7%] | - | ~ | device 2.3x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 4.37 ms | 4.33 ms | -1.0% | [-1.8%, -0.2%] | - | ~ | device 3.1x faster than the host |
| `Weld/blocks/region/float/hostdevice` | 206 µs | 205 µs | -0.2% | [-0.5%, +0.1%] | - | ~ | device 2.0x faster than the host (was 1.8x) |
| `Weld/blocks/closestSurface/float/hostdevice` | 838 µs | 840 µs | +0.2% | [-0.4%, +0.9%] | - | ~ | device 1.0x faster than the host (was 1.1x) |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.20 ms | 2.20 ms | +0.2% | [+0.2%, +0.3%] | - | ~ | device 1.8x faster than the host |
| `Weld/particles/region/double/hostdevice` | 5.11 ms | 5.11 ms | +0.2% | [-0.5%, +0.8%] | - | ~ | device 1.6x faster than the host |
| `Weld/particles/regionDistances/double/hostdevice` | 6.91 ms | 6.88 ms | -0.4% | [-1.3%, +0.5%] | - | ~ | device 2.0x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 267 µs | 267 µs | +0.1% | [-0.2%, +0.3%] | - | ~ | device 1.5x faster than the host |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.20 ms | 1.20 ms | +0.1% | [-0.6%, +0.7%] | - | ~ | device 0.8x faster than the host (was 0.7x) |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.51 ms | 3.48 ms | -0.9% | [-1.0%, -0.8%] | - | ~ | device 1.2x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/hostdevice` | 987 µs | 984 µs | -0.3% | [-0.6%, -0.0%] | - | ~ | device 7.2x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/hostdevice` | 517 µs | 518 µs | +0.1% | [+0.0%, +0.2%] | - | ~ | device 5.2x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/hostdevice` | 619 µs | 619 µs | +0.0% | [-0.5%, +0.6%] | - | ~ | device 6.2x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/hostdevice` | 258 µs | 258 µs | +0.1% | [-0.0%, +0.2%] | - | ~ | device 6.0x faster than the host |
| `WeldedUnion/blocks-bvh/firstHit/float/hostdevice` | 23.7 ms | 23.7 ms | +0.4% | [+0.2%, +0.5%] | - | ~ | device 0.5x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/hostdevice` | 3.61 ms | 3.61 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 1.9x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/hostdevice` | 1.61 ms | 1.61 ms | -0.2% | [-0.6%, +0.1%] | - | ~ | device 1.7x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/hostdevice` | 2.17 ms | 2.17 ms | -0.1% | [-0.3%, +0.2%] | - | ~ | device 1.8x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/hostdevice` | 3.72 ms | 3.74 ms | +0.5% | [+0.5%, +0.5%] | - | ~ | device 0.4x faster than the host |
| `WeldedUnion/blocks-bvh/firstHit/double/hostdevice` | 71.6 ms | 70.5 ms | -1.5% | [-2.9%, +0.1%] | - | ~ | device 0.2x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 8808.6 s → 8883.1 s (+0.8%), the largest peak 7024 MB → 7234 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.2 s | 14.3 s | +0.5% | 673 MB | 675 MB | +0.3% | ~ |
| `BVHRefit` | 7.6 s | 7.7 s | +0.4% | 578 MB | 583 MB | +0.8% | ~ |
| `BVHUnion` | 26.5 s | 26.5 s | -0.1% | 1097 MB | 1099 MB | +0.2% | ~ |
| `BVHUnionMixed` | 11.8 s | 11.9 s | +1.0% | 690 MB | 692 MB | +0.3% | ~ |
| `ClosestPrimitive` | 180.3 s | 180.3 s | +0.0% | 1648 MB | 1648 MB | +0.0% | ~ |
| `ClosestSurface` | 202.7 s | 201.6 s | -0.5% | 1759 MB | 1759 MB | +0.0% | ~ |
| `ConnectedComponents` | 25.0 s | 24.7 s | -1.0% | 1117 MB | 1120 MB | +0.2% | ~ |
| `Domain` | 69.2 s | 69.4 s | +0.3% | 1170 MB | 1172 MB | +0.2% | ~ |
| `DomainObject` | 67.6 s | 67.9 s | +0.5% | 1131 MB | 1132 MB | +0.2% | ~ |
| `EBGrid` | 21.6 s | 21.3 s | -1.5% | 822 MB | 824 MB | +0.3% | ~ |
| `Fused` | 62.7 s | 63.9 s | +1.9% | 1349 MB | 1351 MB | +0.1% | ~ |
| `LaunchTuning` | 613.2 s | 611.1 s | -0.4% | 4158 MB | 4167 MB | +0.2% | ~ |
| `Mesh` | 22.7 s | 23.1 s | +1.6% | 879 MB | 882 MB | +0.2% | ~ |
| `MeshBuild` | 14.5 s | 14.3 s | -1.2% | 632 MB | 634 MB | +0.3% | ~ |
| `MeshCSG` | 462.1 s | 473.2 s | +2.4% | 6294 MB | 6501 MB | +3.3% | ~ |
| `MeshClosestPoint` | 19.9 s | 20.2 s | +1.3% | 830 MB | 832 MB | +0.2% | ~ |
| `MeshIngest` | 11.7 s | 11.6 s | -0.7% | 603 MB | 605 MB | +0.3% | ~ |
| `MeshReconcile` | 11.1 s | 11.6 s | +4.5% | 580 MB | 583 MB | +0.4% | ~ |
| `MeshTape` | 964.6 s | 968.3 s | +0.4% | 7024 MB | 7234 MB | +3.0% | ~ |
| `PointCloud` | 13.7 s | 13.8 s | +0.7% | 634 MB | 637 MB | +0.4% | ~ |
| `PointCloudBVHBuild` | 8.0 s | 8.2 s | +1.8% | 578 MB | 583 MB | +0.9% | ~ |
| `PointCloudHashGridBuild` | 7.7 s | 7.5 s | -2.6% | 578 MB | 583 MB | +0.8% | ~ |
| `PointCloudWithin` | 10.7 s | 10.9 s | +1.5% | 578 MB | 583 MB | +0.8% | ~ |
| `Profiles` | 11.7 s | 11.9 s | +2.0% | 578 MB | 583 MB | +0.8% | ~ |
| `QueryOrder` | 17.0 s | 17.0 s | -0.0% | 762 MB | 764 MB | +0.2% | ~ |
| `Ray` | 214.8 s | 216.0 s | +0.5% | 4060 MB | 4152 MB | +2.3% | ~ |
| `RayCSG` | 244.4 s | 248.9 s | +1.8% | 4346 MB | 4445 MB | +2.3% | ~ |
| `RayCrossing` | 506.3 s | 506.6 s | +0.1% | 4438 MB | 4390 MB | -1.1% | ~ |
| `RayParticles` | 868.2 s | 878.3 s | +1.2% | 6024 MB | 6034 MB | +0.2% | ~ |
| `RayShell` | 489.6 s | 491.6 s | +0.4% | 5855 MB | 5863 MB | +0.1% | ~ |
| `Regions` | 427.3 s | 424.0 s | -0.8% | 4626 MB | 4626 MB | -0.0% | ~ |
| `Render` | 300.0 s | 312.6 s | +4.2% | 6062 MB | 6076 MB | +0.2% | ~ |
| `RenderExploded` | 615.8 s | 620.2 s | +0.7% | 7021 MB | 6828 MB | -2.7% | ~ |
| `RenderPhysical` | 262.9 s | 287.6 s | +9.4% | 5678 MB | 5934 MB | +4.5% | ~ |
| `RenderSection` | 360.1 s | 360.9 s | +0.2% | 6943 MB | 6751 MB | -2.8% | ~ |
| `RenderSkies` | 287.9 s | 289.8 s | +0.7% | 6028 MB | 6225 MB | +3.3% | ~ |
| `ShapeFamilies` | 23.1 s | 24.0 s | +4.0% | 641 MB | 643 MB | +0.3% | ~ |
| `Shapes` | 23.7 s | 23.6 s | -0.2% | 654 MB | 657 MB | +0.4% | ~ |
| `SphereCloudBVH` | 9.8 s | 9.8 s | -0.0% | 578 MB | 583 MB | +0.9% | ~ |
| `SphereCloudRays` | 207.7 s | 207.6 s | -0.0% | 4219 MB | 4162 MB | -1.4% | ~ |
| `SphereContacts` | 9.2 s | 9.3 s | +1.2% | 578 MB | 583 MB | +0.8% | ~ |
| `SurfaceParts` | 487.3 s | 492.8 s | +1.1% | 4817 MB | 4826 MB | +0.2% | ~ |
| `Tape` | 77.1 s | 75.9 s | -1.6% | 1163 MB | 1165 MB | +0.2% | ~ |
| `TapeBVHUnion` | 52.9 s | 52.2 s | -1.4% | 1103 MB | 1106 MB | +0.2% | ~ |
| `Weld` | 264.4 s | 265.0 s | +0.2% | 4687 MB | 4691 MB | +0.1% | ~ |
| `WeldedUnion` | 198.4 s | 194.5 s | -2.0% | 4129 MB | 4059 MB | -1.7% | ~ |
| **all, in both** | 8808.6 s | 8883.1 s | +0.8% | 7024 MB | 7234 MB | +3.0% | ~ |

Device kernels: 274 in both, 58 changed (10 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, TriMeshSDF<double, 4ul, 4ul…` | 90 → 96 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, TriMeshSDF<double, 4ul, 4ul> >, …` | 90 → 96 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float, TriMeshSDF<fl…` | 168 → 168 | 15728 → 15728 | 3384/2376 → 3408/2384 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, TriMeshSDF<float, 4ul, 4ul> >, unsig…` | 168 → 168 | 1392 → 1456 | 100/108 → 108/116 | **spills** |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, TriMeshSDF<double, 4ul, 4ul> >, …` | 90 → 96 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, TriMeshSDF<double, 4ul, 4ul…` | 90 → 96 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, TriMeshSDF<double, 4ul, 4ul> >, …` | 90 → 96 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, TriMeshSDF<float, 4ul, 4ul> >, unsig…` | 168 → 168 | 1392 → 1456 | 100/108 → 108/116 | **spills** |
| `RenderPhysical` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double> >, unsigned int const,…` | 168 → 168 | 20528 → 21360 | 240/236 → 248/300 | **spills** |
| `RenderPhysical` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float> >, unsigned int const, f…` | 168 → 168 | 14384 → 14960 | 172/144 → 180/188 | **spills** |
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
| `RenderExploded` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float> > >, unsigned…` | 168 → 168 | 15664 → 15664 | 3468/2392 → 3444/2384 | ~ |
| `RenderSection` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double> > >, unsign…` | 168 → 168 | 21488 → 21552 | 2980/2596 → 2980/2596 | ~ |
| `RenderSection` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float> > >, unsigned…` | 168 → 168 | 15664 → 15664 | 3468/2392 → 3444/2384 | ~ |
| `RenderSkies` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double> >, unsigned int const,…` | 168 → 168 | 20464 → 20528 | 1744/1444 → 1744/1444 | ~ |
| `SphereCloudRays` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, SphereCloudBVH<doub…` | 168 → 168 | 17616 → 17632 | 158/128 → 158/128 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17792 → 17824 | 210/220 → 210/220 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17728 → 17760 | 330/356 → 330/356 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12672 → 12688 | 130/136 → 130/136 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12592 → 12576 | 214/232 → 214/232 | ~ |
| `Weld` | `void parallelForKernel<128u, 384u, Apply<Query<double, (Operation)3>, Vec3T<double> const,…` | 168 → 168 | 17760 → 17792 | 424/340 → 424/340 | ~ |
| `Weld` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)3>, Vec3T<float> const, A…` | 168 → 168 | 12752 → 12768 | 356/272 → 356/272 | ~ |
| `WeldedUnion` | `void parallelForKernel<128u, 384u, Apply<Crossing<double>, Vec3T<double> const, double> >(…` | 168 → 168 | 17680 → 17696 | 152/140 → 152/140 | ~ |


Flagged after 2 rounds, and judged on 10 (3 cases): MeshCSG/smooth-fused/firstHit-random/double/hostdevice, RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice, RayParticles/armadillo/step-random/double/hostdevice

These probes compiled to the same code on both sides and were not run (200 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (8), MeshBuild (6), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), PointCloudWithin (12), QueryOrder (6), SphereCloudBVH (8), SphereContacts (2), Tape (20), TapeBVHUnion (4)

<!-- END receipt cuda -->
