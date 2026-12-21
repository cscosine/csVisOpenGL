# csVisOpenGL

3D visualisation in C++ with OpenGL and Eigen

<!-- cs-template:begin (this block is owned by cs-project-template: do not edit; the rest of the file is the project's) -->
## Getting started

csVisOpenGL is built by the project that consumes it: no setup or build CI of its own. Formatting and checks:
`pre-commit install` once, then `pre-commit run --all-files` (also run by `.github/workflows/checks.yml`).

The shared files (setup, checks, CI, agent rules) come from
[cs-project-template](https://github.com/cscosine/cs-project-template); to bring them to its latest version, on a
branch: `copier update --defaults`.

## Working in VS Code

```bash
./open-code.sh [filter]       # Windows: .\open-code.ps1 [filter]
```

It opens VS Code on a build made by the project that builds csVisOpenGL; the filter, a part of its name (`gcc`),
chooses among several. For the first time in a window, the tests and the debugger refer to
[Working in VS Code](https://github.com/cscosine/cs-project-template/blob/main/docs/vscode.md).
<!-- cs-template:end -->

## What it draws

A `Frame` (a `QOpenGLWidget`) shows the scene of its visualizers through a camera moved by a camera controller.

- `Frame`: the widget. `addVisualizer` adds a `VisualizerInterface`; `connectSlotsInterface` and
  `connectCameraControllerSignals` connect a camera controller (its input events in, its cameras out).
- `VisualizerInterface`: what a scene implements. `initialize` once with an OpenGL context, then each frame `update`,
  `paintBackground`, `paint`, `paintTransparent`, `paintQt` (a `QPainter` over the image), `afterPaint`.
- `OrbitCameraController`: the camera orbits a pivot (mouse: rotate, move, zoom; keyboard: W A S D or the arrows,
  Shift faster), smoothed, within limits; perspective or orthographic.
- `Camera`: pose (x forward, y left, z up), projection, `worldToScreen` / `screenToWorld`.
- Component `renderers`: points, lines, meshes (uniform or per-vertex colour, lit), ellipsoids, a texture, backgrounds
  (solid, gradient). Component `painters`: axes, grid, boxes, cameras, checkerboard.
- `Color`, `ColorLight`, `ColorDark` (named colours and a 16-colour `kPalette`), `ColorUtils` (HSV, gradients).

A minimal scene, red points on a grid:

```cpp
#include <csVisOpenGL/Frame.hpp>
#include <csVisOpenGL/OrbitCameraController.hpp>
#include <csVisOpenGL/VisualizerInterface.hpp>
#include <csVisOpenGL/painters/PainterGrid.hpp>
#include <csVisOpenGL/renderers/UniformPointRenderer.hpp>

class Scene : public csVisOpenGL::VisualizerInterface {
public:
  void initialize(csVisOpenGL::ShaderFactory &shaderFactory,
                  std::shared_ptr<QOpenGLExtraFunctions> const &glExtraFunctions) override {
    m_points.initialize(shaderFactory, glExtraFunctions);
    m_points.setPoints(Eigen::Matrix3Xf::Random(3, 100));
    m_points.setUniformColor(Eigen::Vector3f(1.0F, 0.0F, 0.0F));
    m_points.setPointSize(5.0F);
    m_grid.initialize(shaderFactory, glExtraFunctions);
  }
  void paint(csVisOpenGL::Camera const &camera) override {
    m_points.draw(camera);
    m_grid.draw(camera);
  }

private:
  csVisOpenGL::UniformPointRenderer m_points;
  csVisOpenGL::PainterGrid m_grid;
};

// in a window: frame is a csVisOpenGL::Frame, the controller is kept alive with it
auto controller = std::make_shared<csVisOpenGL::OrbitCameraController>();
frame->connectSlotsInterface(*controller);
frame->connectCameraControllerSignals(controller->getCameraControllerSignals());
frame->addVisualizer(std::make_shared<Scene>());
```

CMake: `cs_find_package(myApp PUBLIC csVisOpenGL COMPONENTS csVisOpenGL painters renderers REQUIRED CONFIG)`.

The sample (`sample/`, target `csVisOpenGLSample`) is a window with every renderer and painter, the solid or gradient
background and the perspective or orthographic camera.

## Tests and quality checks

The tests (`csVisOpenGL/tests`, Catch2, target `csVisOpenGLTest`) run without an OpenGL context: the camera, the orbit
controller, the signals between a frame, a controller and a receiver, the colours; the classes owning OpenGL objects are
checked not copyable at compile time. The renderers, the painters and `Frame` need a context and are checked through
the sample.

The library builds without warnings with Clang and GCC (`cscmake_checks_standard`) and without clang-tidy errors. The
configurations `Coverage` and `Sanitize` (csCMake's) give the coverage (minimum: `COVERAGE_MINIMUM_LINES` /
`_BRANCHES` in `CMakeLists.txt`) and the AddressSanitizer / UndefinedBehaviorSanitizer runs of the tests; the CI of
csfoundation runs them.

## Sample

[`sample/`](sample/) shows how the library is used. It is built with the library, and it is a csCMake project of its own:
csfoundation builds it alone, on a clean machine, against the package just made, and starts it on another one.
