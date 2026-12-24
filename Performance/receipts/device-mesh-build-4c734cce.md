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
base: a052a51a
base-fingerprint: e355c5c70ef39aebe959dc17baa6bf574f94b091
head: 205c7cf9
head-fingerprint: 4c734cce88e8677911e72ec8bf0864fed080caa3
cases: 324
rounds: 2
reps: 3
date: 2026-12-24
-->

## Host comparison: yellow

**Accepted:** Accept it as side effect of compiled code layout

`205c7cf9` against `a052a51a` (a052a51a1ee90130a309415a2927514b106a78b4), 2026-12-24.

**VERDICT: 1 minor regression; look at it before accepting (see Flagged above)**

Performance comparison: 0 major, 1 minor, 6 faster, 0 differ, 0 lost, 324 cases

- base: a052a51a (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 205c7cf9 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `BVH/mesh-boxes/ray-nearest/float/host` | 261 ms | 261 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-any/float/host` | 140 ms | 140 ms | +0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/point-nearest/float/host` | 513 ms | 514 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-nearest/double/host` | 269 ms | 269 ms | -0.2% | [-0.3%, -0.2%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-any/double/host` | 159 ms | 143 ms | -10.3% | [-18.7%, +0.0%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/point-nearest/double/host` | 562 ms | 561 ms | -0.2% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `BVHRefit/uniform/refit/float/host` | 41.0 ms | 40.9 ms | -0.4% | [-1.1%, +0.3%] | +0.0% | ~ |  |
| `BVHRefit/uniform/refit/double/host` | 75.1 ms | 75.1 ms | -0.0% | [-2.2%, +2.2%] | +0.0% | ~ |  |
| `BVHUnion/spheres/build/float/host` | 55.7 ms | 56.0 ms | +0.4% | [+0.1%, +0.8%] | +0.0% | ~ |  |
| `BVHUnion/spheres/query-random/float/host` | 51.2 ms | 51.2 ms | +0.0% | [-0.4%, +0.5%] | +0.0% | ~ |  |
| `BVHUnion/spheres/build/double/host` | 64.4 ms | 64.7 ms | +0.5% | [+0.3%, +0.7%] | +0.0% | ~ |  |
| `BVHUnion/spheres/query-random/double/host` | 54.2 ms | 54.3 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/build/float/host` | 60.3 ms | 60.6 ms | +0.6% | [+0.1%, +1.0%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/query-random/float/host` | 72.3 ms | 72.3 ms | -0.1% | [-0.4%, +0.3%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/build/double/host` | 72.8 ms | 72.7 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/query-random/double/host` | 77.2 ms | 77.3 ms | +0.2% | [-0.3%, +0.7%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/build/float/host` | 64.2 ms | 64.8 ms | +0.9% | [+0.6%, +1.2%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/query-random/float/host` | 99.9 ms | 100.0 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/build/double/host` | 77.2 ms | 77.8 ms | +0.8% | [+0.5%, +1.0%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/query-random/double/host` | 108 ms | 108 ms | -0.0% | [-0.5%, +0.4%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/build/float/host` | 63.7 ms | 63.9 ms | +0.3% | [+0.2%, +0.5%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/float/host` | 95.4 ms | 95.5 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/build/double/host` | 76.4 ms | 76.6 ms | +0.2% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/double/host` | 100 ms | 100 ms | -0.2% | [-0.3%, -0.0%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/float/host` | 19.5 ms | 19.4 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/float/host` | 39.5 ms | 39.8 ms | +0.7% | [+0.5%, +0.8%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/host` | 72.5 ms | 74.6 ms | +2.9% | [+0.3%, +5.5%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/double/host` | 19.7 ms | 19.8 ms | +0.8% | [-0.0%, +1.6%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/double/host` | 41.3 ms | 40.1 ms | -2.8% | [-3.4%, -2.2%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/host` | 80.4 ms | 80.5 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestSurface/float/host` | 139 ms | 152 ms | +9.5% | [-0.3%, +19.4%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/float/host` | 75.3 ms | 76.1 ms | +1.0% | [+0.1%, +1.9%] | +0.0% | ~ | surface/leaf 2.00x (was 1.85x) |
| `ClosestSurface/union/closestSurface/float/host` | 152 ms | 146 ms | -3.9% | [-7.5%, -0.0%] | +0.0% | faster |  |
| `ClosestSurface/union/closestLeaf/float/host` | 76.3 ms | 77.0 ms | +0.8% | [+0.4%, +1.3%] | +0.0% | ~ | surface/leaf 1.89x (was 1.99x) |
| `ClosestSurface/cloud/closestSurface/double/host` | 157 ms | 157 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/double/host` | 80.2 ms | 80.5 ms | +0.5% | [-0.3%, +1.2%] | +0.0% | ~ | surface/leaf 1.95x |
| `ClosestSurface/union/closestSurface/double/host` | 155 ms | 155 ms | -0.4% | [-2.2%, +1.5%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/double/host` | 81.4 ms | 80.8 ms | -0.8% | [-1.6%, +0.1%] | +0.0% | ~ | surface/leaf 1.91x |
| `ConnectedComponents/shells/build-coarse/float/host` | 145 ms | 144 ms | -0.8% | [-1.1%, -0.4%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/float/host` | 644 ms | 641 ms | -0.4% | [-0.7%, +0.0%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-coarse/double/host` | 148 ms | 148 ms | -0.2% | [-0.4%, -0.1%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/double/host` | 659 ms | 660 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ |  |
| `Domain/particles/labels/float/host` | 13.5 ms | 13.5 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/float/host` | 6.67 ms | 6.64 ms | -0.5% | [-0.7%, -0.4%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/float/host` | 1.31 ms | 1.33 ms | +1.8% | [+1.1%, +2.5%] | +0.0% | ~ |  |
| `Domain/particles/labels/double/host` | 13.9 ms | 13.9 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/double/host` | 7.20 ms | 7.15 ms | -0.8% | [-1.1%, -0.5%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/double/host` | 1.32 ms | 1.31 ms | -0.2% | [-0.5%, +0.0%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labels/float/host` | 38.2 ms | 38.3 ms | +0.3% | [+0.3%, +0.4%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/float/host` | 21.7 ms | 21.4 ms | -1.3% | [-1.7%, -1.0%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/float/host` | 555 µs | 553 µs | -0.3% | [-1.7%, +1.1%] | +0.0% | ~ | whole/own 69.22x |
| `DomainObject/partsOwn/labelAt/float/host` | 294 µs | 295 µs | +0.4% | [-0.9%, +1.7%] | +0.0% | ~ | whole/own 72.41x |
| `DomainObject/partsWhole/labels/double/host` | 39.7 ms | 40.0 ms | +0.8% | [-0.1%, +1.6%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/double/host` | 25.1 ms | 27.3 ms | +8.5% | [-24.3%, +51.8%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/double/host` | 576 µs | 576 µs | -0.0% | [-1.7%, +1.7%] | +0.0% | ~ | whole/own 69.40x |
| `DomainObject/partsOwn/labelAt/double/host` | 314 µs | 315 µs | +0.6% | [-0.7%, +1.8%] | +0.0% | ~ | whole/own 86.51x (was 80.18x) |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/host` | 63.6 ms | 63.5 ms | -0.0% | [-0.6%, +0.6%] | +0.0% | ~ |  |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/host` | 59.1 ms | 59.0 ms | -0.2% | [-0.4%, -0.0%] | +0.0% | ~ | grid/morton 1.08x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/host` | 77.0 ms | 77.0 ms | -0.0% | [-0.4%, +0.3%] | +0.0% | ~ | grid/shuffled 0.83x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/host` | 68.2 ms | 67.7 ms | -0.7% | [-0.8%, -0.6%] | +0.0% | ~ |  |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/host` | 63.2 ms | 63.1 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/host` | 87.9 ms | 87.3 ms | -0.7% | [-1.1%, -0.3%] | +0.0% | ~ | grid/shuffled 0.78x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/host` | 189 ms | 189 ms | +0.3% | [+0.1%, +0.4%] | +0.0% | ~ |  |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/host` | 177 ms | 178 ms | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ | grid/morton 1.06x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/host` | 256 ms | 255 ms | -0.5% | [-1.3%, +0.3%] | +0.0% | ~ | grid/shuffled 0.74x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/host` | 200 ms | 200 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ |  |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/host` | 186 ms | 186 ms | +0.1% | [-0.6%, +0.8%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/host` | 287 ms | 286 ms | -0.1% | [-1.4%, +1.3%] | +0.0% | ~ | grid/shuffled 0.70x |
| `Fused/csg/signedDistance/float/host` | 4.49 ms | 4.46 ms | -0.7% | [-2.0%, +0.6%] | - | ~ | tape/fused 2.89x |
| `Fused/smooth/signedDistance/float/host` | 12.3 ms | 12.3 ms | +0.5% | [+0.3%, +0.6%] | - | ~ | tape/fused 2.03x |
| `Fused/chain16/signedDistance/float/host` | 969 µs | 978 µs | +0.9% | [-0.3%, +2.1%] | - | ~ | tape/fused 16.56x |
| `Fused/drilled-mesh/signedDistance/float/host` | 45.9 ms | 46.0 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ | tape/fused 1.00x |
| `Fused/drilled-mesh-tape/signedDistance/float/host` | 46.1 ms | 46.1 ms | -0.0% | [-0.3%, +0.2%] | +0.0% | ~ |  |
| `Fused/csg/signedDistance/double/host` | 4.56 ms | 4.62 ms | +1.4% | [-0.8%, +3.6%] | - | ~ | tape/fused 2.85x |
| `Fused/smooth/signedDistance/double/host` | 14.3 ms | 12.8 ms | -10.5% | [-19.1%, +0.2%] | - | ~ | tape/fused 2.05x (was 1.85x) |
| `Fused/chain16/signedDistance/double/host` | 4.76 ms | 10.4 ms | +117.8% | [-30.5%, +334.6%] | - | ~ | tape/fused 1.58x (was 3.42x) |
| `Fused/drilled-mesh/signedDistance/double/host` | 52.0 ms | 51.9 ms | -0.3% | [-0.8%, +0.2%] | +0.0% | ~ | tape/fused 1.01x (was 1.10x) |
| `Fused/drilled-mesh-tape/signedDistance/double/host` | 57.3 ms | 52.4 ms | -8.7% | [-15.9%, -0.1%] | +0.0% | faster |  |
| `TriMeshSDF/w4/build/float/host` | 83.3 ms | 82.8 ms | -0.6% | [-1.3%, +0.1%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/query-random/float/host` | 228 ms | 228 ms | -0.1% | [-0.1%, -0.1%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/build/double/host` | 115 ms | 114 ms | -0.7% | [-1.2%, -0.2%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/query-random/double/host` | 258 ms | 258 ms | -0.0% | [-0.6%, +0.6%] | +0.0% | ~ |  |
| `TriMeshSDF/w8/build/float/host` | 71.4 ms | 71.2 ms | -0.2% | [-0.6%, +0.1%] | +0.0% | ~ |  |
| `TriMeshSDF/w8/query-random/float/host` | 212 ms | 213 ms | +0.4% | [-0.0%, +0.8%] | +0.0% | ~ |  |
| `MeshSDF/build/float/host` | 96.9 ms | 96.8 ms | -0.2% | [-0.2%, -0.1%] | +0.0% | ~ |  |
| `MeshSDF/refit/float/host` | 28.3 ms | 28.1 ms | -0.7% | [-1.9%, +0.4%] | - | ~ |  |
| `MeshSDF/query-random/float/host` | 752 ms | 753 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `MeshSDF/build/double/host` | 118 ms | 118 ms | +0.4% | [+0.3%, +0.5%] | +0.0% | ~ |  |
| `MeshSDF/refit/double/host` | 41.7 ms | 51.3 ms | +23.2% | [-0.0%, +47.2%] | - | ~ |  |
| `MeshSDF/query-random/double/host` | 837 ms | 850 ms | +1.5% | [+0.0%, +3.0%] | +0.0% | ~ |  |
| `MeshBuild/armadillo/build-morton/float/host` | - | - | - | - | - | new |  |
| `MeshBuild/armadillo/query-random-morton/float/host` | - | - | - | - | - | new |  |
| `MeshBuild/armadillo/build-morton/double/host` | - | - | - | - | - | new |  |
| `MeshBuild/armadillo/query-random-morton/double/host` | - | - | - | - | - | new |  |
| `MeshCSG/union-tape/firstHit/float/host` | 25.4 ms | 25.4 ms | +0.3% | [-0.2%, +0.8%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.4 ms | 15.2 ms | -0.7% | [-0.8%, -0.6%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 316 ms | 318 ms | +0.5% | [+0.3%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 230 ms | 230 ms | +0.2% | [+0.2%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 89.6 ms | 89.4 ms | -0.3% | [-0.7%, +0.2%] | +0.0% | ~ | tape/fused 3.56x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.7 ms | 80.7 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ | tape/fused 2.85x |
| `MeshCSG/union-tape/firstHit/double/host` | 27.6 ms | 27.5 ms | -0.1% | [-0.7%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 16.9 ms | 16.8 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 353 ms | 354 ms | +0.4% | [+0.0%, +0.7%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 245 ms | 245 ms | +0.1% | [+0.0%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 95.8 ms | 96.0 ms | +0.2% | [-0.4%, +0.8%] | +0.0% | ~ | tape/fused 3.69x |
| `MeshCSG/smooth-fused/frame/double/host` | 87.5 ms | 86.5 ms | -1.2% | [-1.3%, -1.1%] | +0.0% | ~ | tape/fused 2.84x |
| `MeshClosestPoint/tri/signedDistance/float/host` | 229 ms | 228 ms | -0.5% | [-1.1%, +0.1%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/closestPoint/float/host` | 232 ms | 232 ms | -0.3% | [-1.2%, +0.6%] | +0.0% | ~ | signedDistance/closestPoint 0.98x |
| `MeshClosestPoint/mesh/closestPoint/float/host` | 306 ms | 306 ms | -0.0% | [-1.0%, +0.9%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/gradient/float/host` | 232 ms | 235 ms | +1.7% | [-0.2%, +3.5%] | +0.0% | ~ | closestPoint/gradient 0.98x |
| `MeshClosestPoint/tri/signedDistance/double/host` | 259 ms | 259 ms | +0.2% | [-0.0%, +0.4%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/closestPoint/double/host` | 263 ms | 262 ms | -0.4% | [-0.9%, +0.1%] | +0.0% | ~ | signedDistance/closestPoint 0.99x |
| `MeshClosestPoint/mesh/closestPoint/double/host` | 336 ms | 336 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/gradient/double/host` | 261 ms | 262 ms | +0.5% | [+0.3%, +0.7%] | +0.0% | ~ | closestPoint/gradient 1.00x |
| `MeshTape/mesh/firstHit/float/host` | 43.1 ms | 42.9 ms | -0.6% | [-1.1%, -0.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 43.1 ms | 43.0 ms | -0.3% | [-0.3%, -0.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 18.6 ms | 18.8 ms | +0.8% | [+0.4%, +1.2%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 74.7 ms | 74.5 ms | -0.4% | [-0.7%, -0.1%] | +0.0% | ~ | mesh/tape 0.58x |
| `MeshTape/tape/firstCrossing/float/host` | 45.9 ms | 45.4 ms | -1.1% | [-1.3%, -1.0%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/float/host` | 24.3 ms | 24.2 ms | -0.4% | [-1.0%, +0.3%] | +0.0% | ~ | mesh/tape 0.78x |
| `MeshTape/view/firstHit/float/host` | 77.1 ms | 77.1 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ | mesh/view 0.56x |
| `MeshTape/view/frame/float/host` | 25.0 ms | 25.2 ms | +0.6% | [+0.3%, +0.9%] | +0.0% | ~ | mesh/view 0.75x |
| `MeshTape/mesh/firstHit/double/host` | 48.0 ms | 48.0 ms | -0.1% | [-1.0%, +0.9%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 47.9 ms | 48.0 ms | +0.3% | [-1.2%, +1.8%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 20.5 ms | 19.5 ms | -4.8% | [-9.1%, -0.2%] | +0.0% | faster |  |
| `MeshTape/tape/firstHit/double/host` | 82.1 ms | 80.7 ms | -1.7% | [-2.4%, -1.1%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/double/host` | 49.9 ms | 50.3 ms | +0.7% | [+0.0%, +1.3%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/double/host` | 26.1 ms | 25.9 ms | -0.9% | [-2.0%, +0.2%] | +0.0% | ~ | mesh/tape 0.75x (was 0.79x) |
| `MeshTape/view/firstHit/double/host` | 85.3 ms | 83.3 ms | -2.3% | [-3.4%, -1.1%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/double/host` | 28.3 ms | 28.3 ms | -0.2% | [-0.5%, -0.0%] | +0.0% | ~ | mesh/view 0.69x (was 0.72x) |
| `PointCloudBVH/uniform/build/float/host` | 52.9 ms | 52.9 ms | +0.1% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/float/host` | 142 ms | 143 ms | +0.1% | [-0.0%, +0.3%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/float/host` | 360 ms | 360 ms | +0.2% | [-0.1%, +0.5%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/float/host` | 80.1 ms | 80.2 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/float/host` | 6.72 ms | 6.72 ms | +0.1% | [-0.4%, +0.6%] | - | ~ |  |
| `PointCloudBVH/uniform/build/double/host` | 55.7 ms | 55.9 ms | +0.2% | [-0.1%, +0.6%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/double/host` | 155 ms | 155 ms | -0.2% | [-0.2%, -0.1%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/double/host` | 391 ms | 392 ms | +0.1% | [+0.0%, +0.2%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/double/host` | 86.6 ms | 87.4 ms | +0.8% | [-0.9%, +2.6%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/double/host` | 6.97 ms | 7.04 ms | +1.0% | [-0.5%, +2.5%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/float/host` | 14.1 ms | 13.9 ms | -1.1% | [-4.5%, +2.6%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/float/host` | 118 ms | 118 ms | -0.0% | [-0.6%, +0.6%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/float/host` | 472 ms | 471 ms | -0.2% | [-0.5%, +0.2%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/float/host` | 141 ms | 141 ms | -0.0% | [-0.4%, +0.3%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/float/host` | 798 ms | 801 ms | +0.3% | [+0.0%, +0.6%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/double/host` | 14.8 ms | 14.9 ms | +1.1% | [-0.7%, +3.0%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/double/host` | 120 ms | 120 ms | -0.1% | [-0.3%, +0.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/double/host` | 496 ms | 493 ms | -0.5% | [-0.9%, -0.2%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/double/host` | 144 ms | 144 ms | +0.2% | [-0.6%, +0.9%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/double/host` | 780 ms | 780 ms | -0.0% | [-0.6%, +0.6%] | - | ~ |  |
| `PointCloudBVH/sphere/build/float/host` | 53.8 ms | 53.7 ms | -0.1% | [-0.9%, +0.8%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/float/host` | 129 ms | 129 ms | -0.2% | [-0.6%, +0.1%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/float/host` | 268 ms | 267 ms | -0.2% | [-0.6%, +0.1%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/float/host` | 149 ms | 149 ms | +0.2% | [-0.2%, +0.5%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/float/host` | 134 ms | 134 ms | +0.1% | [-0.2%, +0.3%] | - | ~ |  |
| `PointCloudBVH/sphere/build/double/host` | 56.9 ms | 57.2 ms | +0.6% | [-0.3%, +1.5%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/double/host` | 139 ms | 138 ms | -0.3% | [-1.2%, +0.5%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/double/host` | 298 ms | 297 ms | -0.1% | [-0.3%, +0.1%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/double/host` | 161 ms | 161 ms | -0.0% | [-0.4%, +0.4%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/double/host` | 147 ms | 147 ms | -0.0% | [-0.3%, +0.3%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/float/host` | 12.1 ms | 11.8 ms | -3.1% | [-5.4%, -0.8%] | +0.0% | faster |  |
| `PointCloudHashGrid/sphere/all1nn/float/host` | 114 ms | 114 ms | -0.2% | [-0.3%, -0.1%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/float/host` | 340 ms | 315 ms | -7.5% | [-7.6%, -7.4%] | - | faster |  |
| `PointCloudHashGrid/sphere/closest-random/float/host` | 154 ms | 155 ms | +0.0% | [-0.3%, +0.3%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/float/host` | 319 ms | 320 ms | +0.1% | [-0.0%, +0.3%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/double/host` | 13.8 ms | 13.5 ms | -1.9% | [-3.8%, -0.0%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/double/host` | 115 ms | 115 ms | -0.1% | [-0.6%, +0.5%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/double/host` | 346 ms | 345 ms | -0.2% | [-0.3%, -0.1%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/double/host` | 163 ms | 164 ms | +0.4% | [+0.4%, +0.5%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/double/host` | 307 ms | 307 ms | -0.0% | [-0.2%, +0.1%] | - | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/float/host` | 34.9 ms | 34.9 ms | -0.0% | [-0.5%, +0.5%] | +0.0% | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/double/host` | 38.0 ms | 37.8 ms | -0.4% | [-0.6%, -0.3%] | +0.0% | ~ |  |
| `QueryOrder/random/mortonOrder/float/host` | 61.1 ms | 60.8 ms | -0.5% | [-0.7%, -0.2%] | - | ~ |  |
| `QueryOrder/armadillo/distance-arrived/float/host` | 223 ms | 222 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ |  |
| `QueryOrder/armadillo/distance-ordered/float/host` | 159 ms | 160 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ | arrived/ordered 1.39x |
| `QueryOrder/random/mortonOrder/double/host` | 62.3 ms | 62.2 ms | -0.2% | [-0.3%, +0.0%] | - | ~ |  |
| `QueryOrder/armadillo/distance-arrived/double/host` | 259 ms | 259 ms | +0.3% | [-0.0%, +0.5%] | +0.0% | ~ |  |
| `QueryOrder/armadillo/distance-ordered/double/host` | 170 ms | 170 ms | -0.2% | [-0.7%, +0.4%] | +0.0% | ~ | arrived/ordered 1.53x |
| `Ray/mesh/firstHit/float/host` | 42.9 ms | 43.2 ms | +0.8% | [+0.1%, +1.5%] | +0.0% | ~ | hand/api 0.99x |
| `Ray/mesh/firstHit-handrolled/float/host` | 43.0 ms | 42.9 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 36.3 ms | 36.2 ms | -0.3% | [-0.7%, +0.1%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 72.7 ms | 72.6 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ | triangles/polygons 0.60x |
| `Ray/mesh-polygons/intersects/float/host` | 60.0 ms | 59.7 ms | -0.5% | [-1.1%, +0.1%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 5.21 ms | 5.19 ms | -0.4% | [-1.4%, +0.6%] | - | ~ | tape/fused 1.46x |
| `Ray/csg-tape/firstHit/float/host` | 7.66 ms | 7.57 ms | -1.3% | [-2.5%, +0.0%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 47.7 ms | 47.3 ms | -0.9% | [-1.1%, -0.7%] | +0.0% | ~ | hand/api 1.01x |
| `Ray/mesh/firstHit-handrolled/double/host` | 46.9 ms | 47.8 ms | +1.8% | [+1.3%, +2.4%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 40.1 ms | 40.6 ms | +1.1% | [+1.1%, +1.2%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 81.2 ms | 80.9 ms | -0.3% | [-1.3%, +0.6%] | +0.0% | ~ | triangles/polygons 0.58x |
| `Ray/mesh-polygons/intersects/double/host` | 66.8 ms | 66.5 ms | -0.4% | [-0.9%, +0.2%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.52 ms | 5.47 ms | -0.9% | [-2.8%, +0.9%] | - | ~ | tape/fused 1.46x |
| `Ray/csg-tape/firstHit/double/host` | 7.93 ms | 7.96 ms | +0.4% | [-0.3%, +1.1%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 17.7 ms | 17.3 ms | -2.7% | [-3.8%, -1.6%] | - | ~ | marched/traced 6.79x (was 6.53x) |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 116 ms | 117 ms | +1.2% | [+1.2%, +1.3%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 18.9 ms | 19.1 ms | +0.7% | [-0.7%, +2.1%] | +0.0% | ~ | marched/traced 7.77x |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 148 ms | 148 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 32.3 ms | 32.3 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 22.8 ms | 18.9 ms | -17.2% | [-30.1%, +0.9%] | - | ~ | marched/traced 6.60x (was 5.47x) |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 125 ms | 125 ms | -0.2% | [-0.5%, +0.1%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 19.8 ms | 20.0 ms | +0.8% | [+0.6%, +1.1%] | +0.0% | ~ | marched/traced 7.78x |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 155 ms | 156 ms | +0.5% | [+0.4%, +0.6%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 33.7 ms | 33.9 ms | +0.8% | [+0.7%, +0.8%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 43.0 ms | 42.9 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 42.9 ms | 43.0 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.60 ms | 7.69 ms | +1.3% | [+0.9%, +1.6%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.15 ms | 6.23 ms | +1.3% | [+1.1%, +1.4%] | +0.0% | ~ | hit/crossing 1.24x |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 165 ms | 167 ms | +1.0% | [+0.8%, +1.2%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 145 ms | 146 ms | +0.9% | [+0.7%, +1.2%] | +0.0% | ~ | hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 68.4 ms | 68.5 ms | +0.1% | [+0.1%, +0.2%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 56.2 ms | 56.3 ms | +0.3% | [-0.0%, +0.6%] | +0.0% | ~ | hit/crossing 1.22x |
| `RayCrossing/mesh/firstHit/double/host` | 47.6 ms | 47.8 ms | +0.5% | [-0.6%, +1.7%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 48.5 ms | 47.7 ms | -1.5% | [-2.3%, -0.7%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/double/host` | 8.01 ms | 7.94 ms | -0.8% | [-2.3%, +0.6%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.32 ms | 6.40 ms | +1.2% | [-0.8%, +3.2%] | +0.0% | ~ | hit/crossing 1.24x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 188 ms | 187 ms | -0.4% | [-0.8%, +0.0%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 165 ms | 165 ms | +0.1% | [-0.4%, +0.5%] | +0.0% | ~ | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 76.8 ms | 76.8 ms | +0.1% | [-0.3%, +0.4%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 64.1 ms | 63.7 ms | -0.6% | [-2.0%, +0.8%] | +0.0% | ~ | hit/crossing 1.21x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 9.52 ms | 9.63 ms | +1.2% | [-0.3%, +2.7%] | +0.0% | ~ | marched/traced 5.36x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 51.4 ms | 51.6 ms | +0.5% | [+0.1%, +0.8%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 6.43 ms | 6.43 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 1.76 ms | 1.75 ms | -0.5% | [-1.0%, -0.1%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.77 ms | 6.80 ms | +0.4% | [-0.0%, +0.7%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 9.59 ms | 9.64 ms | +0.5% | [+0.2%, +0.9%] | +0.0% | ~ | marched/traced 6.23x |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 60.4 ms | 60.1 ms | -0.5% | [-1.2%, +0.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 6.80 ms | 6.61 ms | -2.9% | [-5.6%, -0.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 1.84 ms | 1.85 ms | +0.5% | [-2.3%, +3.5%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/double/host` | 7.01 ms | 7.06 ms | +0.8% | [+0.2%, +1.5%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 211 ms | 215 ms | +2.0% | [+1.8%, +2.1%] | +0.0% | ~ | marched/traced 1.52x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 326 ms | 326 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 209 ms | 214 ms | +2.4% | [+2.1%, +2.7%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 221 ms | 221 ms | -0.3% | [-0.6%, -0.0%] | +0.0% | ~ | marched/traced 1.66x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 363 ms | 366 ms | +0.8% | [+0.5%, +1.1%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 220 ms | 219 ms | -0.3% | [-0.5%, -0.0%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.24 ms | 7.21 ms | -0.5% | [-1.2%, +0.3%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.9 ms | 11.9 ms | +0.2% | [-0.0%, +0.5%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 273 ms | 272 ms | -0.3% | [-0.4%, -0.2%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/host` | 12.4 ms | 12.3 ms | -0.8% | [-1.5%, -0.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 28.1 ms | 28.1 ms | -0.2% | [-1.4%, +1.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 19.7 ms | 20.0 ms | +1.4% | [-0.5%, +3.3%] | +0.0% | ~ | regions/hit 1.41x |
| `Regions/particles/region/double/host` | 7.73 ms | 7.66 ms | -0.9% | [-2.2%, +0.4%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.1 ms | 12.2 ms | +0.8% | [-0.4%, +2.0%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 280 ms | 279 ms | -0.1% | [-0.8%, +0.5%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 12.9 ms | 13.0 ms | +0.6% | [-2.6%, +3.9%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 30.4 ms | 29.6 ms | -2.6% | [-5.0%, -0.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 21.3 ms | 21.1 ms | -0.7% | [-1.2%, -0.3%] | +0.0% | ~ | regions/hit 1.40x |
| `Render/csg/frame/float/host` | 13.0 ms | 13.3 ms | +1.8% | [+1.5%, +2.2%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.1 ms | 13.4 ms | +2.3% | [-0.0%, +4.8%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 18.7 ms | 18.7 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.3 ms | 13.9 ms | -2.3% | [-4.6%, +0.2%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.8 ms | 13.8 ms | -0.3% | [-0.9%, +0.3%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 19.5 ms | 19.9 ms | +1.9% | [-0.0%, +3.9%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 67.9 ms | 67.9 ms | -0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 70.4 ms | 70.0 ms | -0.5% | [-0.7%, -0.4%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/build/float/host` | 56.0 ms | 56.0 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/float/host` | 36.0 ms | 35.9 ms | -0.4% | [-0.6%, -0.1%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/float/host` | 91.8 ms | 91.9 ms | +0.1% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/build/double/host` | 62.9 ms | 62.8 ms | -0.1% | [-0.2%, -0.0%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/double/host` | 41.2 ms | 41.2 ms | -0.1% | [-0.5%, +0.6%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/double/host` | 107 ms | 106 ms | -0.2% | [-3.0%, +2.8%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 73.0 ms | 75.0 ms | +2.7% | [-0.2%, +5.6%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 293 ms | 300 ms | +2.4% | [-2.9%, +7.8%] | +0.0% | ~ | tape/fused 0.98x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 292 ms | 293 ms | +0.6% | [-0.1%, +1.3%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 84.6 ms | 84.5 ms | -0.2% | [-1.4%, +1.0%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 343 ms | 342 ms | -0.3% | [-0.9%, +0.4%] | +0.0% | ~ | tape/fused 1.00x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 342 ms | 341 ms | -0.4% | [-1.3%, +0.5%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/float/host` | 165 ms | 165 ms | -0.1% | [-0.4%, +0.3%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/double/host` | 191 ms | 189 ms | -0.9% | [-1.8%, -0.0%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 143 ms | 143 ms | -0.0% | [-1.3%, +1.2%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 89.4 ms | 89.9 ms | +0.6% | [+0.2%, +0.9%] | +0.0% | ~ | surface/leaf 1.59x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 130 ms | 131 ms | +0.4% | [-0.0%, +0.8%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 72.7 ms | 72.6 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | surface/leaf 1.80x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 59.3 ms | 59.5 ms | +0.2% | [+0.0%, +0.4%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 31.8 ms | 32.0 ms | +0.7% | [+0.7%, +0.8%] | +0.0% | ~ | surface/hit 1.86x |
| `SurfaceParts/boxes/closestSurface/double/host` | 145 ms | 145 ms | -0.2% | [-0.3%, -0.0%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 91.0 ms | 90.6 ms | -0.4% | [-0.5%, -0.2%] | +0.0% | ~ | surface/leaf 1.59x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 143 ms | 143 ms | +0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 80.3 ms | 80.4 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ | surface/leaf 1.78x |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 66.0 ms | 65.7 ms | -0.4% | [-1.0%, +0.1%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 36.1 ms | 42.6 ms | +18.1% | [-0.6%, +37.2%] | +0.0% | ~ | surface/hit 1.54x (was 1.83x) |
| `Tape/csg/signedDistance/float/host` | 13.0 ms | 12.9 ms | -0.4% | [-1.0%, +0.1%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/float/host` | 4.58 ms | 4.60 ms | +0.5% | [-0.8%, +1.7%] | - | ~ |  |
| `Tape/smooth/signedDistance/float/host` | 24.9 ms | 25.0 ms | +0.3% | [-0.7%, +1.3%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/float/host` | 40.1 ms | 39.7 ms | -0.9% | [-1.2%, -0.7%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/float/host` | 1.76 ms | 1.73 ms | -1.4% | [-2.7%, -0.1%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/float/host` | 135 µs | 131 µs | -3.1% | [-10.4%, +4.6%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/float/host` | 29.9 ms | 29.9 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/float/host` | 5.67 ms | 5.65 ms | -0.3% | [-0.8%, +0.1%] | - | ~ |  |
| `Tape/chain16/signedDistance/float/host` | 16.3 ms | 16.2 ms | -0.5% | [-1.7%, +0.7%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/float/host` | 4.65 ms | 4.63 ms | -0.5% | [-0.7%, -0.3%] | - | ~ |  |
| `Tape/csg/signedDistance/double/host` | 13.1 ms | 13.2 ms | +0.6% | [+0.3%, +0.8%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/double/host` | 4.61 ms | 4.65 ms | +0.9% | [+0.3%, +1.5%] | - | ~ |  |
| `Tape/smooth/signedDistance/double/host` | 26.3 ms | 26.1 ms | -0.6% | [-1.4%, +0.1%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/double/host` | 41.5 ms | 41.5 ms | +0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/double/host` | 1.74 ms | 1.77 ms | +1.9% | [-0.1%, +4.0%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/double/host` | 295 µs | 297 µs | +1.0% | [-0.8%, +2.8%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/double/host` | 29.7 ms | 29.7 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/double/host` | 7.70 ms | 7.72 ms | +0.2% | [-1.5%, +2.0%] | - | ~ |  |
| `Tape/chain16/signedDistance/double/host` | 16.3 ms | 16.4 ms | +0.6% | [-0.1%, +1.4%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/double/host` | 7.72 ms | 7.78 ms | +0.7% | [+0.3%, +1.2%] | - | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/host` | 41.8 ms | 41.8 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/host` | 200 ms | 200 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/host` | 42.4 ms | 42.3 ms | -0.2% | [-0.6%, +0.3%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/host` | 218 ms | 217 ms | -0.3% | [-0.4%, -0.1%] | +0.0% | ~ |  |
| `Weld/particles/region/float/host` | 7.79 ms | 7.71 ms | -0.9% | [-1.4%, -0.4%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.1 ms | 12.2 ms | +0.4% | [+0.0%, +0.8%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 437 µs | 418 µs | -4.2% | [-4.6%, -3.8%] | +0.0% | faster |  |
| `Weld/blocks/closestSurface/float/host` | 920 µs | 934 µs | +1.5% | [+0.4%, +2.7%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.93 ms | 3.87 ms | -1.6% | [-2.2%, -1.1%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.33 ms | 8.25 ms | -1.0% | [-2.1%, +0.1%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.1 ms | 13.1 ms | +0.2% | [+0.2%, +0.2%] | +0.0% | ~ |  |
| `Weld/blocks/region/double/host` | 422 µs | 421 µs | -0.3% | [-1.3%, +0.6%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 967 µs | 963 µs | -0.4% | [-1.9%, +1.1%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.13 ms | 4.10 ms | -0.9% | [-1.7%, +0.0%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/host` | 5.83 ms | 5.85 ms | +0.3% | [+0.0%, +0.6%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/host` | 2.07 ms | 2.06 ms | -0.6% | [-1.2%, +0.0%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/host` | 3.97 ms | 3.97 ms | -0.0% | [-1.9%, +1.8%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/host` | 1.28 ms | 1.32 ms | +3.2% | [+1.8%, +5.2%] | - | minor |  |
| `WeldedUnion/blocks-bvh/firstHit/float/host` | 7.76 ms | 7.69 ms | -0.8% | [-1.2%, -0.5%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/host` | 5.97 ms | 6.05 ms | +1.3% | [+1.1%, +1.5%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/host` | 2.20 ms | 2.23 ms | +1.4% | [+1.2%, +1.7%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/host` | 4.07 ms | 4.16 ms | +2.2% | [+1.4%, +3.9%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/host` | 1.37 ms | 1.37 ms | -0.5% | [-0.8%, -0.3%] | - | ~ |  |
| `WeldedUnion/blocks-bvh/firstHit/double/host` | 8.87 ms | 8.85 ms | -0.3% | [-0.7%, +0.1%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 990.9 s → 997.7 s (+0.7%), the largest peak 1672 MB → 1673 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.8 s | 9.8 s | +0.1% | 641 MB | 642 MB | +0.2% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | -0.8% | 533 MB | 566 MB | +6.2% | ~ |
| `BVHUnion` | 19.4 s | 20.0 s | +3.4% | 975 MB | 978 MB | +0.3% | ~ |
| `BVHUnionMixed` | 7.8 s | 7.9 s | +0.3% | 597 MB | 600 MB | +0.4% | ~ |
| `ClosestPrimitive` | 39.8 s | 40.1 s | +0.6% | 1517 MB | 1518 MB | +0.1% | ~ |
| `ClosestSurface` | 32.7 s | 33.1 s | +1.2% | 1326 MB | 1328 MB | +0.2% | ~ |
| `ConnectedComponents` | 18.3 s | 18.2 s | -0.3% | 969 MB | 972 MB | +0.3% | ~ |
| `Domain` | 21.1 s | 21.5 s | +1.6% | 1109 MB | 1114 MB | +0.4% | ~ |
| `DomainObject` | 18.7 s | 19.0 s | +1.7% | 1003 MB | 1014 MB | +1.1% | ~ |
| `EBGrid` | 14.7 s | 15.1 s | +2.4% | 830 MB | 832 MB | +0.2% | ~ |
| `Fused` | 28.0 s | 28.3 s | +0.9% | 1336 MB | 1340 MB | +0.3% | ~ |
| `LaunchTuning` | 44.4 s | 44.1 s | -0.7% | 1334 MB | 1335 MB | +0.1% | ~ |
| `Mesh` | 15.9 s | 16.4 s | +2.6% | 834 MB | 835 MB | +0.1% | ~ |
| `MeshBuild` | - | 9.1 s | | - | 585 MB | | new |
| `MeshCSG` | 45.9 s | 45.9 s | +0.2% | 1394 MB | 1397 MB | +0.3% | ~ |
| `MeshClosestPoint` | 14.5 s | 14.6 s | +0.6% | 832 MB | 833 MB | +0.1% | ~ |
| `MeshIngest` | 7.3 s | 7.4 s | +1.6% | 587 MB | 587 MB | +0.1% | ~ |
| `MeshReconcile` | 7.1 s | 7.2 s | +0.4% | 589 MB | 590 MB | +0.1% | ~ |
| `MeshTape` | 48.0 s | 48.4 s | +0.8% | 1428 MB | 1428 MB | -0.0% | ~ |
| `PointCloud` | 7.6 s | 7.8 s | +2.8% | 586 MB | 587 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 4.0 s | 4.0 s | -1.8% | 496 MB | 497 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 3.5 s | 3.5 s | +1.6% | 474 MB | 474 MB | +0.1% | ~ |
| `Profiles` | 4.9 s | 5.0 s | +0.7% | 525 MB | 558 MB | +6.2% | ~ |
| `QueryOrder` | 11.8 s | 11.7 s | -0.4% | 758 MB | 764 MB | +0.7% | ~ |
| `Ray` | 43.1 s | 43.1 s | +0.0% | 1364 MB | 1368 MB | +0.3% | ~ |
| `RayCSG` | 38.5 s | 38.3 s | -0.6% | 1262 MB | 1261 MB | -0.1% | ~ |
| `RayCrossing` | 54.0 s | 54.4 s | +0.8% | 1649 MB | 1650 MB | +0.1% | ~ |
| `RayParticles` | 56.3 s | 57.6 s | +2.2% | 1623 MB | 1624 MB | +0.1% | ~ |
| `RayShell` | 44.6 s | 44.5 s | -0.1% | 1319 MB | 1320 MB | +0.1% | ~ |
| `Regions` | 35.7 s | 35.5 s | -0.6% | 1285 MB | 1286 MB | +0.1% | ~ |
| `Render` | 42.3 s | 43.2 s | +2.3% | 1318 MB | 1320 MB | +0.2% | ~ |
| `RenderSection` | 35.3 s | 35.4 s | +0.3% | 1286 MB | 1286 MB | +0.0% | ~ |
| `ShapeFamilies` | 8.5 s | 8.8 s | +3.1% | 584 MB | 585 MB | +0.1% | ~ |
| `Shapes` | 8.9 s | 8.8 s | -0.3% | 586 MB | 586 MB | +0.1% | ~ |
| `SphereCloudBVH` | 4.9 s | 5.1 s | +3.2% | 582 MB | 582 MB | +0.1% | ~ |
| `SphereCloudRays` | 33.7 s | 33.5 s | -0.4% | 1293 MB | 1293 MB | +0.0% | ~ |
| `SphereContacts` | 4.4 s | 4.4 s | +0.5% | 515 MB | 516 MB | +0.1% | ~ |
| `SurfaceParts` | 48.8 s | 48.7 s | -0.3% | 1672 MB | 1673 MB | +0.1% | ~ |
| `Tape` | 20.1 s | 20.4 s | +1.4% | 1070 MB | 1076 MB | +0.6% | ~ |
| `TapeBVHUnion` | 17.9 s | 18.2 s | +1.8% | 938 MB | 945 MB | +0.7% | ~ |
| `Weld` | 32.9 s | 33.0 s | +0.5% | 1288 MB | 1289 MB | +0.1% | ~ |
| `WeldedUnion` | 31.4 s | 31.5 s | +0.3% | 1285 MB | 1292 MB | +0.6% | ~ |
| **all, in both** | 990.9 s | 997.7 s | +0.7% | 1672 MB | 1673 MB | +0.1% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (4 cases): RayParticles/box-shell-tape/step/double/host, SphereCloudBVH/polydisperse/rebuild/double/host, WeldedUnion/blocks-fused-gaps/signedDistance/float/host, WeldedUnion/blocks-list-gaps/signedDistance/double/host

These probes compiled to the same code on both sides and were not run (66 cases): MeshIngest (8), MeshReconcile (4), PointCloudHashGridBuild (2), Profiles (8), ShapeFamilies (24), Shapes (20)

The probes differ between the sides (each side ran its own): Performance/MeshBuild/main.cpp

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: a052a51a
base-fingerprint: e355c5c70ef39aebe959dc17baa6bf574f94b091
head: 205c7cf9
head-fingerprint: 4c734cce88e8677911e72ec8bf0864fed080caa3
cases: 416
rounds: 2
reps: 3
date: 2026-12-24
-->

## Device comparison (CUDA): green

**Accepted:** -

`205c7cf9` against `a052a51a` (a052a51a1ee90130a309415a2927514b106a78b4), 2026-12-24.

**VERDICT: no regression (0 major, 0 minor across 416 cases)**

Performance comparison: 0 major, 0 minor, 8 faster, 0 differ, 0 lost, 416 cases

- base: a052a51a (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 205c7cf9 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `BVH/mesh-boxes/ray-nearest-morton/float/hostdevice` | 1.49 ms | 1.46 ms | -1.9% | [-2.5%, -1.2%] | - | ~ | device 12.3x faster than the host |
| `BVH/mesh-boxes/ray-nearest-random/float/hostdevice` | 3.27 ms | 3.29 ms | +0.5% | [-0.7%, +1.8%] | - | ~ | device 8.2x faster than the host (was 8.5x) |
| `BVH/mesh-boxes/ray-any-morton/float/hostdevice` | 918 µs | 923 µs | +0.5% | [-0.8%, +1.9%] | - | ~ | device 10.7x faster than the host |
| `BVH/mesh-boxes/ray-any-random/float/hostdevice` | 2.04 ms | 2.04 ms | -0.0% | [-0.5%, +0.5%] | - | ~ | device 6.7x faster than the host |
| `BVH/mesh-boxes/point-nearest-morton/float/hostdevice` | 6.26 ms | 6.27 ms | +0.1% | [-1.3%, +2.9%] | - | ~ | device 7.1x faster than the host |
| `BVH/mesh-boxes/point-nearest-random/float/hostdevice` | 12.0 ms | 11.8 ms | -1.9% | [-4.4%, +0.8%] | - | ~ | device 5.4x faster than the host |
| `BVH/mesh-boxes/ray-nearest-morton/double/hostdevice` | 26.5 ms | 26.5 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 0.6x faster than the host |
| `BVH/mesh-boxes/ray-nearest-random/double/hostdevice` | 45.5 ms | 45.6 ms | +0.3% | [-0.1%, +0.7%] | - | ~ | device 0.6x faster than the host |
| `BVH/mesh-boxes/ray-any-morton/double/hostdevice` | 16.2 ms | 16.2 ms | +0.4% | [-1.1%, +1.8%] | - | ~ | device 0.6x faster than the host |
| `BVH/mesh-boxes/ray-any-random/double/hostdevice` | 37.9 ms | 37.9 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `BVH/mesh-boxes/point-nearest-morton/double/hostdevice` | 62.2 ms | 61.3 ms | -1.3% | [-2.2%, -0.5%] | - | ~ | device 0.7x faster than the host |
| `BVH/mesh-boxes/point-nearest-random/double/hostdevice` | 110 ms | 106 ms | -3.7% | [-5.1%, -2.3%] | - | faster | device 0.6x faster than the host (was 0.6x) |
| `BVHRefit/uniform/refit/float/hostdevice` | 8.17 ms | 7.04 ms | -13.9% | [-14.5%, -13.2%] | +0.0% | faster | device 5.7x faster than the host (was 4.9x) |
| `BVHRefit/uniform/refit/double/hostdevice` | 9.84 ms | 8.69 ms | -11.8% | [-13.3%, -10.2%] | +0.0% | faster | device 9.3x faster than the host (was 8.0x) |
| `BVHUnion/spheres/query-morton/float/hostdevice` | 386 µs | 387 µs | +0.3% | [-0.0%, +0.6%] | - | ~ | device 15.1x faster than the host |
| `BVHUnion/spheres/query-random/float/hostdevice` | 842 µs | 845 µs | +0.3% | [-0.1%, +0.7%] | - | ~ | device 10.0x faster than the host |
| `BVHUnion/spheres/query-morton/double/hostdevice` | 4.54 ms | 4.51 ms | -0.7% | [-1.0%, -0.4%] | - | ~ | device 1.3x faster than the host |
| `BVHUnion/spheres/query-random/double/hostdevice` | 4.66 ms | 4.64 ms | -0.3% | [-0.8%, +0.1%] | - | ~ | device 1.9x faster than the host |
| `BVHUnion/capsules-diagonal/query-morton/float/hostdevice` | 584 µs | 581 µs | -0.5% | [-1.2%, +0.3%] | - | ~ | device 13.0x faster than the host |
| `BVHUnion/capsules-diagonal/query-random/float/hostdevice` | 1.38 ms | 1.38 ms | -0.1% | [-0.3%, +0.0%] | - | ~ | device 8.2x faster than the host |
| `BVHUnion/capsules-diagonal/query-morton/double/hostdevice` | 6.77 ms | 6.76 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 1.1x faster than the host |
| `BVHUnion/capsules-diagonal/query-random/double/hostdevice` | 7.01 ms | 7.02 ms | +0.2% | [-0.2%, +0.5%] | - | ~ | device 1.7x faster than the host |
| `BVHUnion/cylinders-random/query-morton/float/hostdevice` | 901 µs | 899 µs | -0.2% | [-0.5%, +0.1%] | - | ~ | device 14.4x faster than the host |
| `BVHUnion/cylinders-random/query-random/float/hostdevice` | 2.24 ms | 2.22 ms | -0.5% | [-0.7%, -0.2%] | - | ~ | device 7.9x faster than the host |
| `BVHUnion/cylinders-random/query-morton/double/hostdevice` | 9.46 ms | 9.49 ms | +0.3% | [+0.1%, +0.4%] | - | ~ | device 1.4x faster than the host |
| `BVHUnion/cylinders-random/query-random/double/hostdevice` | 10.1 ms | 10.1 ms | +0.0% | [-0.4%, +0.4%] | - | ~ | device 1.8x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-morton/float/hostdevice` | 843 µs | 845 µs | +0.2% | [-0.2%, +0.6%] | - | ~ | device 13.6x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/float/hostdevice` | 2.05 ms | 2.06 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 7.9x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-morton/double/hostdevice` | 9.12 ms | 9.08 ms | -0.5% | [-0.6%, -0.4%] | - | ~ | device 1.3x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/double/hostdevice` | 9.79 ms | 9.82 ms | +0.3% | [-0.1%, +0.7%] | - | ~ | device 1.7x faster than the host |
| `ClosestPrimitive/csg/closestPrimitive/float/hostdevice` | 345 µs | 344 µs | -0.4% | [-0.7%, -0.1%] | - | ~ | device 10.4x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/float/hostdevice` | 1.51 ms | 1.51 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 5.4x faster than the host (was 5.2x) |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/hostdevice` | 51.3 ms | 51.3 ms | +0.0% | [-0.4%, +0.4%] | - | ~ | device 3.8x faster than the host (was 4.4x) |
| `ClosestPrimitive/csg/closestPrimitive/double/hostdevice` | 1.31 ms | 1.31 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 2.9x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/double/hostdevice` | 5.44 ms | 5.45 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 1.5x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/hostdevice` | 500 ms | 501 ms | +0.2% | [-0.7%, +1.2%] | - | ~ | device 0.4x faster than the host |
| `ClosestSurface/cloud/closestSurface/float/hostdevice` | 19.9 ms | 19.9 ms | +0.0% | [-0.2%, +0.3%] | - | ~ | device 3.4x faster than the host (was 4.3x) |
| `ClosestSurface/cloud/closestLeaf/float/hostdevice` | 8.34 ms | 8.34 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 5.5x faster than the host (was 5.8x); surface/leaf 2.39x |
| `ClosestSurface/union/closestSurface/float/hostdevice` | 15.6 ms | 15.6 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 9.2x faster than the host (was 8.0x) |
| `ClosestSurface/union/closestLeaf/float/hostdevice` | 6.19 ms | 6.19 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 10.5x faster than the host; surface/leaf 2.52x |
| `ClosestSurface/cloud/closestSurface/double/hostdevice` | 146 ms | 145 ms | -0.8% | [-2.6%, +1.0%] | - | ~ | device 0.5x faster than the host |
| `ClosestSurface/cloud/closestLeaf/double/hostdevice` | 60.0 ms | 60.0 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 0.7x faster than the host; surface/leaf 2.42x |
| `ClosestSurface/union/closestSurface/double/hostdevice` | 71.7 ms | 72.0 ms | +0.5% | [-0.0%, +0.9%] | - | ~ | device 1.7x faster than the host |
| `ClosestSurface/union/closestLeaf/double/hostdevice` | 28.0 ms | 28.0 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 2.4x faster than the host (was 2.3x); surface/leaf 2.57x |
| `Domain/particles/labels/float/hostdevice` | 4.04 ms | 4.04 ms | +0.1% | [-0.3%, +0.4%] | - | ~ | device 3.4x faster than the host |
| `Domain/particles/labelAt/float/hostdevice` | 2.76 ms | 2.75 ms | -0.5% | [-0.6%, -0.4%] | - | ~ | device 2.5x faster than the host |
| `Domain/particles/surfaceGroups/float/hostdevice` | 113 µs | 113 µs | -0.0% | [-1.5%, +1.4%] | - | ~ | device 13.3x faster than the host |
| `Domain/particles/labels/double/hostdevice` | 7.02 ms | 7.00 ms | -0.3% | [-1.5%, +1.0%] | - | ~ | device 2.0x faster than the host |
| `Domain/particles/labelAt/double/hostdevice` | 3.42 ms | 3.40 ms | -0.6% | [-1.0%, -0.2%] | - | ~ | device 2.1x faster than the host |
| `Domain/particles/surfaceGroups/double/hostdevice` | 117 µs | 113 µs | -3.5% | [-4.5%, -2.5%] | - | faster | device 13.0x faster than the host |
| `DomainObject/partsWhole/labels/float/hostdevice` | 12.3 ms | 12.3 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 3.5x faster than the host |
| `DomainObject/partsWhole/labelAt/float/hostdevice` | 8.88 ms | 8.86 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 2.6x faster than the host |
| `DomainObject/partsOwn/labels/float/hostdevice` | 274 µs | 273 µs | -0.4% | [-1.1%, +0.3%] | - | ~ | device 2.3x faster than the host; whole/own 45.03x |
| `DomainObject/partsOwn/labelAt/float/hostdevice` | 168 µs | 168 µs | +0.1% | [-0.8%, +1.1%] | - | ~ | device 2.3x faster than the host (was 2.0x); whole/own 52.66x |
| `DomainObject/partsWhole/labels/double/hostdevice` | 19.0 ms | 19.1 ms | +0.7% | [+0.4%, +1.0%] | - | ~ | device 2.4x faster than the host (was 2.8x) |
| `DomainObject/partsWhole/labelAt/double/hostdevice` | 11.1 ms | 11.1 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 2.6x faster than the host |
| `DomainObject/partsOwn/labels/double/hostdevice` | 384 µs | 392 µs | +2.0% | [+0.5%, +3.5%] | - | ~ | device 2.7x faster than the host (was 2.4x); whole/own 48.78x |
| `DomainObject/partsOwn/labelAt/double/hostdevice` | 228 µs | 228 µs | -0.0% | [-0.7%, +0.6%] | - | ~ | device 1.6x faster than the host (was 1.5x); whole/own 48.45x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/hostdevice` | 7.99 ms | 8.12 ms | +1.6% | [-1.4%, +4.7%] | +0.0% | ~ | device 12.8x faster than the host |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/hostdevice` | 7.49 ms | 7.49 ms | -0.1% | [-1.8%, +1.7%] | +0.0% | ~ | device 12.8x faster than the host; grid/morton 1.08x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/hostdevice` | 12.2 ms | 12.3 ms | +0.5% | [-0.3%, +1.4%] | +0.0% | ~ | device 10.7x faster than the host (was 11.4x); grid/shuffled 0.66x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/hostdevice` | 206 ms | 207 ms | +0.4% | [-1.5%, +2.4%] | +0.0% | ~ | device 0.5x faster than the host |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/hostdevice` | 153 ms | 151 ms | -1.1% | [-2.4%, +0.2%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.37x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/hostdevice` | 266 ms | 268 ms | +0.9% | [-0.4%, +2.2%] | +0.0% | ~ | device 0.5x faster than the host; grid/shuffled 0.77x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/hostdevice` | 27.0 ms | 27.0 ms | -0.0% | [-0.8%, +0.7%] | +0.0% | ~ | device 4.2x faster than the host (was 5.3x) |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/hostdevice` | 29.1 ms | 29.2 ms | +0.3% | [+0.0%, +0.6%] | +0.0% | ~ | device 3.4x faster than the host; grid/morton 0.92x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/hostdevice` | 61.3 ms | 61.3 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ | device 2.7x faster than the host (was 2.5x); grid/shuffled 0.44x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/hostdevice` | 206 ms | 204 ms | -0.6% | [-4.3%, +3.2%] | +0.0% | ~ | device 0.6x faster than the host (was 0.5x) |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/hostdevice` | 157 ms | 161 ms | +2.0% | [+1.0%, +3.1%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.27x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/hostdevice` | 250 ms | 250 ms | +0.1% | [-0.7%, +0.9%] | +0.0% | ~ | device 0.6x faster than the host; grid/shuffled 0.82x |
| `Fused/csg/signedDistance/float/hostdevice` | 48.2 µs | 48.0 µs | -0.5% | [-1.3%, +0.4%] | - | ~ | device 24.3x faster than the host (was 23.2x); tape/fused 4.78x |
| `Fused/smooth/signedDistance/float/hostdevice` | 49.8 µs | 49.9 µs | +0.2% | [+0.0%, +0.4%] | - | ~ | device 44.2x faster than the host (was 42.9x); tape/fused 7.64x |
| `Fused/chain16/signedDistance/float/hostdevice` | 47.8 µs | 47.9 µs | +0.3% | [+0.2%, +0.4%] | - | ~ | device 9.5x faster than the host (was 10.4x); tape/fused 10.65x |
| `Fused/drilled-mesh/signedDistance/float/hostdevice` | 12.3 ms | 12.3 ms | +0.1% | [-0.8%, +1.0%] | - | ~ | device 9.6x faster than the host; tape/fused 2.54x |
| `Fused/drilled-mesh-tape/signedDistance/float/hostdevice` | 31.2 ms | 31.2 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 4.2x faster than the host |
| `Fused/csg/signedDistance/double/hostdevice` | 809 µs | 810 µs | +0.0% | [+0.0%, +0.1%] | - | ~ | device 1.5x faster than the host (was 1.5x); tape/fused 1.06x |
| `Fused/smooth/signedDistance/double/hostdevice` | 1.55 ms | 1.55 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.6x faster than the host; tape/fused 1.11x |
| `Fused/chain16/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 0.6x faster than the host (was 0.6x); tape/fused 1.01x |
| `Fused/drilled-mesh/signedDistance/double/hostdevice` | 258 ms | 266 ms | +2.8% | [+1.5%, +4.2%] | - | ~ | device 0.5x faster than the host (was 0.5x); tape/fused 1.06x |
| `Fused/drilled-mesh-tape/signedDistance/double/hostdevice` | 279 ms | 280 ms | +0.6% | [-1.0%, +2.3%] | - | ~ | device 0.4x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 6.15 ms | 6.11 ms | -0.6% | [-1.3%, +0.0%] | +0.0% | ~ | device 14.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 6.00 ms | 6.06 ms | +0.9% | [-0.6%, +2.5%] | +0.0% | ~ | device 15.2x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 6.06 ms | 6.07 ms | +0.2% | [-1.0%, +1.3%] | +0.0% | ~ | device 14.5x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 6.20 ms | 6.06 ms | -2.1% | [-3.2%, -1.1%] | +0.0% | ~ | device 14.7x faster than the host; default/this 1.01x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 735 µs | 732 µs | -0.5% | [-0.6%, -0.4%] | +0.0% | ~ | device 3.5x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.83 ms | 1.83 ms | -0.3% | [-0.4%, -0.3%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.40x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.09 ms | 1.09 ms | -0.0% | [-0.4%, +0.3%] | +0.0% | ~ | device 2.4x faster than the host; default/this 0.67x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 854 µs | 855 µs | +0.2% | [-0.4%, +0.7%] | +0.0% | ~ | device 3.0x faster than the host; default/this 0.86x |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 729 µs | 731 µs | +0.2% | [-0.6%, +1.0%] | +0.0% | ~ | device 12.2x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 816 µs | 816 µs | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ | device 10.9x faster than the host; default/this 0.90x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 727 µs | 732 µs | +0.7% | [+0.3%, +1.2%] | +0.0% | ~ | device 12.1x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 722 µs | 723 µs | +0.1% | [-0.9%, +1.0%] | +0.0% | ~ | device 12.1x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 147 ms | 145 ms | -1.6% | [-3.3%, +0.2%] | +0.0% | ~ | device 0.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 146 ms | 145 ms | -0.4% | [-2.0%, +1.2%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 147 ms | 149 ms | +2.0% | [-1.2%, +5.2%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.97x (was 1.00x) |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 145 ms | 147 ms | +1.3% | [-0.8%, +3.4%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.99x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.41 ms | 1.41 ms | +0.4% | [+0.1%, +0.7%] | +0.0% | ~ | device 1.9x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 2.81 ms | 2.82 ms | +0.4% | [-0.1%, +0.9%] | +0.0% | ~ | device 0.9x faster than the host; default/this 0.50x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.97 ms | 1.96 ms | -0.4% | [-0.9%, +0.0%] | +0.0% | ~ | device 1.3x faster than the host; default/this 0.72x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.60 ms | 1.59 ms | -0.4% | [-0.6%, -0.3%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.89x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.24 ms | 7.27 ms | +0.4% | [-0.1%, +0.9%] | +0.0% | ~ | device 1.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.29 ms | 7.27 ms | -0.2% | [-0.5%, +0.2%] | +0.0% | ~ | device 1.2x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.24 ms | 7.23 ms | -0.1% | [-0.7%, +0.5%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.01x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.33 ms | 7.31 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `TriMeshSDF/w4/query-morton/float/hostdevice` | 6.19 ms | 6.21 ms | +0.4% | [-0.1%, +0.9%] | - | ~ | device 15.3x faster than the host |
| `TriMeshSDF/w4/query-random/float/hostdevice` | 11.9 ms | 11.9 ms | +0.6% | [-0.1%, +1.4%] | - | ~ | device 9.9x faster than the host |
| `TriMeshSDF/w4/query-morton/double/hostdevice` | 154 ms | 155 ms | +0.6% | [-2.4%, +3.7%] | - | ~ | device 0.6x faster than the host (was 0.6x) |
| `TriMeshSDF/w4/query-random/double/hostdevice` | 260 ms | 264 ms | +1.5% | [-1.2%, +2.6%] | - | ~ | device 0.5x faster than the host |
| `MeshSDF/query-morton/float/hostdevice` | 24.4 ms | 24.5 ms | +0.3% | [-1.5%, +2.1%] | - | ~ | device 4.1x faster than the host (was 4.2x) |
| `MeshSDF/query-random/float/hostdevice` | 58.8 ms | 58.9 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 2.5x faster than the host |
| `MeshSDF/query-morton/double/hostdevice` | 160 ms | 161 ms | +1.0% | [-0.8%, +2.7%] | - | ~ | device 0.6x faster than the host |
| `MeshSDF/query-random/double/hostdevice` | 242 ms | 242 ms | +0.1% | [-1.5%, +1.7%] | - | ~ | device 0.6x faster than the host |
| `MeshBuild/armadillo/build-morton/float/hostdevice` | - | - | - | - | - | new |  |
| `MeshBuild/armadillo/query-morton-morton/float/hostdevice` | - | - | - | - | - | new |  |
| `MeshBuild/armadillo/query-morton-random/float/hostdevice` | - | - | - | - | - | new |  |
| `MeshBuild/armadillo/build-morton/double/hostdevice` | - | - | - | - | - | new |  |
| `MeshBuild/armadillo/query-morton-morton/double/hostdevice` | - | - | - | - | - | new |  |
| `MeshBuild/armadillo/query-morton-random/double/hostdevice` | - | - | - | - | - | new |  |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.04 ms | 2.04 ms | -0.5% | [-0.6%, -0.4%] | - | ~ | device 4.2x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.44 ms | 3.46 ms | +0.3% | [+0.2%, +0.4%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.03 ms | 6.07 ms | +0.7% | [+0.5%, +0.8%] | - | ~ | device 3.9x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.8 ms | 63.8 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 3.2x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 92.0 ms | 94.6 ms | +2.8% | [+1.4%, +4.3%] | - | ~ | device 2.3x faster than the host (was 2.8x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 235 ms | 236 ms | +0.6% | [-0.8%, +2.0%] | - | ~ | device 3.6x faster than the host (was 3.7x) |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 18.4 ms | 18.3 ms | -0.4% | [-0.9%, +0.1%] | - | ~ | device 2.7x faster than the host (was 3.0x); tape/fused 3.49x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 20.2 ms | 20.4 ms | +0.9% | [-0.1%, +1.8%] | - | ~ | device 2.8x faster than the host; tape/fused 4.64x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 49.7 ms | 49.5 ms | -0.4% | [-1.6%, +0.9%] | - | ~ | device 5.0x faster than the host; tape/fused 4.77x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 20.9 ms | 21.0 ms | +0.6% | [-3.2%, +5.9%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 38.7 ms | 37.9 ms | -2.1% | [-4.1%, -0.0%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 40.4 ms | 40.1 ms | -0.9% | [-2.2%, +0.5%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 534 ms | 540 ms | +1.2% | [-1.3%, +3.7%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 852 ms | 851 ms | -0.1% | [-0.8%, +0.6%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.96 s | 1.99 s | +1.6% | [-1.1%, +4.4%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 190 ms | 181 ms | -4.5% | [-9.7%, +1.2%] | - | ~ | device 0.3x faster than the host (was 0.3x); tape/fused 2.98x (was 2.81x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 290 ms | 282 ms | -2.8% | [-4.2%, -1.5%] | - | ~ | device 0.2x faster than the host (was 0.2x); tape/fused 3.02x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 505 ms | 487 ms | -3.6% | [-6.8%, -0.3%] | - | faster | device 0.5x faster than the host (was 0.6x); tape/fused 4.08x (was 3.88x) |
| `MeshClosestPoint/tri/closestPoint/float/hostdevice` | 12.0 ms | 12.0 ms | -0.4% | [-1.1%, +0.3%] | - | ~ | device 9.8x faster than the host |
| `MeshClosestPoint/mesh/closestPoint/float/hostdevice` | 59.2 ms | 59.4 ms | +0.3% | [+0.2%, +0.5%] | - | ~ | device 2.6x faster than the host (was 2.5x) |
| `MeshClosestPoint/tri/closestPoint/double/hostdevice` | 259 ms | 260 ms | +0.3% | [-0.7%, +1.3%] | - | ~ | device 0.5x faster than the host |
| `MeshClosestPoint/mesh/closestPoint/double/hostdevice` | 238 ms | 244 ms | +2.3% | [-0.3%, +5.0%] | - | ~ | device 0.6x faster than the host |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.27 ms | 1.27 ms | -0.2% | [-0.7%, +0.3%] | - | ~ | device 8.8x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.27 ms | 1.27 ms | +0.1% | [-0.6%, +0.7%] | - | ~ | device 8.8x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.13 ms | 2.13 ms | -0.0% | [-0.9%, +0.8%] | - | ~ | device 5.4x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.50 ms | 3.49 ms | -0.3% | [-0.5%, -0.2%] | - | ~ | device 5.6x faster than the host; mesh/tape 0.36x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.38 ms | 2.37 ms | -0.1% | [-0.2%, -0.1%] | - | ~ | device 5.0x faster than the host; mesh/tape 0.53x |
| `MeshTape/tape/frame/float/hostdevice` | 4.05 ms | 4.06 ms | +0.3% | [-0.3%, +0.8%] | - | ~ | device 3.7x faster than the host; mesh/tape 0.52x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.73 ms | 3.73 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 5.4x faster than the host; mesh/view 0.34x |
| `MeshTape/view/frame/float/hostdevice` | 5.34 ms | 5.32 ms | -0.4% | [-0.5%, -0.2%] | - | ~ | device 3.1x faster than the host; mesh/view 0.40x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 28.0 ms | 28.0 ms | -0.1% | [-1.0%, +0.8%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 28.0 ms | 28.1 ms | +0.1% | [-0.0%, +0.1%] | - | ~ | device 0.4x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 24.3 ms | 24.2 ms | -0.4% | [-1.2%, +0.4%] | - | ~ | device 0.5x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.2 ms | 40.2 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 0.5x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 28.2 ms | 28.3 ms | +0.4% | [+0.1%, +0.7%] | - | ~ | device 0.4x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 30.9 ms | 31.0 ms | +0.3% | [+0.0%, +0.6%] | - | ~ | device 0.6x faster than the host (was 0.5x); mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 40.3 ms | 40.3 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 0.5x faster than the host; mesh/view 0.69x |
| `MeshTape/view/frame/double/hostdevice` | 34.0 ms | 33.7 ms | -0.7% | [-2.0%, +0.7%] | - | ~ | device 0.5x faster than the host; mesh/view 0.72x |
| `PointCloudBVH/uniform/closest-morton/float/hostdevice` | 679 µs | 680 µs | +0.1% | [-0.3%, +0.5%] | - | ~ | device 11.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/float/hostdevice` | 1.81 ms | 1.82 ms | +0.4% | [-0.0%, +0.9%] | - | ~ | device 5.7x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/float/hostdevice` | 995 µs | 995 µs | -0.0% | [-0.3%, +0.2%] | - | ~ | device 9.4x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/float/hostdevice` | 4.61 ms | 4.61 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/float/hostdevice` | 2.97 ms | 2.97 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/uniform/closest-morton/double/hostdevice` | 7.09 ms | 7.05 ms | -0.5% | [-0.8%, -0.2%] | - | ~ | device 1.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/double/hostdevice` | 7.80 ms | 7.81 ms | +0.0% | [-0.5%, +0.5%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/double/hostdevice` | 13.4 ms | 13.3 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 0.8x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/double/hostdevice` | 20.9 ms | 20.9 ms | -0.1% | [-0.1%, -0.1%] | - | ~ | device 1.3x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/double/hostdevice` | 11.9 ms | 11.9 ms | -0.1% | [-0.6%, +0.5%] | - | ~ | device 1.4x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/float/hostdevice` | 1.47 ms | 1.46 ms | -0.7% | [-2.2%, +0.8%] | - | ~ | device 6.4x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/float/hostdevice` | 3.88 ms | 3.88 ms | +0.2% | [-0.3%, +0.7%] | - | ~ | device 3.3x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/float/hostdevice` | 524 µs | 524 µs | -0.0% | [-0.5%, +0.5%] | - | ~ | device 15.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/float/hostdevice` | 4.56 ms | 4.49 ms | -1.5% | [-1.9%, -1.1%] | - | ~ | device 6.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/float/hostdevice` | 4.19 ms | 4.26 ms | +1.6% | [+0.8%, +2.4%] | - | ~ | device 5.3x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/double/hostdevice` | 8.09 ms | 8.10 ms | +0.2% | [-1.1%, +1.5%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/double/hostdevice` | 15.8 ms | 15.9 ms | +0.4% | [+0.1%, +0.7%] | - | ~ | device 0.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/double/hostdevice` | 4.00 ms | 4.00 ms | +0.1% | [-0.2%, +0.5%] | - | ~ | device 2.1x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/double/hostdevice` | 17.4 ms | 17.4 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 1.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/double/hostdevice` | 15.1 ms | 14.9 ms | -1.2% | [-2.3%, -0.1%] | - | ~ | device 1.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/float/hostdevice` | 1.57 ms | 1.58 ms | +0.2% | [-0.3%, +0.7%] | - | ~ | device 10.4x faster than the host |
| `PointCloudBVH/sphere/closest-random/float/hostdevice` | 4.59 ms | 4.58 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/float/hostdevice` | 828 µs | 831 µs | +0.4% | [-0.3%, +1.0%] | - | ~ | device 10.3x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/float/hostdevice` | 2.86 ms | 2.86 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 6.9x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/float/hostdevice` | 4.13 ms | 4.14 ms | +0.2% | [-0.4%, +0.8%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/double/hostdevice` | 16.5 ms | 16.5 ms | -0.1% | [-0.7%, +0.6%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/closest-random/double/hostdevice` | 21.1 ms | 21.1 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 1.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/double/hostdevice` | 8.94 ms | 8.94 ms | -0.0% | [-0.4%, +0.3%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/double/hostdevice` | 14.5 ms | 14.6 ms | +0.1% | [+0.1%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/double/hostdevice` | 20.2 ms | 20.1 ms | -0.1% | [-1.5%, +1.3%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/float/hostdevice` | 2.77 ms | 2.75 ms | -0.8% | [-2.6%, +1.2%] | - | ~ | device 4.6x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/float/hostdevice` | 6.72 ms | 6.72 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 2.3x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/float/hostdevice` | 1.38 ms | 1.39 ms | +0.7% | [+0.2%, +1.2%] | - | ~ | device 6.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/float/hostdevice` | 2.73 ms | 2.72 ms | -0.5% | [-0.7%, -0.3%] | - | ~ | device 7.9x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/float/hostdevice` | 6.37 ms | 6.41 ms | +0.5% | [-0.5%, +1.5%] | - | ~ | device 3.0x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/double/hostdevice` | 33.8 ms | 33.9 ms | +0.2% | [-0.7%, +1.1%] | - | ~ | device 0.4x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/double/hostdevice` | 68.6 ms | 68.5 ms | -0.2% | [-0.4%, +0.0%] | - | ~ | device 0.2x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/double/hostdevice` | 18.4 ms | 18.5 ms | +0.3% | [-0.1%, +0.8%] | - | ~ | device 0.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/double/hostdevice` | 20.7 ms | 20.8 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 1.0x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/double/hostdevice` | 38.3 ms | 38.6 ms | +0.8% | [+0.4%, +1.1%] | - | ~ | device 0.5x faster than the host |
| `PointCloudBVHBuild/uniform/build/float/hostdevice` | 7.87 ms | 7.88 ms | +0.2% | [-0.4%, +0.7%] | +0.0% | ~ | device 5.9x faster than the host |
| `PointCloudBVHBuild/uniform/rebuild/float/hostdevice` | 4.77 ms | 4.76 ms | -0.3% | [-0.6%, +0.0%] | +0.0% | ~ | device 7.2x faster than the host |
| `PointCloudBVHBuild/uniform/build/double/hostdevice` | 7.93 ms | 7.95 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ | device 5.8x faster than the host |
| `PointCloudBVHBuild/uniform/rebuild/double/hostdevice` | 5.32 ms | 5.34 ms | +0.4% | [+0.1%, +0.6%] | +0.0% | ~ | device 7.0x faster than the host |
| `QueryOrder/random/mortonOrder/float/hostdevice` | 7.23 ms | 7.23 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 8.1x faster than the host |
| `QueryOrder/armadillo/distance-arrived/float/hostdevice` | 5.73 ms | 5.69 ms | -0.7% | [-1.4%, -0.0%] | +0.0% | ~ | device 8.0x faster than the host |
| `QueryOrder/armadillo/distance-ordered/float/hostdevice` | 5.03 ms | 5.05 ms | +0.3% | [-1.0%, +1.7%] | +0.0% | ~ | device 7.9x faster than the host; arrived/ordered 1.13x |
| `QueryOrder/random/mortonOrder/double/hostdevice` | 7.92 ms | 7.93 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 7.5x faster than the host |
| `QueryOrder/armadillo/distance-arrived/double/hostdevice` | 104 ms | 102 ms | -1.4% | [-2.2%, -0.6%] | +0.0% | ~ | device 0.5x faster than the host |
| `QueryOrder/armadillo/distance-ordered/double/hostdevice` | 74.2 ms | 71.2 ms | -4.0% | [-8.3%, +0.4%] | +0.0% | ~ | device 0.6x faster than the host (was 0.5x); arrived/ordered 1.44x |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 662 µs | 664 µs | +0.2% | [-0.3%, +0.8%] | - | ~ | device 12.2x faster than the host; hand/api 0.92x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.27 ms | 1.27 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 8.7x faster than the host (was 9.2x); hand/api 0.93x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 611 µs | 609 µs | -0.3% | [-0.6%, -0.0%] | - | ~ | device 12.1x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.19 ms | 1.19 ms | -0.6% | [-1.3%, -0.0%] | - | ~ | device 8.5x faster than the host |
| `Ray/mesh/intersects-morton/float/hostdevice` | 569 µs | 575 µs | +1.1% | [+0.7%, +1.5%] | - | ~ | device 10.5x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.08 ms | 1.09 ms | +0.2% | [-0.6%, +0.9%] | - | ~ | device 7.6x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.16 ms | 1.16 ms | -0.0% | [-0.5%, +0.5%] | - | ~ | device 7.4x faster than the host; triangles/polygons 0.57x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.46 ms | 2.46 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 5.4x faster than the host; triangles/polygons 0.52x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.04 ms | 1.04 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 7.6x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.15 ms | 2.15 ms | -0.0% | [-0.4%, +0.4%] | - | ~ | device 5.8x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 611 µs | 615 µs | +0.7% | [-4.2%, +5.9%] | - | ~ | device 2.4x faster than the host; tape/fused 1.19x |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 727 µs | 728 µs | +0.1% | [-0.6%, +0.7%] | - | ~ | device 2.5x faster than the host; tape/fused 1.22x |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 731 µs | 735 µs | +0.4% | [+0.2%, +0.7%] | - | ~ | device 3.3x faster than the host |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 886 µs | 887 µs | +0.1% | [-0.1%, +0.3%] | - | ~ | device 3.3x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 17.3 ms | 17.4 ms | +0.6% | [-0.4%, +1.5%] | - | ~ | device 0.5x faster than the host; hand/api 0.96x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 28.0 ms | 28.0 ms | +0.1% | [-0.5%, +0.7%] | - | ~ | device 0.4x faster than the host; hand/api 0.97x |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 16.9 ms | 16.8 ms | -0.7% | [-1.4%, +0.1%] | - | ~ | device 0.5x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 27.2 ms | 27.2 ms | -0.1% | [-0.4%, +0.3%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh/intersects-morton/double/hostdevice` | 14.5 ms | 14.6 ms | +0.4% | [-0.2%, +1.0%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 24.2 ms | 23.9 ms | -1.0% | [-1.8%, -0.1%] | - | ~ | device 0.4x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 15.2 ms | 15.3 ms | +0.5% | [+0.1%, +0.9%] | - | ~ | device 0.6x faster than the host; triangles/polygons 1.14x |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 22.5 ms | 22.5 ms | +0.2% | [-0.1%, +0.6%] | - | ~ | device 0.6x faster than the host; triangles/polygons 1.24x |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 13.2 ms | 13.2 ms | -0.2% | [-1.0%, +0.7%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 20.1 ms | 20.1 ms | +0.3% | [-0.1%, +0.7%] | - | ~ | device 0.6x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.25 ms | 1.24 ms | -0.4% | [-1.0%, +0.1%] | - | ~ | device 1.3x faster than the host; tape/fused 1.13x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.37 ms | 2.38 ms | +0.6% | [-0.2%, +1.4%] | - | ~ | device 0.8x faster than the host; tape/fused 1.05x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.41 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 1.9x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.51 ms | -0.3% | [-0.7%, -0.0%] | - | ~ | device 1.2x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.55 ms | 2.55 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 2.9x faster than the host; marched/traced 3.52x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.98 ms | 2.99 ms | +0.2% | [-0.2%, +0.6%] | - | ~ | device 2.7x faster than the host; marched/traced 4.64x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 9.00 ms | 8.99 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 4.2x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.9 ms | 13.9 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 3.1x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.42 ms | 2.43 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 2.6x faster than the host; marched/traced 12.24x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 6.15 ms | 6.15 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.3x faster than the host; marched/traced 9.16x |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 29.9 ms | 29.7 ms | -0.4% | [-0.7%, -0.1%] | - | ~ | device 2.3x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 56.4 ms | 56.3 ms | -0.2% | [-0.2%, -0.1%] | - | ~ | device 2.0x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.77 ms | 5.78 ms | +0.1% | [-0.3%, +0.6%] | - | ~ | device 1.5x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 9.78 ms | 9.76 ms | -0.2% | [-0.3%, +0.0%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 6.15 ms | 6.20 ms | +0.8% | [+0.6%, +1.0%] | - | ~ | device 1.2x faster than the host (was 1.1x); marched/traced 25.64x (was 26.55x) |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.6 ms | 10.6 ms | +0.0% | [-0.2%, +0.3%] | - | ~ | device 0.8x faster than the host (was 0.7x); marched/traced 24.24x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 163 ms | 159 ms | -2.6% | [-4.1%, -1.0%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 257 ms | 257 ms | +0.1% | [-1.3%, +1.5%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.78 ms | 4.78 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.4x faster than the host; marched/traced 23.66x |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.3 ms | 12.3 ms | -0.3% | [-0.3%, -0.2%] | - | ~ | device 0.7x faster than the host; marched/traced 17.39x |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 111 ms | 113 ms | +2.3% | [-0.5%, +5.2%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 215 ms | 214 ms | -0.2% | [-2.1%, +1.7%] | - | ~ | device 0.5x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 16.8 ms | 16.8 ms | +0.2% | [-0.7%, +1.0%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 23.5 ms | 23.5 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 0.6x faster than the host |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 659 µs | 663 µs | +0.5% | [-1.6%, +2.7%] | - | ~ | device 12.2x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.27 ms | 1.26 ms | -0.6% | [-1.7%, +0.5%] | - | ~ | device 8.8x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 662 µs | 662 µs | -0.0% | [-0.6%, +0.6%] | - | ~ | device 12.2x faster than the host; hit/crossing 1.00x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.27 ms | 1.26 ms | -0.3% | [-0.8%, +0.2%] | - | ~ | device 8.7x faster than the host; hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 695 µs | 696 µs | +0.2% | [-0.0%, +0.4%] | - | ~ | device 3.7x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 875 µs | 880 µs | +0.6% | [+0.3%, +0.8%] | - | ~ | device 3.4x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 593 µs | 594 µs | +0.1% | [+0.0%, +0.2%] | - | ~ | device 3.4x faster than the host; hit/crossing 1.17x |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 618 µs | 618 µs | -0.0% | [-0.3%, +0.3%] | - | ~ | device 3.8x faster than the host; hit/crossing 1.42x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.68 ms | 4.69 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 6.9x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.2 ms | 10.2 ms | -0.2% | [-0.4%, +0.0%] | - | ~ | device 4.0x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.09 ms | 4.09 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 6.9x faster than the host; hit/crossing 1.15x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 8.92 ms | 8.91 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 4.1x faster than the host; hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 58.4 ms | 56.8 ms | -2.8% | [-3.4%, -2.1%] | - | ~ | device 3.4x faster than the host (was 3.0x) |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 83.4 ms | 83.3 ms | -0.1% | [-1.5%, +1.2%] | - | ~ | device 2.4x faster than the host (was 2.2x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 47.9 ms | 47.5 ms | -0.7% | [-1.9%, +0.5%] | - | ~ | device 3.0x faster than the host; hit/crossing 1.20x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 62.4 ms | 62.7 ms | +0.3% | [-0.9%, +1.6%] | - | ~ | device 2.5x faster than the host (was 2.7x); hit/crossing 1.33x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 17.3 ms | 17.3 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 0.5x faster than the host |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 27.9 ms | 28.0 ms | +0.4% | [-0.2%, +1.1%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 17.3 ms | 17.4 ms | +0.8% | [+0.4%, +1.3%] | - | ~ | device 0.5x faster than the host; hit/crossing 0.99x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 28.0 ms | 27.9 ms | -0.2% | [-0.8%, +0.4%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.40 ms | 1.41 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 1.9x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.52 ms | 2.51 ms | -0.4% | [-0.7%, -0.1%] | - | ~ | device 1.3x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.12 ms | 1.12 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 1.8x faster than the host; hit/crossing 1.26x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.17 ms | 1.17 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 2.1x faster than the host; hit/crossing 2.14x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 63.8 ms | 64.1 ms | +0.3% | [-0.0%, +0.7%] | - | ~ | device 0.5x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 120 ms | 121 ms | +0.3% | [-0.9%, +1.5%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 57.8 ms | 57.7 ms | -0.3% | [-0.5%, +0.0%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.11x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 109 ms | 110 ms | +0.3% | [-1.3%, +1.9%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.10x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 470 ms | 490 ms | +4.2% | [-2.6%, +11.4%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 716 ms | 717 ms | +0.3% | [-1.7%, +2.3%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 382 ms | 383 ms | +0.3% | [-5.1%, +6.0%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.28x (was 1.23x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 534 ms | 522 ms | -2.2% | [-4.2%, -0.2%] | - | ~ | device 0.3x faster than the host; hit/crossing 1.37x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.64 ms | 3.52 ms | -3.1% | [-3.5%, -2.7%] | - | faster | device 0.9x faster than the host; marched/traced 3.42x (was 3.31x) |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.75 ms | 4.83 ms | +1.8% | [+1.0%, +2.7%] | - | ~ | device 0.7x faster than the host; marched/traced 5.52x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.0 ms | 12.1 ms | +0.3% | [-0.5%, +1.2%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.7 ms | 26.7 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.25 ms | 1.26 ms | +0.4% | [-0.2%, +0.9%] | - | ~ | device 1.7x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.83 ms | 1.83 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 1.2x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 92.6 µs | 93.5 µs | +1.0% | [-0.0%, +2.0%] | - | ~ | device 8.2x faster than the host (was 8.0x) |
| `RayParticles/armadillo/step-random/float/hostdevice` | 144 µs | 143 µs | -0.9% | [-1.5%, -0.3%] | - | ~ | device 6.5x faster than the host (was 6.3x) |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 822 µs | 820 µs | -0.3% | [-0.7%, +0.2%] | - | ~ | device 2.9x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 961 µs | 960 µs | -0.1% | [-0.3%, +0.1%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 36.5 ms | 35.2 ms | -3.5% | [-8.0%, +1.3%] | - | ~ | device 0.1x faster than the host (was 0.1x); marched/traced 3.46x (was 3.35x) |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 35.9 ms | 35.8 ms | -0.3% | [-1.5%, +0.9%] | - | ~ | device 0.1x faster than the host; marched/traced 6.54x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 123 ms | 122 ms | -0.4% | [-0.9%, +0.1%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 234 ms | 234 ms | +0.2% | [-0.7%, +1.0%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 16.0 ms | 16.0 ms | +0.4% | [-6.9%, +7.9%] | - | ~ | device 0.1x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 21.2 ms | 21.3 ms | +0.7% | [-0.7%, +2.2%] | - | ~ | device 0.1x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.06 ms | 1000 µs | -5.2% | [-7.5%, -2.9%] | - | faster | device 0.8x faster than the host (was 0.7x) |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.20 ms | 2.21 ms | +0.4% | [-0.2%, +1.0%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 6.00 ms | 6.00 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.71 ms | 6.71 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 23.0 ms | 23.2 ms | +0.8% | [-0.8%, +2.4%] | - | ~ | device 2.0x faster than the host; marched/traced 2.70x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.4 ms | 28.4 ms | -0.2% | [-1.2%, +0.9%] | - | ~ | device 1.7x faster than the host; marched/traced 3.69x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 63.0 ms | 62.8 ms | -0.4% | [-1.2%, +0.3%] | - | ~ | device 3.5x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 105 ms | 105 ms | -0.7% | [-3.2%, +1.8%] | - | ~ | device 2.3x faster than the host (was 2.5x) |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 13.8 ms | 14.0 ms | +1.0% | [+0.2%, +1.7%] | - | ~ | device 3.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.5 ms | 17.4 ms | -0.4% | [-0.6%, -0.1%] | - | ~ | device 2.8x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 293 ms | 301 ms | +2.8% | [+1.7%, +3.8%] | - | ~ | device 0.2x faster than the host; marched/traced 1.86x (was 1.92x) |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 349 ms | 344 ms | -1.3% | [-2.3%, -0.3%] | - | ~ | device 0.2x faster than the host; marched/traced 2.86x |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 563 ms | 561 ms | -0.4% | [-2.4%, +1.7%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 1.00 s | 985 ms | -1.8% | [-2.8%, -0.7%] | - | ~ | device 0.2x faster than the host (was 0.4x) |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 191 ms | 182 ms | -4.5% | [-5.1%, -3.8%] | - | faster | device 0.3x faster than the host (was 0.3x) |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 239 ms | 236 ms | -1.0% | [-3.6%, +1.7%] | - | ~ | device 0.2x faster than the host |
| `Regions/particles/region/float/hostdevice` | 2.76 ms | 2.77 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 2.6x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.67 ms | 3.67 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 3.5x faster than the host |
| `Regions/particles/regionByRegion/float/hostdevice` | 91.9 ms | 92.1 ms | +0.2% | [-0.3%, +0.7%] | - | ~ | device 3.1x faster than the host (was 3.5x); one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/hostdevice` | 3.75 ms | 3.75 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 3.5x faster than the host |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 7.56 ms | 7.55 ms | -0.1% | [-0.2%, -0.1%] | - | ~ | device 2.0x faster than the host |
| `Regions/assembly/firstHit/float/hostdevice` | 5.99 ms | 5.98 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 1.3x faster than the host; regions/hit 1.26x |
| `Regions/particles/region/double/hostdevice` | 3.95 ms | 3.93 ms | -0.6% | [-1.3%, +0.1%] | - | ~ | device 1.9x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.76 ms | 5.77 ms | +0.2% | [-0.0%, +0.5%] | - | ~ | device 2.2x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 120 ms | 121 ms | +0.5% | [+0.0%, +1.1%] | - | ~ | device 3.0x faster than the host (was 2.5x); one-pass/each 0.05x |
| `Regions/particles/domainLabels/double/hostdevice` | 5.85 ms | 5.86 ms | +0.3% | [-0.8%, +1.4%] | - | ~ | device 2.3x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 14.9 ms | 14.9 ms | -0.4% | [-0.7%, -0.2%] | - | ~ | device 1.0x faster than the host |
| `Regions/assembly/firstHit/double/hostdevice` | 12.1 ms | 12.1 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 0.7x faster than the host; regions/hit 1.23x |
| `Render/csg/frame/float/hostdevice` | 2.59 ms | 2.59 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.57 ms | 2.58 ms | +0.1% | [-0.2%, +0.3%] | - | ~ | device 2.7x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.10 ms | 2.13 ms | +1.4% | [+0.2%, +2.7%] | - | ~ | device 5.4x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.74 ms | 5.74 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.73 ms | 5.74 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 24.4 ms | 24.1 ms | -1.0% | [-2.6%, +0.7%] | - | ~ | device 0.5x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.3 ms | +0.3% | [+0.1%, +0.6%] | - | ~ | device 2.2x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.4 ms | 34.4 ms | +0.2% | [+0.1%, +0.4%] | - | ~ | device 1.2x faster than the host (was 1.1x) |
| `SphereCloudBVH/polydisperse/closest-morton/float/hostdevice` | 890 µs | 885 µs | -0.6% | [-1.4%, +0.1%] | +0.0% | ~ | device 10.5x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/float/hostdevice` | 2.65 ms | 2.65 ms | -0.0% | [-0.4%, +0.4%] | +0.0% | ~ | device 4.8x faster than the host |
| `SphereCloudBVH/polydisperse/build/float/hostdevice` | 8.66 ms | 8.64 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | device 5.6x faster than the host (was 6.1x) |
| `SphereCloudBVH/polydisperse/rebuild/float/hostdevice` | 5.18 ms | 5.19 ms | +0.3% | [+0.2%, +0.3%] | +0.0% | ~ | device 6.8x faster than the host |
| `SphereCloudBVH/polydisperse/closest-morton/double/hostdevice` | 13.1 ms | 13.1 ms | -0.2% | [-0.5%, +0.2%] | +0.0% | ~ | device 0.8x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/double/hostdevice` | 14.4 ms | 14.4 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ | device 1.0x faster than the host |
| `SphereCloudBVH/polydisperse/build/double/hostdevice` | 9.08 ms | 9.07 ms | -0.1% | [-0.3%, +0.0%] | +0.0% | ~ | device 5.7x faster than the host |
| `SphereCloudBVH/polydisperse/rebuild/double/hostdevice` | 6.18 ms | 6.17 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ | device 6.6x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 2.95 ms | 2.95 ms | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ | device 4.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.74 ms | 4.74 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ | device 3.1x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.7 ms | 16.7 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ | device 3.4x faster than the host; tape/fused 1.37x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.2 ms | 24.2 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ | device 2.5x faster than the host; tape/fused 1.26x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 22.9 ms | 22.9 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ | device 2.5x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.5 ms | 30.4 ms | -0.2% | [-0.2%, -0.1%] | +0.0% | ~ | device 2.0x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 41.5 ms | 41.3 ms | -0.5% | [-1.4%, +0.5%] | +0.0% | ~ | device 0.3x faster than the host (was 0.3x) |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 42.9 ms | 42.9 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ | device 0.4x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 116 ms | 117 ms | +0.9% | [-2.9%, +4.9%] | +0.0% | ~ | device 0.5x faster than the host; tape/fused 1.04x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 118 ms | 116 ms | -1.5% | [-2.0%, -1.0%] | +0.0% | ~ | device 0.6x faster than the host; tape/fused 1.07x |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 121 ms | 121 ms | +0.3% | [-2.0%, +2.7%] | +0.0% | ~ | device 0.5x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 123 ms | 124 ms | +1.3% | [+1.1%, +1.5%] | +0.0% | ~ | device 0.6x faster than the host |
| `SphereContacts/polydisperse/force-morton/float/hostdevice` | 1.59 ms | 1.59 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ | device 10.7x faster than the host |
| `SphereContacts/polydisperse/force-morton/double/hostdevice` | 31.1 ms | 31.1 ms | +0.2% | [+0.1%, +0.2%] | +0.0% | ~ | device 0.6x faster than the host |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 9.31 ms | 9.29 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 11.3x faster than the host |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.89 ms | 5.90 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 10.1x faster than the host; surface/leaf 1.57x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 96.9 ms | 95.8 ms | -1.2% | [-2.1%, -0.2%] | - | ~ | device 4.1x faster than the host (was 3.7x) |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 63.5 ms | 63.4 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 3.2x faster than the host (was 3.5x); surface/leaf 1.51x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 29.4 ms | 29.5 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 4.0x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 9.90 ms | 9.91 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 4.0x faster than the host; surface/hit 2.97x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.1 ms | 59.1 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 1.8x faster than the host |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 38.9 ms | 38.9 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 1.6x faster than the host (was 1.5x); surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 788 ms | 783 ms | -0.7% | [-1.0%, -0.4%] | - | ~ | device 0.5x faster than the host (was 0.5x) |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 532 ms | 527 ms | -1.0% | [-1.4%, -0.7%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.49x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 313 ms | 307 ms | -1.8% | [-2.8%, -0.7%] | - | ~ | device 0.4x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 118 ms | 118 ms | -0.7% | [-1.0%, -0.3%] | - | ~ | device 0.4x faster than the host; surface/hit 2.61x |
| `Tape/csg/signedDistance/float/hostdevice` | 229 µs | 229 µs | -0.0% | [-0.1%, +0.1%] | - | ~ | device 10.8x faster than the host |
| `Tape/csg-handwritten/signedDistance/float/hostdevice` | 48.0 µs | 47.8 µs | -0.5% | [-0.8%, -0.1%] | - | ~ | device 23.0x faster than the host (was 23.8x) |
| `Tape/smooth/signedDistance/float/hostdevice` | 381 µs | 381 µs | +0.1% | [-0.0%, +0.3%] | - | ~ | device 12.0x faster than the host |
| `Tape/union64/signedDistance/float/hostdevice` | 1.63 ms | 1.63 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 8.7x faster than the host |
| `Tape/sphere/signedDistance/float/hostdevice` | 75.4 µs | 75.3 µs | -0.3% | [-0.4%, -0.1%] | - | ~ | device 6.9x faster than the host (was 7.5x) |
| `Tape/sphere-handwritten/signedDistance/float/hostdevice` | 47.6 µs | 47.6 µs | -0.0% | [-0.2%, +0.1%] | - | ~ | device 4.8x faster than the host (was 5.5x) |
| `Tape/sphere/signedDistance-x16/float/hostdevice` | 653 µs | 653 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 10.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/float/hostdevice` | 133 µs | 134 µs | +1.1% | [-0.2%, +2.3%] | - | ~ | device 11.7x faster than the host |
| `Tape/chain16/signedDistance/float/hostdevice` | 511 µs | 511 µs | -0.1% | [-0.4%, +0.2%] | - | ~ | device 7.0x faster than the host |
| `Tape/chain16-handwritten/signedDistance/float/hostdevice` | 47.9 µs | 48.0 µs | +0.1% | [-0.7%, +0.8%] | - | ~ | device 28.0x faster than the host |
| `Tape/csg/signedDistance/double/hostdevice` | 859 µs | 858 µs | -0.1% | [-0.1%, -0.0%] | - | ~ | device 3.1x faster than the host |
| `Tape/csg-handwritten/signedDistance/double/hostdevice` | 810 µs | 811 µs | +0.1% | [-0.0%, +0.2%] | - | ~ | device 1.5x faster than the host |
| `Tape/smooth/signedDistance/double/hostdevice` | 1.73 ms | 1.73 ms | -0.1% | [-0.2%, -0.1%] | - | ~ | device 2.8x faster than the host |
| `Tape/union64/signedDistance/double/hostdevice` | 6.65 ms | 6.65 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 2.0x faster than the host |
| `Tape/sphere/signedDistance/double/hostdevice` | 192 µs | 192 µs | -0.1% | [-0.1%, -0.0%] | - | ~ | device 3.0x faster than the host (was 2.7x) |
| `Tape/sphere-handwritten/signedDistance/double/hostdevice` | 163 µs | 163 µs | -0.1% | [-0.2%, -0.1%] | - | ~ | device 1.8x faster than the host (was 1.8x) |
| `Tape/sphere/signedDistance-x16/double/hostdevice` | 2.78 ms | 2.78 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 2.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/double/hostdevice` | 2.50 ms | 2.50 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `Tape/chain16/signedDistance/double/hostdevice` | 2.12 ms | 2.12 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 1.8x faster than the host |
| `Tape/chain16-handwritten/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.0x faster than the host (was 0.9x) |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/hostdevice` | 1.68 ms | 1.67 ms | -0.5% | [-0.8%, -0.3%] | - | ~ | device 7.9x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/hostdevice` | 3.82 ms | 3.82 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 10.6x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/hostdevice` | 6.52 ms | 6.52 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/hostdevice` | 17.8 ms | 17.8 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 2.4x faster than the host (was 3.1x) |
| `Weld/particles/region/float/hostdevice` | 3.48 ms | 3.48 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 2.3x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 4.30 ms | 4.29 ms | -0.3% | [-0.9%, +0.4%] | - | ~ | device 3.2x faster than the host |
| `Weld/blocks/region/float/hostdevice` | 206 µs | 204 µs | -0.6% | [-1.2%, -0.1%] | - | ~ | device 2.0x faster than the host |
| `Weld/blocks/closestSurface/float/hostdevice` | 842 µs | 840 µs | -0.2% | [-0.4%, +0.0%] | - | ~ | device 1.1x faster than the host |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.19 ms | 2.20 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 1.8x faster than the host |
| `Weld/particles/region/double/hostdevice` | 5.13 ms | 5.13 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.6x faster than the host |
| `Weld/particles/regionDistances/double/hostdevice` | 6.92 ms | 6.97 ms | +0.7% | [-0.7%, +2.0%] | - | ~ | device 2.0x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 265 µs | 264 µs | -0.4% | [-0.9%, -0.0%] | - | ~ | device 1.4x faster than the host (was 1.5x) |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.21 ms | 1.21 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 0.7x faster than the host (was 0.7x) |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.51 ms | 3.50 ms | -0.2% | [-0.4%, -0.0%] | - | ~ | device 1.2x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/hostdevice` | 988 µs | 993 µs | +0.5% | [+0.1%, +0.8%] | - | ~ | device 7.2x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/hostdevice` | 517 µs | 519 µs | +0.4% | [+0.1%, +0.7%] | - | ~ | device 5.2x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/hostdevice` | 618 µs | 621 µs | +0.4% | [-0.1%, +0.9%] | - | ~ | device 6.2x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/hostdevice` | 258 µs | 259 µs | +0.3% | [+0.2%, +0.4%] | - | ~ | device 6.0x faster than the host |
| `WeldedUnion/blocks-bvh/firstHit/float/hostdevice` | 23.9 ms | 23.8 ms | -0.2% | [-0.9%, +0.5%] | - | ~ | device 0.5x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/hostdevice` | 3.61 ms | 3.62 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 1.9x faster than the host |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/hostdevice` | 1.61 ms | 1.61 ms | +0.2% | [-0.4%, +0.9%] | - | ~ | device 1.6x faster than the host |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/hostdevice` | 2.18 ms | 2.19 ms | +0.4% | [-0.4%, +1.2%] | - | ~ | device 1.8x faster than the host |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/hostdevice` | 3.72 ms | 3.72 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `WeldedUnion/blocks-bvh/firstHit/double/hostdevice` | 72.1 ms | 72.2 ms | +0.1% | [-4.0%, +4.3%] | - | ~ | device 0.2x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 7502.2 s → 7510.7 s (+0.1%), the largest peak 7162 MB → 7162 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.2 s | 14.2 s | -0.2% | 661 MB | 662 MB | +0.2% | ~ |
| `BVHRefit` | 7.5 s | 7.6 s | +0.4% | 569 MB | 570 MB | +0.1% | ~ |
| `BVHUnion` | 26.1 s | 26.3 s | +0.8% | 1084 MB | 1086 MB | +0.2% | ~ |
| `BVHUnionMixed` | 11.7 s | 11.7 s | +0.4% | 679 MB | 680 MB | +0.2% | ~ |
| `ClosestPrimitive` | 179.8 s | 180.9 s | +0.7% | 1648 MB | 1648 MB | +0.0% | ~ |
| `ClosestSurface` | 201.6 s | 201.7 s | +0.0% | 1759 MB | 1759 MB | +0.0% | ~ |
| `ConnectedComponents` | 24.5 s | 24.2 s | -1.2% | 1107 MB | 1107 MB | +0.1% | ~ |
| `Domain` | 68.9 s | 70.0 s | +1.6% | 1156 MB | 1160 MB | +0.4% | ~ |
| `DomainObject` | 66.7 s | 67.7 s | +1.4% | 1115 MB | 1121 MB | +0.5% | ~ |
| `EBGrid` | 20.5 s | 20.8 s | +1.2% | 810 MB | 811 MB | +0.2% | ~ |
| `Fused` | 63.0 s | 63.1 s | +0.2% | 1337 MB | 1338 MB | +0.1% | ~ |
| `LaunchTuning` | 612.1 s | 606.0 s | -1.0% | 4162 MB | 4162 MB | +0.0% | ~ |
| `Mesh` | 23.0 s | 22.9 s | -0.3% | 867 MB | 869 MB | +0.3% | ~ |
| `MeshBuild` | - | 13.9 s | | - | 621 MB | | new |
| `MeshCSG` | 459.1 s | 460.7 s | +0.3% | 6437 MB | 6438 MB | +0.0% | ~ |
| `MeshClosestPoint` | 20.0 s | 19.9 s | -0.5% | 818 MB | 820 MB | +0.2% | ~ |
| `MeshIngest` | 11.3 s | 11.6 s | +2.7% | 593 MB | 594 MB | +0.1% | ~ |
| `MeshReconcile` | 11.2 s | 11.5 s | +2.2% | 570 MB | 570 MB | +0.1% | ~ |
| `MeshTape` | 925.9 s | 927.5 s | +0.2% | 7162 MB | 7162 MB | -0.0% | ~ |
| `PointCloud` | 13.6 s | 13.9 s | +2.3% | 623 MB | 624 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 8.2 s | 8.1 s | -0.7% | 569 MB | 570 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 7.4 s | 7.3 s | -1.8% | 569 MB | 570 MB | +0.1% | ~ |
| `Profiles` | 12.0 s | 11.9 s | -0.9% | 569 MB | 570 MB | +0.1% | ~ |
| `QueryOrder` | 16.9 s | 17.2 s | +1.9% | 751 MB | 752 MB | +0.1% | ~ |
| `Ray` | 212.5 s | 213.9 s | +0.6% | 4061 MB | 4060 MB | -0.0% | ~ |
| `RayCSG` | 244.3 s | 245.2 s | +0.4% | 4342 MB | 4346 MB | +0.1% | ~ |
| `RayCrossing` | 508.0 s | 508.0 s | +0.0% | 4438 MB | 4438 MB | -0.0% | ~ |
| `RayParticles` | 835.4 s | 838.2 s | +0.3% | 6024 MB | 6024 MB | +0.0% | ~ |
| `RayShell` | 491.4 s | 490.8 s | -0.1% | 5855 MB | 5855 MB | +0.0% | ~ |
| `Regions` | 424.5 s | 423.7 s | -0.2% | 4604 MB | 4626 MB | +0.5% | ~ |
| `Render` | 296.9 s | 298.6 s | +0.6% | 6013 MB | 6013 MB | -0.0% | ~ |
| `RenderSection` | 342.9 s | 346.3 s | +1.0% | 6690 MB | 6691 MB | +0.0% | ~ |
| `ShapeFamilies` | 22.7 s | 23.1 s | +1.8% | 631 MB | 631 MB | +0.1% | ~ |
| `Shapes` | 22.7 s | 22.6 s | -0.5% | 644 MB | 644 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.5 s | 9.5 s | -0.4% | 569 MB | 570 MB | +0.1% | ~ |
| `SphereCloudRays` | 196.4 s | 195.4 s | -0.5% | 4218 MB | 4218 MB | -0.0% | ~ |
| `SphereContacts` | 9.0 s | 8.3 s | -7.1% | 569 MB | 570 MB | +0.1% | ~ |
| `SurfaceParts` | 465.5 s | 465.4 s | -0.0% | 4818 MB | 4818 MB | +0.0% | ~ |
| `Tape` | 72.6 s | 72.3 s | -0.5% | 1149 MB | 1153 MB | +0.4% | ~ |
| `TapeBVHUnion` | 52.8 s | 52.0 s | -1.4% | 1089 MB | 1094 MB | +0.4% | ~ |
| `Weld` | 280.9 s | 282.4 s | +0.5% | 4687 MB | 4687 MB | +0.0% | ~ |
| `WeldedUnion` | 208.8 s | 208.3 s | -0.2% | 4129 MB | 4129 MB | -0.0% | ~ |
| **all, in both** | 7502.2 s | 7510.7 s | +0.1% | 7162 MB | 7162 MB | -0.0% | ~ |

Device kernels: 252 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 2 new, 0 gone. Spills are bytes stored/loaded per thread.


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (3 cases): BVH/mesh-boxes/point-nearest-morton/float/hostdevice, TriMeshSDF/w4/query-random/double/hostdevice, MeshCSG/union-tape/firstHit-morton/double/hostdevice

These probes compiled to the same code on both sides and were not run (58 cases): MeshReconcile (2), PointCloudHashGridBuild (4), Profiles (8), ShapeFamilies (24), Shapes (20)

The probes differ between the sides (each side ran its own): Performance/MeshBuild/main.cpp

<!-- END receipt cuda -->
