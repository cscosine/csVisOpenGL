#include <QOpenGLContext>
#include <QOpenGLShader>
#include <QSurfaceFormat>
#include <csVisOpenGL/ShaderFactory.hpp>
#include <iostream>
#include <utility>

#include <csVisOpenGL/Shader.hpp>

#include <QFile>
#include <QImage>
#include <QOpenGLWidget>

namespace csVisOpenGL {

namespace {

// The #version line of the shaders for the current context: GLSL ES 3.00 for OpenGL ES; for a core profile (macOS: its
// only context newer than OpenGL 2.1) GLSL 3.30 core, 1.50 core below OpenGL 3.3; else GLSL 1.30 (OpenGL 3.0 and
// newer, compatibility profile: Linux, Windows)
QString glslVersionLine() {
  QOpenGLContext const *context = QOpenGLContext::currentContext();
  if (context->isOpenGLES())
    return QStringLiteral("#version 300 es\n");
  QSurfaceFormat const format = context->format();
  if (format.profile() == QSurfaceFormat::CoreProfile)
    return format.version() < qMakePair(3, 3) ? QStringLiteral("#version 150 core\n")
                                              : QStringLiteral("#version 330 core\n");
  return QStringLiteral("#version 130\n");
}

// The shader of type type compiled from the file fileName (read from the resources), cached in shaders; nullptr (and
// the error on std::cerr) when the file cannot be read or does not compile
QOpenGLShader *getOrCompileShader(std::map<QString, std::unique_ptr<QOpenGLShader>> &shaders, QString const &fileName,
                                  QOpenGLShader::ShaderTypeBit type) {
  auto const it = shaders.find(fileName);
  if (it != shaders.end())
    return it->second.get();

  QFile file(fileName);
  if (!file.open(QFile::ReadOnly)) {
    std::cerr << fileName.toStdString() << " shader: cannot open the file: " << file.errorString().toStdString()
              << '\n';
    return nullptr;
  }
  QString source = QString::fromUtf8(file.readAll());
  source.prepend(glslVersionLine());

  auto shader = std::make_unique<QOpenGLShader>(type);
  if (!shader->compileSourceCode(source)) {
    std::cerr << fileName.toStdString() << " shader compile error: " << shader->log().toStdString() << '\n';
    return nullptr;
  }
  QOpenGLShader *const compiled = shader.get();
  shaders.emplace(fileName, std::move(shader));
  return compiled;
}

} // namespace

ShaderFactory::ShaderFactory() {
  m_shaderProgramNames[ShaderNames::kDiffuseUniform] =
      ShaderProgramNames(":/shaders/uniformColor.vp", ":/shaders/diffuse.fp");
  m_shaderProgramNames[ShaderNames::kDiffusePerVertex] =
      ShaderProgramNames(":/shaders/vertexColor.vp", ":/shaders/diffuse.fp");
  m_shaderProgramNames[ShaderNames::kMesh] = ShaderProgramNames(":/shaders/mesh.vp", ":/shaders/mesh.fp");
  m_shaderProgramNames[ShaderNames::kMeshColor] =
      ShaderProgramNames(":/shaders/meshColor.vp", ":/shaders/meshColor.fp");
  m_shaderProgramNames[ShaderNames::kBackground] = ShaderProgramNames(":/shaders/bkg.vp", ":/shaders/bkg.fp");
  m_shaderProgramNames[ShaderNames::kTexture] = ShaderProgramNames(":/shaders/texture.vp", ":/shaders/texture.fp");
}

ShaderFactory::~ShaderFactory() = default;

std::unique_ptr<Shader> ShaderFactory::createShader(ShaderNames shader) {
  // Get the program names
  auto shaderNamesIterator = m_shaderProgramNames.find(int(shader));
  if (shaderNamesIterator == m_shaderProgramNames.end())
    return nullptr;
  QString const &vertexName = shaderNamesIterator->second.vertexProgramName;
  QString const &fragmentName = shaderNamesIterator->second.fragmentProgramName;

  QOpenGLShader *const vertex = getOrCompileShader(m_vertexShaders, vertexName, QOpenGLShader::Vertex);
  if (vertex == nullptr)
    return nullptr;
  QOpenGLShader *const fragment = getOrCompileShader(m_fragmentShaders, fragmentName, QOpenGLShader::Fragment);
  if (fragment == nullptr)
    return nullptr;

  return std::make_unique<Shader>(vertex, fragment);
}

} // namespace csVisOpenGL
