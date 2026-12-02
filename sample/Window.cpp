#include <memory>
#include <sample/Window.hpp>

#include <sample/ui_Window.h>

#include <csVisOpenGL/Camera.hpp>

#include <QFileDialog>
#include <atomic>
#include <iostream>

Window::Window(QWidget *parent)
    : QMainWindow(parent), m_ui(new Ui::Window()),
      m_cameraController(std::make_shared<csVisOpenGL::OrbitCameraController>())

{
  m_cameraController->setRadius(10);
  m_cameraController->setTraslationLimits(-Eigen::Vector3f::Ones(), Eigen::Vector3f::Ones());

  m_ui->setupUi(this);
  connect(m_ui->radioButtonBkgSolid, &QAbstractButton::clicked, this, &Window::onRadioButtonBkgSolidClicked);
  connect(m_ui->radioButtonBkgGradient, &QAbstractButton::clicked, this, &Window::onRadioButtonBkgGradientClicked);
  connect(m_ui->checkBoxOrthoCamera, &QAbstractButton::clicked, this, &Window::onCheckBoxOrthoCameraClicked);

  m_ui->preview->connectSlotsInterface(*m_cameraController);
  m_ui->preview->connectCameraControllerSignals(m_cameraController->getCameraControllerSignals());

  m_vis = std::make_shared<TestcsVisOpenGL>();
  m_vis->bkgSolid = m_ui->radioButtonBkgSolid->isChecked();
  m_ui->preview->addVisualizer(m_vis);

  // later
  this->show();
}

Window::~Window() {}

void Window::onCheckBoxOrthoCameraClicked() {
  if (m_ui->checkBoxOrthoCamera->isChecked()) {
    m_cameraController->resetDestinations();
    m_cameraController->setCameraOrthogonal();
  } else {
    m_cameraController->setCameraPerspective(45.0);
    m_cameraController->resetDestinations();
  }
}

void Window::onRadioButtonBkgSolidClicked() { m_vis->bkgSolid = m_ui->radioButtonBkgSolid->isChecked(); }

void Window::onRadioButtonBkgGradientClicked() { m_vis->bkgSolid = m_ui->radioButtonBkgSolid->isChecked(); }
