cmake_minimum_required(VERSION 3.31)

# before project(): the oldest macOS the binaries run on (Qt 6.12)
include(csCMakeSetup)
cs_macos_deployment_target(14.4)

project(csVisOpenGLSol VERSION 0.2.0 LANGUAGES CXX)

# add the csCMake system
include(csCMake)

cs_initialize_project(
  NAMESPACE csVisOpenGL
  CXX_STANDARD 17
  # standard checks (the likely bugs as errors), strict when the library is revised
  DEFAULT_COMPILE_PROFILES cscmake_checks_standard
  # the default configurations supported by this project; Paranoid (Debug with every standard library check) is
  # csCMake's (no Coverage, Sanitize: no tests yet)
  DEFAULT_CONFIG Debug Release Paranoid
  DEFAULT_CONFIG_MAPPED RelWithDebInfo
  MAPPED_TO "RelWithDebInfo,Release,"
)

# add libs, executables, etc
add_subdirectory(csVisOpenGL)
add_subdirectory(sample)
