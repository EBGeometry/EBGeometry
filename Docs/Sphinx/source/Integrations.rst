.. _Chap:Integrations:

Integrations
============

The integrations show how EBGeometry is used with third-party code. They live in a repository of their own,
`EBGeometry-Integrations <https://github.com/EBGeometry/EBGeometry-Integrations>`_, with their own continuous
integration, which builds and runs every one of them on CPUs, and their own site,
`EBGeometry Integrations <https://ebgeometry.github.io/EBGeometry-Integrations/>`_, with a page for each: what it
shows, the library features it uses, and how to build and run it. The repository holds EBGeometry as a git submodule,
pinned to one commit of the library, and states the versions of the third-party codes each integration is built and
run with.

Each integration is kept to the basics of the coupling: what a user of that code needs to see to do it in their own
code. Treat them as a starting point for your own integration.

.. _Sec:ParallelUse:

Parallel use with MPI
---------------------

EBGeometry contains no MPI, and needs none. It is built for codes in which **every rank holds the whole geometry**:
a signed distance, a ray, a closest face or a region is then answered by the rank that asks, from its own copy, with
no communication. A domain-decomposed code keeps its own decomposition (of cells, of particles) and communicates
what it does anyway, such as ghost cells or particles that move to another rank; the geometry adds nothing to that.

The cost of replicating the geometry is memory: every rank holds a copy, so the memory a rank can spare limits the
size of the geometry, and a node with many ranks holds many identical copies. Two things reduce it, both with the
library's public calls:

* **Build once.** The geometry lives in a `Pool <doxygen/html/classEBGeometry_1_1Pool.html>`__
  (:ref:`Chap:MemoryModel`), which holds offsets rather than addresses, so its bytes are valid in any process. One
  rank builds the object (reads a mesh or a model, compiles a tape) and freezes its pool; the pool's size, its bytes
  and the object's ``Layout`` (offsets only) are broadcast. Every other rank receives the bytes into a pool made for
  them with ``Pool::forImage()`` and rebuilds the object from its layout and the pool's ``location()``, instead of
  reading and building it again (see :ref:`Sec:PoolImage`).
* **One copy per node.** A `MemoryResource <doxygen/html/classEBGeometry_1_1MemoryResource.html>`__ of your own,
  over an MPI shared-memory window (``MPI_Win_allocate_shared``), backs the pool on every rank of a node. Only one
  rank of the node receives the bytes, and every rank reads that copy, wherever the window is mapped in its process.
  A node then holds the geometry once, however many ranks run on it.

On a node with GPUs, each device still needs its own copy: freeze the pool and mirror it into device memory, as for
one process (:ref:`Sec:BuildingGPU`).

.. list-table::
   :header-rows: 1
   :widths: 22 56 22

   * - Integration
     - What it shows
     - Library features
   * - `OctreeLevelSet <https://ebgeometry.github.io/EBGeometry-Integrations/MPI/OctreeLevelSet.html>`__
     - Queries without communication: an adaptive octree whose root cells are split among the ranks in Morton order;
       each rank reads the model into a ``Tape`` of its own, refines its roots toward the surface and the interfaces
       between regions, and writes its leaves as a VTK file.
     - :ref:`Chap:Language`, ``Tape``, regions, ``SFC::Morton``
   * - `SharedGeometry <https://ebgeometry.github.io/EBGeometry-Integrations/MPI/SharedGeometry.html>`__
     - Build once, one copy per node: rank 0 reads a model and compiles it into a ``Tape``, and the other ranks
       rebuild the tape from its pool's bytes and its layout, with one copy per node in a shared-memory window behind
       a ``MemoryResource``.
     - ``Pool::forImage()``, ``Layout``, ``MemoryResource``

They need an MPI installation and nothing else.

.. _Sec:IntegrationsAMReX:

AMReX
-----

The AMReX integrations hand EBGeometry geometry to the embedded-boundary grid generation of AMReX
:cite:`AMReX2019`, on CPUs and, in a CUDA or HIP build of AMReX, on GPUs, and merge its particles. Three read a
``.ebg`` model (see :ref:`Chap:Language`), compile its object into a ``Tape`` and hand it to AMReX as an implicit
function; the fourth builds a ``PointCloudBVH`` per tile. Everything in EBGeometry is negative inside an object, and
AMReX reads negative values as fluid: the implicit function flips the sign where the fluid is around the object, at
the boundary between the two codes, never by complementing the EBGeometry object. A header the four share holds a
``MemoryResource`` over an AMReX arena, the pool's copy where AMReX's kernels read it, and the implicit function.

.. list-table::
   :header-rows: 1
   :widths: 18 52 30

   * - Integration
     - What it shows
     - Library features
   * - `Nozzle <https://ebgeometry.github.io/EBGeometry-Integrations/AMReX/Nozzle.html>`__
     - The inside of a nozzle, a profile turned about its axis (``revolve``), whose surfaces are labeled ``inlet``,
       ``wall`` and ``outlet`` in the model; each cut cell takes the boundary condition of the surface closest to it.
     - :ref:`Chap:Language`, ``Tape::closestSurface()``, surface labels; mirrors :ref:`Chap:ExampleLathe` and
       :ref:`Chap:ExampleSurfaceLabels`
   * - `MeshCSG <https://ebgeometry.github.io/EBGeometry-Integrations/AMReX/MeshCSG.html>`__
     - The armadillo with a cylinder bored through it (``difference``), the fluid around it, and the level set at
       every cell center.
     - :ref:`Chap:Language`, a mesh in a ``Tape``; mirrors :ref:`Chap:ExampleMeshCSG` and
       :ref:`Chap:ExampleLanguageCSG`
   * - `PackedBed <https://ebgeometry.github.io/EBGeometry-Integrations/AMReX/PackedBed.html>`__
     - The particles of the :ref:`Chap:ExampleSphereClouds` example, read from a CSV file (``spheres``) and standing
       free, the fluid around them; each cut cell is labeled with the particle closest to it.
     - :ref:`Chap:Language`, ``Tape::closestSurface()`` on a cloud's parts; mirrors
       :ref:`Chap:ExampleSphereClouds`
   * - `ParticleMerging <https://ebgeometry.github.io/EBGeometry-Integrations/AMReX/ParticleMerging.html>`__
     - AMReX particles merged in pairs within each tile: a ``PointCloudBVH`` built over the particles where they are
       (on the device in a GPU build), and every two particles that are each other's nearest neighbor and closer
       than a merge distance merged into one.
     - ``PointCloudBVH``, ``nearestNeighbor()``, a ``MemoryResource`` over an AMReX arena; mirrors
       :ref:`Chap:ExamplePointClouds` and :ref:`Chap:ExampleParticleNeighbors`

.. _Sec:IntegrationsCabana:

Cabana and Kokkos
-----------------

`Cabana <https://github.com/ECP-copa/Cabana>`_ is a particle library on Kokkos, whose kernels run on the host or on a
GPU from the same source. The integration's header has the same parts as the AMReX one, for Kokkos: a
``MemoryResource`` over a Kokkos memory space and the pool's copy there. Kokkos has no implicit-function protocol, so
a kernel calls the queries itself and keeps EBGeometry's sign convention.

.. list-table::
   :header-rows: 1
   :widths: 18 52 30

   * - Integration
     - What it shows
     - Library features
   * - `ParticleFill <https://ebgeometry.github.io/EBGeometry-Integrations/Cabana/ParticleFill.html>`__
     - A hopper read from a model (``revolve``), its surfaces labeled ``wall`` and ``outlet``. Particles are seeded
       at random in its box and kept where they are inside it, then stepped under gravity: a particle bounces off a
       wall along the surface's normal and leaves through the outlet. It writes the particles as a VTK file.
     - :ref:`Chap:Language`, ``Tape::closestSurface()``, ``normal()``, a ``MemoryResource`` over a Kokkos memory
       space; mirrors :ref:`Chap:ExampleLathe` and :ref:`Chap:ExampleSurfaceLabels`

.. _Sec:IntegrationsContributed:

Contributed integrations
------------------------

Integrations with other codes are welcome, and we would love to see yours. Send it as a pull request from a fork of
`EBGeometry-Integrations <https://github.com/EBGeometry/EBGeometry-Integrations>`_: a folder of its own holding the
program, kept to the basics of the coupling, its build files and a README; a page on the site; and a job in its
continuous integration that builds and runs it on CPUs. Its
`Contributing an integration <https://ebgeometry.github.io/EBGeometry-Integrations/Contributing.html>`_ page has the
conventions. An issue asking for an integration with a code is welcome too.
