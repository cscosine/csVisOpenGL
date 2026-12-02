#include <csVisOpenGL/Camera.hpp>

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <Eigen/Core>
#include <Eigen/Geometry>

#include <cmath>

namespace csVisOpenGL {
namespace {

constexpr float kTolerance = 1e-4F;

// Catch's WithinAbs for floats
Catch::Matchers::WithinAbsMatcher near(float target, float tolerance = kTolerance) {
  return Catch::Matchers::WithinAbs(static_cast<double>(target), static_cast<double>(tolerance));
}

// the depth in normalized device coordinates of a point on the optical axis at the given distance from the camera
float ndcDepth(Camera const &camera, float distance) {
  Eigen::Vector4f const clip = camera.getProjection() * Eigen::Vector4f(0.0F, 0.0F, -distance, 1.0F);
  return clip.z() / clip.w();
}

} // namespace

TEST_CASE("Camera: the default is a perspective camera at the origin looking along +X", "[Camera]") {
  Camera const camera;
  CHECK(camera.isPerspective());
  CHECK_FALSE(camera.isOrthogonal());
  CHECK(camera.getPose().isApprox(Eigen::Isometry3f::Identity()));
  CHECK(camera.forward().isApprox(Eigen::Vector3f::UnitX()));
  CHECK(camera.left().isApprox(Eigen::Vector3f::UnitY()));
  CHECK(camera.up().isApprox(Eigen::Vector3f::UnitZ()));
  CHECK(camera.getViewSize().isApprox(Eigen::Vector2f(100.0F, 100.0F)));
  CHECK_THAT(camera.getScale(), near(1.0F, 0.0F));
}

TEST_CASE("Camera: the perspective projection of a 45 degree field of view", "[Camera]") {
  Camera camera;
  float const focal = 1.0F / std::tan(static_cast<float>(EIGEN_PI) / 8.0F); // 1 / tan(45 / 2 degrees)
  CHECK_THAT(camera.getProjection()(1, 1), near(focal));
  CHECK_THAT(camera.getProjection()(0, 0), near(focal));

  SECTION("the horizontal focal length follows the aspect ratio") {
    camera.setViewSize(Eigen::Vector2f(200.0F, 100.0F));
    CHECK_THAT(camera.getProjection()(1, 1), near(focal));
    CHECK_THAT(camera.getProjection()(0, 0), near(focal / 2.0F));
  }

  SECTION("the inverse projection is the inverse") {
    camera.setViewSize(Eigen::Vector2f(640.0F, 480.0F));
    CHECK((camera.getProjection() * camera.getInverseProjection()).isApprox(Eigen::Matrix4f::Identity(), kTolerance));
  }
}

TEST_CASE("Camera: the clipping planes map to the depth range [-1, 1]", "[Camera]") {
  Camera camera;
  CHECK_THAT(camera.kZNearDefault, near(0.01F, 1e-7F));
  CHECK_THAT(camera.kZFarDefault, near(1000.0F, 1e-7F));

  camera.setClippingPlanes(1.0F, 100.0F);
  CHECK_THAT(ndcDepth(camera, 1.0F), near(-1.0F));
  CHECK_THAT(ndcDepth(camera, 100.0F), near(1.0F));
  CHECK(ndcDepth(camera, 10.0F) < ndcDepth(camera, 20.0F)); // farther is deeper: GL_LESS keeps the nearer

  SECTION("orthographic") {
    camera.setOrthogonal();
    CHECK_THAT(ndcDepth(camera, 1.0F), near(-1.0F));
    CHECK_THAT(ndcDepth(camera, 100.0F), near(1.0F));
  }
}

TEST_CASE("Camera: the orthographic projection", "[Camera]") {
  Camera camera;
  camera.setOrthogonal();
  CHECK(camera.isOrthogonal());
  CHECK_FALSE(camera.isPerspective());

  camera.setScale(2.0F);
  camera.setViewSize(Eigen::Vector2f(200.0F, 100.0F));
  CHECK_THAT(camera.getProjection()(0, 0), near(0.25F)); // 1 / (scale * aspect ratio)
  CHECK_THAT(camera.getProjection()(1, 1), near(0.5F));  // 1 / scale
  CHECK_THAT(camera.getProjection()(3, 2), near(0.0F, 0.0F));
  CHECK_THAT(camera.getProjection()(3, 3), near(1.0F, 0.0F));

  SECTION("the screen position does not depend on the depth") {
    Eigen::Vector3f const point(5.0F, 0.5F, -0.25F);
    Eigen::Vector3f const fartherPoint(50.0F, 0.5F, -0.25F);
    CHECK(camera.worldToScreen(point, false).isApprox(camera.worldToScreen(fartherPoint, false), kTolerance));
  }
}

TEST_CASE("Camera: world to screen", "[Camera]") {
  Camera const camera; // 100 x 100 pixels

  SECTION("a point on the optical axis is at the centre") {
    Eigen::Vector2f const centre = camera.worldToScreen(Eigen::Vector3f(5.0F, 0.0F, 0.0F), false);
    CHECK_THAT(centre.x(), near(50.0F));
    CHECK_THAT(centre.y(), near(50.0F));
    Eigen::Vector2f const centreFlipped = camera.worldToScreen(Eigen::Vector3f(5.0F, 0.0F, 0.0F), true);
    CHECK_THAT(centreFlipped.y(), near(49.0F)); // height - 1 - y
  }

  SECTION("left of the camera is left on the screen, up is up") {
    Eigen::Vector2f const leftPoint = camera.worldToScreen(Eigen::Vector3f(5.0F, 1.0F, 0.0F), false);
    CHECK(leftPoint.x() < 50.0F);
    CHECK_THAT(leftPoint.y(), near(50.0F));

    Eigen::Vector2f const upPoint = camera.worldToScreen(Eigen::Vector3f(5.0F, 0.0F, 1.0F), false);
    CHECK(upPoint.y() > 50.0F);
    CHECK(camera.worldToScreen(Eigen::Vector3f(5.0F, 0.0F, 1.0F), true).y() < 50.0F); // flipped: y down
  }

  SECTION("the camera pose moves the view") {
    Camera moved;
    Eigen::Isometry3f pose = Eigen::Isometry3f::Identity();
    pose.translation() = Eigen::Vector3f(1.0F, 2.0F, 3.0F);
    pose.linear() = Eigen::AngleAxisf(static_cast<float>(EIGEN_PI) / 2.0F, Eigen::Vector3f::UnitZ()).toRotationMatrix();
    moved.setPose(pose);
    CHECK(moved.forward().isApprox(Eigen::Vector3f::UnitY(), kTolerance));
    // a point in front of the moved camera, on its optical axis
    Eigen::Vector2f const centre = moved.worldToScreen(Eigen::Vector3f(1.0F, 7.0F, 3.0F), false);
    CHECK_THAT(centre.x(), near(50.0F));
    CHECK_THAT(centre.y(), near(50.0F));
  }
}

TEST_CASE("Camera: screen to world is the ray through the pixel", "[Camera]") {
  Camera camera;
  camera.setViewSize(Eigen::Vector2f(640.0F, 480.0F));

  CHECK(camera.screenToWorld(Eigen::Vector2f(320.0F, 240.0F), false).isApprox(Eigen::Vector3f::UnitX(), kTolerance));

  for (bool const flipY : {false, true}) {
    Eigen::Vector3f const point(5.0F, 0.7F, -0.4F);
    Eigen::Vector2f const pixel = camera.worldToScreen(point, flipY);
    Eigen::Vector3f const ray = camera.screenToWorld(pixel, flipY);
    CHECK_THAT(ray.norm(), near(1.0F));
    CHECK(ray.isApprox(point.normalized(), kTolerance));
  }
}

} // namespace csVisOpenGL
