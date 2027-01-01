.. _Chap:ImplemRender:

The renderer
============

The renderer is in `EBGeometry_Render.hpp <doxygen/html/EBGeometry__Render_8hpp.html>`__, the viewer without a
window in `EBGeometry_ViewerCore.hpp <doxygen/html/EBGeometry__ViewerCore_8hpp.html>`__ and the window in
`EBGeometry_Viewer.hpp <doxygen/html/EBGeometry__Viewer_8hpp.html>`__; ``EBGeometry.hpp`` includes all three. The
finishes of the physical view are in `EBGeometry_RenderFinish.hpp <doxygen/html/EBGeometry__RenderFinish_8hpp.html>`__,
which the renderer includes. It draws any shape through the shape's own ray queries (see
:ref:`Chap:ImplemRays`): the shaded view and the cost of finding hits use ``firstHit()``, the depth view and the cost
of finding crossings ``firstCrossing()``. :ref:`Chap:Rendering` describes what it draws, and :ref:`Chap:Viewer` the window.

.. contents:: On this page
   :local:
   :depth: 1

Rendering an image
------------------

The classes are in namespace ``Render``:

.. code-block:: c++

   Render::Settings<T> settings;                       // 960 x 960, 2 x 2 rays per pixel, ...
   settings.m_colorBy = Render::ColorBy::Primitive;

   const Render::Renderer<T> renderer(settings);
   const auto                camera = Render::Camera<T>::fit(shape.computeBoundingVolume());

   Render::Image       image;                          // 0xRRGGBBAA, row by row from the top
   const Render::Stats stats = renderer.render(shape, camera, image);

   Render::writeImage(image, "shape.ppm");             // a binary PPM

* `Camera <doxygen/html/structEBGeometry_1_1Render_1_1Camera.html>`__ orbits a target: yaw about the up axis
  (+y by default), pitch above the horizontal plane, a distance and a vertical field of view.
  ``Camera::fit(box)`` aims it at a box from far enough to see all of it, ``Camera::fit(box, view)`` does so
  from a named direction (``View::Front``, ``Back``, ``Left``, ``Right``, ``Top`` or ``Bottom``), and
  ``Camera::lookAt(eye, target)`` places it directly. ``m_orthographic`` makes the rays parallel, and
  ``m_nearClip`` starts every camera ray that far from the eye. A shape with an unbounded box (a plane, a
  complement) has nothing to fit: give it a camera, or fit one to a box of your own.
* `Renderer <doxygen/html/classEBGeometry_1_1Render_1_1Renderer.html>`__ holds the settings.
  ``render(shape, camera, image)`` renders on the host's threads; ``renderOnDevice(deviceShape, camera, image)``
  renders on a device, from a device view of the shape (see :ref:`Chap:RunningOnGPU`). Overloads of both take a
  ``std::atomic<bool>`` that another thread sets to stop the render, which stops before the next pixel, and a
  counter of the rows done; a stopped render says so in ``Stats::m_complete``, and the pixels it did not reach
  stay black.
* ``pick(shape, camera, column, row)`` returns the hit (``HitT``: the primitive, the point, the normal) of the
  ray through a point of the image, cut as the render cuts it, looking through hidden primitives; ``pickAll()``
  lists every crossing under the point, front to back, hidden ones included (at most ``Renderer::MaxCrossings``).
* `Stats <doxygen/html/structEBGeometry_1_1Render_1_1Stats.html>`__ reports the rays cast, those that hit the
  shape, those that hit it from inside the solid (drawn apart, see ``m_insideColor`` below), those that were
  unresolved (drawn as
  misses), and whether the eye is inside the solid; in a cost view, also the cost scale and the frame's rays
  per second (below). The renderer prints nothing.
* ``Render::toCode(camera, settings)`` writes a camera and settings as C++ statements, the fields that differ
  from their defaults: a view found by hand in the window, ready to paste into a program.
* ``Render::setLook(settings, Render::Look::Studio)`` sets the backdrop and the floor to one of eleven named looks
  (``lookName()`` gives their names), the ones the viewer's B key steps through; change any of their fields
  afterwards to adjust one: ``m_backdrop`` and ``m_floorStyle`` set afterwards put another sky over a look's floor, or
  another floor under its sky (``backdropName()`` and ``floorStyleName()`` give their names).

The settings
------------

`Settings <doxygen/html/structEBGeometry_1_1Render_1_1Settings.html>`__ is a plain value; every field has a
default.

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - Fields
     - Set
   * - ``m_width``, ``m_height``, ``m_supersampling``, ``m_threads``
     - The image size in pixels (960 x 960); rays per pixel along each axis (2, so 2 x 2; from 1 to 15); host
       threads (0: one per hardware thread).
   * - ``m_viewMode``, ``m_xrayOpacity``, ``m_xrayColored``
     - What is drawn: ``ViewMode::Shaded`` (the default), ``Physical``, ``Depth``, ``XRay``, ``CostHit`` or
       ``CostCrossing`` (see :ref:`Chap:Rendering`); how opaque each surface is in an x-ray, and whether the x-ray
       draws each surface in its color over the backdrop, rather than glowing white on black.
   * - ``m_focusPrimitive``, ``m_focusCount``, ``m_ghost``
     - Looking inside: the keys in focus, ``m_focusCount`` of them from ``m_focusPrimitive`` on (none by default).
       The colored x-ray draws them solid; with ``m_ghost``, the physical view makes every other key a ghost, clear
       thin-walled glass tinted by its color (``Settings::isFocused()`` tells a key in focus).
   * - ``m_finish``, ``m_finishes``, ``m_hasFinish``, ``m_bounces``, ``m_tracedGlass``,
       ``m_caustics``, ``m_causticRays``, ``m_causticSize``, ``m_causticExtent``
     - In the physical view: the finish of every surface, the finishes of the first ``Settings::PrimitiveColors`` keys
       that have their own (colored by primitive), how many reflections and refractions a ray is followed through
       (6), whether what a clear solid reflects is traced too (off), and whether the floor gets the light clear
       solids bend onto it (off), from how many rays and into how fine a map. See `The physical view`_.
   * - ``m_lightColor``, ``m_lights``, ``m_numLights``
     - In the physical view: the key light's color, and up to ``Settings::MaxLights`` (8) lights besides it, points,
       spots or rectangles, each alone or repeated in a row or a grid. See `The physical view`_.
   * - ``m_exposure``, ``m_toneMap``
     - In the physical view: the exposure in stops (0, from -32 to 32; +1 doubles the light, -1 halves it), and how
       the exposed light is mapped onto the screen: ``ToneMap::Shoulder`` (the default, the curve ``m_shoulder``
       sets) or ``Filmic``, a film-like curve with darker shadows and a long roll-off in the highlights, for scenes
       much brighter in places than elsewhere, which also darkens white a little (``toneMapName()`` gives their
       names). Both apply to everything the camera sees, the backdrop included.
   * - ``m_colorBy``, ``m_color``, ``m_primitiveColors``
     - How surfaces are colored: ``ColorBy::Normal`` (the default), ``Uniform`` (in ``m_color``) or
       ``Primitive``, by ``HitT::m_primitive`` (a tape's leaf, a mesh's face); ``m_primitiveColors`` gives the
       first ``Settings::PrimitiveColors`` (16) primitives colors of their own, and the others take the
       built-in palette's.
   * - ``m_shadows``, ``m_occlusion``, ``m_lightSize``
     - Shadows, and ambient occlusion (darker creases); both on. The light's size softens the shadows' edges: with
       supersampling, each of a pixel's rays sees the light from a different point of it.
   * - ``m_light``, ``m_lightFromCamera``, ``m_lightIntensity``, ``m_ambient``, ``m_specular``, ``m_shininess``
     - The direction toward the light, by default in the camera's frame so that it lights the side in view
       wherever the camera goes (``m_lightFromCamera`` false fixes it in the scene); how strongly it lights;
       the light from the sky; the highlights' brightness and size.
   * - ``m_fillIntensity``, ``m_shoulder``
     - A fill light, which lights the sides the light leaves dark: it comes from the camera's other side, a
       little below the horizon, and follows the light; it casts no shadow, makes no highlights and costs no
       rays (0 turns it off). Where lit surfaces start to roll off towards white instead of clipping at it (1:
       a hard clip).
   * - ``m_floor``, ``m_floorStyle``, ``m_floorColor``, ``m_floorCellSize``, ``m_floorLineColor``,
       ``m_floorMajorEvery``, ``m_floorFade``, ``m_floorReflectance``, ``m_floorBox``
     - A floor under the shape that catches its shadow, fading into the backdrop far away: a checkerboard
       (``FloorStyle::Checker``, the default), a grid with heavier lines every few, a plain floor, only the shape's
       shadow on the backdrop (``ShadowOnly``), or a floor that reflects the shape (``Mirror``, which traces one more
       ray per pixel of the floor; under a sky it reflects the sky too). ``m_floorBox`` puts the floor under another
       box than the shape's: a shape unbounded along a direction (a complement, a plane) has its floor in view only
       under a box it is given, such as that of its bounded part.
   * - ``m_backdrop``, ``m_skyHorizon``, ``m_skyZenith``, ``m_background``, ``m_gradientFrom``, ``m_gradientTo``,
       ``m_cloudCover``, ``m_cloudScale``, ``m_softboxes``, ``m_softboxIntensity``
     - What is behind the shape: a sky (``Backdrop::Sky``, the default), a sky with clouds (``Clouds``, with a glow
       around the light), an overcast sky (``Overcast``), a photographer's studio (``Softboxes``), a plain background,
       a gradient from the top of the view to its bottom, or a vignette from its center to its corners. The three skies
       and the studio go by a ray's direction, so that a reflection shows them; the clouds stay put as the camera
       turns. The studio is a seamless gray sweep holding up to four softboxes, large soft lights placed around the
       key light, that turn with it: they are out of shot, and only what the physical view reflects or refracts shows
       them, which is what makes a metal look like metal. ``Look::Softboxes`` sets it up with a plain floor.
   * - ``m_section``, ``m_sectionPoint``, ``m_sectionNormal``, ``m_ghostOpacity``
     - A section plane, removing the part of the shape on the side its normal points to; with ``m_ghostOpacity``
       above 0, that part is drawn translucent in front of the cut instead of left out, and the fill covers only the
       cut.
   * - ``m_cutOpacity``, ``m_cutColor``, ``m_contourWidth``, ``m_contourColor``, ``m_sheetOpacity``,
       ``m_sheetColor``, ``m_sheetEdgeColor``
     - How the section is drawn: the cut face (opaque unless ``m_cutOpacity`` is below 1, when the next
       surface behind it shows through), the contour where the plane meets the surface, and a faint sheet
       where the plane lies outside the shape, within its box.
   * - ``m_isoSpacing``, ``m_isoColor``
     - Lines of equal distance on the section plane, inside and outside, this far apart (0: none).
   * - ``m_gridSpacing``, ``m_gridColor``, ``m_gridOpacity``, ``m_gridWidth``
     - Grid lines on the section plane, within the object's box, this far apart (0: none), every fifth and tenth
       stronger: at whole multiples of the spacing in the plane's own coordinates, the scene's for a plane across an
       axis. Like the lines of equal distance, they are hidden where the scene is in front of the plane.
       `sectionAxes() <doxygen/html/EBGeometry__Render_8hpp.html#ac092ee3d4612d32411d56995f45f12da>`__ gives the plane's two directions, for a
       program drawing rulers to go with them.
   * - ``m_sectionFill``, ``m_sectionFillOutside``, ``m_materialColors``, ``m_fillSecondaryColor``,
       ``m_isoSecondary``, ``m_isoSecondaryColor``
     - For a view of regions: the plane filled by each point's material, in the material's color (gray where
       a region has none, or where a domain shown on the plane does not compute), and whether lines are drawn
       there, in another color. With ``m_sectionFillOutside`` false, only the cut is filled, as in a CAD
       section: the plane outside the visible regions is left clear.
   * - ``m_highlightPrimitive``, ``m_highlightCount``, ``m_highlightColor``
     - Primitives tinted, and outlined, in a highlight color (what a viewer has picked).
   * - ``m_hidden``
     - Up to ``Settings::HiddenPrimitives`` (8) primitives seen through: a ray that meets one goes on.
   * - ``m_peel``
     - Peel the frame: every camera ray passes this many surfaces (entering or leaving, a cut face too) and shows
       the next, as seen from outside, with what lies in front of it left out; where a ray meets fewer, the floor or
       the backdrop shows. It must be below ``Renderer::MaxCrossings`` (64).
   * - ``m_volumePrimitive``, ``m_volumeColor``, ``m_volumeOpacity``
     - A part whose inside is filled with a translucent color (``AllPrimitives``: the whole solid).
   * - ``m_insideColor``, ``m_insideSaturation``, ``m_insideBrightness``
     - How a surface seen from inside the solid is drawn: while the camera is outside the solid (a defect, such as
       a mesh with faces wound the wrong way), tinted toward ``m_insideColor``; while the camera is inside it too
       (the air around a part, a room), with a share of its color's saturation and its brightness scaled, so that
       it is told apart from an outside and still shows which region it belongs to.
   * - ``m_regions``, ``m_seenThroughOpacity``
     - For a view of regions (below): what is shown, hidden and seen through, and how opaque a surface seen
       through is.
   * - ``m_recordPrimitives``
     - Record each pixel's primitive in ``Image::m_primitives`` (for picking in a window).
   * - ``m_rays``
     - How rays march where a shape is not traced exactly (``RayOptions``, see :ref:`Chap:SphereTracing`), and
       whether a triangle mesh is shaded as the smooth surface it approximates (``m_rays.m_smoothNormals``, on by
       default in the renderer, unlike in a ``RayOptions`` of one's own) or face by face.

Views of regions
----------------

An object of regions (see :ref:`Chap:Regions`) renders as any shape does, as its outer surface. To see its
regions, the surfaces between them, and its domains' surface groups, render a
`RegionView <doxygen/html/classEBGeometry_1_1RegionView.html>`__ of its tape instead:

.. code-block:: c++

   const RegionView<Tape<T>> regions(tape);

   settings.m_regions.m_coloring = RegionColoring::Material;   // or Region, SurfaceGroup, SurfaceLabel, ...
   settings.m_regions.setVisible(1, false);                    // hide region 1 (the air)

   renderer.render(regions, camera, image);

A ``RegionView`` is a shape: it shows the surfaces of the visible regions, the interfaces between them
included, and passes through the rest. What it shows is set by the
`RegionSettings <doxygen/html/structEBGeometry_1_1RegionSettings.html>`__ in ``Settings::m_regions``: the
regions hidden (``setVisible()``, ``showOnly()``), what surfaces are colored and named by (``m_coloring``: by
region, material, surface label, surface, part, interface or surface group), a key shown alone, the
surfaces, regions and surface groups seen through, a domain's surface groups (``m_surfaceGroups``, from
``Domain::surfaceGroups()``), and what is highlighted. Regions are hidden and seen through by bits, so only
the first 64 can be; later ones are always shown.

The physical view
-----------------

``ViewMode::Physical`` lights each surface by its finish, a
`Finish <doxygen/html/structEBGeometry_1_1Render_1_1Finish.html>`__: how metallic and how rough it is, how much light
it lets through and with what index of refraction, how worn or brushed it looks, and how much it disperses light. A
metal reflects what is around it in its own color, a clear solid refracts it and is tinted by its color with depth,
and a rough surface blurs both over a pixel's rays, so the physical view wants several rays per pixel
(``m_supersampling``). The color of a surface is the one it has in the other views; the finish adds only how it
takes the light. The physical view has a kernel of its own, so the other views run the same code with or without
it; each reflection or refraction it follows costs about another trace of the scene.

Besides the key light (``m_light``, in ``m_lightColor``), the physical view takes up to eight lights,
`Light <doxygen/html/structEBGeometry_1_1Render_1_1Light.html>`__ values in ``m_lights``, the first ``m_numLights``
of them. A light is a point (``LightKind::Point``), a spot lighting a cone that fades out at its edge (``Spot``), or a
rectangle facing one way, an area light (``Area``); a point or spot with a radius is a sphere. A light is placed in the
scene, and its intensity is given where it matters: it is how brightly it lights a surface facing it at the middle of
the shape's box, on the key light's scale, falling off with the square of the distance. Repeated along a step, and along
a second one for a grid (``m_copies``, ``m_step``, ``m_rows``, ``m_rowStep``), it is one light of many copies, a row of
ceiling lamps, say, at about the cost of one; each copy is as bright as the first, and a repeated light needs several
rays per pixel to look even, as each ray sees one copy. A light below the floor lights nothing. A light with a size
softens its shadows over a pixel's rays, as the copies of a repeated one share them, and is seen in what the shape
reflects and refracts, though not by the camera itself nor in the floor, as a studio's lights are out of shot. Each
light costs about one shadow ray per surface lit, and a light turned off (``m_on``) costs nothing:

.. code-block:: c++

   settings.m_numLights = 2;

   Render::Light<T>& area = settings.m_lights[0];   // an area light above and in front, facing the shape

   area.m_kind      = Render::LightKind::Area;
   area.m_position  = Vec3T<T>(0, 3, 3);
   area.m_direction = Vec3T<T>(0, -1, -1);
   area.m_width     = 2;
   area.m_height    = 1;

   Render::Light<T>& lamps = settings.m_lights[1];     // four warm lamps in a row behind it
   lamps.m_position = Vec3T<T>(-1.5, 2, -2);
   lamps.m_radius   = 0.05;
   lamps.m_color    = Vec3T<T>(1, 0.8, 0.6);
   lamps.m_copies   = 4;
   lamps.m_step     = Vec3T<T>(1, 0, 0);

The light a pixel receives is exposed and tone mapped as a camera would: ``m_exposure`` scales it in stops, and
``m_toneMap`` maps it onto the screen, either with the shoulder the other views use (``ToneMap::Shoulder``, the
default) or with a film-like curve (``ToneMap::Filmic``) that keeps detail in the bright parts of a scene much brighter
in places than elsewhere. The defaults leave the image as computed. In a model's view block they are ``exposure`` and
``tone`` (see :ref:`Sec:LanguageView`).

Fourteen named finishes cover the usual surfaces, each in the surface's own color: ``polished_metal``, ``metal``,
``brushed_metal``, ``worn_metal``, ``rough_metal``, ``glossy``, ``satin``, ``matte``, ``rubber``, ``weathered``,
``clear``, ``frosted``, ``liquid`` and ``thin_glass``. ``finishByName()`` gives one by its name and ``finishName()`` the
name of each of the ``NumFinishes``; a finish is a plain value, so a named one can be changed afterwards:


.. code-block:: c++

   Render::Settings<T> settings;

   settings.m_viewMode      = Render::ViewMode::Physical;
   settings.m_colorBy       = Render::ColorBy::Primitive;
   settings.m_supersampling = 4;

   Render::finishByName("metal", settings.m_finish);           // every key without a finish of its own

   Render::finishByName("clear", settings.m_finishes[2]);      // key 2: a lens of fused silica
   settings.m_finishes[2].m_ior = T(1.46);
   settings.m_hasFinish[2]      = true;

A key without a finish of its own takes ``m_finish``, by default a dielectric of medium roughness. A model names its
finishes in its view block (``finish.NAME``, see :ref:`Sec:LanguageView`), and a viewer gives them to the keys
through ``RegionNames::finishOf()``, as it gives colors. ``clear`` and
``frosted`` start at the index of glass, 1.5, and ``liquid`` at water's, 1.33. ``thin_glass`` is a thin wall
(``Finish::m_thin``): a pane, a bottle's wall or a bubble rather than a solid block, which reflects by its index but
lets light through unbent, tinted towards its color at each surface. Some common indices:

.. list-table::
   :header-rows: 1
   :widths: 40 20

   * - Material
     - Index
   * - Ice
     - 1.31
   * - Water
     - 1.33
   * - Fused silica (quartz glass)
     - 1.46
   * - Oil
     - 1.47
   * - Acrylic
     - 1.49
   * - Window glass
     - 1.52
   * - Sapphire
     - 1.77
   * - Diamond
     - 2.42

``m_abbe`` sets how much a clear solid disperses light, by its Abbe number (crown glass about 58, flint glass about
30; 0, the default, for none). Each of a pixel's rays then follows one of red, green and blue through the solid, so
the colors separate only with several rays per pixel; with one, as a viewer draws while the camera moves, nothing
disperses.

The section plane cuts the physical view as it cuts the shaded one: the cut face is opaque, in the cut color, with its
key's finish, and the plane's contour, sheet and lines are drawn over it. Hidden primitives are seen through; the
ghost of the removed side and the see-through surfaces are not drawn. Each ray follows one path: at a clear solid it
goes through, and what the solid's surface reflects is taken from the backdrop alone, not from the floor or other
objects beside it, unless ``m_tracedGlass`` is on: each of a pixel's rays then follows either the reflection or the
refraction, a share of them reflecting (at least a quarter, so that a faint reflection is not left to one ray), so
that its reflections show the floor, the shape and its own inside, at the cost of needing several rays per pixel to
look even. Light is not bent on its way to a surface, unless ``m_caustics`` is on: a clear solid otherwise casts a
lighter shadow, not a focused one. With it, a pass before the frame sends rays from the key light and from each light
through the clear solids, and gathers what reaches the floor in a map (``m_causticSize`` cells along each side,
``m_causticExtent`` scene scales each way from the middle of the shape's box), which the floor is lit by: a glass
sphere focuses the light into a bright spot in its shadow. The map is noisy where few rays land; more rays
(``m_causticRays`` along each side of a square, from each light) smooth it, at the cost of a longer pass before every
frame. The finishes by key apply when colored by primitive; with another coloring, every surface takes ``m_finish``.
``m_bounces`` is followed up to ``Settings::MaxBounces`` (64).

The cost views
--------------

The cost views (``ViewMode::CostHit`` and ``ViewMode::CostCrossing``) trace one ray per pixel and color each
pixel by what its ray cost, on a log scale over the frame. ``Stats::m_costUnit`` says what a cost counts:
nanoseconds on the host, each pixel's ray timed on the thread that traced it; clock cycles on a device, as
the device counts them. A device traces the 32 threads of a warp together, so each pixel includes waiting
for the slowest ray of its warp (the picture shows blocks of 32 pixels along a row), and the device runs
other warps meanwhile. The two units differ, and so do the scales: the colors compare the pixels of one
frame, never the host with the device. ``Stats::m_costLow`` and ``m_costHigh`` are the costs of the
darkest and the brightest colors; the cheapest and dearest hundredth of the pixels take those colors too, so
that a few interrupted rays do not stretch the scale.

To compare the host with a device, use ``Stats::m_raysPerSecond``, set in the cost views only: the frame's
rays over the time their tracing took. It times the tracing only, not the whole ``render()`` call (not
allocating the device's buffers, copying the image back or coloring it), and a frame with much background
traces many cheap misses. To time your own queries, use the ``Performance/`` probes (see
:ref:`Chap:PerformanceTesting`). A program that draws its own colorbar takes a cost's place on the frame's
scale from ``Render::costPlace(stats, cost)`` (0 at ``m_costLow``, 1 at ``m_costHigh``) and its color from
``Render::costColor(place)``. A view of regions shows the cost of its tape's queries, the whole object's
``firstHit()`` and ``firstCrossing()``, whatever regions are shown, except for a domain shown alone when the
window was given the domain's own shape (below): then the cost of finding the first surface of one of the
domain's regions on the domain's own tape, passing through the regions kept around them, as a solver of the
domain finds a subdomain's surface (``Tape::firstSurface()``).

.. figure:: _static/render_cost_firstCrossing.jpg
   :width: 100%
   :align: center

   The cost of ``firstCrossing()`` per pixel on a mesh, on the host in nanoseconds (left) and on a GPU in
   clock cycles (right), with each frame's rays per second in its colorbar.

Opening the window
------------------

``Render::view(shape, argc, argv)`` opens a window on a shape, from a camera fitted to its box. Overloads
take a camera and settings, a device view of the shape to render on a GPU, and a
`RegionNames <doxygen/html/classEBGeometry_1_1RegionNames.html>`__, the names of a view of regions' regions,
materials, surfaces and domains (see :ref:`Chap:ImplemRegions`), and with them each domain's own shape, a
`Render::DomainShape <doxygen/html/structEBGeometry_1_1Render_1_1DomainShape.html>`__: a view of regions of
the domain's own tape (see "A domain on its own" there) and its map to the whole object's regions, for the cost
views of the domain shown alone. ``Render::view(shape, pool, argc, argv)``
takes instead the pool the shape lives in: in a GPU build with a visible device, it freezes the pool, mirrors
it for as long as the window is open and renders on the device (G switches to the host and back), and
otherwise renders on the host.

The window needs SDL2 and is compiled only on request (see :ref:`Sec:ConfigViewer`). Without it, and
whenever no window should open (the program was given ``--no-view``, there is no display, or SDL cannot
start), ``view()`` prints one line saying why and returns, so a program that calls it still runs
unattended. :ref:`Chap:Viewer` describes the window, and :ref:`Chap:ExampleMeshSDF` ends by opening it on a
mesh.

The viewer in a program's own window
------------------------------------

The window is one front end of `Render::Viewer <doxygen/html/classEBGeometry_1_1Render_1_1Viewer.html>`__, the
viewer without a window: the camera, the settings, picking, measuring and probing, the section plane, the exploded
view and, for a view of regions, the panel of regions, domains and surface groups. It needs no SDL2 and is
always compiled. A program with a window of its own (a GUI toolkit, a game engine) keeps a ``Viewer`` and, in each
pass of its event loop:

- hands it the input: ``pointerDown()``, ``pointerUp()``, ``pointerMove()`` and ``wheel()`` in the frame's
  pixels, ``key()`` with the library's own
  `Render::Key <doxygen/html/namespaceEBGeometry_1_1Render.html>`__ (the program maps its key codes to it, and
  every front end gets the bindings :ref:`Chap:Viewer` lists), ``text()`` while ``wantsText()``, and
  ``resize()`` when its window changes size;
- calls ``update()``, which renders a preview at once, or refines on a background thread the viewer owns once
  nothing moves, and returns whether anything changed;
- shows ``frame()`` when ``frameNumber()`` moved, and draws ``marks()`` over it (a measurement, the axis
  planes, the probe), the ``status()`` text, and the ``panel()``, whose buttons call ``act()``;
- prints or logs ``takeMessages()``: what C prints, a pick's or a measurement's numbers, an image saved.

Buttons and widgets of the program's own set what the keys set: ``setSettings()``, ``setCamera()``,
``setSection()`` and ``setExplode()``; ``settings()``, ``camera()``, ``section()`` and ``explode()`` read them back.
A program that reloads its model gives the viewer the new shape with ``replace()``, which keeps the camera, the
settings, the section plane and the hidden regions, and stops the background render first, so that the old shape's
pool can be freed when it returns.

.. code-block:: c++

   Render::Viewer<RegionView<Tape<T>>> viewer(regions, camera, settings, names);

   while (viewer.running()) {
     for (const Event& e : events()) {     // the program's own events, in the frame's pixels
       if (e.isClick()) {
         viewer.pointerDown(e.x, e.y, Render::Button::Left, Render::Modifiers());
         viewer.pointerUp(e.x, e.y, Render::Button::Left, Render::Modifiers());
       }
     }

     if (viewer.update()) {
       showImage(viewer.frame());          // RGBA, row by row
     }
   }

Like the window, the viewer runs on one thread of the program: every call comes from it.
