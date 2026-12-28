#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
# SPDX-License-Identifier: BSD-3-Clause

"""The F18 animation on the documentation's landing page (f18_assembly.mp4, an asset of the media release), rendered
frame by frame by `ebgstudio render` from generated .ebg files, and joined by ffmpeg (on the path, as are numpy).

The story, each change of view a cross-fade, each part labeled in the top left corner: the CAD assembly in the
shaded view, colored by the surfaces' normals, its parts coming together and the camera closing in until the jet fills
the frame with some room at its edges; the physical view (physically based reflections), held; a see-through cross
section along the fuselage with lines of equal distance (the signed distance field), held; the X-ray view, the camera
turning past the nose from the port side to the starboard side; what a ray's first hit (firstCrossing()) cost at each
pixel, timed on one host thread, of the parts in one BVH union, held; and a fade to black.

Usage: Scripts/render-f18-animation.py PARTS_DIR STUDIO OUT [--size W H] [--fps N] [--supersample N] [--cost-runs N]
PARTS_DIR holds the jet's part*.STL (part.STL, the dorsal spine, included; part-61 to part-66, the side number, left
out), STUDIO is ebgstudio (a GPU build renders the frames on the device; the cost view is always timed on the host),
and OUT a folder for the frames and the videos: OUT/f18.mp4 for the guide's front page (the media release's
f18_assembly.mp4) and OUT/f18.gif for the README (its f18_assembly.gif). The landing page's take is
`--size 1920 1080 --fps 30 --supersample 2`; the defaults make a quick draft. A frame already in OUT is
used again, whatever it was rendered with: clear OUT after changing the size, the supersampling or the script."""
import argparse, glob, math, os, re, struct, subprocess, sys

import numpy as np

ap = argparse.ArgumentParser()
ap.add_argument("parts"); ap.add_argument("studio"); ap.add_argument("out")
ap.add_argument("--size", nargs=2, type=int, default=[480, 270]); ap.add_argument("--fps", type=int, default=15)
ap.add_argument("--supersample", type=int, default=1, help="render N times larger and scale down")

ap.add_argument("--cost-runs", type=int, default=9, help="host renders of the cost view, each pixel their median")
a = ap.parse_args()

# The kinds of part (by file number; -1 is part.STL) and their materials; every other part is the airframe's paint.
KINDS = {
    "glass": [0, 2, 4], "frame": [1, 3, 5], "rubber": [17, 20, 45, 46], "hub": [18, 22],
    "gear": [19, 21, 51, 52, 47, 48, 49, 50], "missile": [30, 36, 54, 58, 29, 31, 37, 38, 55, 56, 59, 60],
    "rail": [32, 35, 53, 57], "light": [67, 68], "wing": [10, 11, 12, 13, 14, 15, 16], "nacelle": [8, 9],
    "pylon": [24, 25, 27, 33, 34, 39, 40, 41, 42, 43, 44],
}
LEFT_OUT = {61, 62, 63, 64, 65, 66}
MATERIALS = {  # color, finish, finish fields: three grays of metallic paint, a frosted canopy (a solid, not a shell)
    "paint": ((0.36, 0.40, 0.44), "satin", {"metallic": 0.8}),
    "wing": ((0.44, 0.47, 0.50), "satin", {"metallic": 0.8}),
    "nacelle": ((0.26, 0.28, 0.31), "satin", {"metallic": 0.8}),
    "pylon": ((0.50, 0.52, 0.54), "satin", {"metallic": 0.6}),
    "glass": ((0.80, 0.85, 0.90), "frosted", {"transmission": 0.3}),
    "frame": ((0.16, 0.17, 0.19), "satin", {}),
    "rubber": ((0.04, 0.04, 0.04), "rubber", {}),
    "hub": ((0.70, 0.70, 0.72), "metal", {}),
    "gear": ((0.88, 0.89, 0.90), "glossy", {}),
    "missile": ((0.90, 0.90, 0.88), "glossy", {}),
    "rail": ((0.32, 0.33, 0.35), "worn_metal", {}),
    "light": ((0.85, 0.12, 0.08), "glossy", {}),
}
kind = {p: k for k, ps in KINDS.items() for p in ps}

parts = []
for f in glob.glob(os.path.join(a.parts, "part*.STL")):
    found = re.findall(r"part-(\d+)", f)
    n = int(found[0]) if found else -1
    if n in LEFT_OUT:
        continue
    d = open(f, "rb").read(); m = struct.unpack("<I", d[80:84])[0]
    lo = [1e30] * 3; hi = [-1e30] * 3
    for i in range(m):
        v = struct.unpack("<9f", d[84 + 50 * i + 12:84 + 50 * i + 48])
        for k in range(3):
            lo[k] = min(lo[k], v[k], v[k + 3], v[k + 6]); hi[k] = max(hi[k], v[k], v[k + 3], v[k + 6])
    parts.append((n, [(lo[k] + hi[k]) / 2 for k in range(3)]))
parts.sort()

MIDDLE = (5.3, 1.2, 4.0)  # what the parts move away from
def smooth(t): t = min(max(t, 0.0), 1.0); return t * t * (3 - 2 * t)
def mix(x, y, s): return tuple(x[k] + (y[k] - x[k]) * s for k in range(len(x)))

# In seconds: the assembly (exploded, put together, closer), the turn, each change of view, each view held, the fade.
T_HOLD, T_ASM, T_ZOOM, T_TURN = 1.0, 4.0, 2.5, 4.0
T_FADE, T_STAY, T_BLACK = 1.0, 4.0, 2.0
DIST_FAR, DIST_NEAR = 19.0, 13.5

# Looking down at 20 degrees, from 45 degrees off the nose on the port side (+z; the nose is -x); the turn goes past
# the nose to 45 degrees off it on the starboard side.
def camera(t, turn=0.0):
    e = 1.0 - smooth((t - T_HOLD) / T_ASM)
    z = smooth((t - T_HOLD - T_ASM) / T_ZOOM)
    dist = DIST_FAR + (DIST_NEAR - DIST_FAR) * z
    target = mix(MIDDLE, (5.85, 1.45, 4.0), z)
    return e, dist, target, 45.0 + 90.0 * smooth(turn), 20.0

def model(e, dist, target, yaw, pitch, mode, style):
    y = math.radians(yaw); p = math.radians(pitch)
    eye = (target[0] - dist * math.cos(p) * math.sin(y), target[1] + dist * math.sin(p),
           target[2] + dist * math.cos(p) * math.cos(y))
    # The regions of an overlay: each part a material of its own, colored from the viewer's palette ("parts"), or of its
    # kind, with a color and a finish ("kinds"); for the cost view, the parts in one BVH union with no weld ("union"),
    # what a program queries (an overlay's crossings ask every region's solid in turn).
    L = ["ebg 1", ""]
    meshes = []
    for n, c in parts:
        off = tuple(0.9 * e * (c[k] - MIDDLE[k]) for k in range(3))
        name = "part.STL" if n < 0 else f"part-{n}.STL"
        meshes.append((n, f'mesh("F18/{name}").translate(({off[0]:.5f}, {off[1]:.5f}, {off[2]:.5f}))'))
    def own(n):
        return "spine" if n < 0 else f"p{n}"
    if style == "union":
        L.append("object bvh_union(" + ", ".join(m for _, m in meshes) + ")")
    else:
        L.append("object overlay {")
        L += [f"  region r_{own(n)} = {m} material {own(n) if style == 'parts' else kind.get(n, 'paint')}"
              for n, m in meshes]
        L.append("}")
    L += [f"material {own(n)}" for n, _ in meshes] if style == "parts" else [f"material {m}" for m in MATERIALS]
    L.append("view {")
    L.append(f'  look = "light_mirror", mode = "{mode}",')
    L.append(f"  camera = ({eye[0]:.4f}, {eye[1]:.4f}, {eye[2]:.4f}), "
             f"target = ({target[0]:.4f}, {target[1]:.4f}, {target[2]:.4f}),")
    for m, (c, f, x) in MATERIALS.items() if style == "kinds" else []:
        L.append(f'  color.{m} = ({c[0]}, {c[1]}, {c[2]}), finish.{m} = "{f}",')
        L += [f"  finish.{m}.{k} = {v}," for k, v in x.items()]
    L[-1] = L[-1].rstrip(",")
    L.append("}")
    return "\n".join(L) + "\n"

W, H = a.size
os.makedirs(a.out, exist_ok=True)
if not os.path.exists(os.path.join(a.out, "F18")):
    os.symlink(os.path.abspath(a.parts), os.path.join(a.out, "F18"))

def readPPM(path):
    d = open(path, "rb").read()
    m = re.match(rb"P6\s+(\d+)\s+(\d+)\s+\d+\s", d)  # one whitespace byte after the maximum, then the pixels
    if m is None:
        sys.exit(f"{path}: not a PPM image")
    w, h = int(m.group(1)), int(m.group(2))
    return np.frombuffer(d[m.end(): m.end() + w * h * 3], np.uint8).reshape(h, w, 3)

def render(name, state, mode, extra=(), style="kinds"):
    out = os.path.join(a.out, name + ".ppm")
    if not os.path.exists(out):
        path = os.path.join(a.out, name + ".ebg")
        open(path, "w").write(model(*state, mode, style))
        s = a.supersample
        r = subprocess.run([a.studio, "render", path, "-o", out, "--size", str(W * s), str(H * s), *extra],
                           stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True)
        if r.returncode:
            sys.exit(f"{name}: {r.stderr[-2000:]}")
    img = readPPM(out)
    if a.supersample > 1:
        img = img.reshape(H, a.supersample, W, a.supersample, 3).mean(axis=(1, 3)).astype(np.uint8)
    return img

enc = subprocess.Popen(["ffmpeg", "-v", "error", "-y", "-f", "rawvideo", "-pix_fmt", "rgb24", "-s", f"{W}x{H}",
                        "-r", str(a.fps), "-i", "-", "-c:v", "libx264", "-pix_fmt", "yuv420p", "-crf", "18",
                        os.path.join(a.out, "plain.mp4")], stdin=subprocess.PIPE)
clock = 0.0
labels = []  # (name, start, end)

def emit(img):
    global clock
    enc.stdin.write(img.tobytes())
    clock += 1.0 / a.fps

def hold(img, seconds):
    for _ in range(int(round(seconds * a.fps))):
        emit(img)

def fade(x, y, seconds, name=None):
    n = int(round(seconds * a.fps))
    for i in range(1, n + 1):
        if name is not None and i == n // 2 + 1:
            label(name)
        s = smooth(i / n)
        emit(((1 - s) * x.astype(np.float32) + s * y.astype(np.float32)).astype(np.uint8))

def label(name):
    if labels:
        labels[-1][2] = clock
    labels.append([name, clock, None])

# The CAD assembly: the parts put together, the camera closing in.
label("CAD assembly")
assembled = None
for i in range(int(round((T_HOLD + T_ASM + T_ZOOM) * a.fps))):
    assembled = render(f"a{i:04d}", camera(i / a.fps), "shaded", ["--normals"])
    emit(assembled)

near = camera(T_HOLD + T_ASM + T_ZOOM)

# The physical view, then a see-through cross section along the fuselage, the half towards the camera taken away, with
# lines of equal distance.
physical = render("physical", near, "physical")
cut = render("section", near, "shaded",
             ["--section", "5.3", "1.2", "4.115", "0", "0", "1", "--contours", "0.2", "--see-through"])

fade(assembled, physical, T_FADE, "Physically based reflections")
hold(physical, T_STAY)
fade(physical, cut, T_FADE, "Signed distance field")
hold(cut, T_STAY)

# The X-ray view, turning, the cross section fading out over its first second.
frames = int(round(T_TURN * a.fps))
fading = int(round(T_FADE * a.fps))
xray = None
for i in range(frames):
    xray = render(f"x{i:04d}", camera(T_HOLD + T_ASM + T_ZOOM, i / (frames - 1)), "xray")
    if i == fading // 2:
        label("X-ray render")
    s_ = smooth((i + 1) / fading) if i < fading else 1.0
    emit(((1 - s_) * cut.astype(np.float32) + s_ * xray.astype(np.float32)).astype(np.uint8))

end = camera(T_HOLD + T_ASM + T_ZOOM, 1.0)

# The cost of each pixel's first hit, timed on one host thread (a device times a warp's lanes together, and threads
# side by side slow each other's rows); each pixel's median over several renders takes out the rest of the noise.
runs = [render(f"cost{k}", end, "shaded", ["--mode", "cost_crossing", "--threads", "1"], style="union")
        for k in range(a.cost_runs)]
cost = np.median(np.stack(runs), axis=0).astype(np.uint8)

fade(xray, cost, T_FADE, "Ray tracer cost")
hold(cost, T_STAY)
fade(cost, np.zeros_like(cost), T_BLACK)
labels[-1][2] = clock - 0.5 * T_BLACK
enc.stdin.close(); enc.wait()

size = max(12, H // 18)
filters = []
for name, t0, t1 in labels:
    alpha = f"min(1,min((t-{t0:.3f})/0.3,({t1:.3f}-t)/0.3))"
    filters.append(f"drawtext=text='{name}':x={size}:y={size}:fontsize={size}:fontcolor=white:"
                   f"box=1:boxcolor=black@0.45:boxborderw={size // 3}:alpha='{alpha}':"
                   f"enable='between(t,{t0:.3f},{t1:.3f})'")
subprocess.run(["ffmpeg", "-nostdin", "-v", "error", "-y", "-i", os.path.join(a.out, "plain.mp4"), "-vf",
                ",".join(filters), "-c:v", "libx264", "-pix_fmt", "yuv420p", "-crf", "18",
                os.path.join(a.out, "f18.mp4")], check=True)

# The GIF for the README, smaller and at a lower rate, with one palette for all its frames.
subprocess.run(["ffmpeg", "-nostdin", "-v", "error", "-y", "-i", os.path.join(a.out, "f18.mp4"), "-vf",
                "fps=12,scale=960:-1:flags=lanczos,split[a][b];[a]palettegen=max_colors=128:stats_mode=diff[p];"
                "[b][p]paletteuse=dither=bayer:bayer_scale=4:diff_mode=rectangle", os.path.join(a.out, "f18.gif")],
               check=True)
print("done", flush=True)
