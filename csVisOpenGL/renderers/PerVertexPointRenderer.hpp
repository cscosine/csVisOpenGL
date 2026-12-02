#pragma once

#include <csVisOpenGL/Renderer.hpp>

namespace csVisOpenGL {
class PerVertexPointRenderer : public Renderer {

public:
  PerVertexPointRenderer();
  ~PerVertexPointRenderer() override;

  void setPointSize(float pointSize) { this->m_pointSize = pointSize; }
  void setSmoothPoints(bool set) { this->m_smoothPoints = set; }

  void setUniformColor(const Eigen::Vector4f &color);
  void setUniformColor(const Eigen::Vector3f &color);
  void setPoints(const Eigen::Matrix3Xf &positions, const Eigen::Matrix4Xf &colors);
  void setPoints(const Eigen::Matrix3Xf &positions, const Eigen::Matrix3Xf &colors);
  void setColors(const Eigen::Matrix3Xf &colors);
  void setColors(const Eigen::Matrix4Xf &colors);

private:
  void initializeConcrete() override;
  void drawConcrete(const Camera &camera, const Eigen::Matrix4f &m) override;

  GLfloat m_pointSize;
  bool m_smoothPoints;
};
} // namespace csVisOpenGL
