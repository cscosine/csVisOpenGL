# How csVisOpenGL is used. Added by the library, and a project of its own: csfoundation builds it alone, on a clean
# machine, against the package just made, and starts it on another one.
cmake_minimum_required(VERSION 3.31)
include(csCMakeSetup)
cs_macos_deployment_target(14.4)
project(csVisOpenGLSample VERSION 1.0.0 LANGUAGES CXX)

if(PROJECT_IS_TOP_LEVEL)
  include(csCMake)
  cs_initialize_project(
    NAMESPACE csVisOpenGLSample
    CXX_STANDARD 17
    DEFAULT_CONFIG Release
    DEFAULT_COMPILE_PROFILES cscmake_checks_standard
  )
endif()

# prepare application
cs_add_executable(csVisOpenGLSample)

if(NOT TARGET csVisOpenGL::csVisOpenGL)
  cs_find_package(csVisOpenGLSample PRIVATE csVisOpenGL COMPONENTS csVisOpenGL renderers painters REQUIRED CONFIG)
endif()
cs_find_package(csVisOpenGLSample PRIVATE Qt6 COMPONENTS Widgets REQUIRED CONFIG)

cs_target_sources(
  csVisOpenGLSample
  PRIVATE TestVis.hpp Window.hpp Window.cpp TestVis.cpp main.cpp Window.ui
)
set_target_properties(csVisOpenGLSample PROPERTIES AUTOMOC ON)
set_target_properties(csVisOpenGLSample PROPERTIES AUTOUIC ON)
set_target_properties(csVisOpenGLSample PROPERTIES AUTORCC ON)

cs_target_link_libraries(csVisOpenGLSample PUBLIC csVisOpenGL::csVisOpenGL csVisOpenGL::renderers csVisOpenGL::painters)

# a sample: built, not installed; its deployment (cs_deployment): a folder that runs on another machine, made by the
# install (Release), with the Qt plugins of a GUI application (cs_deployment_qt_gui, offscreen too); CI runs it
# (--smoke)
cs_deployment(sample TARGETS csVisOpenGLSample)
cs_deployment_qt_gui(sample OFFSCREEN)
