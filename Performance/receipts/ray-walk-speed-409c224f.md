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
verdict: yellow
base: 0ef15afb
base-fingerprint: 47b9796ba33a81a175b11b4043bf20074d7e126f
head: 48d8a3e9
head-fingerprint: 409c224f11af8ac50894aa074e281da3babf9b7c
cases: 148
rounds: 2
reps: 3
date: 2026-12-22
-->

## Host comparison: yellow

**Accepted:** Accept as noise

`48d8a3e9` against `0ef15afb` (0ef15afb), 2026-12-22.

**VERDICT: 2 minor regressions; look at them before accepting (see Flagged above)**

Performance comparison: 0 major, 2 minor, 65 faster, 0 differ, 0 lost, 148 cases

- base: 0ef15afb (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 48d8a3e9 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `BVH/mesh-boxes/ray-nearest/float/host` | 331 ms | 261 ms | -21.3% | [-21.3%, -21.2%] | +0.0% | faster |  |
| `BVH/mesh-boxes/ray-any/float/host` | 178 ms | 139 ms | -21.7% | [-21.9%, -21.5%] | +0.0% | faster |  |
| `BVH/mesh-boxes/point-nearest/float/host` | 512 ms | 512 ms | -0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-nearest/double/host` | 347 ms | 269 ms | -22.4% | [-22.5%, -22.3%] | +0.0% | faster |  |
| `BVH/mesh-boxes/ray-any/double/host` | 186 ms | 143 ms | -23.3% | [-23.4%, -23.3%] | +0.0% | faster |  |
| `BVH/mesh-boxes/point-nearest/double/host` | 560 ms | 561 ms | +0.2% | [+0.2%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/firstHit/float/host` | 26.1 ms | 25.5 ms | -2.4% | [-2.6%, -2.1%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 22.3 ms | 15.3 ms | -31.6% | [-47.2%, -3.0%] | +0.0% | faster |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 317 ms | 316 ms | -0.3% | [-0.6%, -0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 231 ms | 230 ms | -0.3% | [-0.8%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.9 ms | 89.7 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ | tape/fused 3.52x |
| `MeshCSG/smooth-fused/frame/float/host` | 81.0 ms | 81.0 ms | -0.0% | [-0.8%, +0.8%] | +0.0% | ~ | tape/fused 2.84x |
| `MeshCSG/union-tape/firstHit/double/host` | 28.9 ms | 27.4 ms | -5.0% | [-5.6%, -4.5%] | +0.0% | faster |  |
| `MeshCSG/union-tape/frame/double/host` | 17.1 ms | 16.8 ms | -1.7% | [-2.5%, -1.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 353 ms | 352 ms | -0.2% | [-0.4%, +0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 245 ms | 244 ms | -0.4% | [-0.5%, -0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 96.2 ms | 95.7 ms | -0.5% | [-0.7%, -0.4%] | +0.0% | ~ | tape/fused 3.68x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.7 ms | 86.6 ms | -0.0% | [-0.3%, +0.2%] | +0.0% | ~ | tape/fused 2.82x |
| `MeshTape/mesh/firstHit/float/host` | 48.2 ms | 43.2 ms | -10.3% | [-10.6%, -10.0%] | +0.0% | faster |  |
| `MeshTape/mesh/firstCrossing/float/host` | 48.5 ms | 43.5 ms | -10.4% | [-11.5%, -9.4%] | +0.0% | faster |  |
| `MeshTape/mesh/frame/float/host` | 19.8 ms | 19.0 ms | -4.1% | [-4.3%, -3.8%] | +0.0% | faster |  |
| `MeshTape/tape/firstHit/float/host` | 81.0 ms | 75.0 ms | -7.5% | [-8.6%, -6.3%] | +0.0% | faster | mesh/tape 0.58x (was 0.59x) |
| `MeshTape/tape/firstCrossing/float/host` | 50.1 ms | 59.2 ms | +18.3% | [-9.2%, +46.2%] | +0.0% | ~ | mesh/tape 0.73x (was 0.97x) |
| `MeshTape/tape/frame/float/host` | 25.3 ms | 24.1 ms | -4.9% | [-5.7%, -4.1%] | +0.0% | faster | mesh/tape 0.79x |
| `MeshTape/view/firstHit/float/host` | 83.4 ms | 77.3 ms | -7.3% | [-7.8%, -6.8%] | +0.0% | faster | mesh/view 0.56x (was 0.58x) |
| `MeshTape/view/frame/float/host` | 26.8 ms | 25.0 ms | -6.4% | [-8.0%, -4.7%] | +0.0% | faster | mesh/view 0.76x |
| `MeshTape/mesh/firstHit/double/host` | 52.9 ms | 47.9 ms | -9.4% | [-10.0%, -8.9%] | +0.0% | faster |  |
| `MeshTape/mesh/firstCrossing/double/host` | 52.9 ms | 47.7 ms | -10.0% | [-10.2%, -9.8%] | +0.0% | faster |  |
| `MeshTape/mesh/frame/double/host` | 20.4 ms | 19.7 ms | -3.2% | [-4.0%, -2.4%] | +0.0% | faster |  |
| `MeshTape/tape/firstHit/double/host` | 86.8 ms | 80.8 ms | -7.0% | [-7.5%, -6.4%] | +0.0% | faster | mesh/tape 0.59x |
| `MeshTape/tape/firstCrossing/double/host` | 55.5 ms | 49.7 ms | -10.3% | [-11.4%, -9.2%] | +0.0% | faster | mesh/tape 0.96x |
| `MeshTape/tape/frame/double/host` | 27.0 ms | 25.8 ms | -4.6% | [-4.9%, -4.3%] | +0.0% | faster | mesh/tape 0.77x |
| `MeshTape/view/firstHit/double/host` | 89.7 ms | 83.8 ms | -6.6% | [-6.9%, -6.2%] | +0.0% | faster | mesh/view 0.57x (was 0.59x) |
| `MeshTape/view/frame/double/host` | 29.3 ms | 28.2 ms | -3.7% | [-4.3%, -3.2%] | +0.0% | faster | mesh/view 0.70x |
| `Ray/mesh/firstHit/float/host` | 48.3 ms | 43.0 ms | -11.0% | [-11.1%, -10.9%] | +0.0% | faster | hand/api 1.00x (was 0.95x) |
| `Ray/mesh/firstHit-handrolled/float/host` | 45.8 ms | 42.9 ms | -6.5% | [-6.9%, -6.0%] | +0.0% | faster |  |
| `Ray/mesh/intersects/float/host` | 40.5 ms | 36.4 ms | -10.2% | [-10.9%, -9.5%] | +0.0% | faster |  |
| `Ray/mesh-polygons/firstHit/float/host` | 77.8 ms | 73.2 ms | -5.9% | [-6.6%, -5.2%] | +0.0% | faster | triangles/polygons 0.59x (was 0.62x) |
| `Ray/mesh-polygons/intersects/float/host` | 65.1 ms | 59.8 ms | -8.1% | [-8.1%, -8.0%] | +0.0% | faster |  |
| `Ray/csg-fused/firstHit/float/host` | 5.20 ms | 5.21 ms | +0.3% | [-0.3%, +0.8%] | - | ~ | tape/fused 1.45x |
| `Ray/csg-tape/firstHit/float/host` | 7.54 ms | 7.56 ms | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 53.1 ms | 47.7 ms | -10.1% | [-10.3%, -9.9%] | +0.0% | faster | hand/api 0.98x |
| `Ray/mesh/firstHit-handrolled/double/host` | 51.0 ms | 46.7 ms | -8.4% | [-8.4%, -8.4%] | +0.0% | faster |  |
| `Ray/mesh/intersects/double/host` | 45.0 ms | 40.3 ms | -10.4% | [-10.8%, -10.0%] | +0.0% | faster |  |
| `Ray/mesh-polygons/firstHit/double/host` | 87.9 ms | 81.4 ms | -7.5% | [-8.2%, -6.7%] | +0.0% | faster | triangles/polygons 0.59x |
| `Ray/mesh-polygons/intersects/double/host` | 72.1 ms | 66.5 ms | -7.8% | [-8.1%, -7.5%] | +0.0% | faster |  |
| `Ray/csg-fused/firstHit/double/host` | 5.49 ms | 5.51 ms | +0.3% | [-0.6%, +1.2%] | - | ~ | tape/fused 1.43x |
| `Ray/csg-tape/firstHit/double/host` | 7.93 ms | 7.90 ms | -0.4% | [-0.9%, +0.2%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 16.9 ms | 17.6 ms | +4.4% | [+4.1%, +4.7%] | - | minor | marched/traced 6.55x (was 6.88x) |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 116 ms | 116 ms | -0.6% | [-0.7%, -0.6%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 21.7 ms | 18.9 ms | -13.0% | [-13.7%, -12.3%] | +0.0% | faster | marched/traced 7.84x (was 6.82x) |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 148 ms | 148 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 35.1 ms | 32.3 ms | -7.8% | [-7.9%, -7.8%] | +0.0% | faster |  |
| `RayCSG/scene-fused/firstHit/double/host` | 18.7 ms | 18.9 ms | +0.8% | [-1.1%, +2.7%] | - | ~ | marched/traced 6.59x |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 124 ms | 124 ms | +0.3% | [-0.0%, +0.6%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 23.1 ms | 19.7 ms | -14.6% | [-15.6%, -13.6%] | +0.0% | faster | marched/traced 7.84x (was 7.01x) |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 162 ms | 155 ms | -4.5% | [-8.4%, -0.2%] | +0.0% | faster |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 37.9 ms | 33.7 ms | -11.0% | [-11.2%, -10.7%] | +0.0% | faster |  |
| `RayCrossing/mesh/firstHit/float/host` | 48.2 ms | 43.3 ms | -10.1% | [-10.3%, -9.8%] | +0.0% | faster |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 48.7 ms | 58.5 ms | +20.3% | [-12.0%, +52.8%] | +0.0% | ~ | hit/crossing 0.74x (was 0.99x) |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.70 ms | 7.67 ms | -0.5% | [-1.7%, +0.8%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.22 ms | 6.32 ms | +1.7% | [+0.2%, +3.2%] | +0.0% | ~ | hit/crossing 1.21x |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 177 ms | 165 ms | -6.6% | [-6.8%, -6.5%] | +0.0% | faster |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 156 ms | 145 ms | -7.2% | [-7.3%, -7.0%] | +0.0% | faster | hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 68.4 ms | 68.5 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 56.4 ms | 56.3 ms | -0.2% | [-0.9%, +0.4%] | +0.0% | ~ | hit/crossing 1.22x |
| `RayCrossing/mesh/firstHit/double/host` | 52.4 ms | 48.1 ms | -8.3% | [-8.9%, -7.6%] | +0.0% | faster |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 53.4 ms | 47.9 ms | -10.4% | [-12.5%, -8.2%] | +0.0% | faster | hit/crossing 1.01x |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.89 ms | 7.91 ms | +0.3% | [-0.7%, +1.2%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.29 ms | 6.24 ms | -0.7% | [-1.5%, -0.0%] | +0.0% | ~ | hit/crossing 1.27x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 199 ms | 186 ms | -6.1% | [-6.4%, -5.8%] | +0.0% | faster |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 176 ms | 165 ms | -5.8% | [-6.3%, -5.4%] | +0.0% | faster | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 77.2 ms | 76.6 ms | -0.8% | [-1.4%, -0.2%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 63.5 ms | 63.5 ms | +0.1% | [-0.5%, +0.7%] | +0.0% | ~ | hit/crossing 1.21x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 11.1 ms | 9.74 ms | -11.9% | [-12.1%, -11.7%] | +0.0% | faster | marched/traced 5.28x (was 4.66x) |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 51.5 ms | 51.4 ms | -0.2% | [-0.3%, +0.0%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 7.94 ms | 6.44 ms | -18.8% | [-19.2%, -18.4%] | +0.0% | faster |  |
| `RayParticles/armadillo/step/float/host` | 2.00 ms | 1.76 ms | -12.1% | [-12.5%, -11.6%] | +0.0% | faster |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.76 ms | 6.78 ms | +0.4% | [-0.4%, +1.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 11.7 ms | 9.62 ms | -18.1% | [-18.2%, -17.9%] | +0.0% | faster | marched/traced 6.26x (was 5.12x) |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 60.1 ms | 60.3 ms | +0.3% | [-0.4%, +0.9%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 8.60 ms | 6.71 ms | -21.9% | [-22.2%, -21.6%] | +0.0% | faster |  |
| `RayParticles/armadillo/step/double/host` | 2.03 ms | 1.84 ms | -9.3% | [-9.8%, -8.9%] | +0.0% | faster |  |
| `RayParticles/box-shell-tape/step/double/host` | 8.84 ms | 6.94 ms | -21.6% | [-34.9%, -1.5%] | +0.0% | faster |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 235 ms | 211 ms | -10.3% | [-10.4%, -10.2%] | +0.0% | faster | marched/traced 1.55x (was 1.39x) |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 326 ms | 326 ms | +0.0% | [+0.0%, +0.1%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 234 ms | 210 ms | -10.2% | [-10.6%, -9.9%] | +0.0% | faster |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 250 ms | 221 ms | -11.6% | [-12.0%, -11.3%] | +0.0% | faster | marched/traced 1.65x (was 1.45x) |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 362 ms | 364 ms | +0.7% | [+0.4%, +0.9%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 248 ms | 220 ms | -11.2% | [-11.5%, -11.0%] | +0.0% | faster |  |
| `Regions/particles/region/float/host` | 7.23 ms | 7.22 ms | -0.2% | [-0.4%, -0.1%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.9 ms | 11.9 ms | +0.3% | [+0.1%, +0.4%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 272 ms | 272 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/host` | 12.4 ms | 12.4 ms | +0.4% | [-0.3%, +1.0%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 30.5 ms | 28.0 ms | -8.2% | [-8.7%, -7.7%] | +0.0% | faster |  |
| `Regions/assembly/firstHit/float/host` | 22.2 ms | 20.0 ms | -10.0% | [-10.3%, -9.8%] | +0.0% | faster | regions/hit 1.40x |
| `Regions/particles/region/double/host` | 7.74 ms | 7.75 ms | +0.1% | [+0.1%, +0.1%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.2 ms | 12.2 ms | +0.2% | [+0.0%, +0.4%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 280 ms | 279 ms | -0.5% | [-0.6%, -0.4%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 12.9 ms | 12.8 ms | -1.1% | [-1.9%, -0.2%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 32.5 ms | 29.9 ms | -8.1% | [-8.3%, -7.8%] | +0.0% | faster |  |
| `Regions/assembly/firstHit/double/host` | 23.8 ms | 21.0 ms | -12.0% | [-12.9%, -11.2%] | +0.0% | faster | regions/hit 1.43x (was 1.37x) |
| `Render/csg/frame/float/host` | 13.0 ms | 13.0 ms | -0.3% | [-0.6%, -0.1%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.0 ms | 12.9 ms | -1.0% | [-1.9%, -0.2%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 19.6 ms | 18.8 ms | -4.1% | [-4.7%, -3.5%] | +0.0% | faster |  |
| `Render/csg/frame/double/host` | 14.2 ms | 14.1 ms | -0.9% | [-2.0%, +0.2%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.9 ms | 14.2 ms | +2.3% | [+0.4%, +4.2%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 20.5 ms | 19.5 ms | -4.5% | [-4.9%, -4.1%] | +0.0% | faster |  |
| `RenderSection/assembly/frame-section/float/host` | 66.8 ms | 68.0 ms | +1.9% | [+1.8%, +2.0%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 69.1 ms | 70.4 ms | +1.9% | [+1.8%, +2.0%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 74.4 ms | 72.9 ms | -2.0% | [-2.2%, -1.9%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 294 ms | 291 ms | -1.0% | [-1.4%, -0.6%] | +0.0% | ~ | tape/fused 1.00x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 294 ms | 291 ms | -0.9% | [-1.2%, -0.6%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 84.6 ms | 83.5 ms | -1.3% | [-1.4%, -1.1%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 338 ms | 336 ms | -0.6% | [-1.3%, +0.1%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 342 ms | 339 ms | -0.9% | [-1.7%, -0.1%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 143 ms | 143 ms | -0.2% | [-0.3%, +0.0%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 89.6 ms | 89.5 ms | -0.0% | [-0.3%, +0.2%] | +0.0% | ~ | surface/leaf 1.60x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 130 ms | 130 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 72.6 ms | 72.8 ms | +0.2% | [-0.1%, +0.6%] | +0.0% | ~ | surface/leaf 1.79x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 61.1 ms | 59.2 ms | -3.1% | [-3.3%, -2.9%] | +0.0% | faster |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 34.1 ms | 31.7 ms | -6.9% | [-7.0%, -6.8%] | +0.0% | faster | surface/hit 1.87x (was 1.79x) |
| `SurfaceParts/boxes/closestSurface/double/host` | 145 ms | 144 ms | -0.3% | [-0.3%, -0.2%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 91.0 ms | 91.1 ms | +0.1% | [+0.1%, +0.2%] | +0.0% | ~ | surface/leaf 1.59x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 143 ms | 147 ms | +2.7% | [+0.1%, +5.3%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 79.9 ms | 80.5 ms | +0.8% | [+0.5%, +1.0%] | +0.0% | ~ | surface/leaf 1.82x |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 68.7 ms | 65.7 ms | -4.3% | [-4.5%, -4.1%] | +0.0% | faster |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 38.7 ms | 35.7 ms | -7.8% | [-8.1%, -7.5%] | +0.0% | faster | surface/hit 1.84x (was 1.77x) |
| `Weld/particles/region/float/host` | 7.79 ms | 7.76 ms | -0.3% | [-0.9%, +0.3%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.1 ms | 12.1 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 415 µs | 437 µs | +5.2% | [+3.7%, +6.9%] | +0.0% | minor |  |
| `Weld/blocks/closestSurface/float/host` | 945 µs | 915 µs | -3.2% | [-6.2%, +0.1%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.86 ms | 3.83 ms | -0.9% | [-1.8%, +0.1%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.26 ms | 8.29 ms | +0.5% | [-0.5%, +1.4%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.7 ms | 13.1 ms | -4.2% | [-5.2%, -3.2%] | +0.0% | faster |  |
| `Weld/blocks/region/double/host` | 422 µs | 422 µs | -0.1% | [-0.5%, +0.4%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 954 µs | 964 µs | +1.0% | [+0.6%, +1.5%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.08 ms | 4.06 ms | -0.5% | [-1.0%, -0.0%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/host` | 5.79 ms | 5.86 ms | +1.1% | [-0.2%, +2.4%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/host` | 2.08 ms | 2.06 ms | -1.1% | [-2.2%, +0.0%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/host` | 3.90 ms | 3.91 ms | +0.4% | [+0.1%, +0.8%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/host` | 1.30 ms | 1.29 ms | -0.8% | [-2.4%, +0.8%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/float/host` | 7.68 ms | 7.69 ms | +0.1% | [-1.0%, +1.2%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/host` | 5.98 ms | 5.97 ms | -0.2% | [-0.2%, -0.1%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/host` | 2.19 ms | 2.19 ms | +0.3% | [-0.6%, +1.1%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/host` | 4.05 ms | 4.09 ms | +0.8% | [+0.0%, +1.7%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/host` | 1.37 ms | 1.37 ms | -0.1% | [-0.7%, +0.6%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/double/host` | 8.87 ms | 8.92 ms | +0.6% | [-0.0%, +1.3%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 979.1 s → 987.0 s (+0.8%), the largest peak 1671 MB → 1668 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.8 s | 9.7 s | -0.6% | 641 MB | 641 MB | -0.0% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | -0.1% | 533 MB | 533 MB | -0.0% | ~ |
| `BVHUnion` | 19.4 s | 19.4 s | -0.2% | 975 MB | 975 MB | -0.0% | ~ |
| `BVHUnionMixed` | 7.9 s | 7.8 s | -0.9% | 596 MB | 596 MB | +0.0% | ~ |
| `ClosestPrimitive` | 38.8 s | 39.2 s | +1.1% | 1515 MB | 1516 MB | +0.1% | ~ |
| `ClosestSurface` | 31.9 s | 32.8 s | +2.6% | 1326 MB | 1326 MB | +0.0% | ~ |
| `ConnectedComponents` | 17.9 s | 18.0 s | +0.4% | 968 MB | 969 MB | +0.0% | ~ |
| `Domain` | 20.9 s | 21.0 s | +0.6% | 1109 MB | 1109 MB | -0.0% | ~ |
| `DomainObject` | 18.5 s | 18.8 s | +1.8% | 1003 MB | 1003 MB | -0.0% | ~ |
| `EBGrid` | 14.4 s | 14.7 s | +1.4% | 830 MB | 830 MB | +0.0% | ~ |
| `Fused` | 27.3 s | 27.6 s | +1.3% | 1340 MB | 1339 MB | -0.0% | ~ |
| `LaunchTuning` | 43.9 s | 43.9 s | +0.0% | 1331 MB | 1333 MB | +0.2% | ~ |
| `Mesh` | 15.6 s | 16.1 s | +3.3% | 834 MB | 834 MB | +0.1% | ~ |
| `MeshCSG` | 44.7 s | 45.3 s | +1.3% | 1392 MB | 1394 MB | +0.1% | ~ |
| `MeshClosestPoint` | 14.1 s | 14.3 s | +1.0% | 832 MB | 832 MB | +0.0% | ~ |
| `MeshIngest` | 7.0 s | 7.3 s | +3.9% | 586 MB | 587 MB | +0.1% | ~ |
| `MeshReconcile` | 7.0 s | 7.1 s | +1.6% | 589 MB | 589 MB | +0.0% | ~ |
| `MeshTape` | 47.3 s | 48.3 s | +2.1% | 1425 MB | 1427 MB | +0.2% | ~ |
| `PointCloud` | 7.6 s | 7.6 s | +0.6% | 586 MB | 586 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 3.8 s | 3.9 s | +0.9% | 496 MB | 496 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.4 s | +2.1% | 474 MB | 474 MB | +0.0% | ~ |
| `Profiles` | 4.8 s | 4.9 s | +1.7% | 525 MB | 525 MB | +0.0% | ~ |
| `QueryOrder` | 11.5 s | 11.8 s | +2.3% | 758 MB | 758 MB | +0.0% | ~ |
| `Ray` | 42.2 s | 42.3 s | +0.0% | 1366 MB | 1364 MB | -0.2% | ~ |
| `RayCSG` | 37.8 s | 38.0 s | +0.6% | 1272 MB | 1262 MB | -0.8% | ~ |
| `RayCrossing` | 53.1 s | 54.4 s | +2.4% | 1648 MB | 1649 MB | +0.1% | ~ |
| `RayParticles` | 56.4 s | 56.6 s | +0.4% | 1623 MB | 1622 MB | -0.0% | ~ |
| `RayShell` | 44.2 s | 44.5 s | +0.6% | 1318 MB | 1318 MB | -0.0% | ~ |
| `Regions` | 35.7 s | 35.3 s | -1.1% | 1285 MB | 1285 MB | +0.0% | ~ |
| `Render` | 42.4 s | 42.2 s | -0.5% | 1318 MB | 1318 MB | +0.0% | ~ |
| `RenderSection` | 35.2 s | 35.6 s | +1.2% | 1286 MB | 1285 MB | -0.0% | ~ |
| `ShapeFamilies` | 8.6 s | 8.7 s | +1.8% | 584 MB | 584 MB | +0.0% | ~ |
| `Shapes` | 8.6 s | 8.6 s | -0.2% | 585 MB | 585 MB | -0.0% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.0 s | +0.7% | 582 MB | 582 MB | -0.0% | ~ |
| `SphereCloudRays` | 33.0 s | 33.1 s | +0.4% | 1293 MB | 1293 MB | +0.0% | ~ |
| `SphereContacts` | 4.4 s | 4.4 s | +1.7% | 515 MB | 515 MB | +0.0% | ~ |
| `SurfaceParts` | 49.0 s | 49.0 s | +0.0% | 1671 MB | 1668 MB | -0.2% | ~ |
| `Tape` | 19.9 s | 20.2 s | +1.5% | 1070 MB | 1070 MB | -0.0% | ~ |
| `TapeBVHUnion` | 17.8 s | 18.0 s | +0.9% | 938 MB | 938 MB | +0.0% | ~ |
| `Weld` | 32.9 s | 32.8 s | -0.3% | 1288 MB | 1288 MB | -0.1% | ~ |
| `WeldedUnion` | 31.2 s | 31.3 s | +0.4% | 1286 MB | 1285 MB | -0.1% | ~ |
| **all, in both** | 979.1 s | 987.0 s | +0.8% | 1671 MB | 1668 MB | -0.2% | ~ |


Flagged after 2 rounds, and judged on 10 (2 cases): RayCSG/scene-fused/firstHit/float/host, Weld/blocks/region/float/host

These probes compiled to the same code on both sides and were not run (238 cases): BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereContacts (2), Tape (20), TapeBVHUnion (4)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 0ef15afb
base-fingerprint: 47b9796ba33a81a175b11b4043bf20074d7e126f
head: 48d8a3e9
head-fingerprint: 409c224f11af8ac50894aa074e281da3babf9b7c
cases: 246
rounds: 2
reps: 3
date: 2026-12-22
-->

## Device comparison (CUDA): green

**Accepted:** -

`48d8a3e9` against `0ef15afb` (0ef15afb), 2026-12-22.

**VERDICT: no regression (0 major, 0 minor across 246 cases)**

Performance comparison: 0 major, 0 minor, 75 faster, 0 differ, 0 lost, 246 cases

- base: 0ef15afb (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 48d8a3e9 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `BVH/mesh-boxes/ray-nearest-morton/float/hostdevice` | 1.60 ms | 1.48 ms | -7.5% | [-7.8%, -7.3%] | - | faster | device 12.1x faster than the host (was 22.8x) |
| `BVH/mesh-boxes/ray-nearest-random/float/hostdevice` | 3.40 ms | 3.29 ms | -3.3% | [-3.7%, -2.8%] | - | faster | device 8.2x faster than the host (was 18.9x) |
| `BVH/mesh-boxes/ray-any-morton/float/hostdevice` | 1.05 ms | 902 µs | -13.9% | [-15.3%, -12.5%] | - | faster | device 11.0x faster than the host (was 19.5x) |
| `BVH/mesh-boxes/ray-any-random/float/hostdevice` | 2.30 ms | 2.03 ms | -11.8% | [-12.7%, -10.8%] | - | faster | device 6.7x faster than the host (was 16.6x) |
| `BVH/mesh-boxes/point-nearest-morton/float/hostdevice` | 6.20 ms | 6.15 ms | -0.8% | [-1.8%, +0.2%] | - | ~ | device 7.3x faster than the host |
| `BVH/mesh-boxes/point-nearest-random/float/hostdevice` | 11.9 ms | 11.8 ms | -1.1% | [-1.8%, -0.5%] | - | ~ | device 5.4x faster than the host |
| `BVH/mesh-boxes/ray-nearest-morton/double/hostdevice` | 33.3 ms | 26.5 ms | -20.5% | [-20.6%, -20.4%] | - | faster | device 0.6x faster than the host (was 1.1x) |
| `BVH/mesh-boxes/ray-nearest-random/double/hostdevice` | 57.3 ms | 45.4 ms | -20.7% | [-20.7%, -20.7%] | - | faster | device 0.6x faster than the host (was 1.1x) |
| `BVH/mesh-boxes/ray-any-morton/double/hostdevice` | 20.7 ms | 16.2 ms | -21.5% | [-22.1%, -21.0%] | - | faster | device 0.6x faster than the host (was 1.0x) |
| `BVH/mesh-boxes/ray-any-random/double/hostdevice` | 47.8 ms | 38.0 ms | -20.5% | [-20.8%, -20.2%] | - | faster | device 0.4x faster than the host (was 0.8x) |
| `BVH/mesh-boxes/point-nearest-morton/double/hostdevice` | 61.5 ms | 61.3 ms | -0.3% | [-0.7%, +0.2%] | - | ~ | device 0.7x faster than the host |
| `BVH/mesh-boxes/point-nearest-random/double/hostdevice` | 109 ms | 111 ms | +1.4% | [-0.7%, +3.4%] | - | ~ | device 0.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 8.32 ms | 8.26 ms | -0.7% | [-2.0%, +0.5%] | +0.0% | ~ | device 10.7x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 8.29 ms | 8.24 ms | -0.6% | [-1.3%, +0.2%] | +0.0% | ~ | device 10.7x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 8.24 ms | 8.21 ms | -0.4% | [-2.5%, +1.8%] | +0.0% | ~ | device 10.9x faster than the host (was 11.9x); default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 8.31 ms | 8.24 ms | -0.8% | [-2.4%, +0.8%] | +0.0% | ~ | device 10.9x faster than the host; default/this 1.00x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 727 µs | 710 µs | -2.2% | [-2.7%, -1.8%] | +0.0% | ~ | device 3.6x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.81 ms | 1.84 ms | +1.7% | [+1.5%, +1.9%] | +0.0% | ~ | device 1.4x faster than the host (was 1.4x); default/this 0.39x (was 0.40x) |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.07 ms | 1.08 ms | +0.7% | [+0.2%, +1.2%] | +0.0% | ~ | device 2.4x faster than the host; default/this 0.66x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 846 µs | 857 µs | +1.3% | [+1.2%, +1.5%] | +0.0% | ~ | device 3.0x faster than the host; default/this 0.83x (was 0.86x) |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 728 µs | 729 µs | +0.1% | [-0.8%, +0.9%] | +0.0% | ~ | device 12.2x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 814 µs | 823 µs | +1.1% | [+0.8%, +1.5%] | +0.0% | ~ | device 10.8x faster than the host; default/this 0.89x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 727 µs | 729 µs | +0.3% | [-0.4%, +0.9%] | +0.0% | ~ | device 12.2x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 725 µs | 720 µs | -0.7% | [-2.0%, +0.7%] | +0.0% | ~ | device 12.2x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 160 ms | 161 ms | +0.7% | [-2.2%, +3.8%] | +0.0% | ~ | device 0.6x faster than the host (was 0.7x) |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 164 ms | 163 ms | -0.6% | [-2.0%, +0.9%] | +0.0% | ~ | device 0.5x faster than the host; default/this 0.99x |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 160 ms | 159 ms | -1.1% | [-2.1%, -0.1%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.02x |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 160 ms | 159 ms | -0.1% | [-2.7%, +2.5%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.01x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.41 ms | 1.41 ms | -0.3% | [-0.8%, +0.1%] | +0.0% | ~ | device 1.9x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 2.82 ms | 2.82 ms | -0.1% | [-0.1%, -0.0%] | +0.0% | ~ | device 1.0x faster than the host; default/this 0.50x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 2.00 ms | 1.99 ms | -0.2% | [-0.9%, +0.4%] | +0.0% | ~ | device 1.3x faster than the host; default/this 0.71x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.60 ms | 1.60 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.88x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.23 ms | 7.24 ms | +0.0% | [-0.8%, +0.8%] | +0.0% | ~ | device 1.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.29 ms | 7.29 ms | +0.0% | [-1.2%, +1.2%] | +0.0% | ~ | device 1.3x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.23 ms | 7.26 ms | +0.5% | [+0.1%, +0.9%] | +0.0% | ~ | device 1.2x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.28 ms | 7.27 ms | -0.2% | [-0.7%, +0.4%] | +0.0% | ~ | device 1.2x faster than the host; default/this 1.00x |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.03 ms | 2.04 ms | +0.5% | [-0.7%, +1.7%] | - | ~ | device 4.1x faster than the host (was 5.0x) |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.41 ms | 3.42 ms | +0.4% | [-1.1%, +1.9%] | - | ~ | device 3.1x faster than the host (was 4.0x) |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.37 ms | 6.06 ms | -5.0% | [-5.2%, -4.7%] | - | faster | device 3.9x faster than the host (was 4.4x) |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.0 ms | 63.8 ms | +1.2% | [+0.5%, +1.9%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 93.6 ms | 93.9 ms | +0.2% | [-1.6%, +2.1%] | - | ~ | device 2.5x faster than the host (was 2.3x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 234 ms | 236 ms | +1.2% | [+0.8%, +1.6%] | - | ~ | device 3.4x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 24.7 ms | 24.4 ms | -1.0% | [-1.8%, -0.3%] | - | ~ | device 2.0x faster than the host; tape/fused 2.61x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 27.0 ms | 26.7 ms | -0.8% | [-1.3%, -0.4%] | - | ~ | device 2.1x faster than the host (was 2.2x); tape/fused 3.51x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 65.8 ms | 65.2 ms | -0.8% | [-1.8%, +0.3%] | - | ~ | device 3.9x faster than the host; tape/fused 3.62x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 21.4 ms | 20.9 ms | -2.7% | [-4.2%, -1.2%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 39.0 ms | 38.1 ms | -2.4% | [-2.9%, -1.8%] | - | ~ | device 0.3x faster than the host (was 0.4x) |
| `MeshCSG/union-tape/frame/double/hostdevice` | 42.6 ms | 39.9 ms | -6.5% | [-7.3%, -5.7%] | - | faster | device 0.6x faster than the host (was 0.7x) |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 550 ms | 538 ms | -2.2% | [-4.9%, +0.7%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 846 ms | 842 ms | -0.5% | [-2.7%, +1.8%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 2.00 s | 1.98 s | -0.9% | [-2.2%, +0.4%] | - | ~ | device 0.5x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 202 ms | 197 ms | -2.3% | [-3.1%, -1.5%] | - | ~ | device 0.2x faster than the host; tape/fused 2.73x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 305 ms | 298 ms | -2.1% | [-5.7%, +1.7%] | - | ~ | device 0.2x faster than the host; tape/fused 2.82x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 557 ms | 522 ms | -6.1% | [-9.2%, -2.9%] | - | faster | device 0.6x faster than the host (was 0.5x); tape/fused 3.79x (was 3.59x) |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.31 ms | 1.27 ms | -3.0% | [-3.2%, -2.9%] | - | faster | device 8.7x faster than the host (was 15.8x) |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.31 ms | 1.26 ms | -3.9% | [-4.5%, -3.3%] | - | faster | device 8.8x faster than the host (was 15.7x) |
| `MeshTape/mesh/frame/float/hostdevice` | 2.14 ms | 2.11 ms | -1.4% | [-1.8%, -1.0%] | - | ~ | device 5.4x faster than the host (was 7.9x) |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.51 ms | 3.49 ms | -0.4% | [-0.7%, -0.2%] | - | ~ | device 5.6x faster than the host (was 10.2x); mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.77 ms | 2.38 ms | -14.1% | [-14.3%, -13.9%] | - | faster | device 5.0x faster than the host (was 7.7x); mesh/tape 0.53x (was 0.47x) |
| `MeshTape/tape/frame/float/hostdevice` | 4.57 ms | 4.08 ms | -10.8% | [-11.0%, -10.6%] | - | faster | device 3.7x faster than the host (was 4.8x); mesh/tape 0.52x (was 0.47x) |
| `MeshTape/view/firstHit/float/hostdevice` | 3.78 ms | 3.74 ms | -1.1% | [-1.1%, -1.0%] | - | ~ | device 5.3x faster than the host (was 9.7x); mesh/view 0.34x |
| `MeshTape/view/frame/float/hostdevice` | 5.84 ms | 5.33 ms | -8.6% | [-9.1%, -8.1%] | - | faster | device 3.1x faster than the host (was 4.1x); mesh/view 0.40x (was 0.37x) |
| `MeshTape/mesh/firstHit/double/hostdevice` | 30.2 ms | 27.9 ms | -7.7% | [-7.9%, -7.6%] | - | faster | device 0.4x faster than the host (was 0.7x) |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 30.2 ms | 28.0 ms | -7.5% | [-8.1%, -6.9%] | - | faster | device 0.4x faster than the host (was 0.7x) |
| `MeshTape/mesh/frame/double/hostdevice` | 26.1 ms | 24.4 ms | -6.5% | [-7.8%, -5.2%] | - | faster | device 0.5x faster than the host (was 0.7x) |
| `MeshTape/tape/firstHit/double/hostdevice` | 43.5 ms | 40.1 ms | -7.7% | [-7.8%, -7.7%] | - | faster | device 0.5x faster than the host (was 0.8x); mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 30.6 ms | 28.3 ms | -7.6% | [-8.4%, -6.7%] | - | faster | device 0.4x faster than the host (was 0.7x); mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 32.9 ms | 31.0 ms | -5.8% | [-6.0%, -5.6%] | - | faster | device 0.5x faster than the host (was 0.7x); mesh/tape 0.79x |
| `MeshTape/view/firstHit/double/hostdevice` | 43.3 ms | 40.1 ms | -7.3% | [-7.4%, -7.2%] | - | faster | device 0.5x faster than the host (was 0.9x); mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 36.3 ms | 33.8 ms | -6.8% | [-7.0%, -6.6%] | - | faster | device 0.5x faster than the host (was 0.7x); mesh/view 0.72x |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 698 µs | 662 µs | -5.2% | [-6.7%, -3.6%] | - | faster | device 12.2x faster than the host (was 17.4x); hand/api 0.92x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.32 ms | 1.26 ms | -4.1% | [-4.4%, -3.8%] | - | faster | device 8.7x faster than the host (was 15.1x); hand/api 0.94x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 656 µs | 607 µs | -7.4% | [-8.6%, -6.3%] | - | faster | device 12.1x faster than the host (was 17.9x) |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.23 ms | 1.19 ms | -3.7% | [-4.0%, -3.4%] | - | faster | device 8.3x faster than the host (was 15.7x) |
| `Ray/mesh/intersects-morton/float/hostdevice` | 629 µs | 577 µs | -8.2% | [-8.9%, -7.5%] | - | faster | device 10.4x faster than the host (was 16.0x) |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.16 ms | 1.08 ms | -6.3% | [-6.8%, -5.7%] | - | faster | device 7.6x faster than the host (was 14.9x) |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.20 ms | 1.16 ms | -3.0% | [-3.1%, -2.8%] | - | ~ | device 7.4x faster than the host (was 11.8x); triangles/polygons 0.57x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.48 ms | 2.45 ms | -1.2% | [-1.6%, -0.9%] | - | ~ | device 5.4x faster than the host (was 9.6x); triangles/polygons 0.51x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.07 ms | 1.04 ms | -3.0% | [-3.7%, -2.3%] | - | faster | device 7.6x faster than the host (was 11.7x) |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.18 ms | 2.15 ms | -1.1% | [-1.2%, -1.0%] | - | ~ | device 5.7x faster than the host (was 9.8x) |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 615 µs | 631 µs | +2.6% | [-0.1%, +5.4%] | - | ~ | device 2.3x faster than the host (was 2.4x); tape/fused 1.12x (was 1.18x) |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 695 µs | 697 µs | +0.2% | [-8.8%, +10.2%] | - | ~ | device 2.6x faster than the host; tape/fused 1.26x |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 724 µs | 709 µs | -2.1% | [-2.7%, -1.4%] | - | ~ | device 3.5x faster than the host |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 867 µs | 878 µs | +1.3% | [+1.1%, +1.4%] | - | ~ | device 3.4x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 18.8 ms | 17.3 ms | -7.7% | [-8.5%, -7.0%] | - | faster | device 0.5x faster than the host (was 0.7x); hand/api 0.97x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 30.3 ms | 28.0 ms | -7.6% | [-8.5%, -6.7%] | - | faster | device 0.4x faster than the host (was 0.7x); hand/api 0.97x |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 18.0 ms | 16.8 ms | -6.8% | [-7.1%, -6.5%] | - | faster | device 0.5x faster than the host (was 0.6x) |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 29.2 ms | 27.2 ms | -6.8% | [-7.2%, -6.4%] | - | faster | device 0.4x faster than the host (was 0.7x) |
| `Ray/mesh/intersects-morton/double/hostdevice` | 15.8 ms | 14.6 ms | -7.8% | [-8.7%, -7.0%] | - | faster | device 0.4x faster than the host (was 0.6x) |
| `Ray/mesh/intersects-random/double/hostdevice` | 26.0 ms | 24.0 ms | -7.6% | [-7.9%, -7.3%] | - | faster | device 0.4x faster than the host (was 0.7x) |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 17.2 ms | 15.2 ms | -11.8% | [-12.2%, -11.4%] | - | faster | device 0.6x faster than the host (was 0.8x); triangles/polygons 1.14x (was 1.09x) |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 25.5 ms | 22.4 ms | -11.9% | [-12.2%, -11.7%] | - | faster | device 0.7x faster than the host (was 1.0x); triangles/polygons 1.25x (was 1.19x) |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 15.0 ms | 13.2 ms | -12.2% | [-12.8%, -11.7%] | - | faster | device 0.6x faster than the host (was 0.9x) |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 23.0 ms | 20.1 ms | -12.5% | [-12.5%, -12.4%] | - | faster | device 0.6x faster than the host (was 1.0x) |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.25 ms | 1.25 ms | +0.4% | [-0.1%, +1.0%] | - | ~ | device 1.3x faster than the host; tape/fused 1.12x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.37 ms | 2.37 ms | -0.1% | [-0.4%, +0.3%] | - | ~ | device 0.8x faster than the host; tape/fused 1.06x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.41 ms | +0.1% | [-0.2%, +0.3%] | - | ~ | device 1.9x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.50 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 1.2x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.54 ms | 2.54 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 2.9x faster than the host; marched/traced 3.55x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.99 ms | 2.99 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 2.6x faster than the host; marched/traced 4.62x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 8.98 ms | 9.03 ms | +0.5% | [+0.1%, +0.8%] | - | ~ | device 4.1x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.8 ms | 13.8 ms | +0.2% | [+0.1%, +0.4%] | - | ~ | device 3.1x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.42 ms | 2.44 ms | +0.9% | [+0.3%, +1.4%] | - | ~ | device 2.6x faster than the host (was 3.5x); marched/traced 12.23x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 6.10 ms | 6.01 ms | -1.5% | [-1.6%, -1.4%] | - | ~ | device 1.3x faster than the host (was 2.5x); marched/traced 9.39x |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 29.6 ms | 29.8 ms | +0.9% | [+0.5%, +1.2%] | - | ~ | device 2.3x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 56.0 ms | 56.4 ms | +0.9% | [+0.6%, +1.1%] | - | ~ | device 2.0x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.85 ms | 5.81 ms | -0.8% | [-1.2%, -0.4%] | - | ~ | device 1.6x faster than the host (was 2.7x) |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 9.81 ms | 9.78 ms | -0.3% | [-0.6%, -0.1%] | - | ~ | device 1.3x faster than the host (was 2.8x) |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 6.17 ms | 6.19 ms | +0.2% | [-0.3%, +0.8%] | - | ~ | device 1.1x faster than the host (was 1.3x); marched/traced 26.28x |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.6 ms | 10.6 ms | +0.7% | [+0.2%, +1.2%] | - | ~ | device 0.7x faster than the host (was 0.8x); marched/traced 23.76x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 162 ms | 163 ms | +0.3% | [-2.5%, +3.2%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 252 ms | 253 ms | +0.1% | [-1.7%, +1.9%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.98 ms | 4.78 ms | -4.1% | [-4.2%, -3.9%] | - | faster | device 1.4x faster than the host (was 1.7x); marched/traced 23.34x (was 22.50x) |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.6 ms | 12.3 ms | -2.1% | [-2.3%, -1.9%] | - | ~ | device 0.7x faster than the host (was 1.2x); marched/traced 17.63x |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 112 ms | 112 ms | -0.5% | [-2.3%, +1.3%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 218 ms | 218 ms | -0.2% | [-2.8%, +2.4%] | - | ~ | device 0.5x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 19.3 ms | 16.8 ms | -12.8% | [-13.5%, -12.1%] | - | faster | device 0.6x faster than the host (was 0.8x) |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 27.0 ms | 23.5 ms | -13.0% | [-13.3%, -12.7%] | - | faster | device 0.6x faster than the host (was 1.0x) |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 703 µs | 661 µs | -5.9% | [-6.7%, -5.0%] | - | faster | device 12.5x faster than the host (was 17.7x) |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.31 ms | 1.26 ms | -4.0% | [-4.7%, -3.4%] | - | faster | device 8.9x faster than the host (was 15.7x) |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 701 µs | 658 µs | -6.1% | [-6.5%, -5.7%] | - | faster | device 12.4x faster than the host (was 17.7x); hit/crossing 1.01x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.31 ms | 1.27 ms | -3.3% | [-3.7%, -2.8%] | - | faster | device 8.8x faster than the host (was 15.8x); hit/crossing 0.99x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 735 µs | 737 µs | +0.2% | [+0.1%, +0.3%] | - | ~ | device 3.5x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 886 µs | 883 µs | -0.3% | [-1.2%, +0.6%] | - | ~ | device 3.4x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 629 µs | 600 µs | -4.6% | [-5.1%, -4.2%] | - | faster | device 3.3x faster than the host (was 3.1x); hit/crossing 1.23x (was 1.17x) |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 649 µs | 621 µs | -4.4% | [-4.6%, -4.1%] | - | faster | device 3.8x faster than the host (was 3.6x); hit/crossing 1.42x (was 1.36x) |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.77 ms | 4.69 ms | -1.7% | [-1.8%, -1.5%] | - | ~ | device 6.9x faster than the host (was 10.1x) |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.3 ms | 10.2 ms | -1.1% | [-1.2%, -1.1%] | - | ~ | device 4.0x faster than the host (was 6.9x) |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.20 ms | 4.11 ms | -2.2% | [-2.2%, -2.1%] | - | ~ | device 6.9x faster than the host (was 10.0x); hit/crossing 1.14x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 9.09 ms | 8.95 ms | -1.4% | [-1.6%, -1.3%] | - | ~ | device 4.1x faster than the host (was 6.8x); hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 57.2 ms | 57.6 ms | +0.7% | [-0.3%, +1.6%] | - | ~ | device 3.0x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 82.7 ms | 83.5 ms | +1.0% | [+0.3%, +1.8%] | - | ~ | device 2.2x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 47.3 ms | 47.5 ms | +0.3% | [-1.2%, +1.7%] | - | ~ | device 3.0x faster than the host; hit/crossing 1.21x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 62.6 ms | 62.7 ms | +0.1% | [-0.2%, +0.5%] | - | ~ | device 2.5x faster than the host; hit/crossing 1.33x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 18.6 ms | 17.2 ms | -7.6% | [-8.2%, -7.0%] | - | faster | device 0.5x faster than the host (was 0.7x) |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 30.1 ms | 27.9 ms | -7.3% | [-7.6%, -6.9%] | - | faster | device 0.4x faster than the host (was 0.7x) |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 18.7 ms | 17.4 ms | -7.2% | [-7.8%, -6.5%] | - | faster | device 0.5x faster than the host (was 0.7x); hit/crossing 0.99x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 30.2 ms | 28.1 ms | -7.0% | [-7.6%, -6.5%] | - | faster | device 0.4x faster than the host (was 0.7x); hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.40 ms | -0.7% | [-0.8%, -0.5%] | - | ~ | device 1.9x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.53 ms | 2.50 ms | -0.8% | [-1.3%, -0.3%] | - | ~ | device 1.3x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.11 ms | 1.10 ms | -0.5% | [-1.1%, +0.1%] | - | ~ | device 1.8x faster than the host; hit/crossing 1.27x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.16 ms | 1.16 ms | -0.6% | [-1.0%, -0.1%] | - | ~ | device 2.1x faster than the host; hit/crossing 2.16x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 68.6 ms | 63.9 ms | -6.8% | [-7.0%, -6.6%] | - | faster | device 0.5x faster than the host (was 0.7x) |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 129 ms | 121 ms | -6.1% | [-6.7%, -5.5%] | - | faster | device 0.4x faster than the host (was 0.6x) |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 62.0 ms | 58.0 ms | -6.6% | [-6.8%, -6.3%] | - | faster | device 0.5x faster than the host (was 0.7x); hit/crossing 1.10x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 119 ms | 110 ms | -7.8% | [-8.9%, -6.8%] | - | faster | device 0.4x faster than the host (was 0.5x); hit/crossing 1.10x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 472 ms | 486 ms | +2.8% | [-0.5%, +5.2%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 712 ms | 709 ms | -0.5% | [-0.9%, +0.0%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 394 ms | 385 ms | -2.2% | [-3.8%, -0.5%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.26x (was 1.20x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 528 ms | 533 ms | +0.8% | [-0.2%, +1.8%] | - | ~ | device 0.3x faster than the host; hit/crossing 1.33x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.57 ms | 3.55 ms | -0.6% | [-3.4%, +2.2%] | - | ~ | device 0.9x faster than the host (was 1.2x); marched/traced 3.40x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.79 ms | 4.74 ms | -0.9% | [-1.8%, +0.0%] | - | ~ | device 0.7x faster than the host (was 0.9x); marched/traced 5.62x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.1 ms | 12.1 ms | -0.6% | [-0.9%, -0.2%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.7 ms | 26.6 ms | -0.4% | [-0.9%, +0.2%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.27 ms | 1.26 ms | -0.7% | [-1.3%, -0.0%] | - | ~ | device 1.7x faster than the host (was 2.4x) |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.84 ms | 1.84 ms | -0.3% | [-1.1%, +0.5%] | - | ~ | device 1.2x faster than the host (was 1.7x) |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 98.6 µs | 93.9 µs | -4.7% | [-6.0%, -3.5%] | - | faster | device 7.9x faster than the host (was 14.7x) |
| `RayParticles/armadillo/step-random/float/hostdevice` | 154 µs | 146 µs | -4.8% | [-6.1%, -3.5%] | - | faster | device 6.1x faster than the host (was 10.8x) |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 817 µs | 820 µs | +0.3% | [-0.1%, +0.7%] | - | ~ | device 2.9x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 957 µs | 962 µs | +0.6% | [+0.3%, +0.8%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 35.7 ms | 34.3 ms | -3.9% | [-14.2%, +7.5%] | - | ~ | device 0.1x faster than the host (was 0.1x); marched/traced 3.55x (was 3.42x) |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 37.0 ms | 36.4 ms | -1.7% | [-2.2%, -1.2%] | - | ~ | device 0.1x faster than the host (was 0.1x); marched/traced 6.31x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 122 ms | 122 ms | -0.3% | [-2.6%, +2.0%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 230 ms | 230 ms | -0.0% | [-1.8%, +1.8%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 16.3 ms | 16.0 ms | -2.3% | [-3.6%, -0.9%] | - | ~ | device 0.1x faster than the host (was 0.2x) |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 22.0 ms | 21.3 ms | -3.1% | [-4.4%, -1.7%] | - | faster | device 0.1x faster than the host (was 0.2x) |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.13 ms | 1.06 ms | -6.7% | [-9.4%, -3.8%] | - | faster | device 0.7x faster than the host (was 1.4x) |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.52 ms | 2.21 ms | -12.0% | [-12.3%, -11.8%] | - | faster | device 0.4x faster than the host (was 0.7x) |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 5.99 ms | 6.00 ms | +0.2% | [-0.8%, +1.2%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.71 ms | 6.70 ms | -0.2% | [-0.6%, +0.1%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 23.1 ms | 23.0 ms | -0.3% | [-1.3%, +0.6%] | - | ~ | device 2.0x faster than the host (was 2.2x); marched/traced 2.74x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.4 ms | 28.3 ms | -0.4% | [-1.6%, +0.7%] | - | ~ | device 1.8x faster than the host (was 1.9x); marched/traced 3.72x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 62.9 ms | 63.0 ms | +0.1% | [-0.4%, +0.7%] | - | ~ | device 3.5x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 107 ms | 105 ms | -1.4% | [-3.1%, +0.2%] | - | ~ | device 2.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 13.8 ms | 13.8 ms | +0.4% | [+0.2%, +0.6%] | - | ~ | device 3.3x faster than the host (was 3.6x) |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.4 ms | 17.4 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 2.8x faster than the host (was 3.1x) |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 307 ms | 303 ms | -1.4% | [-3.1%, +0.2%] | - | ~ | device 0.2x faster than the host (was 0.2x); marched/traced 1.85x |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 349 ms | 354 ms | +1.4% | [+0.1%, +2.7%] | - | ~ | device 0.1x faster than the host (was 0.2x); marched/traced 2.83x |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 558 ms | 561 ms | +0.6% | [-2.4%, +3.6%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 985 ms | 1.00 s | +1.7% | [-0.3%, +3.7%] | - | ~ | device 0.2x faster than the host (was 0.3x) |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 192 ms | 182 ms | -5.0% | [-6.1%, -3.9%] | - | faster | device 0.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 241 ms | 240 ms | -0.2% | [-1.0%, +0.5%] | - | ~ | device 0.2x faster than the host (was 0.2x) |
| `Regions/particles/region/float/hostdevice` | 2.75 ms | 2.75 ms | -0.3% | [-0.5%, -0.0%] | - | ~ | device 2.7x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.66 ms | 3.66 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 3.5x faster than the host |
| `Regions/particles/regionByRegion/float/hostdevice` | 94.9 ms | 94.4 ms | -0.5% | [-1.2%, +0.1%] | - | ~ | device 3.1x faster than the host; one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/hostdevice` | 3.74 ms | 3.74 ms | +0.1% | [-0.3%, +0.6%] | - | ~ | device 3.6x faster than the host |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 7.52 ms | 7.55 ms | +0.4% | [+0.2%, +0.5%] | - | ~ | device 2.0x faster than the host (was 3.4x) |
| `Regions/assembly/firstHit/float/hostdevice` | 5.99 ms | 5.99 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.3x faster than the host (was 2.9x); regions/hit 1.26x |
| `Regions/particles/region/double/hostdevice` | 3.70 ms | 3.69 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 2.0x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.63 ms | 5.65 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 2.3x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 127 ms | 127 ms | -0.4% | [-1.0%, +0.1%] | - | ~ | device 2.3x faster than the host; one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/hostdevice` | 5.85 ms | 5.85 ms | +0.1% | [-0.2%, +0.3%] | - | ~ | device 2.3x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 15.9 ms | 14.9 ms | -6.2% | [-6.4%, -6.0%] | - | faster | device 1.0x faster than the host (was 1.6x) |
| `Regions/assembly/firstHit/double/hostdevice` | 13.1 ms | 12.1 ms | -8.0% | [-8.4%, -7.6%] | - | faster | device 0.7x faster than the host (was 1.3x); regions/hit 1.23x |
| `Render/csg/frame/float/hostdevice` | 2.60 ms | 2.59 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 2.7x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.59 ms | 2.58 ms | -0.3% | [-0.7%, +0.0%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.15 ms | 2.10 ms | -2.5% | [-3.3%, -1.7%] | - | ~ | device 5.5x faster than the host (was 7.7x) |
| `Render/csg/frame/double/hostdevice` | 5.73 ms | 5.74 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.73 ms | 5.72 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 25.9 ms | 24.5 ms | -5.5% | [-5.9%, -5.1%] | - | faster | device 0.5x faster than the host (was 0.7x) |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.2 ms | 16.2 ms | -0.1% | [-0.3%, +0.2%] | - | ~ | device 2.2x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.5 ms | 34.4 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 1.1x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 3.00 ms | 2.94 ms | -2.1% | [-2.3%, -1.8%] | +0.0% | ~ | device 4.3x faster than the host (was 7.2x) |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.76 ms | 4.75 ms | -0.4% | [-1.2%, +0.5%] | +0.0% | ~ | device 3.1x faster than the host (was 5.1x) |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.8 ms | 16.6 ms | -0.9% | [-0.9%, -0.9%] | +0.0% | ~ | device 3.4x faster than the host (was 5.1x); tape/fused 1.38x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.0 ms | 24.0 ms | -0.2% | [-0.3%, -0.2%] | +0.0% | ~ | device 2.8x faster than the host (was 3.8x); tape/fused 1.27x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 23.1 ms | 22.9 ms | -0.8% | [-0.8%, -0.7%] | +0.0% | ~ | device 2.9x faster than the host (was 4.5x) |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.7 ms | 30.4 ms | -0.8% | [-0.8%, -0.7%] | +0.0% | ~ | device 2.3x faster than the host (was 3.0x) |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 44.0 ms | 41.3 ms | -6.0% | [-6.4%, -5.7%] | +0.0% | faster | device 0.3x faster than the host (was 0.5x) |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 45.5 ms | 42.9 ms | -5.9% | [-6.7%, -5.1%] | +0.0% | faster | device 0.4x faster than the host (was 0.6x) |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 121 ms | 116 ms | -3.9% | [-4.1%, -3.6%] | +0.0% | faster | device 0.5x faster than the host (was 0.7x); tape/fused 1.03x (was 1.10x) |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 126 ms | 120 ms | -4.9% | [-7.8%, -2.0%] | +0.0% | faster | device 0.6x faster than the host (was 0.8x); tape/fused 1.07x |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 133 ms | 120 ms | -9.7% | [-11.1%, -8.3%] | +0.0% | faster | device 0.5x faster than the host (was 0.7x) |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 134 ms | 128 ms | -4.4% | [-6.5%, -2.3%] | +0.0% | faster | device 0.6x faster than the host (was 0.7x) |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 9.30 ms | 9.30 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 11.3x faster than the host |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.90 ms | 5.89 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 11.1x faster than the host (was 10.0x); surface/leaf 1.58x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 97.2 ms | 97.6 ms | +0.5% | [-0.1%, +1.1%] | - | ~ | device 3.6x faster than the host (was 3.9x) |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 63.6 ms | 63.4 ms | -0.3% | [-0.4%, -0.1%] | - | ~ | device 3.2x faster than the host; surface/leaf 1.54x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 29.4 ms | 29.4 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 4.0x faster than the host (was 5.5x) |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 10.0 ms | 9.90 ms | -1.4% | [-1.6%, -1.2%] | - | ~ | device 4.2x faster than the host (was 6.9x); surface/hit 2.97x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.1 ms | 59.0 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 2.3x faster than the host (was 2.2x) |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 38.9 ms | 38.9 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 1.6x faster than the host; surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 784 ms | 786 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 529 ms | 528 ms | -0.2% | [-1.4%, +1.0%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.49x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 316 ms | 310 ms | -1.8% | [-4.8%, +1.3%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 127 ms | 120 ms | -5.0% | [-5.5%, -4.5%] | - | faster | device 0.4x faster than the host (was 0.6x); surface/hit 2.58x (was 2.49x) |
| `Weld/particles/region/float/hostdevice` | 3.58 ms | 3.59 ms | +0.3% | [-0.3%, +0.9%] | - | ~ | device 2.2x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 4.46 ms | 4.44 ms | -0.6% | [-1.5%, +0.3%] | - | ~ | device 3.0x faster than the host |
| `Weld/blocks/region/float/hostdevice` | 210 µs | 210 µs | +0.2% | [-0.2%, +0.5%] | - | ~ | device 1.9x faster than the host (was 1.9x) |
| `Weld/blocks/closestSurface/float/hostdevice` | 859 µs | 858 µs | -0.1% | [-0.3%, +0.1%] | - | ~ | device 1.0x faster than the host |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.23 ms | 2.19 ms | -2.0% | [-2.1%, -2.0%] | - | ~ | device 1.8x faster than the host |
| `Weld/particles/region/double/hostdevice` | 4.90 ms | 4.93 ms | +0.6% | [-0.0%, +1.2%] | - | ~ | device 1.7x faster than the host |
| `Weld/particles/regionDistances/double/hostdevice` | 7.28 ms | 7.16 ms | -1.6% | [-2.9%, -0.3%] | - | ~ | device 1.9x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 264 µs | 264 µs | +0.3% | [+0.0%, +0.5%] | - | ~ | device 1.4x faster than the host (was 1.5x) |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.21 ms | 1.21 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 0.7x faster than the host (was 0.7x) |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.52 ms | 3.51 ms | -0.5% | [-0.7%, -0.2%] | - | ~ | device 1.2x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/hostdevice` | 987 µs | 985 µs | -0.3% | [-0.5%, -0.1%] | - | ~ | device 7.3x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/hostdevice` | 518 µs | 518 µs | +0.0% | [-0.2%, +0.3%] | - | ~ | device 5.2x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/hostdevice` | 621 µs | 619 µs | -0.3% | [-0.9%, +0.3%] | - | ~ | device 6.2x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/hostdevice` | 259 µs | 259 µs | +0.1% | [-0.2%, +0.4%] | - | ~ | device 6.0x faster than the host |
| `WeldedUnion/blocks-bvh/firstHit/float/hostdevice` | 23.8 ms | 24.1 ms | +1.2% | [+0.3%, +2.1%] | - | ~ | device 0.5x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/hostdevice` | 3.61 ms | 3.60 ms | -0.3% | [-0.6%, -0.1%] | - | ~ | device 1.9x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/hostdevice` | 1.61 ms | 1.61 ms | -0.3% | [-0.6%, -0.1%] | - | ~ | device 1.7x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/hostdevice` | 2.17 ms | 2.18 ms | +0.3% | [+0.0%, +0.7%] | - | ~ | device 1.8x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/hostdevice` | 3.72 ms | 3.73 ms | +0.3% | [+0.1%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `WeldedUnion/blocks-bvh/firstHit/double/hostdevice` | 73.6 ms | 70.8 ms | -3.8% | [-4.3%, -3.4%] | - | faster | device 0.2x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 7499.6 s → 7493.5 s (-0.1%), the largest peak 7126 MB → 7150 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.0 s | 14.1 s | +0.7% | 660 MB | 661 MB | +0.1% | ~ |
| `BVHRefit` | 7.5 s | 7.5 s | +0.3% | 568 MB | 568 MB | +0.0% | ~ |
| `BVHUnion` | 25.9 s | 26.4 s | +2.0% | 1084 MB | 1084 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.7 s | 11.7 s | +0.5% | 679 MB | 679 MB | +0.0% | ~ |
| `ClosestPrimitive` | 181.2 s | 178.3 s | -1.6% | 1642 MB | 1642 MB | +0.0% | ~ |
| `ClosestSurface` | 202.5 s | 202.8 s | +0.1% | 1758 MB | 1758 MB | -0.0% | ~ |
| `ConnectedComponents` | 24.2 s | 24.6 s | +1.5% | 1106 MB | 1106 MB | -0.0% | ~ |
| `Domain` | 68.7 s | 68.8 s | +0.1% | 1155 MB | 1155 MB | +0.0% | ~ |
| `DomainObject` | 66.9 s | 67.0 s | +0.2% | 1115 MB | 1115 MB | +0.0% | ~ |
| `EBGrid` | 20.6 s | 21.0 s | +1.6% | 808 MB | 808 MB | -0.0% | ~ |
| `Fused` | 62.7 s | 62.2 s | -0.9% | 1335 MB | 1335 MB | +0.0% | ~ |
| `LaunchTuning` | 604.2 s | 608.5 s | +0.7% | 4140 MB | 4158 MB | +0.4% | ~ |
| `Mesh` | 22.3 s | 22.9 s | +2.3% | 865 MB | 865 MB | +0.0% | ~ |
| `MeshCSG` | 459.1 s | 463.2 s | +0.9% | 6399 MB | 6423 MB | +0.4% | ~ |
| `MeshClosestPoint` | 19.5 s | 20.1 s | +3.1% | 818 MB | 818 MB | +0.0% | ~ |
| `MeshIngest` | 11.1 s | 11.6 s | +4.7% | 593 MB | 593 MB | +0.0% | ~ |
| `MeshReconcile` | 11.3 s | 10.9 s | -3.7% | 570 MB | 570 MB | +0.0% | ~ |
| `MeshTape` | 922.7 s | 923.6 s | +0.1% | 7126 MB | 7150 MB | +0.3% | ~ |
| `PointCloud` | 13.6 s | 13.4 s | -1.2% | 622 MB | 622 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 8.0 s | 8.1 s | +1.7% | 569 MB | 569 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 7.4 s | 7.5 s | +1.4% | 569 MB | 569 MB | +0.0% | ~ |
| `Profiles` | 11.7 s | 11.9 s | +1.7% | 569 MB | 569 MB | +0.0% | ~ |
| `QueryOrder` | 16.8 s | 16.9 s | +0.5% | 750 MB | 749 MB | -0.0% | ~ |
| `Ray` | 213.7 s | 213.5 s | -0.1% | 4047 MB | 4061 MB | +0.4% | ~ |
| `RayCSG` | 242.8 s | 246.7 s | +1.6% | 4336 MB | 4342 MB | +0.1% | ~ |
| `RayCrossing` | 506.1 s | 505.9 s | -0.0% | 4408 MB | 4438 MB | +0.7% | ~ |
| `RayParticles` | 860.0 s | 836.0 s | -2.8% | 6072 MB | 6023 MB | -0.8% | ~ |
| `RayShell` | 486.7 s | 488.4 s | +0.4% | 5819 MB | 5853 MB | +0.6% | ~ |
| `Regions` | 423.2 s | 423.6 s | +0.1% | 4598 MB | 4603 MB | +0.1% | ~ |
| `Render` | 293.9 s | 299.4 s | +1.9% | 5981 MB | 6012 MB | +0.5% | ~ |
| `RenderSection` | 345.2 s | 340.1 s | -1.5% | 6651 MB | 6692 MB | +0.6% | ~ |
| `ShapeFamilies` | 23.5 s | 22.7 s | -3.4% | 630 MB | 630 MB | +0.0% | ~ |
| `Shapes` | 23.0 s | 22.5 s | -2.1% | 643 MB | 643 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.4 s | 9.2 s | -2.6% | 569 MB | 569 MB | +0.0% | ~ |
| `SphereCloudRays` | 192.1 s | 196.1 s | +2.1% | 4133 MB | 4213 MB | +1.9% | ~ |
| `SphereContacts` | 8.2 s | 8.3 s | +1.2% | 568 MB | 568 MB | +0.0% | ~ |
| `SurfaceParts` | 467.1 s | 462.5 s | -1.0% | 4800 MB | 4818 MB | +0.4% | ~ |
| `Tape` | 71.5 s | 72.6 s | +1.5% | 1148 MB | 1148 MB | +0.0% | ~ |
| `TapeBVHUnion` | 51.7 s | 52.2 s | +1.0% | 1088 MB | 1088 MB | +0.0% | ~ |
| `Weld` | 281.2 s | 281.3 s | +0.0% | 4670 MB | 4687 MB | +0.4% | ~ |
| `WeldedUnion` | 206.6 s | 209.5 s | +1.4% | 4114 MB | 4129 MB | +0.4% | ~ |
| **all, in both** | 7499.6 s | 7493.5 s | -0.1% | 7126 MB | 7150 MB | +0.3% | ~ |

Device kernels: 274 in both, 49 changed (19 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `BVH` | `void parallelForKernel<128u, 384u, Apply<RayAny<double>, Vec3T<double> const, double> >(Ap…` | 80 → 86 | 256 → 256 | 0/0 → 0/0 | **registers** |
| `BVH` | `void parallelForKernel<128u, 384u, Apply<RayNearest<double>, Vec3T<double> const, double> …` | 80 → 86 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float, TriMeshSDF<float, 4ul, 4…` | 168 → 168 | 14576 → 14576 | 1448/1212 → 1452/1212 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<float, TriMeshSDF<float, 4ul, 4ul> …` | 61 → 60 | 272 → 272 | 0/0 → 0/0 | **registers** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, TriMeshSDF<float, 4ul, 4ul> >, Ve…` | 61 → 60 | 272 → 272 | 0/0 → 0/0 | **registers** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float, TriMeshSDF<float, 4ul, 4…` | 168 → 168 | 14576 → 14576 | 1448/1212 → 1452/1212 | **spills** |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, MeshSDF<double, 4ul> >, Vec3T<do…` | 91 → 93 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, TriMeshSDF<float, 4ul, 4ul> >, Ve…` | 61 → 60 | 272 → 272 | 0/0 → 0/0 | **registers** |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<HandRolled<float>, Vec3T<float> const, float> >(A…` | 56 → 54 | 272 → 272 | 0/0 → 0/0 | **registers** |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<Intersects<double, MeshSDF<double, 4ul> >, Vec3T<…` | 90 → 92 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<Intersects<double, TriMeshSDF<double, 4ul, 4ul> >…` | 90 → 91 | 288 → 288 | 0/0 → 0/0 | **registers** |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<Intersects<float, TriMeshSDF<float, 4ul, 4ul> >, …` | 58 → 56 | 272 → 272 | 0/0 → 0/0 | **registers** |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<float, TriMeshSDF<float, 4ul, 4ul> …` | 61 → 60 | 272 → 272 | 0/0 → 0/0 | **registers** |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, TriMeshSDF<float, 4ul, 4ul> >, Ve…` | 61 → 60 | 272 → 272 | 0/0 → 0/0 | **registers** |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<float, Fused::Node<Fused::ShiftOp<float, …` | 162 → 168 | 2184 → 2184 | 0/0 → 0/0 | **registers** |
| `RayShell` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Fused::Node<Fused::CombineOp<fal…` | 168 → 168 | 4360 → 4360 | 216/316 → 216/320 | **spills** |
| `SphereCloudRays` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Fused::Node<Fused::CombineOp<fal…` | 126 → 124 | 2896 → 2896 | 0/0 → 0/0 | **registers** |
| `SphereCloudRays` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, SphereCloudBVH<double, 4ul, 4ul>…` | 98 → 100 | 832 → 832 | 0/0 → 0/0 | **registers** |
| `SphereCloudRays` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Fused::Node<Fused::CombineOp<fals…` | 86 → 85 | 2312 → 2312 | 0/0 → 0/0 | **registers** |
| `LaunchTuning` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17712 → 17696 | 206/244 → 206/244 | ~ |
| `LaunchTuning` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 12560 → 12592 | 130/148 → 130/148 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17808 → 17792 | 210/244 → 210/244 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12656 → 12640 | 130/148 → 130/148 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17808 → 17792 | 210/244 → 210/244 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12656 → 12640 | 130/148 → 130/148 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double, TriMeshSDF<…` | 168 → 168 | 21552 → 21488 | 3004/2620 → 3004/2620 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float, TriMeshSDF<fl…` | 168 → 168 | 15728 → 15728 | 3492/2444 → 3384/2376 | ~ |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17712 → 17696 | 206/244 → 206/244 | ~ |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 12560 → 12592 | 130/148 → 130/148 | ~ |
| `RayCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 12480 → 12464 | 148/148 → 148/148 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, Tape<double, TriMeshSDF<dou…` | 168 → 168 | 16928 → 16944 | 48/36 → 48/36 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<float, Tape<float, TriMeshSDF<float…` | 168 → 168 | 12128 → 12176 | 40/28 → 40/28 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<float, Tape<float> >, Vec3T<float> …` | 168 → 168 | 12080 → 12064 | 40/28 → 40/28 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17808 → 17792 | 210/244 → 210/244 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17712 → 17696 | 206/244 → 206/244 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12672 → 12656 | 130/148 → 130/148 | ~ |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<double, Fused::Node<Fused::ShiftOp<double…` | 168 → 168 | 3088 → 3096 | 8/8 → 8/8 | ~ |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<double, Tape<double, TapeFeature::ExactOf…` | 168 → 168 | 19664 → 19648 | 262/232 → 262/232 | ~ |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<float, Tape<float, TapeFeature::ExactOffs…` | 168 → 168 | 13792 → 13776 | 194/176 → 194/176 | ~ |
| `RayShell` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TapeFeature::ExactOff…` | 168 → 168 | 14016 → 13984 | 188/192 → 188/192 | ~ |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, true>, Vec3T<double> const, Regi…` | 168 → 168 | 17664 → 17648 | 8/8 → 8/8 | ~ |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, false>, Vec3T<float> const, Regio…` | 168 → 168 | 12544 → 12576 | 130/136 → 130/136 | ~ |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, true>, Vec3T<float> const, Region…` | 168 → 168 | 12704 → 12688 | 8/8 → 8/8 | ~ |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float> >, unsigned int const, f…` | 168 → 168 | 14384 → 14384 | 1480/1248 → 1452/1216 | ~ |
| `RenderSection` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float> > >, unsigned…` | 168 → 168 | 15664 → 15664 | 3480/2428 → 3468/2392 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17808 → 17792 | 210/220 → 210/220 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17744 → 17728 | 330/356 → 330/356 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12688 → 12672 | 130/136 → 130/136 | ~ |
| `WeldedUnion` | `void parallelForKernel<128u, 384u, Apply<Crossing<float>, Vec3T<float> const, float> >(App…` | 168 → 168 | 12544 → 12576 | 100/92 → 100/92 | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (1 cases): RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice

These probes compiled to the same code on both sides and were not run (222 cases): BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (8), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), Profiles (8), QueryOrder (6), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereContacts (2), Tape (20), TapeBVHUnion (4)

<!-- END receipt cuda -->
