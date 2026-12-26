Examples/NeighborsWithin
------------------------

Every particle's neighbors within a cutoff, with `forEachWithin()` on a
[`PointCloudHashGrid`](https://ebgeometry.github.io/EBGeometry/doxygen/html/classEBGeometry_1_1PointCloudHashGrid.html),
which hands each neighbor to a callable and stores nothing:

    Grid grid = Grid::build(gridPool, positions, Grid::CellSize{cutoff});   // cells of the cutoff
    // a density: the sum lives in the callable, with no list
    grid.forEachWithin(i, cutoff, [&rho](const Hit& hit) { rho += weight(hit.distanceSquared); });

Then the neighbors as lists, in two passes: one counts each particle's neighbors, `GPU::exclusiveScan()` turns
the counts into where each particle's list starts, and a second pass fills the lists. The particles crowd into a
corner of their box, so their neighbor counts differ widely. In a CUDA or HIP build the grid and the lists are in
device memory and every pass runs in kernels; in a plain C++ build the same code runs on the host.

Building
--------

This example is standalone and can be built in three ways. Each needs the path
to the EBGeometry root -- the directory that contains `EBGeometry.hpp` -- which
is two levels up from this folder (`../..`) when building in place. See
[Direct compilation](https://ebgeometry.github.io/EBGeometry/Building.html#sec-buildingdirectcompile),
[Building with GNU Make](https://ebgeometry.github.io/EBGeometry/Building.html#sec-buildinggnumake), and
[Building with CMake](https://ebgeometry.github.io/EBGeometry/Building.html#sec-buildingcmake) in the user
documentation for more detail on each approach.

**CMake**

    cmake -S . -B build
    cmake --build build

The binary is `NeighborsWithin.ex`, in this same directory (same as the other two methods below). Build
in single precision, against a library in a different location, or with `EBGEOMETRY_EXPECT()` runtime
assertions enabled, with cache variables:

    cmake -S . -B build -DEBGEOMETRY_PRECISION=float -DEBGEOMETRY_HOME=/path/to/EBGeometry -DEBGEOMETRY_ENABLE_ASSERTIONS=ON

**GNU make**

    make

This produces `./NeighborsWithin.ex`. Override the defaults on the command line:

    make PRECISION=float EBGEOMETRY_HOME=/path/to/EBGeometry ASSERTIONS=ON

**Directly with a compiler**

    g++ -std=c++17 -O3 -march=native -I../.. main.cpp -o NeighborsWithin.ex

Add `-DEBGEOMETRY_PRECISION=float` for single precision, or `-DEBGEOMETRY_ENABLE_ASSERTIONS` to enable
`EBGEOMETRY_EXPECT()` runtime assertion checks.

**For a GPU**

The same source also builds for a GPU, and the whole run then executes in kernels (a GPU build
without a visible GPU skips it):

    make GPU=HIP HIP_ARCH=gfx90a                                  # or GPU=CUDA CUDA_ARCH=sm_80
    cmake -S . -B build -DEBGEOMETRY_EXAMPLE_GPU=HIP              # or CUDA
    hipcc -std=c++17 -O3 -x hip --offload-arch=gfx90a -I../.. main.cpp -o NeighborsWithin.ex

See [GPU builds](https://ebgeometry.github.io/EBGeometry/Examples.html#sec-examplesgpu) in the user documentation.

Running
-------

    ./NeighborsWithin.ex

Takes no arguments. The particle count and the cutoff are constants at the top of `main.cpp`. The program prints
the cell size used, the mean, smallest and largest density, and the mean number of neighbors within the cutoff
with how many there are in all.
