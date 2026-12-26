.. _Chap:ExampleNeighborsWithin:

NeighborsWithin
===============

Every particle's neighbors within a cutoff, with ``forEachWithin()`` on a
`PointCloudHashGrid <doxygen/html/classEBGeometry_1_1PointCloudHashGrid.html>`__ (see
:ref:`Chap:ImplemPointCloud`): first a density summed over them with no list, then the neighbors gathered into
lists. In a CUDA or HIP build the grid and the lists are in device memory and every pass runs on the device.

The source is at :file:`Examples/NeighborsWithin/main.cpp`. See :ref:`Chap:Building` for how to compile it
with CMake, GNU Make, or a direct compiler invocation.

.. code-block:: bash

   cd Examples/NeighborsWithin
   ./NeighborsWithin.ex

The grid
--------

Four in five particles crowd into a small corner of the unit cube, and the rest spread over all of it. The grid is
built with cells of the cutoff, a ``Grid::CellSize``, which keeps the search local where the particles crowd; the
default cells are sized by the box's average density, and each would hold many of the crowded particles. The cells
are larger than asked only when the box would need more cells than the grid allows for that many points;
``cellSize()`` reports the size used. A view of the grid is passed to kernels from a frozen pool:

.. code-block:: c++

   EBGeometry::Pool gridPool(EBGeometry::GPU::memoryResource());

   const Grid grid = Grid::build(gridPool, positions, Grid::CellSize{cutoff});

   gridPool.freeze();

A density, with no list
-----------------------

``forEachWithin(i, cutoff, visit)`` calls ``visit`` once for every other particle within the cutoff of particle
``i``, with a ``Hit`` holding its index and squared distance, and stores nothing. A sum over the neighbors lives in
the callable's own variable, so it needs no list and, on a device, no atomics:

.. code-block:: c++

   T rho = T(1);   // the particle itself

   grid.forEachWithin(i, cutoff, [&rho](const Hit& hit) {
     const T w = T(1) - hit.distanceSquared / (cutoff * cutoff);

     rho += w * w * w;
   });

``Density`` holds this in a trivially copyable struct with an ``EBGEOMETRY_HOST_DEVICE`` call operator, run over
every particle by ``GPU::transform()``.

The neighbors as lists
----------------------

Lists pay off when a code uses the neighbors several times, as a solver iterating over them does. Their length is
known only after counting, so they are built in two passes over the same query, with an exclusive scan between
them:

.. code-block:: c++

   EBGeometry::GPU::parallelFor(numParticles, CountWithin{view, start});                  // start[i] = count
   const uint32_t total = EBGeometry::GPU::exclusiveScan(start, numParticles, scratch);   // start[i] = where i's list starts

   neighbors.reserveSizedFrom(neighborPool, total);                                        // now the size is known
   EBGeometry::GPU::parallelFor(numParticles, FillWithin{view, start, neighbors.data(neighborPool.base())});

``CountWithin`` counts in its callable, ``[&c](const Hit&) { c++; }``, and ``FillWithin`` writes each neighbor's
index at the next place in its particle's list, ``neighbors[next++] = hit.index``. Particle ``i``'s neighbors are
then ``neighbors[start[i]]`` up to ``neighbors[start[i + 1]]``. The program prints the mean number of neighbors
and the total. See :ref:`Sec:ExamplesGPU`.
