#pragma once
#include <csVisOpenGL/TexturesManager.hpp>
#include <csVisOpenGL/VisualizerInterface.hpp>
#include <csVisOpenGL/painters/PainterAxes.hpp>
#include <csVisOpenGL/painters/PainterGrid.hpp>
#include <csVisOpenGL/renderers/BackgroundRenderer.hpp>
#include <csVisOpenGL/renderers/BackgroundSolidRenderer.hpp>
#include <csVisOpenGL/renderers/MeshColorRenderer.hpp>
#include <csVisOpenGL/renderers/MeshRenderer.hpp>
#include <csVisOpenGL/renderers/PerVertexLineRenderer.hpp>
#include <csVisOpenGL/renderers/PerVertexMeshRenderer.hpp>
#include <csVisOpenGL/renderers/PerVertexPointRenderer.hpp>
#include <csVisOpenGL/renderers/SingleTextureRenderer.hpp>
#include <csVisOpenGL/renderers/UniformEllipsoidsRenderer.hpp>
#include <csVisOpenGL/renderers/UniformLineRenderer.hpp>
#include <csVisOpenGL/renderers/UniformMeshRenderer.hpp>
#include <csVisOpenGL/renderers/UniformPointRenderer.hpp>

class TestcsVisOpenGL : public csVisOpenGL::VisualizerInterface {
  csVisOpenGL::TexturesManager m_texturesManager;

  csVisOpenGL::UniformPointRenderer m_uniformPointRenderer;
  csVisOpenGL::PerVertexPointRenderer m_perVertexPointRenderer;
  csVisOpenGL::UniformLineRenderer m_uniformLineRenderer;
  csVisOpenGL::PerVertexLineRenderer m_perVertexLineRenderer;

  csVisOpenGL::UniformMeshRenderer m_uniformMeshRenderer;
  csVisOpenGL::PerVertexMeshRenderer m_perVertexMeshRendered;

  csVisOpenGL::MeshRenderer m_meshRenderer;
  csVisOpenGL::MeshColorRenderer m_meshColorRenderer;

  csVisOpenGL::PainterAxes m_axes;
  csVisOpenGL::PainterGrid m_grid;

  csVisOpenGL::BackgroundRenderer m_bkgRenderer;
  csVisOpenGL::BackgroundSolidRenderer m_bkgSolidRenderer;

  csVisOpenGL::UniformEllipsoidsRenderer3D m_unifEllipsRenderer3d;
  csVisOpenGL::UniformEllipsoidsRenderer2D m_unifEllipsRenderer2d;

  csVisOpenGL::SingleTextureRenderer m_singleTextureRenderer;

public:
  TestcsVisOpenGL();
  ~TestcsVisOpenGL() override;

  void initialize(csVisOpenGL::ShaderFactory &shaderFactory,
                  std::shared_ptr<QOpenGLExtraFunctions> const &glExtraFunctions) override;
  void update(const csVisOpenGL::Camera &camera) override;
  void paintBackground(const csVisOpenGL::Camera &camera) override;
  void paint(const csVisOpenGL::Camera &camera) override;
  void paintTransparent(const csVisOpenGL::Camera &camera) override;
  void paintQt(const csVisOpenGL::Camera &camera, QPainter &painter) override;

  bool bkgSolid;
};
