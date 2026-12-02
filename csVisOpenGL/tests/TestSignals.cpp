// The Qt plumbing of a Frame, without the Frame: its signals (FrameSignals) drive a controller (FrameSlotsInterface),
// whose cameras reach a CameraControllerSlots; each signal can be forwarded.

#include <csVisOpenGL/Camera.hpp>
#include <csVisOpenGL/CameraControllerSignals.hpp>
#include <csVisOpenGL/CameraControllerSlots.hpp>
#include <csVisOpenGL/FrameSignals.hpp>
#include <csVisOpenGL/FrameSlotsInterface.hpp>
#include <csVisOpenGL/OrbitCameraController.hpp>

#include <catch2/catch_test_macros.hpp>

#include <Eigen/Core>

#include <QEvent>
#include <QFocusEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPoint>
#include <QPointF>
#include <QWheelEvent>

namespace csVisOpenGL {
namespace {

constexpr float kTolerance = 1e-4F;

// what the Frame keeps of the cameras it receives
class CameraReceiver : public CameraControllerSlots {
public:
  void onNewCamera(Camera const &camera) override {
    m_camera = camera;
    ++m_received;
  }

  [[nodiscard]] Camera const &camera() const { return m_camera; }
  [[nodiscard]] int received() const { return m_received; }

private:
  Camera m_camera;
  int m_received = 0;
};

// every Frame signal, in the order a Frame emits them: what a controller receives
void emitAll(FrameSignals &frame) {
  emit frame.initializeGL();
  emit frame.resizeGL(320, 240);

  QPointF const position(10.0, 10.0);
  QMouseEvent press(QEvent::MouseButtonPress, position, position, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
  emit frame.mousePressEvent(press);
  QMouseEvent move(QEvent::MouseMove, position, position, Qt::NoButton, Qt::LeftButton, Qt::NoModifier);
  emit frame.mouseMoveEvent(move);
  QMouseEvent doubleClick(QEvent::MouseButtonDblClick, position, position, Qt::LeftButton, Qt::LeftButton,
                          Qt::NoModifier);
  emit frame.mouseDoubleClick(doubleClick);
  QMouseEvent release(QEvent::MouseButtonRelease, position, position, Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
  emit frame.mouseReleaseEvent(release);

  QWheelEvent wheel(position, position, QPoint(0, 0), QPoint(0, 120), Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase,
                    false);
  emit frame.wheelEvent(wheel);

  QKeyEvent keyPress(QEvent::KeyPress, Qt::Key_W, Qt::NoModifier);
  emit frame.keyPressEvent(keyPress);
  QKeyEvent keyRelease(QEvent::KeyRelease, Qt::Key_W, Qt::NoModifier);
  emit frame.keyReleaseEvent(keyRelease);

  QFocusEvent focusOut(QEvent::FocusOut);
  emit frame.focusOutEvent(focusOut);

  emit frame.paintGL();
}

// after emitAll: the controller received the events, the receiver its cameras
void checkDriven(OrbitCameraController const &controller, CameraReceiver const &receiver) {
  CHECK(receiver.received() > 0);
  CHECK(receiver.camera().getViewSize().isApprox(Eigen::Vector2f(320.0F, 240.0F))); // resizeGL
  CHECK(controller.getRadius() < 10.0F);                                            // the wheel zoomed in
  CHECK_FALSE(controller.isLeftClicked());                                          // released
  CHECK((receiver.camera().getPose().translation() + receiver.camera().forward() * controller.getRadius())
            .isApprox(controller.getPivotPosition(), kTolerance));
}

} // namespace

TEST_CASE("Signals: a frame drives the controller, the cameras reach the receiver", "[Signals]") {
  FrameSignals frameSignals;
  OrbitCameraController controller;
  controller.setRadius(10.0F, false);
  CameraReceiver receiver;
  FrameSlotsInterface::connect(frameSignals, controller);
  CameraControllerSlots::connect(controller.getCameraControllerSignals(), receiver);

  emitAll(frameSignals);
  checkDriven(controller, receiver);
}

TEST_CASE("Signals: the frame and camera signals can be forwarded", "[Signals]") {
  FrameSignals frameSignals;
  FrameSignals forwardedFrameSignals;
  OrbitCameraController controller;
  controller.setRadius(10.0F, false);
  CameraControllerSignals forwardedCameraSignals;
  CameraReceiver receiver;
  FrameSignals::connect(frameSignals, forwardedFrameSignals);
  FrameSlotsInterface::connect(forwardedFrameSignals, controller);
  CameraControllerSignals::connect(controller.getCameraControllerSignals(), forwardedCameraSignals);
  CameraControllerSlots::connect(forwardedCameraSignals, receiver);

  emitAll(frameSignals);
  checkDriven(controller, receiver);
}

} // namespace csVisOpenGL
