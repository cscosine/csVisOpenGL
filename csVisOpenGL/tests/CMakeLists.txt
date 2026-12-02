project(csVisOpenGLTest LANGUAGES CXX)

include(CTest)

# what needs no OpenGL context: the camera, the controller (Qt events, no window), the colors, the static checks
cs_add_executable(csVisOpenGLTest)
cs_find_package(csVisOpenGLTest PRIVATE Catch2 3 REQUIRED CONFIG)
include(Catch)

cs_target_sources(
  csVisOpenGLTest
  PRIVATE TestCamera.cpp TestColors.cpp TestNonCopyable.cpp TestOrbitCameraController.cpp TestSignals.cpp main.cpp
)

cs_target_link_libraries(csVisOpenGLTest PRIVATE csVisOpenGL::csVisOpenGL Catch2::Catch2)

catch_discover_tests(csVisOpenGLTest DISCOVERY_MODE "PRE_TEST")
