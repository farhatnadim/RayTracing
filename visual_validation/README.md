# visual_validation

A small native OpenGL viewer that draws the ray-tracer's geometry in 3D so you
can rotate around it and see exactly what the ray-tracer is computing:

- camera origin at `(0, 0, 0)` (yellow frustum marker)
- the viewport rectangle at `z = -1` (pale blue outline)
- the sphere at `(0, 0, -1)` with radius `0.5` (red wireframe)
- the tangent cone from the camera to the sphere (orange rulings),
  plus its cross-section on the viewport — the projected disc the
  rasterizer paints red (bright red ring)
- a grid of sample rays from the camera through the viewport, red when
  `hit_sphere` returns true, dim blue otherwise

The hit test is a verbatim port of `color.h::hit_sphere`, so what you see in 3D
matches what the renderer puts in `image.ppm`.

## Dependencies

macOS (Homebrew):

```bash
brew install glfw glm
```

OpenGL is provided by the system framework — no GLEW needed.

Linux (Debian/Ubuntu):

```bash
sudo apt install libglfw3-dev libglm-dev libglew-dev
```

Windows (vcpkg):

```powershell
vcpkg install glfw3 glm glew
cmake -S visual_validation -B visual_validation/build ^
      -DCMAKE_TOOLCHAIN_FILE=<vcpkg-root>/scripts/buildsystems/vcpkg.cmake
cmake --build visual_validation/build --config Release
```

GLEW is used as the OpenGL 3.3 core extension loader on Linux and Windows.

## Build & run

```bash
cmake -S visual_validation -B visual_validation/build
cmake --build visual_validation/build
./visual_validation/build/visualize
```

## Controls

| Input                | Action                                |
| -------------------- | ------------------------------------- |
| left-mouse drag      | orbit the view                        |
| scroll               | zoom in / out                         |
| `1`                  | toggle XYZ axes                       |
| `2`                  | toggle camera marker                  |
| `3`                  | toggle viewport rectangle             |
| `4`                  | toggle sphere wireframe               |
| `5`                  | toggle tangent cone + projected disc  |
| `6`                  | toggle sample rays                    |
| `R`                  | reset the orbit camera                |
| `Esc`                | quit                                  |

## What to look for

- The bright red ring (projected disc on the viewport) is **larger** than the
  sphere's equator — that's the perspective silhouette, and it's the boundary
  between hit-rays and miss-rays.
- Rotating the view from above makes it visually obvious that the camera sees
  the *whole* sphere through a tangent cone, not a "slice" at the viewport
  plane.
- Toggling rays (`6`) and sphere (`4`) lets you see how every red ray
  intersects the sphere and every blue ray misses it.
