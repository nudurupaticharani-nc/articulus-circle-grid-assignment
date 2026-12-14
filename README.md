# Circle Rasterization and Best-Fit Circle

Two small interactive programs written in C++ with OpenGL/GLUT, built on the provided `Canvas` skeleton.
Both draw a 20 x 20 grid of points and let the user work with circles on it.

* **Problem 1 - Circle rasterization.** Drag with the left mouse button to draw a circle. When the button is
  released, the grid points that best represent the circle are highlighted in blue, and three circles are
  drawn: the original (thick blue) and the inner and outer circles of the highlighted points (thin red).
* **Problem 2 - Best-fit circle.** Click grid points to select or deselect them (blue). Press `G` to draw the
  circle that best fits the selected points in the least-squares sense, and `C` to clear everything.

The extra-credit ellipse was not attempted.

## Build and run

Requirements: Windows, Visual Studio 2022 or newer with the *Desktop development with C++* workload.

1. Open `Assignment.sln`. The project was created for Visual Studio 2013 and is set to use whichever platform
   toolset the installed Visual Studio provides by default (`$(DefaultPlatformToolset)`). If Visual Studio reports a
   missing toolset, set *Project > Properties > Configuration Properties > General > Platform Toolset* to an
   installed one (for example v143 or v145) for all configurations.
2. Select the **Debug** (or Release) configuration and the **Win32** (x86) platform. The supplied GLUT library
   (`glut32.lib` / `glut32.dll`, included in the project folder) is 32-bit, so x64 will not link.
3. Press F5. A console window asks which program to run: type `1` or `2` and press Enter.
   (You can also pass the number as a command-line argument, e.g. `Assignment.exe 2`.)

### Controls

| Program | Input | Action |
|---|---|---|
| 1 | Left button down, drag, release | Draw a circle: the press point is the center, the distance to the mouse is the radius. A new press starts over. |
| 2 | Left click on a point | Select / deselect the point (clicks that miss every point by more than half a spacing are ignored) |
| 2 | `G` | Draw the best-fit circle through the selected points |
| 2 | `C` | Deselect all points and remove the circle |
| both | `ESC` | Quit |

The window title bar and the console show status messages (radius, number of highlighted points, fitted
center and radius, or why no circle can be drawn). The window can be resized; the grid scales with it.

## Source layout (folder `Assignment`)

| File(s) | Responsibility |
|---|---|
| `Canvas.h/.cpp` | Provided skeleton. Two small changes: a mouse-motion hook (`onMouseMove`, needed to follow a drag) and the `std::cos/sin/atan2` float overloads in place of `std::cosf/sinf/atan2f` for portability. |
| `Config.h` | All tunable constants (grid size, margins, colors, point sizes, line widths) |
| `Geometry.h` | `Vec2`, `Circle`, distance helper |
| `GridView.h/.cpp` | Maps between grid space (points at integer positions) and canvas pixels; keeps the grid square and centered when the window is resized |
| `PointGrid.h/.cpp` | Which grid points are selected; nearest-point lookup for mouse clicks |
| `CircleRasterizer.h/.cpp` | Problem 1 algorithm (no graphics code) |
| `CircleFitter.h/.cpp` | Problem 2 algorithm: least-squares fit with Gaussian elimination (no graphics code) |
| `GridCanvas.h/.cpp` | Shared canvas: draws the grid, converts mouse positions, draws circles in grid space |
| `CircleRasterizerCanvas.h/.cpp` | Problem 1 user interaction |
| `BestFitCircleCanvas.h/.cpp` | Problem 2 user interaction |
| `main.cpp` | Chooses and starts a program |

The two algorithms contain no OpenGL code, so they can be tested on their own (see `Tests`).

## Documentation

* `Docs/ALGORITHMS.md` - how both algorithms work and why, including edge cases and limitations.
* `Docs/TEST_REPORT.md` - what was tested, how, and the results.
* `Screenshots` - screenshots of both programs running.
* `Tests/LogicTests.cpp` - automated checks of the two algorithms.

## Notes and limitations

* Windows and 32-bit only (because of the supplied GLUT library).
* All geometry is computed in floating point in grid space. `Canvas::drawCircle` takes an integer pixel center
  and radius, so a drawn circle can be off by up to half a pixel; this affects only the picture.
* Problem 2 minimizes the algebraic error (a linear problem solved exactly). For points on a short arc, or
  with noise, this tends to give a slightly smaller circle than a geometric (true distance) fit; see
  `Docs/ALGORITHMS.md`.

## Development note

Developed with assistance from an AI assistant (Claude) for design discussion and code; built, run and
tested by the author.
