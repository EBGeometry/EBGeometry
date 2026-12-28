#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
# SPDX-License-Identifier: BSD-3-Clause
#
# Records the studio's animation in the documentation: ebgstudio plays the session in Scripts/studio-demo.txt in a
# window of its own (SDL's offscreen driver: nothing shows on the screen) and records every frame, and the recording is
# written as a video for the user guide and a GIF for the README:
#   Docs/Sphinx/source/_static/studio_demo.mp4
#   Docs/Sphinx/source/_static/studio_demo.gif
# Run it by hand after a change to the studio that the animation shows; nothing runs it automatically. The studio's
# settings from earlier runs are not read (it starts from its defaults), and none are written.
#
# The two files are not committed (git ignores them): they are assets of the repository's media release, which the
# README links to and the documentation's deployment downloads, so that a new take replaces the old one instead of
# adding to the history. Look at the take, then replace the release's assets with it (--upload, through gh).
#
# Requires: a build of the studio with a GPU (cd Studio && make GPU=CUDA), so that the switch between the CPU and the
# GPU is shown; ffmpeg; and the common-3d-test-models submodule (git submodule update --init).
#
# Usage:
#   Scripts/record-studio-demo.sh [path/to/ebgstudio]     # record; default: Studio/ebgstudio
#   Scripts/record-studio-demo.sh --upload                # replace the media release's assets with the take

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OUT="${ROOT}/Docs/Sphinx/source/_static"

if [[ "${1:-}" == "--upload" ]]; then
  command -v gh > /dev/null || { echo "record-studio-demo: gh is needed to upload" >&2; exit 1; }
  for f in studio_demo.mp4 studio_demo.gif; do
    [[ -f "${OUT}/${f}" ]] || { echo "record-studio-demo: no ${OUT}/${f}; record first" >&2; exit 1; }
  done
  gh release upload media "${OUT}/studio_demo.mp4" "${OUT}/studio_demo.gif" --clobber -R EBGeometry/EBGeometry
  exit 0
fi

STUDIO="$(realpath "${1:-${ROOT}/Studio/ebgstudio}")"
WORK="$(mktemp -d)"
trap 'rm -rf "${WORK}"' EXIT

for tool in ffmpeg; do
  command -v "${tool}" > /dev/null || { echo "record-studio-demo: ${tool} is needed" >&2; exit 1; }
done

[[ -x "${STUDIO}" ]] || { echo "record-studio-demo: no studio at ${STUDIO} (cd Studio && make GPU=CUDA)" >&2; exit 1; }
[[ -f "${ROOT}/common-3d-test-models/data/armadillo.obj" ]] ||
  { echo "record-studio-demo: the mesh is missing (git submodule update --init)" >&2; exit 1; }

# The session, from a folder laid out as the repository's root (the script's paths are from there) holding what it
# reads: the meshes, linked, and a copy of the model it opens. The backups of the models it leaves unsaved are written
# there, not beside the repository's files, where the next take would be asked to restore them. The studio's settings
# are in a folder of their own too.
RUN="${WORK}/run"
mkdir -p "${RUN}/Studio/Models"
ln -s "${ROOT}/common-3d-test-models" "${RUN}/common-3d-test-models"
cp -R "${ROOT}/Studio/Models/nozzle" "${RUN}/Studio/Models/nozzle"
cd "${RUN}"
XDG_CONFIG_HOME="${WORK}/config" SDL_VIDEODRIVER=offscreen \
  "${STUDIO}" --demo "${ROOT}/Scripts/studio-demo.txt" --record "${WORK}/studio_demo.mp4"

# The video for the user guide, as recorded; the GIF for the README, smaller and at a lower rate, with one palette for
# all its frames.
cp "${WORK}/studio_demo.mp4" "${OUT}/studio_demo.mp4"
ffmpeg -loglevel error -y -i "${WORK}/studio_demo.mp4" \
  -vf "fps=12,scale=960:-1:flags=lanczos,split[a][b];[a]palettegen=max_colors=128:stats_mode=diff[p];[b][p]paletteuse=dither=bayer:bayer_scale=4:diff_mode=rectangle" \
  "${OUT}/studio_demo.gif"

ls -l "${OUT}/studio_demo.mp4" "${OUT}/studio_demo.gif"
