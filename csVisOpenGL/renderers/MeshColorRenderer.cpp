#include <csVisOpenGL/renderers/MeshColorRenderer.hpp>

#include <cmath>

#include <csVisOpenGL/Camera.hpp>
#include <csVisOpenGL/Shader.hpp>
#include <csVisOpenGL/Vao.hpp>

namespace csVisOpenGL {

MeshColorRenderer::Light::Light()
    : enabled(false), position(Eigen::Vector3f::Zero()), dir(Eigen::Vector3f::UnitX()), color(Eigen::Vector3f::Ones()),
      spot(false), specularEnabled(true), attenuation(0), ambientCoefficient(0.2f),
      coneAngle(static_cast<float>(EIGEN_PI) / 4.0F) {}

MeshColorRenderer::MeshColorRenderer() : Renderer(ShaderFactory::ShaderNames::kMeshColor), m_cull(false) {}

MeshColorRenderer::~MeshColorRenderer() {}

void MeshColorRenderer::initializeConcrete() {
  for (int i = 0; i < 10; i++)
    m_lights.push_back(std::make_unique<Light>());
  for (int i = 0; i < 10; i++)
    updateLight(i);

  setUniformColor(Eigen::Vector4f(0.6f, 0.6f, 0.6f, 1.0f));
  setMaterialShininess(30.0f);
  setMaterialSpecularIntensity(0.9f);

  m_lights[0]->enabled = true;
  m_lights[0]->dir = -Eigen::Vector3f::Ones().normalized();
  m_lights[0]->spot = false;
  updateLight(0);
}

void MeshColorRenderer::drawConcrete(const Camera &camera, const Eigen::Matrix4f & /*m*/) {
  if (m_cull)
    glEnable(GL_CULL_FACE);
  else
    glDisable(GL_CULL_FACE);

  getShader().bind();
  {
    getShader().getProgram().setUniformValue("cameraPosition", camera.getPose().translation().x(),
                                             camera.getPose().translation().y(), camera.getPose().translation().z());
    getQOpenGLExtraFunctions().glBindVertexArray(getVao().getVao());
    glDrawArrays(GL_TRIANGLES, 0, getVao().size());
    getQOpenGLExtraFunctions().glBindVertexArray(0);
  }
  getShader().release();
}

void MeshColorRenderer::setUniformColor(const Eigen::Vector4f &color) {
  getShader().bind();
  getQOpenGLExtraFunctions().glUniform4f(getShader().getUniformLocations().uniformColor, color(0), color(1), color(2),
                                         color(3));
  getShader().release();
}

void MeshColorRenderer::setUniformColor(const Eigen::Vector3f &color) {
  getShader().bind();
  getQOpenGLExtraFunctions().glUniform4f(getShader().getUniformLocations().uniformColor, color(0), color(1), color(2),
                                         1.0f);
  getShader().release();
}

void MeshColorRenderer::setMaterialShininess(float shininess) {
  getShader().bind();
  getShader().getProgram().setUniformValue("materialShininess", shininess);
  getShader().release();
}

void MeshColorRenderer::setMaterialSpecularIntensity(float specular) {
  getShader().bind();
  getShader().getProgram().setUniformValue("materialSpecularIntensity", specular);
  getShader().release();
}

void MeshColorRenderer::updateLight(int i) {
  if (i < 0 || i >= getLightCount())
    return;
  auto const &light = *m_lights[static_cast<std::size_t>(i)];

  QString lightBaseLocation = QString("lights[%1].").arg(i);
  getShader().bind();
  getShader().getProgram().setUniformValue((lightBaseLocation + "enabled").toStdString().c_str(), light.enabled);
  getShader().getProgram().setUniformValue((lightBaseLocation + "position").toStdString().c_str(), light.position.x(),
                                           light.position.y(), light.position.z());
  getShader().getProgram().setUniformValue((lightBaseLocation + "dir").toStdString().c_str(), light.dir.x(),
                                           light.dir.y(), light.dir.z());
  getShader().getProgram().setUniformValue((lightBaseLocation + "color").toStdString().c_str(), light.color.x(),
                                           light.color.y(), light.color.z());
  getShader().getProgram().setUniformValue((lightBaseLocation + "spot").toStdString().c_str(), light.spot);
  getShader().getProgram().setUniformValue((lightBaseLocation + "specularEnabled").toStdString().c_str(),
                                           light.specularEnabled);
  getShader().getProgram().setUniformValue((lightBaseLocation + "attenuation").toStdString().c_str(),
                                           light.attenuation);
  getShader().getProgram().setUniformValue((lightBaseLocation + "ambientCoefficient").toStdString().c_str(),
                                           light.ambientCoefficient);
  getShader().getProgram().setUniformValue((lightBaseLocation + "coneAngle").toStdString().c_str(), light.coneAngle);
  getShader().release();
}

void MeshColorRenderer::setTriangles(const Eigen::Matrix3Xf &positions, const Eigen::Matrix3Xf &normals,
                                     const Eigen::Matrix3Xf &colors) {
  Eigen::Matrix4Xf c = Eigen::Matrix4Xf::Ones(4, colors.cols());
  c.topLeftCorner(3, colors.cols()) = colors;
  setTriangles(positions, normals, c);
}

void MeshColorRenderer::setTriangles(const Eigen::Matrix3Xf &positions, const Eigen::Matrix3Xf &normals,
                                     const Eigen::Matrix4Xf &colors) {
  getVao().uploadPositions(static_cast<GLuint>(getShader().getVertexLocations().position), positions.data(),
                           static_cast<int>(positions.cols()));
  getVao().uploadVertexColors(static_cast<GLuint>(getShader().getVertexLocations().color), colors.data(),
                              static_cast<int>(colors.cols()));
  getVao().uploadNormals(static_cast<GLuint>(getShader().getVertexLocations().normal), normals.data(),
                         static_cast<int>(normals.cols()));
}
} // namespace csVisOpenGL
