# C++ 3D curves hierarchy (CADEX test assignment)

A small C++17 project implementing a hierarchy of 3D parametric curves:

* `Curve` — abstract base with virtual `Evaluate(t)` returning `C(t)` and `C'(t)`;
* `Circle` in the XoY plane: `(r*cos(t), r*sin(t), 0)`;
* `Ellipse` in the XoY plane: `(a*cos(t), b*sin(t), 0)`;
* `Helix`: `(r*cos(t), r*sin(t), step*t/(2*pi))`, so `C(t+2*pi) = C(t) + (0,0,step)`.

All radii and the helix step are validated to be finite and strictly positive.

The program additionally writes two visualizations:

* `curves.svg` — a static isometric 2D drawing with black dots at the
  `t = PI/4` points;
* `curves3d.html` — an interactive 3D scene (three.js assets are vendored in
  `viewer/`, so no internet is needed). Open it in a browser: drag to orbit the
  camera, scroll to zoom, right-drag to pan. Curves are placed on a ring
  around the center; the ring radius is computed from their sizes with a safety
  margin so the figures do not intersect (this is only a display offset — the
  curve maths is unchanged). Z is the vertical axis (X/Y form the ground plane), dashed
  lines show the distance to the origin; labels attached to the curves show
  only their names (`Circle`, `Ellipse`, `Helix`), while the left-panel items
  show the number/type and XYZ coordinates, e.g. `Circle 3 · X 4.39 · Y 5.49 · Z 0.81`.
  Clicking an item in the
  left panel moves the camera target to that curve; the checkbox next to each
  item hides/shows that curve individually, and the **Hide all / Show all**
  buttons do the same for every curve.

The program creates random curves, prints their points/derivatives at `t = PI/4`,
collects **shared** (`std::shared_ptr`, never copies) circles into a second STL
vector, sorts them by radius and prints the total sum of their radii.

Bonus tasks are included: the curves live in a separate shared library
(`curves.dll` / `libcurves.so`) and the sum is computed with an OpenMP reduction
when OpenMP is available.

## Source layout

```
CMakeLists.txt
src/CurvesLib/   # library: public API in include/Curves/, sources in src/
src/App/         # executable using only the library's public API
```

## Build (any CMake-compatible compiler)

```sh
cmake -S . -B build
cmake --build build --config Release
build/bin/curves_demo          # on Windows: build\bin\curves_demo.exe
```

Visual Studio:

```sh
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

Useful options:

* `-DBUILD_SHARED_LIBS=OFF` — build a static library instead of `.dll`/`.so`;
* `-DCURVES_USE_OPENMP=OFF` — disable the OpenMP reduction (works without OpenMP).

There is no manual `new`/`delete`: all objects are owned by `std::shared_ptr`,
so there is neither explicit deallocation nor memory leaks.

Verified by compiling and running with GCC 13.2 (`-std=c++17 -Wall -Wextra`,
with and without OpenMP) and with MSVC (`/std:c++17 /W4 /openmp`), including a
separate DLL build with exported classes and functions. The CMake project was
also configured and built successfully (NMake generator + MSVC), producing
`curves.dll` and `curves_demo.exe` in `build/bin`. No warnings or errors.

Local note for this PC: the Windows SDK lives on `D:\Windows Kits\10` (version
`10.0.26100.0`) and CMake 3.31 does not yet recognize the "Visual Studio 2026"
instance, so configure with `-G "NMake Makefiles"` from a Developer Command
Prompt with the SDK `bin\x64`, `Include\ucrt`, `Include\um`, `Lib\ucrt\x64` and
`Lib\um\x64` paths added.
