# Test Report

## Environment

* Windows 11, Visual Studio Community 2026 (18.13), platform toolset v145, **Win32 Debug** build.
* The automated algorithm checks (section 3) were run separately with g++ (C++11) on a build with graphics
  calls replaced by a recording stub; the Visual Studio build was tested by hand (sections 1 and 2).

## 1. Problem 1 - circle rasterization (manual)

Procedure: run, choose `1`, press and drag with the left button inside the grid, release.

| # | Test | Expected | Result | Screenshot |
|---|---|---|---|---|
| 1.1 | Small circle (about 3 points wide) | Ring of highlighted points, original circle thick blue, inner and outer circles thin red | Passed. Console: inner radius 1.35, outer radius 2.08 | `problem1_small_circle.png` |
| 1.2 | Medium circle (about 9 points wide) | Same | Passed. Console: inner radius 3.96, outer radius 4.88 | `problem1_medium_circle.png` |
| 1.3 | Circle whose center is inside the grid but which extends beyond its upper left edge | Only the part of the circle that reaches grid points is highlighted; nothing is drawn outside the grid | Passed. Console: inner radius 9.05, outer radius 9.61 | `problem1_circle_partly_off_grid.png` |
| 1.4 | Pressing again after a result | The previous result is cleared and a new circle starts | Passed (visible in the sequence of console lines, one line per circle drawn) | - |

## 2. Problem 2 - best-fit circle (manual)

Procedure: run, choose `2`, click points, press `G`; `C` clears.

| # | Test | Expected | Result | Screenshot |
|---|---|---|---|---|
| 2.1 | 9 points: 8 around a ring and the center, then `G` | Red circle around the ring | Passed. Console: best-fit circle center (9.00, 10.00), radius 3.89 (from 9 points). The center point pulls the least-squares radius slightly below the ring radius, as expected | `problem2_best_fit_circle.png` |
| 2.2 | 4 points in a straight line, then `G` | No circle; message that the points are collinear | Passed: "These points lie on a straight line - no circle fits them" | `problem2_collinear_points.png` |
| 2.3 | `C`, then 2 points, then `G` | No circle; message asking for at least 3 points | Passed: "Select at least 3 points first (2 selected)"; the console also shows "Grid cleared" from the `C` press | `problem2_too_few_points.png` |

## 3. Automated checks of the algorithms (`Tests/LogicTests.cpp`)

| Check | Result |
|---|---|
| 20,000 random circles inside the grid (random centers and radii): no duplicate points | Passed |
| Same circles: every highlighted point within 0.5 grid spacing of the circle (worst case seen 0.4999) | Passed |
| Same circles: inner/outer radii equal the minimum/maximum distance of the highlighted points | Passed |
| Same circles: each highlighted point has at least 2 highlighted neighbours (closed ring, no gaps) | Passed |
| Circle of radius 0, a circle entirely outside the grid, a circle larger than the grid | No points highlighted, no errors |
| Circle centered on a grid corner (partial arc) | 12 points highlighted, no errors |
| Tiny circle (radius 0.2) around a grid point | That single point |
| Fit of 6 points exactly on a circle (center (10,10), radius 5) | Center (10.000000, 10.000000), radius 5.000000 |
| Fit through 3 points (0,0), (4,0), (0,3) | Center (2, 1.5), radius 2.5 (the exact circumcircle) |
| Fit of noisy points and of points on a short arc | Matches an independent NumPy least-squares solve to 9 decimals |
| 6 collinear points; 5 points in one row | Reported as degenerate (no circle) |
| 0 points and 2 points | Reported as too few points |

Result: all checks passed. The gap check found a real defect in an earlier version of the rasterizer (gaps at the
boundaries between the shallow and steep parts of the circle); it was fixed by running both the column and row
passes over the whole grid (see `Docs/ALGORITHMS.md`).

## 4. Not tested / known limits

* Window resizing and the maximized window were not checked by hand in Visual Studio.
* Only Win32 (x86) builds were tested; the supplied GLUT library does not support x64.
* The extra-credit ellipse was not implemented.
