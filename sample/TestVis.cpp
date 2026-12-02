#include <sample/TestVis.hpp>

#include <csVisOpenGL/Camera.hpp>
#include <csVisOpenGL/Colors.hpp>

#include <cmath>
#include <iostream>

TestcsVisOpenGL::TestcsVisOpenGL() : csVisOpenGL::VisualizerInterface(), bkgSolid(false) {}
TestcsVisOpenGL::~TestcsVisOpenGL() { std::cout << "~TestcsVisOpenGL\n"; }

void TestcsVisOpenGL::initialize(csVisOpenGL::ShaderFactory &shaderFactory,
                                 std::shared_ptr<QOpenGLExtraFunctions> const &glExtraFunctions) {

  {
    QImage img(2, 2, QImage::Format_RGB32);
    img.fill(Qt::red);

    auto tid = m_texturesManager.uploadTexture(img);
    m_singleTextureRenderer.initialize(shaderFactory, glExtraFunctions);
    csVisOpenGL::SingleTextureRenderer::Matrix3x4f vectCoords;
    vectCoords.col(0) = Eigen::Vector3f(4 + 0, 4 + 0, 0);
    vectCoords.col(1) = Eigen::Vector3f(4 + 2, 4 + 0, 1);
    vectCoords.col(2) = Eigen::Vector3f(4 + 3, 4 + 1, 2);
    vectCoords.col(3) = Eigen::Vector3f(4 + 0, 4 + 2, 3);
    csVisOpenGL::SingleTextureRenderer::Matrix2x4f texCoords;
    texCoords.col(0) = Eigen::Vector2f(0, 0);
    texCoords.col(1) = Eigen::Vector2f(1, 0);
    texCoords.col(2) = Eigen::Vector2f(1, 1);
    texCoords.col(3) = Eigen::Vector2f(0, 1);
    m_singleTextureRenderer.setTexture(tid, vectCoords, texCoords,
                                       csVisOpenGL::SingleTextureRenderer::TextureInterpolation::kLinear);
  }

  m_bkgRenderer.initialize(shaderFactory, glExtraFunctions);

  m_bkgSolidRenderer.setColor(Eigen::Vector3f(123 / 255.0f, 72 / 255.0f, 48 / 255.0f));
  m_bkgSolidRenderer.initialize(shaderFactory, glExtraFunctions);
  m_uniformPointRenderer.initialize(shaderFactory, glExtraFunctions);
  m_perVertexPointRenderer.initialize(shaderFactory, glExtraFunctions);
  m_uniformLineRenderer.initialize(shaderFactory, glExtraFunctions);
  m_perVertexLineRenderer.initialize(shaderFactory, glExtraFunctions);

  {
    Eigen::Matrix3Xf points = Eigen::Matrix3Xf::Random(3, 512);
    points.colwise().normalize();
    m_uniformPointRenderer.setPoints(points);
    m_uniformPointRenderer.setPointSize(5);
    m_uniformPointRenderer.setSmoothPoints(true);
    m_uniformPointRenderer.setUniformColor(Eigen::Vector3f(Eigen::Vector3f::UnitX()));
  }

  {
    Eigen::Matrix3Xf pointsV = Eigen::Matrix3Xf::Random(3, 512) * 2;
    Eigen::Matrix3Xf colorsV = Eigen::Matrix3Xf::Random(3, 512) / 2;
    colorsV.colwise() += Eigen::Vector3f::Constant(0.5f);
    m_perVertexPointRenderer.setPoints(pointsV, colorsV);
    m_perVertexPointRenderer.setPointSize(2);
    m_perVertexPointRenderer.setSmoothPoints(true);
  }

  {
    Eigen::Matrix3Xf points = Eigen::Matrix3Xf::Random(3, 128);
    points.colwise().normalize();
    points /= 2;
    m_uniformLineRenderer.setLines(points);
    m_uniformLineRenderer.setLineWidth(4);
    Eigen::Vector4f c = Eigen::Vector4f::Random() / 2 + Eigen::Vector4f::Constant(0.5f);
    c.w() = 0.5f;
    m_uniformLineRenderer.setUniformColor(c);
  }

  {
    Eigen::Matrix3Xf pointsV = Eigen::Matrix3Xf::Random(3, 128);
    pointsV.colwise().normalize();
    pointsV *= 4;
    Eigen::Matrix3Xf colorsV = Eigen::Matrix3Xf::Random(3, 128) / 2;
    colorsV.colwise() += Eigen::Vector3f::Constant(0.5f);
    m_perVertexLineRenderer.setLines(pointsV, colorsV);
    m_perVertexLineRenderer.setLineWidth(1);
  }

  m_axes.initialize(shaderFactory, glExtraFunctions);
  m_axes.setPose(Eigen::Isometry3f::Identity(), 1.0f);
  m_grid.initialize(shaderFactory, glExtraFunctions);

  m_uniformMeshRenderer.initialize(shaderFactory, glExtraFunctions);
  {
    Eigen::Matrix3Xf triangles(3, 6);
    float const d = 0.5F;
    triangles.col(0) = Eigen::Vector3f(-d, -d, 0);
    triangles.col(1) = Eigen::Vector3f(+d, -d, 0);
    triangles.col(2) = Eigen::Vector3f(+d, +d, 0);
    triangles.col(3) = triangles.col(2);
    triangles.col(4) = Eigen::Vector3f(-d, +d, 0);
    triangles.col(5) = triangles.col(0);

    m_uniformMeshRenderer.setTriangles(triangles);
    auto c = csVisOpenGL::Color::kCyan;
    c.w() = 0.5;
    m_uniformMeshRenderer.setUniformColor(c);
  }

  m_perVertexMeshRendered.initialize(shaderFactory, glExtraFunctions);
  {
    Eigen::Matrix3Xf triangles(3, 6);
    Eigen::Matrix3Xf colors(3, 6);
    float const d = 0.5F;
    float const z = 1.0F;
    triangles.col(0) = Eigen::Vector3f(-d, -d, z);
    triangles.col(1) = Eigen::Vector3f(+d, -d, z);
    triangles.col(2) = Eigen::Vector3f(+d, +d, z);
    triangles.col(3) = triangles.col(2);
    triangles.col(4) = Eigen::Vector3f(-d, +d, z);
    triangles.col(5) = triangles.col(0);

    colors.col(0) = csVisOpenGL::Color::kRed.head<3>();
    colors.col(1) = csVisOpenGL::Color::kGreen.head<3>();
    colors.col(2) = csVisOpenGL::Color::kBlue.head<3>();
    colors.col(3) = colors.col(2);
    colors.col(4) = csVisOpenGL::Color::kYellow.head<3>();
    colors.col(5) = colors.col(0);

    m_perVertexMeshRendered.setTriangles(triangles, colors);
  }

  //
  m_meshRenderer.initialize(shaderFactory, glExtraFunctions);
  {
    Eigen::Matrix3Xf triangles(3, 6);
    Eigen::Matrix3Xf normals(3, 6);
    float const d = 0.5F;
    float const z = 2.0F;
    triangles.col(0) = Eigen::Vector3f(-d, -d, z);
    triangles.col(1) = Eigen::Vector3f(+d, -d, z);
    triangles.col(2) = Eigen::Vector3f(+d, +d, z);

    normals.col(0) = Eigen::Vector3f::UnitZ();
    normals.col(1) = Eigen::Vector3f::UnitZ();
    normals.col(2) = Eigen::Vector3f::UnitZ();
    normals.col(3) = -Eigen::Vector3f::UnitZ();
    normals.col(4) = -Eigen::Vector3f::UnitZ();
    normals.col(5) = -Eigen::Vector3f::UnitZ();

    triangles.col(3) = triangles.col(2);
    triangles.col(4) = Eigen::Vector3f(-d, +d, z);
    triangles.col(5) = triangles.col(0);

    m_meshRenderer.setTriangles(triangles, normals);
    auto c = csVisOpenGL::Color::kDeepPurple;
    c.w() = 1.0f;
    m_meshRenderer.setCullFaceEnabled(false);
    m_meshRenderer.setUniformColor(c);
    m_meshRenderer.setMaterialShininess(10.0f);
    m_meshRenderer.setMaterialSpecularIntensity(0.4f);
  }

  //
  m_meshColorRenderer.initialize(shaderFactory, glExtraFunctions);
  {
    Eigen::Matrix3Xf triangles(3, 6);
    Eigen::Matrix3Xf normals(3, 6);
    Eigen::Matrix3Xf colors(3, 6);
    float const d = 0.5F;
    float const z = -2.0F;
    triangles.col(0) = Eigen::Vector3f(-d, -d, z);
    triangles.col(1) = Eigen::Vector3f(+d, -d, z);
    triangles.col(2) = Eigen::Vector3f(+d, +d, z);
    triangles.col(3) = triangles.col(2);
    triangles.col(4) = Eigen::Vector3f(-d, +d, z);
    triangles.col(5) = triangles.col(0);

    normals.col(0) = Eigen::Vector3f::UnitZ();
    normals.col(1) = Eigen::Vector3f::UnitZ();
    normals.col(2) = Eigen::Vector3f::UnitZ();
    normals.col(3) = Eigen::Vector3f::UnitZ();
    normals.col(4) = Eigen::Vector3f::UnitZ();
    normals.col(5) = Eigen::Vector3f::UnitZ();

    colors.col(0) = csVisOpenGL::Color::kRed.head<3>();
    colors.col(1) = csVisOpenGL::Color::kGreen.head<3>();
    colors.col(2) = csVisOpenGL::Color::kBlue.head<3>();
    colors.col(3) = colors.col(2);
    colors.col(4) = csVisOpenGL::Color::kYellow.head<3>();
    colors.col(5) = colors.col(0);

    m_meshColorRenderer.setTriangles(triangles, normals, colors);
    m_meshColorRenderer.setMaterialShininess(10.0f);
    m_meshColorRenderer.setMaterialSpecularIntensity(0.4f);
  }
  {
    m_unifEllipsRenderer3d.initialize(shaderFactory, glExtraFunctions);
    m_unifEllipsRenderer3d.setUniformColor(csVisOpenGL::Color::kIndigo);
    std::vector<Eigen::Isometry3f> poses;
    std::vector<Eigen::Matrix3d> covs;

    // radius 1 sphere
    poses.push_back(Eigen::Isometry3f::Identity());
    covs.push_back(Eigen::Matrix3d::Identity());
    // x=2, y=z=1
    poses.push_back(Eigen::Isometry3f::Identity());
    poses.back().translation() = Eigen::Vector3f(2, 2, 1);
    covs.push_back(Eigen::Vector3d(2, 1, 1).asDiagonal());

    // x=2, y=z=1, but 45deg rotated and in 5,5,2 position
    poses.push_back(Eigen::Isometry3f::Identity());
    poses.back().translation() = Eigen::Vector3f(5, 5, 2);
    poses.back().linear() =
        Eigen::AngleAxisf(static_cast<float>(EIGEN_PI / 4), Eigen::Vector3f::UnitZ()).toRotationMatrix();
    covs.push_back(Eigen::Vector3d(2, 1, 1).asDiagonal());

    m_unifEllipsRenderer3d.setCovariances(poses, covs, 1.0);
  }
  {
    m_unifEllipsRenderer2d.initialize(shaderFactory, glExtraFunctions);
    m_unifEllipsRenderer2d.setUniformColor(csVisOpenGL::Color::kIndigo);
    std::vector<Eigen::Isometry3f> poses;
    std::vector<Eigen::Matrix2d> covs;

    // radius 1 circle
    poses.push_back(Eigen::Isometry3f::Identity());
    poses.back().translation() = Eigen::Vector3f(-5, -5, 0);
    covs.push_back(Eigen::Matrix2d::Identity());
    // x=2, y=z=1
    poses.push_back(Eigen::Isometry3f::Identity());
    poses.back().translation() = Eigen::Vector3f(-5, -5, 2);
    covs.push_back(Eigen::Vector2d(2, 1).asDiagonal());
    // x=2, y=z=1, but 45deg rotated and in 5,5,2 position
    poses.push_back(Eigen::Isometry3f::Identity());
    poses.back().translation() = Eigen::Vector3f(-5, -5, 4);
    poses.back().linear() =
        Eigen::AngleAxisf(static_cast<float>(EIGEN_PI / 4), Eigen::Vector3f::UnitZ()).toRotationMatrix();
    covs.push_back(Eigen::Vector2d(2, 1).asDiagonal());

    m_unifEllipsRenderer2d.setCovariances(poses, covs, 1.0);
  }
}

void TestcsVisOpenGL::update(const csVisOpenGL::Camera &camera) {
  auto &light0 = m_meshRenderer.getLight(0);
  light0.enabled = true;
  light0.dir = (-(camera.up() / 4.0f) + (camera.left() / 4.0f) + camera.forward()).normalized();
  light0.color = Eigen::Vector3f::Ones() * 0.6f;
  light0.ambientCoefficient = 0.1f;
  m_meshRenderer.updateLight(0);

  auto &light1 = m_meshRenderer.getLight(1);
  light1.enabled = true;
  light1.dir = -(-(camera.up() / 4.0f) + (camera.left()) + camera.forward()).normalized();
  light1.color = Eigen::Vector3f::Ones() * 0.2f;
  light1.ambientCoefficient = 0;
  light1.specularEnabled = false;
  m_meshRenderer.updateLight(1);
}

void TestcsVisOpenGL::paintBackground(const csVisOpenGL::Camera &camera) {
  if (!bkgSolid)
    m_bkgRenderer.draw(camera);
  else
    m_bkgSolidRenderer.draw(camera);
}

void TestcsVisOpenGL::paint(const csVisOpenGL::Camera &camera) {

  m_uniformPointRenderer.draw(camera);
  m_perVertexPointRenderer.draw(camera);
  m_perVertexLineRenderer.draw(camera);
  m_axes.draw(camera);
  m_grid.draw(camera);
  m_unifEllipsRenderer3d.draw(camera);
  m_unifEllipsRenderer2d.draw(camera);

  m_meshRenderer.draw(camera);
}

void TestcsVisOpenGL::paintTransparent(const csVisOpenGL::Camera &camera) {
  m_singleTextureRenderer.draw(camera);

  m_uniformLineRenderer.draw(camera);

  m_uniformMeshRenderer.draw(camera);
  m_perVertexMeshRendered.draw(camera);
  m_meshColorRenderer.draw(camera);
}

void TestcsVisOpenGL::paintQt(const csVisOpenGL::Camera &camera, QPainter &painter) {
  Eigen::Vector2f origin2d = camera.worldToScreen(Eigen::Vector3f::Zero(), true);

  painter.setPen(QPen(QBrush(Qt::yellow), 2));
  painter.setBrush(QBrush(QColor::fromRgbF(1, 1, 1, 0.5f)));
  painter.drawEllipse(QPoint(static_cast<int>(origin2d.x()), static_cast<int>(origin2d.y())), 5, 5);

  painter.setPen(Qt::white);
  painter.drawText(QPoint(static_cast<int>(origin2d.x()) + 10, static_cast<int>(origin2d.y()) + 4),
                   "This is the origin");
}
