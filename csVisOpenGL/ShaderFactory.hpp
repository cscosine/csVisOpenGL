#pragma once

#include <map>
#include <memory>
#include <unordered_map>

#include <Eigen/Core>

#include <QOpenGLFunctions>
#include <QString>

class QImage;
class QOpenGLShader;

namespace csVisOpenGL {
class Shader;

class ShaderFactory {
public:
  enum ShaderNames { kDiffuseUniform, kDiffusePerVertex, kMesh, kMeshColor, kBackground, kTexture };

public:
  ShaderFactory();
  virtual ~ShaderFactory();

  // owns the compiled shaders: not copyable
  ShaderFactory(ShaderFactory const &) = delete;
  ShaderFactory &operator=(ShaderFactory const &) = delete;

  std::unique_ptr<Shader> createShader(ShaderNames shader);

private:
  struct ShaderProgramNames {
    QString vertexProgramName;
    QString fragmentProgramName;

    ShaderProgramNames(const QString &vertexProgram, const QString &fragmentProgram)
        : vertexProgramName(vertexProgram), fragmentProgramName(fragmentProgram) {}
    ShaderProgramNames() {}
  };

  std::map<int, ShaderProgramNames> m_shaderProgramNames;
  std::map<QString, std::unique_ptr<QOpenGLShader>> m_vertexShaders;
  std::map<QString, std::unique_ptr<QOpenGLShader>> m_fragmentShaders;
};
} // namespace csVisOpenGL
