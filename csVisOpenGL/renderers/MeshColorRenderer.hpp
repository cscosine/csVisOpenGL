#pragma once

#include <cassert>
#include <csVisOpenGL/Renderer.hpp>

namespace csVisOpenGL {
class MeshColorRenderer : public Renderer {
public:
  struct Light {
    bool enabled;
    Eigen::Vector3f position;
    Eigen::Vector3f dir;
    Eigen::Vector3f color;
    bool spot;
    bool specularEnabled;
    float attenuation;
    float ambientCoefficient;
    float coneAngle;

    Light();
  };

public:
  MeshColorRenderer();
  virtual ~MeshColorRenderer();

  void setCullFaceEnabled(bool set) { this->m_cull = set; }

  void setUniformColor(const Eigen::Vector4f &color);
  void setUniformColor(const Eigen::Vector3f &color);
  void setMaterialShininess(float shininess);
  void setMaterialSpecularIntensity(float specular);

  void setTriangles(const Eigen::Matrix3Xf &positions, const Eigen::Matrix3Xf &normals, const Eigen::Matrix3Xf &colors);
  void setTriangles(const Eigen::Matrix3Xf &positions, const Eigen::Matrix3Xf &normals, const Eigen::Matrix4Xf &colors);

  int getLightCount() const { return int(m_lights.size()); }
  Light &getLight(int i) {
    assert(i >= 0);
    assert(i < getLightCount());
    return *m_lights[static_cast<std::size_t>(i)];
  }
  void updateLight(int i);

private:
  virtual void initializeConcrete() override;
  virtual void drawConcrete(const Camera &camera, const Eigen::Matrix4f &m) override;

  bool m_cull;
  std::vector<std::unique_ptr<Light>> m_lights;
};
} // namespace csVisOpenGL
