#pragma once

#include <unordered_map>

#include <Eigen/Core>
#include <QOpenGLFunctions>
#include <QString>

class QImage;
class QOpenGLShader;

namespace csVisOpenGL {
class Shader;

class TexturesManager {
public:
  TexturesManager();
  virtual ~TexturesManager();

  // owns the GL names of the textures, deleted by the destructor: not copyable
  TexturesManager(TexturesManager const &) = delete;
  TexturesManager &operator=(TexturesManager const &) = delete;

  GLuint uploadTexture(const QImage &tex);
  Eigen::Vector2i getTextureSize(GLuint id) const;
  void releaseTexture(GLuint id);

private:
  std::unordered_map<GLuint, Eigen::Vector2i> m_textureSizes;
};
} // namespace csVisOpenGL
