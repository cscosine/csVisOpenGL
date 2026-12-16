# Changelog

The changes of each csVisOpenGL release that matter to the code using it. csVisOpenGL is released with csfoundation.

## Unreleased (0.3.1)

- **Changed, needs csCMake 1.4.0**: the preset layout `src`, csCMake beside csVisOpenGL in `<workspace>/src/csCMake`.

## v0.3.0 (2026-12-02)

- **Changed, breaking: the public names follow the cscosine C++ rules** (clang-tidy `readability-identifier-naming`).
  What to change in a project using csVisOpenGL:
  - the colours: `Color::red` → `Color::kRed` (every colour of `Color`, `ColorLight`, `ColorDark`), `Color::white` /
    `black` → `kWhite` / `kBlack`, `palette` → `kPalette`;
  - `ShaderNames`: `DiffuseUniform` → `kDiffuseUniform` (and `kDiffusePerVertex`, `kMesh`, `kMeshColor`,
    `kBackground`, `kTexture`);
  - `SingleTextureRenderer::TextureInterpolation`: `Linear` / `Nearest` → `kLinear` / `kNearest`;
  - `Camera::zNearDefault` / `zFarDefault` → `kZNearDefault` / `kZFarDefault`;
  - `OrbitCameraController::defaultMouseMoveSpeed` → `kDefaultMouseMoveSpeed` (and the other `kDefault*` speeds and
    smoothings).
- **Changed, breaking: the classes owning OpenGL objects are not copyable** (`Vao`, `TexturesManager`, `ShaderFactory`,
  `Shader`, `Renderer` and the renderers): a copy deleted the same OpenGL names twice. The texture sizes of
  `TexturesManager` are private (`getTextureSize`).
- **Fixed: the depth test.** Each frame sets its depth state (clear to 1, `GL_LESS`, test and writes on) before
  clearing; before, the clear value was set to 0 once in `initializeGL`, which with `GL_LESS` rejects every fragment
  wherever that state holds.
- **Fixed: `Frame::event` passes the events on to `QOpenGLWidget::event`** (it called `QWidget::event`, skipping
  `QOpenGLWidget`'s handling).
- **Fixed: `SingleTextureRenderer` draws nothing without a texture** (it drew with texture name -1).
- **Fixed: `ShaderFactory`** owns its shaders (they leaked) and reports a shader file that cannot be opened.
- Builds without warnings with Clang and GCC and without clang-tidy errors (`cscmake_checks_standard`), `M_PI` replaced
  by `EIGEN_PI` (no `_USE_MATH_DEFINES`), Eigen's deprecated `eulerAngles` by `canonicalEulerAngles`.
- Tests (Catch2, `csVisOpenGLTest`): the camera, the orbit controller, the signals of a frame and a controller, the
  colours. Configurations `Coverage` and `Sanitize` of csCMake, with a minimum coverage: the quality checks of
  csfoundation's CI.
