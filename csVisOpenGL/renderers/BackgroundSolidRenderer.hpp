#pragma once
#include <csVisOpenGL/Renderer.hpp>

namespace csVisOpenGL {

class BackgroundSolidRenderer : public Renderer {

public:
  BackgroundSolidRenderer();
  ~BackgroundSolidRenderer() override {}

  void setColor(const Eigen::Vector4f &color);
  void setColor(const Eigen::Vector3f &color);

  void setDefaultColor();

private:
  void initializeConcrete() override;
  void drawConcrete(const Camera &camera, const Eigen::Matrix4f &m) override;

  Eigen::Vector4f m_color;
};

} // namespace csVisOpenGL
