.. _Chap:Integrations:

Integrations
============

The integrations show how EBGeometry is used with third-party code, under :file:`Integrations/`. They are of two
kinds:

* :file:`Integrations/MPI` uses EBGeometry in a parallel code under MPI (:ref:`Sec:ParallelUse`). It needs only an
  MPI installation.
* :file:`Integrations/AMReX` couples EBGeometry to the embedded-boundary grid generation and the particles of AMReX
  :cite:`AMReX2019` (:ref:`Sec:IntegrationsAMReX`).
* :file:`Integrations/Cabana` moves the particles of Cabana, on Kokkos, in a solid read from a model
  (:ref:`Sec:IntegrationsCabana`).

.. important::

   The integrations are not built as part of EBGeometry's continuous integration: unlike everything under
   :ref:`Chap:Examples`, which is compiled and run on every pull request, a change to the third-party code (or to
   EBGeometry itself) can break them without anyone noticing. Treat them as a starting point for your own
   integration.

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
  over an MPI shared-memory window (``MPI_Win_allocate_shared``), backs the pool on every rank of a node. Only one rank of the node receives the bytes,
  and every rank reads that copy, wherever the window is mapped in its process. A node then holds the geometry once,
  however many ranks run on it.

On a node with GPUs, each device still needs its own copy: freeze the pool and mirror it into device memory, as for
one process (:ref:`Sec:BuildingGPU`).

.. list-table::
   :header-rows: 1
   :widths: 22 78

   * - Folder
     - What it shows
   * - :file:`MPI/OctreeLevelSet`
     - Queries without communication: an adaptive octree whose root cells are split among the ranks in Morton order.
       Each rank reads the model into a ``Tape`` of its own, refines its roots toward the surface and the interfaces
       between regions, and stores the signed distance at each leaf's corners (and the region, ``Tape::region()``);
       one reduction gives a summary. Every rank writes its leaves as a VTK file, which ParaView and VisIt open
       through the ``.pvtu`` file rank 0 writes.
   * - :file:`MPI/SharedGeometry`
     - Build once, one copy per node: rank 0 reads a model and compiles it into a ``Tape``, and the other ranks
       rebuild the tape from its pool's bytes and its layout, never reading the file, with one copy per node in a
       shared-memory window behind a ``MemoryResource``. Every rank evaluates the same points through the shared
       copy and gets rank 0's values.

They read the model of :ref:`Chap:ExampleLanguageCSG` by default, and any other ``.ebg`` model as their first
argument; each checks its own answers and exits with 1 on an error. Each folder builds with GNU make (``mpicxx``) or CMake (``find_package(MPI)``) and runs with, for example,
``mpirun -n 4``; see the README in each folder.

.. _Sec:IntegrationsAMReX:

AMReX
-----

.. important::

   The AMReX integrations are run by hand, on CPUs and on an NVIDIA GPU (CUDA), against AMReX's development branch,
   and never with HIP.

Three of the AMReX integrations read a ``.ebg`` model (see :ref:`Chap:Language`), compile its object into a
``Tape`` and hand it to AMReX's :cite:`AMReX2019` embedded-boundary grid generation as an implicit function, on a
domain around the object's box with cubic cells; each is one wetted surface, the boundary of the fluid. The fourth
merges AMReX particles through a ``PointCloudBVH``. The geometry lives in an EBGeometry ``Pool`` (see
:ref:`Chap:MemoryModel`) that must outlive every evaluation, and the implicit function holds the object by value.

Everything in EBGeometry is negative inside an object and positive outside it, and AMReX reads negative values as
fluid. Where the fluid fills the object (the inside of a nozzle), the implicit function returns EBGeometry's value
as it is; where the fluid is around the object (the armadillo, a bed's particles), it returns the negated value. The
sign is flipped at the boundary between the two codes, never by complementing the EBGeometry object.

.. list-table::
   :header-rows: 1
   :widths: 18 57 25

   * - Folder
     - What it shows
     - Mirrors
   * - :file:`Nozzle`
     - The inside of a nozzle, a profile turned about its axis (``revolve``), whose surfaces are labeled ``inlet``,
       ``wall`` and ``outlet`` in the model; each cut cell takes the boundary condition of the surface closest to it
       (``Tape::closestSurface()``), looked up by its label.
     - :ref:`Chap:ExampleLathe`, :ref:`Chap:ExampleSurfaceLabels`
   * - :file:`MeshCSG`
     - The armadillo with a cylinder bored through it (``difference``), the fluid around it, and the implicit
       function's value at every cell center, a level set of the fluid's boundary.
     - :ref:`Chap:ExampleMeshCSG`, :ref:`Chap:ExampleLanguageCSG`
   * - :file:`PackedBed`
     - The particles of the :ref:`Chap:ExampleSphereClouds` example, read from a CSV file (``spheres``) and
       standing free, the fluid around them; each cut cell is labeled with the particle closest to it.
     - :ref:`Chap:ExampleSphereClouds`
   * - :file:`ParticleMerging`
     - AMReX particles merged in pairs: in each tile, a ``PointCloudBVH`` built over the particles where they are
       (on the device in a GPU build), each particle's nearest neighbor (``nearestNeighbor()``), and every two
       particles that are each other's nearest and closer than a merge distance merged into one, keeping their mass,
       momentum and center of mass. Particles merge only within their own tile.
     - :ref:`Chap:ExamplePointClouds`, :ref:`Chap:ExampleParticleNeighbors`

The mesh of :file:`MeshCSG` comes from the ``common-3d-test-models`` git submodule (see :ref:`Sec:Cloning`).

Building and running
~~~~~~~~~~~~~~~~~~~~

The :file:`Integrations/AMReX/<something>` folders use `AMReX <https://amrex-codes.github.io/amrex/>`_'s ``EB2``
grid generation or its particles, and write plot files. AMReX must
be installed separately, with ``AMREX_HOME`` pointing to it.

The four share one header, :file:`Integrations/AMReX/Common/EBGeometry_AMReX.hpp`, which is part of the
integrations and not of the library: copy it into your own code and change it as you need. It holds:

* ``ArenaResource``, a ``MemoryResource`` that takes EBGeometry's memory from an AMReX arena (``The_Arena()`` by
  default): device memory in a GPU build, beside AMReX's own data, and host memory otherwise.
* ``DevicePool``, which freezes the pool the object was built in and, in a GPU build, copies it in one piece into an
  arena (see :ref:`Sec:BuildingGPU`). Its ``views()`` gives the object twice, as a view of each copy, in a
  ``HostDevice``, whose ``shape()`` returns the one for the side the code is compiled for.
* ``ImplicitFunction``, AMReX's implicit function made from any EBGeometry shape and a ``Fluid`` (``Inside`` or
  ``Outside``): the sign is flipped there and nowhere else. It derives from ``amrex::GPUable``, so the same code runs
  on CPUs and, in a CUDA or HIP build of AMReX, on GPUs. An integration derives from it to add its own point
  queries (a surface's condition, a particle).

The pools must outlive the grid generation, and AMReX keeps a copy of the implicit function until
``EB2::IndexSpace::clear()``. :file:`ParticleMerging` builds its BVH with an ``ArenaResource`` directly, in device
memory in a GPU build, where the particles are. A SYCL build of AMReX is rejected at compile time, since EBGeometry
has no SYCL memory resource.

A mesh's fine features, and particles that nearly touch, can cut a cell edge more than twice, which ``EB2`` refuses
unless it may cover such cells, so :file:`MeshCSG` and :file:`PackedBed` set ``eb2.cover_multiple_cuts = 1`` unless
the inputs say otherwise.

See the README in each folder for build and run instructions.

.. _Sec:IntegrationsCabana:

Cabana and Kokkos
-----------------

.. important::

   The Cabana integration is run by hand, on CPUs (Kokkos's OpenMP backend) and on an NVIDIA GPU (Kokkos's CUDA
   backend), and never with HIP.

`Cabana <https://github.com/ECP-copa/Cabana>`_ is a particle library on Kokkos, whose kernels run on the host or on a
GPU from the same source. The integration's header, :file:`Integrations/Cabana/Common/EBGeometry_Kokkos.hpp`, has the
same parts as the AMReX one, for Kokkos, and is copied the same way:

* ``Resource<MemorySpace>``, a ``MemoryResource`` over a Kokkos memory space (``kokkos_malloc``), so that a build in
  a pool on it runs where that space is.
* ``DevicePool<MemorySpace>``, which freezes the host pool and, when the host cannot read the memory space, copies it
  there; its ``views()`` gives the object as a ``HostDevice``, as above.

Kokkos has no implicit-function protocol, so a kernel calls ``shape().signedDistance()``, ``closestSurface()`` and
the other queries itself, and keeps EBGeometry's sign convention.

.. list-table::
   :header-rows: 1
   :widths: 18 57 25

   * - Folder
     - What it shows
     - Mirrors
   * - :file:`ParticleFill`
     - A hopper read from a model (``revolve``), its surfaces labeled ``wall`` and ``outlet``. Particles are seeded at
       random in its box and kept where they are inside it (``Cabana::createParticles``), then stepped under gravity.
       A particle that would leave the hopper takes the label of the surface closest to where it would go
       (``Tape::closestSurface()``): it bounces off a wall along the surface's normal (``normal()``), and leaves
       through the outlet and is removed (``Cabana::remove``). It writes the particles as a VTK file.
     - :ref:`Chap:ExampleLathe`, :ref:`Chap:ExampleSurfaceLabels`

It needs Cabana and the Kokkos it was built with, and builds with CMake (``find_package(Cabana)``), with Kokkos's
``nvcc_wrapper`` as the compiler for a CUDA backend; see the README in its folder. Kokkos's ``nvcc_wrapper`` passes
``--expt-relaxed-constexpr`` to ``nvcc``, so a CUDA build of the integration does not show whether EBGeometry still
compiles without that flag; EBGeometry's own CUDA builds do.

.. _Sec:IntegrationsContributed:

Contributed integrations
------------------------

Integrations with other codes are welcome, and we would love to see yours. Send it as a pull request from a fork of
the repository (see :ref:`Chap:Contributing`), in a folder of its own, :file:`Integrations/<Code>/<Name>`, holding:

* the program, kept to the basics of the coupling: what a user of that code needs to see to do it themselves;
* its build files;
* a README that says what it shows, the versions of the code it was built and run with, and how to build and run it;

and a row in the table of :file:`Integrations/README.md` and of this page. Like the others, it is not built in
continuous integration. An issue or a discussion asking for an integration with a code is welcome too.
