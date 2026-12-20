// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// A scripted session of the studio, played through its own input and recorded: `ebgstudio --demo SCRIPT --record
// FILE.mp4`. The script moves a drawn pointer to the panes' items, found by their labels, or to points of the frame,
// clicks, drags, presses keys and types, and shows captions; every frame the window draws is piped to ffmpeg at a fixed
// rate. The documentation's animation of the studio is made this way (Scripts/record-studio-demo.sh), so that it is
// made again in one command when the studio changes, and shows what the studio really does.
//
// The input goes in as SDL events, the way a user's does, so that the panes, the viewer and the studio's own handling
// all see it. ImGui's hooks for a test engine (IMGUI_ENABLE_TEST_ENGINE, which the studio's builds define, and which
// cost nothing until the demo turns them on) give each item's label and place on the screen.
//
// The script, one step a line ('#' starts a comment):
//   size W H                        the window's size (in the first lines; 1600 x 900 when not given)
//   supersample N                    N x N rays per pixel from the start, as the View panel's slider sets (1 to 8)
//   wait SECONDS
//   move TARGET [SECONDS]            the pointer to a target
//   click TARGET [ctrl] [SECONDS]    the pointer to a target, then a left click (with Ctrl held)
//   drag TARGET to TARGET [SECONDS]  a left drag from one target to the other
//   wheel TARGET STEPS [ctrl] [shift] [SECONDS]
//                                    the wheel rolled at a target, STEPS notches (up when positive, down when
//                                    negative) spread over SECONDS, with Ctrl or Shift held
//   key NAME [ctrl] [shift]          a key pressed and released: a letter, a digit, enter, escape, tab or backspace
//   type "TEXT"                      the text typed into the field with the focus, replacing what is there
//   file "PATH"                      the answer to the next file dialog (the dialog itself is not shown)
//   caption "TEXT" [SECONDS]         a caption along the foot of the window (2.5 s when not given)
//   items                           the labels of the items last drawn, with their places, printed (to write a script)
// A target is "LABEL" (an item labeled LABEL, or whose ID path is LABEL: "cylinder/tile" for the item "tile" under
// PushID("cylinder"), "##view" for a combo; or, when there is none, one whose label before "##" is; "LABEL"#N for the
// N-th such item in the order they are drawn), frame X Y (a point of the rendered frame, X and Y from 0 to 1) or
// window X Y (a point of the window, X and Y from 0 to 1 too).

#ifndef EBGEOMETRY_STUDIO_DEMO_HPP
#define EBGEOMETRY_STUDIO_DEMO_HPP

#include <algorithm>
#include <chrono>
#include <cmath>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include <SDL.h>

#include "imgui.h"

// ImGui's internals include the host's SIMD intrinsics, which a CUDA or HIP compilation of the studio cannot read (the
// reason for SDL_DISABLE_IMMINTRIN_H too): there, they are left out, and ImGui's few inline helpers that use them fall
// back on plain code.
#if defined(__CUDACC__) || defined(__HIP__)
#ifndef IMGUI_DISABLE_SSE
#define IMGUI_DISABLE_SSE
#endif
#endif

#include "imgui_internal.h"

#if !defined(IMGUI_ENABLE_TEST_ENGINE)
#error \
  "ebgstudio: its builds define IMGUI_ENABLE_TEST_ENGINE for every translation unit and ImGui's sources (see Demo.hpp)"
#endif

// Where a command's output is thrown away, and how a pipe to a command is opened, on each system.
#if defined(_WIN32)
#define EBGEOMETRY_STUDIO_NULL_DEVICE "NUL"
#define EBGEOMETRY_STUDIO_POPEN(a_command) _popen(a_command, "wb")
#define EBGEOMETRY_STUDIO_PCLOSE(a_pipe) _pclose(a_pipe)
#else
#define EBGEOMETRY_STUDIO_NULL_DEVICE "/dev/null"
#define EBGEOMETRY_STUDIO_POPEN(a_command) popen(a_command, "w")
#define EBGEOMETRY_STUDIO_PCLOSE(a_pipe) pclose(a_pipe)
#endif

// A pipe whose reader has gone raises SIGPIPE on POSIX systems, which ends the program unless it is ignored: then the
// write fails instead, and the demo stops with the reason.
#if defined(_WIN32)
#define EBGEOMETRY_STUDIO_IGNORE_SIGPIPE()
#else
#define EBGEOMETRY_STUDIO_IGNORE_SIGPIPE() std::signal(SIGPIPE, SIG_IGN)
#endif

namespace Studio {

class Demo
{
public:
  // A target of the pointer.
  struct Target
  {
    enum class Kind
    {
      Item,
      Frame,
      Window
    };

    Kind        m_kind = Kind::Window;
    std::string m_label;
    int         m_index = 1;
    float       m_x     = 0.5F;
    float       m_y     = 0.5F;
  };

  // A step of the script.
  struct Step
  {
    enum class Kind
    {
      Wait,
      Move,
      Click,
      Drag,
      Wheel,
      Key,
      Type,
      File,
      Caption,
      Items
    };

    Kind        m_kind = Kind::Wait;
    Target      m_from;
    Target      m_to;
    double      m_seconds = 0.0;
    bool        m_ctrl    = false;
    bool        m_shift   = false;
    std::string m_text;
    int         m_notches = 0;
    int         m_line    = 0;
  };

  // Read a script; false, with the reason, when it does not read.
  bool
  load(const std::string& a_path, std::string& a_error)
  {
    std::ifstream in(a_path);

    if (!in) {
      a_error = "the demo script " + a_path + " could not be read";

      return false;
    }

    std::string line;
    int         number = 0;

    while (std::getline(in, line)) {
      number++;

      std::istringstream words(stripComment(line));
      std::string        verb;

      if (!(words >> verb)) {
        continue;
      }

      Step step;

      step.m_line = number;

      const auto bad = [&](const std::string& a_why) {
        a_error = a_path + ":" + std::to_string(number) + ": " + a_why;

        return false;
      };

      if (verb == "size") {
        if (!(words >> m_width >> m_height) || m_width < 64 || m_height < 64) {
          return bad("size takes a width and a height in pixels");
        }

        continue;
      }

      if (verb == "supersample") {
        if (!(words >> m_raysPerSide) || m_raysPerSide < 1 || m_raysPerSide > 8) {
          return bad("supersample takes the rays per pixel along each side, 1 to 8");
        }

        continue;
      }
      if (verb == "wait") {
        step.m_kind = Step::Kind::Wait;

        if (!(words >> step.m_seconds)) {
          return bad("wait takes seconds");
        }
      }
      else if (verb == "move" || verb == "click" || verb == "drag") {
        step.m_kind    = verb == "move" ? Step::Kind::Move : verb == "click" ? Step::Kind::Click : Step::Kind::Drag;
        step.m_seconds = 0.7;

        if (!readTarget(words, step.m_from)) {
          return bad(verb + " takes a target: \"LABEL\", frame X Y or window X Y");
        }
        if (step.m_kind == Step::Kind::Drag) {
          std::string to;

          if (!(words >> to) || to != "to" || !readTarget(words, step.m_to)) {
            return bad("drag takes TARGET to TARGET");
          }

          step.m_seconds = 1.2;
        }

        std::string word;

        while (words >> word) {
          if (word == "ctrl") {
            step.m_ctrl = true;
          }
          else if (!number_(word, step.m_seconds)) {
            return bad("unknown word '" + word + "'");
          }
        }
      }
      else if (verb == "wheel") {
        step.m_kind    = Step::Kind::Wheel;
        step.m_seconds = 0.6;

        if (!readTarget(words, step.m_from) || !(words >> step.m_notches) || step.m_notches == 0) {
          return bad("wheel takes a target and the notches rolled, not 0");
        }

        std::string word;

        while (words >> word) {
          if (word == "ctrl") {
            step.m_ctrl = true;
          }
          else if (word == "shift") {
            step.m_shift = true;
          }
          else if (!number_(word, step.m_seconds)) {
            return bad("unknown word '" + word + "'");
          }
        }
      }
      else if (verb == "key") {
        step.m_kind = Step::Kind::Key;

        if (!(words >> step.m_text)) {
          return bad("key takes a name");
        }

        std::string word;

        while (words >> word) {
          if (word == "ctrl") {
            step.m_ctrl = true;
          }
          else if (word == "shift") {
            step.m_shift = true;
          }
          else {
            return bad("unknown word '" + word + "'");
          }
        }

        if (keyOf(step.m_text) == SDLK_UNKNOWN) {
          return bad("unknown key '" + step.m_text + "'");
        }
      }
      else if (verb == "type" || verb == "file" || verb == "caption") {
        step.m_kind = verb == "type" ? Step::Kind::Type : verb == "file" ? Step::Kind::File : Step::Kind::Caption;

        if (!readQuoted(words, step.m_text)) {
          return bad(verb + " takes a text in quotes");
        }

        step.m_seconds = 2.5;

        double seconds = 0.0;

        if (step.m_kind == Step::Kind::Caption && (words >> seconds)) {
          step.m_seconds = seconds;
        }
      }
      else if (verb == "items") {
        step.m_kind = Step::Kind::Items;
      }
      else {
        return bad("unknown step '" + verb + "'");
      }

      for (const Target* target : {&step.m_from, &step.m_to}) {
        if (target->m_kind == Target::Kind::Item &&
            std::find(m_paths.begin(), m_paths.end(), target->m_label) == m_paths.end()) {
          m_paths.push_back(target->m_label);
        }
      }

      m_steps.push_back(step);
    }

    return true;
  }

  // The window's size the script asks for.
  int
  width() const noexcept
  {
    return m_width;
  }

  int
  height() const noexcept
  {
    return m_height;
  }

  // The rays per pixel along each side the script asks for; 0 when it leaves the studio's own.
  int
  raysPerSide() const noexcept
  {
    return m_raysPerSide;
  }

  // Start recording into a file, through ffmpeg (on the PATH); false, with the reason, when it cannot start.
  bool
  record(const std::string& a_path, std::string& a_error)
  {
    m_output = a_path;

    // The path goes into a shell command in double quotes, which these would break out of.
    if (a_path.find_first_of("\"$`") != std::string::npos) {
      a_error = "--record takes a path without \", $ or `";

      return false;
    }

    if (std::system("ffmpeg -version > " EBGEOMETRY_STUDIO_NULL_DEVICE " 2>&1") != 0) {
      a_error = "--record needs ffmpeg on the PATH";

      return false;
    }

    return true;
  }

  // The demo the hooks report to: the one playing, if any.
  static Demo*&
  current() noexcept
  {
    static Demo* demo = nullptr;

    return demo;
  }

  // Turn ImGui's item hooks on, and this demo on.
  void
  start()
  {
    current() = this;

    ImGui::GetCurrentContext()->TestEngineHookItems = true;

    m_begin  = Clock::now();
    m_next   = 0;
    m_stepAt = 0.0;
  }

  // Whether every step has been played (and the recording closed).
  bool
  finished() const noexcept
  {
    return m_finished;
  }

  // Whether a step failed (a target not found); the reason is in error().
  const std::string&
  error() const noexcept
  {
    return m_error;
  }

  // The answer to a file dialog, when the script gives one: true, with the path.
  bool
  fileAnswer(std::string& a_path)
  {
    if (m_files.empty()) {
      return false;
    }

    a_path = m_files.front();

    m_files.erase(m_files.begin());

    return true;
  }

  // Each frame, before the window takes its events: the events the script gives by now, the pointer's moves among them.
  // The frame's place on the window (where the viewer's image is drawn) resolves the frame targets.
  void
  feed(SDL_Window* a_window, const ImVec2 a_frameAt, const ImVec2 a_frameSize)
  {
    m_windowId  = SDL_GetWindowID(a_window);
    m_frameAt   = a_frameAt;
    m_frameSize = a_frameSize;

    SDL_GetWindowSize(a_window, &m_windowW, &m_windowH);

    const double now = this->seconds();

    // The key and button releases due.
    for (size_t i = 0; i < m_later.size();) {
      if (m_later[i].first <= now) {
        const SDL_Event& event = m_later[i].second;

        // A key let go lets go of the modifiers too; a button let go, of the pointer's press.
        if (event.type == SDL_KEYUP) {
          SDL_SetModState(KMOD_NONE);
        }
        if (event.type == SDL_MOUSEBUTTONUP) {
          m_pressed = false;
        }

        this->push(event);

        m_later.erase(m_later.begin() + static_cast<long>(i));
      }
      else {
        i++;
      }
    }

    while (!m_finished && m_error.empty()) {
      if (!this->play(now)) {
        break;
      }
    }

    // An event every frame, so that the window draws while nothing else happens.
    SDL_Event wake{};

    wake.type = SDL_USEREVENT;

    SDL_PushEvent(&wake);
  }

  // Right before ImGui::NewFrame: the items of the frame just drawn are the ones targets are found among, and the
  // pointer is where the script put it (the backend may have read the system's pointer in between).
  void
  newFrame()
  {
    m_items.swap(m_drawing);
    m_drawing.clear();

    ImGui::GetIO().AddMousePosEvent(m_pointer.x, m_pointer.y);
  }

  // Before ImGui::Render: the pointer and the caption, over everything.
  void
  overlay() const
  {
    ImDrawList*  draw = ImGui::GetForegroundDrawList();
    const float  s    = 1.4F * ImGui::GetStyle().FontScaleDpi;
    const ImVec2 p    = m_pointer;

    if (m_pressed) {
      draw->AddCircleFilled(p, 14.0F * s, IM_COL32(255, 210, 80, 90));
      draw->AddCircle(p, 14.0F * s, IM_COL32(255, 210, 80, 220), 0, 2.0F * s);
    }

    // An arrow: its tip at the pointer.
    const ImVec2 arrow[] = {ImVec2(p.x, p.y),
                            ImVec2(p.x, p.y + 17.0F * s),
                            ImVec2(p.x + 4.5F * s, p.y + 13.0F * s),
                            ImVec2(p.x + 7.5F * s, p.y + 19.5F * s),
                            ImVec2(p.x + 10.0F * s, p.y + 18.5F * s),
                            ImVec2(p.x + 7.0F * s, p.y + 12.0F * s),
                            ImVec2(p.x + 12.0F * s, p.y + 12.0F * s)};

    draw->AddConcavePolyFilled(arrow, 7, IM_COL32(255, 255, 255, 255));
    draw->AddPolyline(arrow, 7, IM_COL32(0, 0, 0, 255), ImDrawFlags_Closed, 1.2F * s);

    if (!m_caption.empty() && this->seconds() < m_captionUntil) {
      ImFont*      font = ImGui::GetFont();
      const float  size = 1.6F * ImGui::GetFontSize();
      const ImVec2 text = font->CalcTextSizeA(size, 1e9F, 0.0F, m_caption.c_str());
      const ImVec2 at(0.5F * (float(m_windowW) - text.x), float(m_windowH) - text.y - 3.0F * size);
      const float  pad = 0.6F * size;

      draw->AddRectFilled(ImVec2(at.x - pad, at.y - 0.5F * pad),
                          ImVec2(at.x + text.x + pad, at.y + text.y + 0.5F * pad),
                          IM_COL32(15, 18, 24, 225),
                          0.4F * size);
      draw->AddText(font, size, at, IM_COL32(255, 255, 255, 255), m_caption.c_str());
    }
  }

  // After the window's frame is drawn, before it is shown: the frame recorded, as many times as the fixed rate asks
  // for since the last.
  void
  capture(SDL_Renderer* a_screen)
  {
    if (m_output.empty() || m_finished) {
      return;
    }

    int w = 0;
    int h = 0;

    SDL_GetRendererOutputSize(a_screen, &w, &h);

    w -= w % 2;
    h -= h % 2;

    if (m_pipe == nullptr) {
      std::ostringstream command;

      command << "ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgba -s " << w << "x" << h << " -r " << Rate
              << " -i - -c:v libx264 -preset slow -crf 18 -pix_fmt yuv420p -movflags +faststart \"" << m_output << "\"";

      EBGEOMETRY_STUDIO_IGNORE_SIGPIPE();

      m_pipe   = EBGEOMETRY_STUDIO_POPEN(command.str().c_str());
      m_pipeW  = w;
      m_pipeH  = h;
      m_frames = 0;

      if (m_pipe == nullptr) {
        m_error = "ffmpeg could not be started";

        return;
      }
    }

    if (w != m_pipeW || h != m_pipeH) {
      m_error = "the window changed size while recording";

      return;
    }

    const auto due = static_cast<uint64_t>(this->seconds() * Rate) + 1U;

    if (due <= m_frames) {
      return;
    }

    m_pixels.resize(size_t(4) * size_t(w) * size_t(h));

    const SDL_Rect all{0, 0, w, h};

    if (SDL_RenderReadPixels(a_screen, &all, SDL_PIXELFORMAT_RGBA32, m_pixels.data(), 4 * w) != 0) {
      m_error = std::string("the frame could not be read (") + SDL_GetError() + ")";

      return;
    }

    for (; m_frames < due; m_frames++) {
      if (std::fwrite(m_pixels.data(), 1, m_pixels.size(), m_pipe) != m_pixels.size()) {
        m_error = "ffmpeg stopped taking frames";

        return;
      }
    }
  }

  ~Demo()
  {
    this->close();

    if (current() == this) {
      current() = nullptr;
    }
  }

  // ImGui's hooks: an item's place, then its label.
  void
  itemAdded(ImGuiContext* a_context, const ImGuiID a_id, const ImRect& a_box)
  {
    m_lastId  = a_id;
    m_lastBox = a_box;

    // The script's labels that are this item's ID path, from the window's ID stack (a combo and an invisible button
    // report no label of their own).
    const ImGuiWindow* window = a_context->CurrentWindow;

    if (window == nullptr || window->IDStack.Size == 0) {
      return;
    }

    for (const std::string& path : m_paths) {
      if (idPathIs(path, a_id, window->IDStack)) {
        m_drawing.emplace_back(path, a_box);
      }
    }
  }

  void
  itemInfo(const ImGuiID a_id, const char* a_label)
  {
    if (a_label != nullptr && a_id == m_lastId && !this->idPathMatched(a_label)) {
      m_drawing.emplace_back(std::string(a_label), m_lastBox);
    }
  }

private:
  using Clock = std::chrono::steady_clock;

  static constexpr int Rate = 30;

  static std::string
  stripComment(const std::string& a_line)
  {
    bool quoted = false;

    for (size_t i = 0; i < a_line.size(); i++) {
      if (a_line[i] == '"') {
        quoted = !quoted;
      }
      else if (a_line[i] == '#' && !quoted && (i == 0 || a_line[i - 1] != '"')) {
        return a_line.substr(0, i);
      }
    }

    return a_line;
  }

  static bool
  number_(const std::string& a_word, double& a_value)
  {
    char*        end   = nullptr;
    const double value = std::strtod(a_word.c_str(), &end);

    if (end == a_word.c_str() || *end != '\0') {
      return false;
    }

    a_value = value;

    return true;
  }

  static bool
  readQuoted(std::istringstream& a_words, std::string& a_text)
  {
    a_words >> std::ws;

    if (a_words.peek() != '"') {
      return false;
    }

    a_words.get();

    return static_cast<bool>(std::getline(a_words, a_text, '"'));
  }

  static bool
  readTarget(std::istringstream& a_words, Target& a_target)
  {
    a_words >> std::ws;

    if (a_words.peek() == '"') {
      a_target.m_kind = Target::Kind::Item;

      if (!readQuoted(a_words, a_target.m_label)) {
        return false;
      }
      if (a_words.peek() == '#') {
        a_words.get();

        return static_cast<bool>(a_words >> a_target.m_index) && a_target.m_index >= 1;
      }

      return true;
    }

    std::string kind;

    if (!(a_words >> kind) || (kind != "frame" && kind != "window")) {
      return false;
    }

    a_target.m_kind = kind == "frame" ? Target::Kind::Frame : Target::Kind::Window;

    return static_cast<bool>(a_words >> a_target.m_x >> a_target.m_y);
  }

  static SDL_Keycode
  keyOf(const std::string& a_name)
  {
    if (a_name.size() == 1 && ((a_name[0] >= 'a' && a_name[0] <= 'z') || (a_name[0] >= '0' && a_name[0] <= '9'))) {
      return SDL_Keycode(a_name[0]);
    }

    return a_name == "enter"       ? SDLK_RETURN
           : a_name == "escape"    ? SDLK_ESCAPE
           : a_name == "tab"       ? SDLK_TAB
           : a_name == "backspace" ? SDLK_BACKSPACE
                                   : SDLK_UNKNOWN;
  }

  // Whether an item's ID is the path's last part hashed under its other parts, from the top of the ID stack ("a/b/tile":
  // the item "tile" under PushID("b") under PushID("a"); a part of digits is an integer ID).
  static bool
  idPathIs(const std::string& a_path, const ImGuiID a_id, const ImVector<ImGuiID>& a_stack)
  {
    std::vector<std::string> parts;
    size_t                   from = 0;

    for (;;) {
      const size_t slash = a_path.find('/', from);

      parts.push_back(a_path.substr(from, slash - from));

      if (slash == std::string::npos) {
        break;
      }

      from = slash + 1;
    }

    if (int(parts.size()) > a_stack.Size) {
      return false;
    }

    const auto hash = [](const std::string& a_part, const ImGuiID a_seed) {
      const bool digits = !a_part.empty() && a_part.find_first_not_of("0123456789") == std::string::npos;

      if (digits) {
        const int n = std::atoi(a_part.c_str());

        return ImHashData(&n, sizeof(n), a_seed);
      }

      return ImHashStr(a_part.c_str(), 0, a_seed);
    };

    // The item under the top of the stack, each part above under the entry below it.
    ImGuiID expected = a_id;
    int     level    = a_stack.Size - 1;

    for (size_t k = parts.size(); k-- > 0;) {
      if (level < 0 || hash(parts[k], a_stack[level]) != expected) {
        return false;
      }

      expected = a_stack[level];
      level--;
    }

    return true;
  }

  // Whether the item just added was taken by an ID path of the same label (not to be listed twice).
  bool
  idPathMatched(const char* a_label) const
  {
    return !m_drawing.empty() && m_drawing.back().first == a_label &&
           m_drawing.back().second.Min.x == m_lastBox.Min.x && m_drawing.back().second.Min.y == m_lastBox.Min.y;
  }

  double
  seconds() const
  {
    return std::chrono::duration<double>(Clock::now() - m_begin).count();
  }

  void
  push(SDL_Event a_event) const
  {
    switch (a_event.type) {
    case SDL_MOUSEMOTION: {
      a_event.motion.windowID = m_windowId;

      break;
    }
    case SDL_MOUSEBUTTONDOWN:
    case SDL_MOUSEBUTTONUP: {
      a_event.button.windowID = m_windowId;

      break;
    }
    case SDL_KEYDOWN:
    case SDL_KEYUP: {
      a_event.key.windowID = m_windowId;

      break;
    }
    case SDL_TEXTINPUT: {
      a_event.text.windowID = m_windowId;

      break;
    }
    default: {
      break;
    }
    }

    SDL_PushEvent(&a_event);
  }

  // Where a target is on the window; false when an item is not drawn.
  bool
  where(const Target& a_target, ImVec2& a_at) const
  {
    switch (a_target.m_kind) {
    case Target::Kind::Frame: {
      a_at = ImVec2(m_frameAt.x + a_target.m_x * m_frameSize.x, m_frameAt.y + a_target.m_y * m_frameSize.y);

      return m_frameSize.x > 0.0F;
    }
    case Target::Kind::Window: {
      a_at = ImVec2(a_target.m_x * float(m_windowW), a_target.m_y * float(m_windowH));

      return true;
    }
    default: {
      // Items labeled exactly so first; only when there are none, those whose label before "##" is.
      for (const bool exact : {true, false}) {
        int seen = 0;

        for (const auto& item : m_items) {
          const std::string& label = item.first;
          const size_t       cut   = label.find("##");
          const bool         match =
            exact ? label == a_target.m_label : (cut != std::string::npos && label.substr(0, cut) == a_target.m_label);

          if (match && ++seen == a_target.m_index) {
            a_at =
              ImVec2(0.5F * (item.second.Min.x + item.second.Max.x), 0.5F * (item.second.Min.y + item.second.Max.y));

            return true;
          }
        }

        if (seen > 0) {
          return false;
        }
      }

      return false;
    }
    }
  }

  void
  moveTo(const ImVec2 a_at)
  {
    m_pointer = a_at;

    SDL_Event event{};

    event.type         = SDL_MOUSEMOTION;
    event.motion.x     = int(std::lround(a_at.x));
    event.motion.y     = int(std::lround(a_at.y));
    event.motion.state = m_pressed ? SDL_BUTTON_LMASK : 0U;

    this->push(event);
  }

  void
  button(const bool a_down, const ImVec2 a_at)
  {
    SDL_Event event{};

    event.type          = a_down ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP;
    event.button.button = SDL_BUTTON_LEFT;
    event.button.state  = a_down ? SDL_PRESSED : SDL_RELEASED;
    event.button.clicks = 1;
    event.button.x      = int(std::lround(a_at.x));
    event.button.y      = int(std::lround(a_at.y));

    m_pressed = a_down;

    this->push(event);
  }

  static SDL_Event
  keyEvent(const bool a_down, const SDL_Keycode a_key, const Uint16 a_mods)
  {
    SDL_Event event{};

    event.type                = a_down ? SDL_KEYDOWN : SDL_KEYUP;
    event.key.state           = a_down ? SDL_PRESSED : SDL_RELEASED;
    event.key.keysym.sym      = a_key;
    event.key.keysym.scancode = SDL_GetScancodeFromKey(a_key);
    event.key.keysym.mod      = a_mods;

    return event;
  }

  // A key pressed with modifiers and let go after a_hold seconds: the modifiers pressed first and let go last, as SDL
  // and ImGui read them (ImGui takes the modifiers from each key event, and ignores typing while Ctrl is held).
  void
  chord(const SDL_Keycode a_key, const Uint16 a_mods, const double a_now, const double a_hold)
  {
    const SDL_Keycode modifiers[2][2] = {{KMOD_LCTRL, SDLK_LCTRL}, {KMOD_LSHIFT, SDLK_LSHIFT}};

    SDL_SetModState(SDL_Keymod(a_mods));

    for (const auto& modifier : modifiers) {
      if ((a_mods & modifier[0]) != 0) {
        this->push(keyEvent(true, modifier[1], a_mods));
      }
    }

    this->push(keyEvent(true, a_key, a_mods));

    const auto release = [&](const SDL_Event& a_event) {
      if (a_hold > 0.0) {
        m_later.emplace_back(a_now + a_hold, a_event);
      }
      else {
        this->push(a_event);
      }
    };

    release(keyEvent(false, a_key, a_mods));

    for (const auto& modifier : modifiers) {
      if ((a_mods & modifier[0]) != 0) {
        release(keyEvent(false, modifier[1], KMOD_NONE));
      }
    }

    if (a_hold <= 0.0) {
      SDL_SetModState(KMOD_NONE);
    }
  }

  // Ctrl held, or let go, as the window reads it: through SDL's modifier state and ImGui's key events.
  void
  holdCtrl(const bool a_down)
  {
    this->holdModifiers(KMOD_LCTRL, a_down);
  }

  // Ctrl and Shift (those in a_mods) held, or let go, likewise.
  void
  holdModifiers(const Uint16 a_mods, const bool a_down)
  {
    SDL_SetModState(a_down ? SDL_Keymod(a_mods) : KMOD_NONE);

    if ((a_mods & KMOD_LCTRL) != 0) {
      this->push(keyEvent(a_down, SDLK_LCTRL, a_down ? a_mods : Uint16(KMOD_NONE)));
    }
    if ((a_mods & KMOD_LSHIFT) != 0) {
      this->push(keyEvent(a_down, SDLK_LSHIFT, a_down ? a_mods : Uint16(KMOD_NONE)));
    }
  }

  // The step under way, or the next one, played on to the time now; false when it waits for a later frame.
  bool
  play(const double a_now)
  {
    if (m_next >= m_steps.size()) {
      if (m_later.empty() && a_now >= m_stepAt + 0.5 && a_now >= m_captionUntil) {
        this->close();

        m_finished = true;
      }

      return false;
    }

    Step&        step    = m_steps[m_next];
    const double elapsed = a_now - m_stepAt;

    // A step's targets are found when it starts, among the items last drawn; an item not drawn yet (a menu opening) is
    // waited for, a while.
    if (!m_started) {
      if (step.m_kind == Step::Kind::Move || step.m_kind == Step::Kind::Click || step.m_kind == Step::Kind::Drag ||
          step.m_kind == Step::Kind::Wheel) {
        if (!this->where(step.m_from, m_to) || (step.m_kind == Step::Kind::Drag && !this->where(step.m_to, m_dragTo))) {
          if (elapsed > 3.0) {
            m_error = "line " + std::to_string(step.m_line) + ": no item '" +
                      (step.m_from.m_kind == Target::Kind::Item ? step.m_from.m_label : step.m_to.m_label) +
                      "' was drawn";
          }

          return false;
        }
      }

      m_started  = true;
      m_stepAt   = a_now;
      m_moveFrom = m_pointer;

      if (step.m_ctrl && step.m_kind == Step::Kind::Click) {
        this->holdCtrl(true);
      }

      return true;
    }

    const auto ease = [](const double a_t) {
      const double t = a_t < 0.0 ? 0.0 : (a_t > 1.0 ? 1.0 : a_t);

      return float(t * t * (3.0 - 2.0 * t));
    };

    const auto lerp = [](const ImVec2 a_a, const ImVec2 a_b, const float a_t) {
      return ImVec2(a_a.x + a_t * (a_b.x - a_a.x), a_a.y + a_t * (a_b.y - a_a.y));
    };

    bool done = true;

    switch (step.m_kind) {
    case Step::Kind::Wait: {
      done = elapsed >= step.m_seconds;

      break;
    }
    case Step::Kind::Move:
    case Step::Kind::Click: {
      // To the target; a click is then pressed, released a moment later, and done once the release has been taken.
      const double press = 0.12;

      this->moveTo(lerp(m_moveFrom, m_to, ease(elapsed / step.m_seconds)));

      done = elapsed >= step.m_seconds;

      if (step.m_kind == Step::Kind::Click && done) {
        if (!m_pressed && !m_released) {
          this->button(true, m_to);
        }
        if (m_pressed && elapsed >= step.m_seconds + press) {
          this->button(false, m_to);

          m_released = true;
        }

        done = m_released && elapsed >= step.m_seconds + 2.0 * press;

        if (done) {
          m_released = false;

          if (step.m_ctrl) {
            this->holdCtrl(false);
          }
        }
      }

      break;
    }
    case Step::Kind::Drag: {
      // To the start, pressed, along to the end, released.
      const double reach = 0.5;

      if (elapsed < reach) {
        this->moveTo(lerp(m_moveFrom, m_to, ease(elapsed / reach)));

        done = false;
      }
      else {
        if (!m_pressed) {
          this->moveTo(m_to);
          this->button(true, m_to);
        }

        this->moveTo(lerp(m_to, m_dragTo, ease((elapsed - reach) / step.m_seconds)));

        done = elapsed >= reach + step.m_seconds;

        if (done) {
          this->button(false, m_dragTo);
        }
      }

      break;
    }
    case Step::Kind::Wheel: {
      // To the target; the modifiers held, the notches rolled one at a time, evenly, and the modifiers let go.
      const double reach = 0.5;
      const Uint16 mods  = Uint16((step.m_ctrl ? KMOD_LCTRL : 0) | (step.m_shift ? KMOD_LSHIFT : 0));
      const int    total = step.m_notches < 0 ? -step.m_notches : step.m_notches;

      if (elapsed < reach) {
        this->moveTo(lerp(m_moveFrom, m_to, ease(elapsed / reach)));

        done = false;

        break;
      }

      if (m_rolled == 0 && !m_holding) {
        this->moveTo(m_to);
        this->holdModifiers(mods, true);

        m_holding = true;
      }

      const double share = (elapsed - reach) / step.m_seconds;
      const int    due   = share >= 1.0 ? total : 1 + int(share * double(total - 1));

      for (; m_rolled < due; m_rolled++) {
        SDL_Event event{};

        event.type            = SDL_MOUSEWHEEL;
        event.wheel.y         = step.m_notches < 0 ? -1 : 1;
        event.wheel.direction = SDL_MOUSEWHEEL_NORMAL;
#if SDL_VERSION_ATLEAST(2, 0, 18)
        event.wheel.preciseY = float(event.wheel.y);
#endif
#if SDL_VERSION_ATLEAST(2, 26, 0)
        event.wheel.mouseX = int(std::lround(m_to.x));
        event.wheel.mouseY = int(std::lround(m_to.y));
#endif

        this->push(event);
      }

      done = m_rolled >= total && elapsed >= reach + step.m_seconds + 0.1;

      if (done) {
        this->holdModifiers(mods, false);

        m_rolled  = 0;
        m_holding = false;
      }

      break;
    }
    case Step::Kind::Key: {
      const Uint16 mods = Uint16((step.m_ctrl ? KMOD_LCTRL : 0) | (step.m_shift ? KMOD_LSHIFT : 0));

      this->chord(keyOf(step.m_text), mods, a_now, 0.08);

      break;
    }
    case Step::Kind::Type: {
      // What is in the field selected and replaced, a character at a time.
      const double rate = 18.0;

      if (m_typed == 0 && !m_selectedAll) {
        this->chord(SDLK_a, KMOD_LCTRL, a_now, 0.0);

        m_selectedAll = true;

        return false;
      }

      // SDL drops text events while its text input is off, as it may be when no field asked for it yet.
      SDL_EventState(SDL_TEXTINPUT, SDL_ENABLE);

      const auto due = std::min(step.m_text.size(), static_cast<size_t>(elapsed * rate) + 1U);

      for (; m_typed < due; m_typed++) {
        SDL_Event event{};

        event.type         = SDL_TEXTINPUT;
        event.text.text[0] = step.m_text[m_typed];
        event.text.text[1] = '\0';

        this->push(event);
      }

      done = m_typed >= step.m_text.size();

      if (done) {
        m_typed       = 0;
        m_selectedAll = false;
      }

      break;
    }
    case Step::Kind::File: {
      m_files.push_back(step.m_text);

      break;
    }
    case Step::Kind::Caption: {
      m_caption      = step.m_text;
      m_captionUntil = a_now + step.m_seconds;

      break;
    }
    case Step::Kind::Items: {
      for (const auto& item : m_items) {
        std::printf("ebgstudio: demo item \"%s\" at (%.0f, %.0f) to (%.0f, %.0f)\n",
                    item.first.c_str(),
                    double(item.second.Min.x),
                    double(item.second.Min.y),
                    double(item.second.Max.x),
                    double(item.second.Max.y));
      }

      break;
    }
    }

    if (done) {
      m_next++;
      m_started = false;
      m_stepAt  = a_now;
    }

    return done;
  }

  // The recording finished: ffmpeg's exit status is the demo's error if it failed (a recording cut short).
  void
  close()
  {
    if (m_pipe != nullptr) {
      const int status = EBGEOMETRY_STUDIO_PCLOSE(m_pipe);

      m_pipe = nullptr;

      if (status != 0 && m_error.empty()) {
        m_error = "ffmpeg failed to write " + m_output + " (status " + std::to_string(status) + ")";
      }
    }
  }

  int m_width       = 1600;
  int m_height      = 900;
  int m_raysPerSide = 0;

  std::vector<Step> m_steps;
  size_t            m_next     = 0;
  bool              m_started  = false;
  bool              m_finished = false;
  int               m_rolled   = 0;
  bool              m_holding  = false;
  std::string       m_error;

  Clock::time_point m_begin  = Clock::now();
  double            m_stepAt = 0.0;

  // The items drawn in the last frame, and in the one being drawn: label and box.
  std::vector<std::pair<std::string, ImRect>> m_items;
  std::vector<std::pair<std::string, ImRect>> m_drawing;
  ImGuiID                                     m_lastId = 0;
  ImRect                                      m_lastBox;

  // The script's labels, also tried as ID paths.
  std::vector<std::string> m_paths;

  // The pointer.
  ImVec2 m_pointer  = ImVec2(800.0F, 450.0F);
  ImVec2 m_moveFrom = ImVec2(0.0F, 0.0F);
  ImVec2 m_to       = ImVec2(0.0F, 0.0F);
  ImVec2 m_dragTo   = ImVec2(0.0F, 0.0F);
  bool   m_pressed  = false;
  bool   m_released = false;

  // Events for later (a button's or a key's release), with their times.
  std::vector<std::pair<double, SDL_Event>> m_later;

  size_t m_typed       = 0;
  bool   m_selectedAll = false;

  std::vector<std::string> m_files;

  std::string m_caption;
  double      m_captionUntil = 0.0;

  // The window.
  Uint32 m_windowId  = 0;
  int    m_windowW   = 0;
  int    m_windowH   = 0;
  ImVec2 m_frameAt   = ImVec2(0.0F, 0.0F);
  ImVec2 m_frameSize = ImVec2(0.0F, 0.0F);

  // The recording.
  std::string          m_output;
  FILE*                m_pipe   = nullptr;
  int                  m_pipeW  = 0;
  int                  m_pipeH  = 0;
  uint64_t             m_frames = 0;
  std::vector<uint8_t> m_pixels;
};

} // namespace Studio

// ImGui's hooks for a test engine, which report each item drawn to the demo playing. Defined here, in the one
// translation unit that includes this header (main.cpp, through Window.hpp).
void
ImGuiTestEngineHook_ItemAdd(ImGuiContext* ctx, ImGuiID a_id, const ImRect& a_box, const ImGuiLastItemData*)
{
  if (Studio::Demo* demo = Studio::Demo::current()) {
    demo->itemAdded(ctx, a_id, a_box);
  }
}

void
ImGuiTestEngineHook_ItemInfo(ImGuiContext*, ImGuiID a_id, const char* a_label, ImGuiItemStatusFlags)
{
  if (Studio::Demo* demo = Studio::Demo::current()) {
    demo->itemInfo(a_id, a_label);
  }
}

void
ImGuiTestEngineHook_Log(ImGuiContext*, const char*, ...)
{}

const char*
ImGuiTestEngine_FindItemDebugLabel(ImGuiContext*, ImGuiID)
{
  return nullptr;
}

#endif
