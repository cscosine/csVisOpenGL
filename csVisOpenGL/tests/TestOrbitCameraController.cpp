#include <csVisOpenGL/Camera.hpp>
#include <csVisOpenGL/CameraControllerSignals.hpp>
#include <csVisOpenGL/OrbitCameraController.hpp>

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <Eigen/Core>
#include <Eigen/Geometry>

#include <QEvent>
#include <QFocusEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QObject>
#include <QPoint>
#include <QPointF>
#include <QWheelEvent>

#include <chrono>
#include <cmath>
#include <thread>

namespace csVisOpenGL {
namespace {

constexpr float kTolerance = 1e-4F;
constexpr int kStepsToConverge = 200; // the smoothing moves 20% of the way at each paint

// Catch's WithinAbs for floats
Catch::Matchers::WithinAbsMatcher near(float target, float tolerance = kTolerance) {
  return Catch::Matchers::WithinAbs(static_cast<double>(target), static_cast<double>(tolerance));
}

// the controller with the last camera it emitted
struct ControllerUnderTest {
  OrbitCameraController controller;
  Camera lastCamera;
  int emitted = 0;

  ControllerUnderTest() {
    QObject::connect(&controller.getCameraControllerSignals(), &CameraControllerSignals::newCamera,
                     [this](Camera const &camera) {
                       lastCamera = camera;
                       ++emitted;
                     });
  }

  void paint(int steps = 1) {
    for (int i = 0; i < steps; ++i)
      controller.onPaintGL();
  }

  void mouse(QEvent::Type type, QPointF const &position, Qt::MouseButton button) {
    QMouseEvent event(type, position, position, button, type == QEvent::MouseButtonRelease ? Qt::NoButton : button,
                      Qt::NoModifier);
    if (type == QEvent::MouseMove)
      controller.onMouseMoveEvent(event);
    else if (type == QEvent::MouseButtonPress)
      controller.onMousePressEvent(event);
    else
      controller.onMouseReleaseEvent(event);
  }

  // press, move by delta, release: the first move only records the position
  void drag(Qt::MouseButton button, QPointF const &delta) {
    QPointF const start(100.0, 100.0);
    mouse(QEvent::MouseButtonPress, start, button);
    mouse(QEvent::MouseMove, start, button);
    mouse(QEvent::MouseMove, start + delta, button);
    mouse(QEvent::MouseButtonRelease, start + delta, button);
  }

  bool wheel(int angleDeltaY) {
    QWheelEvent event(QPointF(50.0, 50.0), QPointF(50.0, 50.0), QPoint(0, 0), QPoint(0, angleDeltaY), Qt::NoButton,
                      Qt::NoModifier, Qt::NoScrollPhase, false);
    event.ignore();
    controller.onWheelEvent(event);
    return event.isAccepted();
  }

  void key(QEvent::Type type, Qt::Key key) {
    QKeyEvent event(type, key, Qt::NoModifier);
    if (type == QEvent::KeyPress)
      controller.onKeyPressEvent(event);
    else
      controller.onKeyReleaseEvent(event);
  }
};

Eigen::Vector3f cameraPosition(ControllerUnderTest const &test) { return test.lastCamera.getPose().translation(); }

} // namespace

TEST_CASE("OrbitCameraController: the default state", "[OrbitCameraController]") {
  OrbitCameraController const controller;
  CHECK(controller.getPivotPosition().isZero());
  CHECK(controller.getYpr().isZero());
  CHECK_THAT(controller.getRadius(), near(0.0F, 0.0F));
  CHECK_FALSE(controller.isLeftClicked());
  CHECK_FALSE(controller.isRightClicked());
  CHECK_FALSE(controller.isMiddleClicked());
}

TEST_CASE("OrbitCameraController: the camera orbits the pivot at the radius", "[OrbitCameraController]") {
  ControllerUnderTest test;

  test.controller.setRadius(10.0F, false);
  CHECK(test.emitted == 1);
  CHECK_THAT(test.controller.getRadius(), near(10.0F, 0.0F));
  CHECK(cameraPosition(test).isApprox(Eigen::Vector3f(-10.0F, 0.0F, 0.0F), kTolerance)); // behind the pivot

  test.controller.setPivotPosition(Eigen::Vector3f(1.0F, 2.0F, 3.0F), false);
  CHECK(cameraPosition(test).isApprox(Eigen::Vector3f(-9.0F, 2.0F, 3.0F), kTolerance));

  SECTION("a painted frame keeps the pose") {
    test.paint();
    CHECK(cameraPosition(test).isApprox(Eigen::Vector3f(-9.0F, 2.0F, 3.0F), kTolerance));
    CHECK(test.lastCamera.forward().isApprox(Eigen::Vector3f::UnitX(), kTolerance));
  }

  SECTION("a smooth change reaches the destination over the frames") {
    test.controller.setRadius(20.0F, true);
    test.paint();
    CHECK(test.controller.getRadius() > 10.0F);
    CHECK(test.controller.getRadius() < 20.0F);
    test.paint(kStepsToConverge);
    CHECK_THAT(test.controller.getRadius(), near(20.0F));
    CHECK(cameraPosition(test).isApprox(Eigen::Vector3f(-19.0F, 2.0F, 3.0F), kTolerance));
  }
}

TEST_CASE("OrbitCameraController: yaw, pitch, roll and rotation", "[OrbitCameraController]") {
  ControllerUnderTest test;
  float const halfPi = static_cast<float>(EIGEN_PI) / 2.0F;

  test.controller.setYpr(Eigen::Vector3f(halfPi, 0.0F, 0.0F), false);
  CHECK(test.lastCamera.forward().isApprox(Eigen::Vector3f::UnitY(), kTolerance));

  Eigen::Matrix3f const rotation =
      (Eigen::AngleAxisf(0.3F, Eigen::Vector3f::UnitZ()) * Eigen::AngleAxisf(-0.2F, Eigen::Vector3f::UnitY()) *
       Eigen::AngleAxisf(0.1F, Eigen::Vector3f::UnitX()))
          .toRotationMatrix();
  test.controller.setRotation(rotation, false);
  CHECK(test.lastCamera.getPose().linear().isApprox(rotation, kTolerance));
  Eigen::Vector3f const ypr = test.controller.getYpr();
  Eigen::Matrix3f const fromYpr =
      (Eigen::AngleAxisf(ypr(0), Eigen::Vector3f::UnitZ()) * Eigen::AngleAxisf(ypr(1), Eigen::Vector3f::UnitY()) *
       Eigen::AngleAxisf(ypr(2), Eigen::Vector3f::UnitX()))
          .toRotationMatrix();
  CHECK(fromYpr.isApprox(rotation, kTolerance));

  SECTION("a painted frame keeps the rotation") {
    test.paint(kStepsToConverge);
    CHECK(test.lastCamera.getPose().linear().isApprox(rotation, kTolerance));
  }
}

TEST_CASE("OrbitCameraController: the mouse", "[OrbitCameraController]") {
  ControllerUnderTest test;
  test.controller.setRadius(10.0F, false);

  SECTION("the buttons") {
    test.mouse(QEvent::MouseButtonPress, QPointF(1.0, 1.0), Qt::LeftButton);
    CHECK(test.controller.isLeftClicked());
    test.mouse(QEvent::MouseButtonPress, QPointF(1.0, 1.0), Qt::RightButton);
    CHECK(test.controller.isRightClicked());
    test.mouse(QEvent::MouseButtonPress, QPointF(1.0, 1.0), Qt::MiddleButton);
    CHECK(test.controller.isMiddleClicked());
    test.mouse(QEvent::MouseButtonRelease, QPointF(1.0, 1.0), Qt::RightButton);
    CHECK_FALSE(test.controller.isRightClicked());

    QFocusEvent focusOut(QEvent::FocusOut);
    test.controller.onFocusOutEvent(focusOut);
    CHECK_FALSE(test.controller.isLeftClicked());
    CHECK_FALSE(test.controller.isMiddleClicked());
  }

  SECTION("a left drag to the right turns the camera to the right") {
    test.drag(Qt::LeftButton, QPointF(10.0, 0.0));
    test.paint(kStepsToConverge);
    float const yaw = -10.0F * 0.005F; // the default rotate speed: 0.005 radians per pixel
    CHECK(test.lastCamera.forward().isApprox(Eigen::Vector3f(std::cos(yaw), std::sin(yaw), 0.0F), kTolerance));
    // the camera orbits the pivot
    CHECK((cameraPosition(test) + test.lastCamera.forward() * 10.0F).isZero(kTolerance));
  }

  SECTION("a right drag to the right moves the pivot to the left") {
    test.drag(Qt::RightButton, QPointF(10.0, 0.0));
    test.paint(kStepsToConverge);
    // the default mouse move speed 0.0015 per pixel, times radius^0.75
    float const expected = 10.0F * 0.0015F * std::pow(10.0F, 0.75F);
    CHECK_THAT(test.controller.getPivotPosition().y(), near(expected));
    CHECK_THAT(test.controller.getPivotPosition().x(), near(0.0F));
  }

  SECTION("disabled rotation and translation") {
    OrbitCameraController::Settings settings;
    settings.enableRot = false;
    settings.enableTrasl = false;
    test.controller.setEnabledControls(settings);
    test.drag(Qt::LeftButton, QPointF(10.0, 0.0));
    test.drag(Qt::RightButton, QPointF(10.0, 0.0));
    test.paint(kStepsToConverge);
    CHECK(test.lastCamera.forward().isApprox(Eigen::Vector3f::UnitX(), kTolerance));
    CHECK(test.controller.getPivotPosition().isZero(kTolerance));
  }
}

TEST_CASE("OrbitCameraController: the wheel zooms", "[OrbitCameraController]") {
  ControllerUnderTest test;
  test.controller.setRadius(10.0F, false);

  SECTION("perspective: the radius, within its limits") {
    CHECK(test.wheel(120));
    test.paint(kStepsToConverge);
    // the default zoom speed 0.005 per unit of angle, times radius^0.5
    CHECK_THAT(test.controller.getRadius(), near(10.0F - (120.0F * 0.005F * std::sqrt(10.0F))));

    test.controller.setMinRadius(5.0F);
    CHECK(test.wheel(12000));
    test.paint(kStepsToConverge);
    CHECK_THAT(test.controller.getRadius(), near(5.0F));
  }

  SECTION("orthographic: the scale") {
    test.controller.setCameraOrthogonal();
    test.controller.setScale(2.0F, false);
    CHECK(test.lastCamera.isOrthogonal());
    CHECK(test.wheel(-120));
    test.paint(kStepsToConverge);
    CHECK_THAT(test.lastCamera.getScale(), near(2.0F + (120.0F * 0.005F * std::sqrt(2.0F))));
    CHECK_THAT(test.controller.getRadius(), near(10.0F)); // the radius does not change

    test.controller.setCameraPerspective(60.0F);
    CHECK(test.lastCamera.isPerspective());
    CHECK_THAT(test.lastCamera.getScale(), near(1.0F, 0.0F));
  }

  SECTION("disabled") {
    OrbitCameraController::Settings settings;
    settings.enableScale = false;
    test.controller.setEnabledControls(settings);
    CHECK_FALSE(test.wheel(120));
    test.paint(kStepsToConverge);
    CHECK_THAT(test.controller.getRadius(), near(10.0F, 0.0F));
  }
}

TEST_CASE("OrbitCameraController: the keyboard moves the pivot", "[OrbitCameraController]") {
  ControllerUnderTest test;
  test.controller.setRadius(10.0F, false);
  test.paint();

  test.key(QEvent::KeyPress, Qt::Key_W);
  std::this_thread::sleep_for(std::chrono::milliseconds(5)); // the movement is proportional to the frame time
  test.paint();
  test.key(QEvent::KeyRelease, Qt::Key_W);
  test.paint(kStepsToConverge);
  Eigen::Vector3f const forward = test.controller.getPivotPosition();
  CHECK(forward.x() > 0.0F);
  CHECK_THAT(forward.y(), near(0.0F));

  test.key(QEvent::KeyPress, Qt::Key_A);
  std::this_thread::sleep_for(std::chrono::milliseconds(5));
  test.paint();
  test.key(QEvent::KeyRelease, Qt::Key_A);
  test.paint(kStepsToConverge);
  CHECK(test.controller.getPivotPosition().y() > 0.0F); // left
  CHECK_THAT(test.controller.getPivotPosition().x(), near(forward.x()));
}

TEST_CASE("OrbitCameraController: the translation limits hold the camera", "[OrbitCameraController]") {
  ControllerUnderTest test;
  test.controller.setTraslationLimits(Eigen::Vector3f::Constant(-1.0F), Eigen::Vector3f::Constant(1.0F));
  test.controller.setRadius(10.0F, false);
  test.paint();
  CHECK_THAT(cameraPosition(test).x(), near(-1.0F));
  CHECK_THAT(test.controller.getPivotPosition().x(), near(9.0F)); // moved with the camera
}

TEST_CASE("OrbitCameraController: the view size", "[OrbitCameraController]") {
  ControllerUnderTest test;
  test.controller.onResizeGL(640, 480);
  CHECK(test.lastCamera.getViewSize().isApprox(Eigen::Vector2f(640.0F, 480.0F)));
  test.controller.setZNearFar(1.0F, 50.0F);
  Eigen::Vector4f const clip = test.lastCamera.getProjection() * Eigen::Vector4f(0.0F, 0.0F, -50.0F, 1.0F);
  CHECK_THAT(clip.z() / clip.w(), near(1.0F));
}

} // namespace csVisOpenGL

namespace csVisOpenGL {

TEST_CASE("OrbitCameraController: the speeds, smoothing and limits", "[OrbitCameraController]") {
  ControllerUnderTest test;
  test.controller.setRadius(10.0F, false);

  SECTION("the limits") {
    test.controller.setMinRadius(1.0F);
    test.controller.setMaxRadius(2.0F);
    test.controller.setScaleLimits(0.5F, 4.0F);
    CHECK_THAT(test.controller.getMinRadius(), near(1.0F, 0.0F));
    CHECK_THAT(test.controller.getMaxRadius(), near(2.0F, 0.0F));
    CHECK_THAT(test.controller.getMinScale(), near(0.5F, 0.0F));
    CHECK_THAT(test.controller.getMaxScale(), near(4.0F, 0.0F));
    test.controller.setMinScale(0.25F);
    test.controller.setMaxScale(8.0F);
    CHECK_THAT(test.controller.getMinScale(), near(0.25F, 0.0F));
    CHECK_THAT(test.controller.getMaxScale(), near(8.0F, 0.0F));
    test.paint(kStepsToConverge);
    CHECK_THAT(test.controller.getRadius(), near(2.0F)); // clamped to the maximum

    test.controller.setTraslationLimits(Eigen::Vector3f(-1.0F, -2.0F, -3.0F), Eigen::Vector3f(1.0F, 2.0F, 3.0F));
    CHECK(test.controller.getMinPos().isApprox(Eigen::Vector3f(-1.0F, -2.0F, -3.0F)));
    CHECK(test.controller.getMaxPos().isApprox(Eigen::Vector3f(1.0F, 2.0F, 3.0F)));
  }

  SECTION("no smoothing: a change in one frame") {
    test.controller.setSmoothing(1.0F);
    test.controller.setRadius(20.0F, true);
    test.paint();
    CHECK_THAT(test.controller.getRadius(), near(20.0F));
  }

  SECTION("the smoothing of each movement") {
    test.controller.setMoveSmoothing(1.0F);
    test.controller.setZoomSmoothing(0.5F);
    test.controller.setRotateSmoothing(1.0F);
    test.controller.setPivotPosition(Eigen::Vector3f(1.0F, 0.0F, 0.0F), true);
    test.controller.setRadius(20.0F, true);
    test.controller.setYpr(Eigen::Vector3f(0.5F, 0.0F, 0.0F), true);
    CHECK_THAT(test.controller.getYprDest().x(), near(0.5F, 0.0F));
    test.paint();
    CHECK(test.controller.getPivotPosition().isApprox(Eigen::Vector3f(1.0F, 0.0F, 0.0F), kTolerance));
    CHECK_THAT(test.controller.getRadius(), near(15.0F)); // half way
    CHECK_THAT(test.controller.getYpr().x(), near(0.5F));
  }

  SECTION("the speeds") {
    test.controller.setRotateSpeed(0.01F);
    test.drag(Qt::LeftButton, QPointF(10.0, 0.0));
    test.paint(kStepsToConverge);
    float const yaw = -10.0F * 0.01F;
    CHECK(test.lastCamera.forward().isApprox(Eigen::Vector3f(std::cos(yaw), std::sin(yaw), 0.0F), kTolerance));

    test.controller.setMouseMoveSpeed(0.002F);
    test.controller.setMoveSpeedScale(2.0F);
    Eigen::Vector3f const pivot = test.controller.getPivotPosition();
    test.drag(Qt::RightButton, QPointF(0.0, 10.0));
    test.paint(kStepsToConverge);
    // a drag down (Qt's y grows downwards) moves the pivot up: 10 pixels * 0.002 * 2 * radius^0.75
    CHECK_THAT(test.controller.getPivotPosition().z() - pivot.z(),
               near(10.0F * 0.002F * 2.0F * std::pow(10.0F, 0.75F)));

    test.controller.setZoomSpeed(0.01F);
    test.controller.setZoomSpeedScale(0.5F);
    CHECK(test.wheel(120));
    test.paint(kStepsToConverge);
    CHECK_THAT(test.controller.getRadius(), near(10.0F - (120.0F * 0.01F * 0.5F * std::sqrt(10.0F))));

    test.controller.setKeyboardMoveSpeed(0.0F);
    test.controller.setKeyboardSpeedBoost(2.0F);
    Eigen::Vector3f const before = test.controller.getPivotPosition();
    test.key(QEvent::KeyPress, Qt::Key_D);
    test.key(QEvent::KeyPress, Qt::Key_Shift);
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
    test.paint(kStepsToConverge);
    CHECK(test.controller.getPivotPosition().isApprox(before, kTolerance)); // keyboard speed 0: no move
  }

  SECTION("the keyboard in orthographic: up and down change the scale") {
    test.controller.setCameraOrthogonal();
    test.controller.setScale(2.0F, false);
    test.paint();
    test.key(QEvent::KeyPress, Qt::Key_Down);
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
    test.paint();
    test.key(QEvent::KeyRelease, Qt::Key_Down);
    test.paint(kStepsToConverge);
    CHECK(test.lastCamera.getScale() > 2.0F);
  }

  SECTION("reset the destinations") {
    test.controller.setRadius(20.0F, true);
    test.controller.setScale(3.0F, true);
    test.controller.setPivotPosition(Eigen::Vector3f(1.0F, 1.0F, 1.0F), true);
    test.controller.resetDestinations();
    test.paint(kStepsToConverge);
    CHECK_THAT(test.controller.getRadius(), near(10.0F));
    CHECK(test.controller.getPivotPosition().isZero(kTolerance));
  }

  SECTION("a double click and initializeGL change nothing but emit the camera") {
    QMouseEvent doubleClick(QEvent::MouseButtonDblClick, QPointF(1.0, 1.0), QPointF(1.0, 1.0), Qt::LeftButton,
                            Qt::LeftButton, Qt::NoModifier);
    doubleClick.ignore();
    test.controller.onMouseDoubleClick(doubleClick);
    CHECK(doubleClick.isAccepted());
    int const emitted = test.emitted;
    test.controller.onInitializeGL();
    CHECK(test.emitted == emitted + 1);
    CHECK(cameraPosition(test).isApprox(Eigen::Vector3f(-10.0F, 0.0F, 0.0F), kTolerance));
  }
}

} // namespace csVisOpenGL
