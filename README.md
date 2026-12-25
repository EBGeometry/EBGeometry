# EBGeometry: performance-portable implicit geometries and geometric queries in C++17

[![CI](https://github.com/EBGeometry/EBGeometry/actions/workflows/CI.yml/badge.svg)](https://github.com/EBGeometry/EBGeometry/actions/workflows/CI.yml)
[![Documentation](https://github.com/EBGeometry/EBGeometry/actions/workflows/docs.yml/badge.svg)](https://ebgeometry.github.io/EBGeometry/)
[![Release](https://img.shields.io/github/v/release/EBGeometry/EBGeometry)](https://github.com/EBGeometry/EBGeometry/releases/latest)
[![License: BSD-3-Clause](https://img.shields.io/badge/License-BSD_3--Clause-blue.svg)](LICENSE)
[![Language](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://en.cppreference.com/w/cpp/17)
[![Header-only](https://img.shields.io/badge/header--only-yes-brightgreen.svg)](EBGeometry.hpp)
[![SIMD](https://img.shields.io/badge/SIMD-SSE4.1%20%7C%20AVX%20%7C%20AVX--512%20%7C%20NEON-blue.svg)](https://ebgeometry.github.io/EBGeometry/ConfigurationOptions.html#simd-acceleration)
[![CUDA](https://img.shields.io/badge/GPU-CUDA-76B900.svg?logo=nvidia&logoColor=white)](https://ebgeometry.github.io/EBGeometry/RunningOnGPU.html)
[![HIP](https://img.shields.io/badge/GPU-HIP-ED1C24.svg?logo=amd&logoColor=white)](https://ebgeometry.github.io/EBGeometry/RunningOnGPU.html)

EBGeometry turns meshes, analytic shapes, point clouds and compositions of them into geometry you can ask questions
(how far away is it, which surface is closest, where does a ray hit it, what lies nearest), and answers them fast on
CPUs and GPUs, from the same code, with no dependencies.

<p align="center">
   <img src="https://github.com/EBGeometry/EBGeometry/releases/download/media/f18_assembly.gif" width="800" alt="A fighter jet assembled from its parts, then cut open to show its distance field, shown in X-ray, and as the ray tracer's cost per pixel"/>
   <br/>
   <sub>A 61-part, 310,000-triangle assembly in one BVH-accelerated union. Model adapted from the
   Boeing EA-18G Growler by Leo Zeng, from
   <a href="https://grabcad.com/library/boeing-ea-18g-growler-1">GrabCAD</a>.</sub>
</p>

## Two ways in

* **[Try it in the studio](https://ebgeometry.github.io/EBGeometry/TryTheStudio.html):**
  [download ebgstudio](https://github.com/EBGeometry/EBGeometry/releases/latest) for Linux (x86-64) or Windows (x64), unpack
  it and open one of the models it comes with. Nothing to compile.

<p align="center">
   <img src="https://github.com/EBGeometry/EBGeometry/releases/download/media/studio_demo.gif" width="800" alt="A session in the studio: a mesh read from a file, a hole drilled through it, other views, the render on the CPU and on the GPU, the hole's wall picked, a section plane with lines of equal distance, and the body colored by its normal"/>
   <br/>
   <sub>A session in the studio: a mesh read from a file, a cylinder typed in and subtracted from it, other views, the
   render on the CPU and on the GPU, the wall of the hole picked, a section plane with the distance field and its lines
   of equal distance on the cut, rolled towards the camera and back with the near side cut away, and the body colored by
   its surface's normal. The Stanford Armadillo, from the
   <a href="http://graphics.stanford.edu/data/3Dscanrep/">Stanford 3D Scanning Repository</a>.</sub>
</p>

* **[Use it in code](https://ebgeometry.github.io/EBGeometry/Quickstart.html):** include `EBGeometry.hpp` and compile with
  C++17; nothing to build or link. The first example:

  ```bash
  git clone --recurse-submodules https://github.com/EBGeometry/EBGeometry.git
  cd EBGeometry/Examples/Shapes && make && ./Shapes.ex
  ```

## What the library does

* **Any geometry.** Triangle meshes read from STL, PLY, OBJ or VTK, analytic shapes and your own, point clouds and
  clouds of spheres, and any composition of them: unions, intersections, differences, smooth blends, offsets,
  repetitions and transforms, and BVH-accelerated unions of thousands of objects.
* **Any query.** Signed distance (negative inside, positive outside), normals and bounding boxes, the surface and the
  primitive that decide the value at a point, ray and segment hits, and the nearest neighbors in a cloud or every
  neighbor within a radius.
* **Any hardware.** The same query runs on the host, with SIMD from SSE to AVX-512 and NEON, and on NVIDIA and AMD GPUs
  (CUDA and HIP), in `float` or `double`.
* **Materials and models.** Objects of several regions, each of a material, the domains a solver computes in with
  their boundary conditions, all of it written as text in the `.ebg` language and read at run time.
* **No dependencies.** One header and a C++17 compiler; nothing to build or link. A renderer, with an optional window,
  shows any shape.

## Where to go next

* [The user guide](https://ebgeometry.github.io/EBGeometry/), also as a [PDF](https://ebgeometry.github.io/EBGeometry/ebgeometry.pdf):
  getting started, the library, models in `.ebg` files, and the studio.
* [The overview](https://ebgeometry.github.io/EBGeometry/Overview.html): which queries each kind of geometry answers, and
  how EBGeometry compares with other libraries.
* [The examples](https://ebgeometry.github.io/EBGeometry/Examples.html): short programs that build on each other, each with
  a page ([`Examples/`](Examples/README.md)).
* [The API reference](https://ebgeometry.github.io/EBGeometry/doxygen/html/index.html): every class and function.
* [The benchmarks](https://ebgeometry.github.io/EBGeometry-benchmarks/): EBGeometry beside other open-source libraries on
  the queries they share, measured on contributors' machines.

## Integrations

EBGeometry in other codes, in a repository of their own,
[EBGeometry-Integrations](https://github.com/EBGeometry/EBGeometry-Integrations), built and run on CPUs by its own
continuous integration, with [a page for each](https://ebgeometry.github.io/EBGeometry-Integrations/):

* **AMReX.** EBGeometry geometry handed to [AMReX](https://amrex-codes.github.io/amrex/)'s embedded-boundary grid
  generation, on CPUs and GPUs: a model read from a `.ebg` file, with a boundary condition on every cut cell from the
  surface labels; and AMReX particles merged through a point cloud built where they are.
* **Cabana and Kokkos.** The particles of [Cabana](https://github.com/ECP-copa/Cabana), on Kokkos, moving in a solid
  read from a model and bouncing off its walls, on the host or a GPU.
* **MPI.** One geometry held by every rank, so that its queries need no communication, built once and kept once per
  node in a shared-memory window.

## Help, contributing and citing

Questions go to [GitHub discussions](https://github.com/EBGeometry/EBGeometry/discussions), bugs and feature requests to
[GitHub issues](https://github.com/EBGeometry/EBGeometry/issues). Contributions are welcome: see
[Contributing and testing](https://ebgeometry.github.io/EBGeometry/Contributing.html).

EBGeometry is human-designed, with AI-assisted implementation: the maintainer designs and decides, and
[Claude Code](https://claude.com/claude-code) implements, tests, documents and measures, steered by
[`CLAUDE.md`](CLAUDE.md). Every change passes the same gates: unit tests against independent references, continuous
integration, a performance comparison against its base, an AI review, and a human review.

If you use EBGeometry in published work, please cite it: GitHub's *Cite this repository* button (from
[`CITATION.cff`](CITATION.cff)) gives the reference in BibTeX and APA.

EBGeometry is BSD-3-Clause licensed; see [LICENSE](LICENSE).
