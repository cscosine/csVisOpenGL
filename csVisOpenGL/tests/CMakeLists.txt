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

# Windows: ctest has no PATH to the DLLs of the other packages (Qt); the folders of the test's DLLs are given to the
# listing of the tests and to each test (empty on the other platforms)
catch_discover_tests(
  csVisOpenGLTest
  DISCOVERY_MODE "PRE_TEST"
  DL_PATHS "$<TARGET_RUNTIME_DLL_DIRS:csVisOpenGLTest>"
)
