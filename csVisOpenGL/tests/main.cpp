#include <catch2/catch_session.hpp>

#include <QCoreApplication>

int main(int argc, char *argv[]) {
  // the Qt input devices of the tests' events belong to the application, which frees them (no display needed)
  QCoreApplication const application(argc, argv);
  return Catch::Session().run(argc, argv);
}
