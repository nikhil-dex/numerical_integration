# GUI Libraries Used in This Project

## Overview

This project uses **Dear ImGui** as the main GUI library, with **ImPlot** for graph visualization, and **GLFW** for window management.

## Libraries Breakdown

### 1. **Dear ImGui** (Main GUI Library)
- **Website:** https://github.com/ocornut/imgui
- **Version:** v1.89.9
- **Type:** Header-only, immediate-mode GUI library
- **Purpose:** 
  - Creates all UI controls (buttons, input fields, dropdowns, tables)
  - Handles user interactions
  - Manages windows and layouts
- **Why we chose it:**
  - ✅ No installation needed (header-only)
  - ✅ Cross-platform (Windows, macOS, Linux)
  - ✅ Simple and lightweight
  - ✅ Auto-downloaded by CMake
  - ✅ Very popular and well-maintained

### 2. **ImPlot** (Graph/Plotting Library)
- **Website:** https://github.com/epezent/implot
- **Version:** v0.16
- **Type:** Extension of ImGui for plotting
- **Purpose:**
  - Creates the graph visualization
  - Plots function curves
  - Shows shaded integration area
  - Displays sample points
- **Why we chose it:**
  - ✅ Works seamlessly with ImGui
  - ✅ Header-only (no installation)
  - ✅ Perfect for mathematical visualizations
  - ✅ Auto-downloaded by CMake

### 3. **GLFW** (Window Management)
- **Website:** https://www.glfw.org/
- **Version:** 3.3.8
- **Type:** Window and input library
- **Purpose:**
  - Creates the application window
  - Handles keyboard and mouse input
  - Manages OpenGL context
- **Why we chose it:**
  - ✅ Standard library for ImGui
  - ✅ Cross-platform
  - ✅ Lightweight
  - ✅ Auto-downloaded by CMake

### 4. **OpenGL** (Rendering)
- **Type:** Graphics API (system-provided)
- **Purpose:**
  - Renders the GUI and graphics
  - Used by ImGui and ImPlot for drawing
- **Note:** Already installed on your system (no download needed)

## How They Work Together

```
┌─────────────────────────────────────────┐
│         Your Application                │
│  (main.cpp)                             │
└─────────────────────────────────────────┘
              │
              ▼
┌─────────────────────────────────────────┐
│         Dear ImGui                      │
│  - Buttons, Inputs, Dropdowns           │
│  - Tables, Windows                      │
└─────────────────────────────────────────┘
              │
    ┌─────────┴─────────┐
    ▼                   ▼
┌──────────┐      ┌──────────┐
│ ImPlot   │      │ GLFW     │
│ - Graphs │      │ - Window │
│ - Charts │      │ - Input  │
└──────────┘      └──────────┘
    │                   │
    └─────────┬─────────┘
              ▼
┌─────────────────────────────────────────┐
│         OpenGL                          │
│  - Rendering                            │
└─────────────────────────────────────────┘
```

## Installation

**No manual installation needed!** All libraries are automatically downloaded by CMake when you build the project:

```bash
cmake ..
cmake --build .
```

CMake's `FetchContent` automatically:
1. Downloads Dear ImGui from GitHub
2. Downloads ImPlot from GitHub
3. Downloads GLFW from GitHub
4. Compiles them with your project

## File Locations

After building, you can find the downloaded libraries in:
```
build/_deps/
├── imgui-src/     (Dear ImGui source code)
├── implot-src/    (ImPlot source code)
└── glfw-src/      (GLFW source code)
```

## Advantages of This Approach

1. **No Manual Installation** - Everything is auto-downloaded
2. **Cross-Platform** - Works on Windows, macOS, and Linux
3. **Lightweight** - Header-only libraries, no large dependencies
4. **Simple** - Just need CMake and a C++ compiler
5. **Professional** - Industry-standard libraries used in many applications

## Comparison with Other GUI Libraries

| Library | Installation | Complexity | Cross-Platform |
|---------|-------------|------------|----------------|
| **Qt** | Requires installation | Complex | ✅ Yes |
| **GTK** | Requires installation | Complex | ✅ Yes |
| **wxWidgets** | Requires installation | Moderate | ✅ Yes |
| **Dear ImGui** | Auto-downloaded | Simple | ✅ Yes |

## Summary

- **Main GUI:** Dear ImGui (immediate-mode, header-only)
- **Graph/Plotting:** ImPlot (extension of ImGui)
- **Window Management:** GLFW (standard for ImGui)
- **Rendering:** OpenGL (system-provided)

All libraries are automatically downloaded and compiled with your project - no manual installation required!

