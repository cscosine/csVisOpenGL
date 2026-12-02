#include <csVisOpenGL/ColorUtils.hpp>
#include <csVisOpenGL/Colors.hpp>

#include <catch2/catch_test_macros.hpp>

#include <Eigen/Core>

#include <vector>

namespace csVisOpenGL {
namespace {

constexpr float kTolerance = 1e-2F; // QColor stores 16 bits per channel

bool isNear(Eigen::Vector3f const &a, Eigen::Vector3f const &b) { return (a - b).cwiseAbs().maxCoeff() < kTolerance; }

bool isValidColor(Eigen::Vector4f const &color) {
  return (color.array() >= 0.0F).all() && (color.array() <= 1.0F).all() && color.w() >= 1.0F;
}

} // namespace

TEST_CASE("Colors: the constants are opaque colors in [0, 1]", "[Colors]") {
  CHECK(Color::kWhite.isApprox(Eigen::Vector4f::Ones()));
  CHECK(Color::kBlack.head<3>().isZero());
  for (Eigen::Vector4f const &color : Color::kPalette) {
    CHECK(isValidColor(color));
  }
  for (Eigen::Vector4f const &color : ColorLight::kPalette) {
    CHECK(isValidColor(color));
  }
  for (Eigen::Vector4f const &color : ColorDark::kPalette) {
    CHECK(isValidColor(color));
  }
  CHECK(Color::kPalette[0].isApprox(Color::kRed));
}

TEST_CASE("ColorUtils: HSV", "[Colors]") {
  CHECK(isNear(ColorUtils::fromHSV(0, 255, 255), Eigen::Vector3f(1.0F, 0.0F, 0.0F)));
  CHECK(isNear(ColorUtils::fromHSV(120, 255, 255), Eigen::Vector3f(0.0F, 1.0F, 0.0F)));
  CHECK(isNear(ColorUtils::fromHSV(240, 255, 255), Eigen::Vector3f(0.0F, 0.0F, 1.0F)));
  CHECK(isNear(ColorUtils::fromHSV(0, 0, 255), Eigen::Vector3f::Ones()));
}

TEST_CASE("ColorUtils: gradients from min to max, clamped", "[Colors]") {
  Eigen::Vector3f const blue(0.0F, 0.0F, 1.0F);
  Eigen::Vector3f const green(0.0F, 1.0F, 0.0F);

  CHECK(isNear(ColorUtils::gradientBlueToGreen(2.0F, 2.0F, 4.0F), blue));
  CHECK(isNear(ColorUtils::gradientBlueToGreen(4.0F, 2.0F, 4.0F), green));
  CHECK(isNear(ColorUtils::gradientBlueToGreen(-10.0F, 2.0F, 4.0F), blue)); // below min
  CHECK(isNear(ColorUtils::gradientBlueToGreen(10.0F, 2.0F, 4.0F), green)); // above max

  // red to green through blue (hue 359 to 120), or directly (hue 0 to 119)
  CHECK(isNear(ColorUtils::gradientRedToGreen(4.0F, 2.0F, 4.0F), green));
  CHECK(ColorUtils::gradientRedToGreen(2.0F, 2.0F, 4.0F).x() > 0.99F);
  CHECK(ColorUtils::gradientRedToGreen(3.0F, 2.0F, 4.0F, true).z() > 0.5F);
  CHECK(isNear(ColorUtils::gradientRedToGreen(2.0F, 2.0F, 4.0F, false), Eigen::Vector3f(1.0F, 0.0F, 0.0F)));
  CHECK(ColorUtils::gradientRedToGreen(3.0F, 2.0F, 4.0F, false).z() < kTolerance);

  // green to red is red to green reversed
  for (float const v : {2.0F, 2.5F, 3.0F, 3.5F, 4.0F}) {
    CHECK(isNear(ColorUtils::gradientGreenToRed(v, 2.0F, 4.0F), ColorUtils::gradientRedToGreen(6.0F - v, 2.0F, 4.0F)));
  }
}

TEST_CASE("ColorUtils: gradients of many values, one column each", "[Colors]") {
  std::vector<double> const values{0.0, 0.5, 1.0};
  Eigen::Vector3d const eigenValues(0.0, 0.5, 1.0);
  Eigen::Vector3f const eigenValuesFloat(0.0F, 0.5F, 1.0F);

  Eigen::Matrix3Xf const fromVector = ColorUtils::gradientBlueToGreen(values, 0.0F, 1.0F);
  REQUIRE(fromVector.cols() == 3);
  for (Eigen::Index i = 0; i < 3; ++i) {
    CHECK(isNear(fromVector.col(i), ColorUtils::gradientBlueToGreen(static_cast<float>(eigenValues(i)), 0.0F, 1.0F)));
  }
  CHECK(ColorUtils::gradientBlueToGreen(eigenValues, 0.0F, 1.0F).isApprox(fromVector));
  CHECK(ColorUtils::gradientBlueToGreen(eigenValuesFloat, 0.0F, 1.0F).isApprox(fromVector));
  CHECK(ColorUtils::gradientRedToGreen(eigenValues, 0.0F, 1.0F)
            .isApprox(ColorUtils::gradientRedToGreen(values, 0.0F, 1.0F)));
  CHECK(ColorUtils::gradientGreenToRed(eigenValues, 0.0F, 1.0F)
            .isApprox(ColorUtils::gradientGreenToRed(values, 0.0F, 1.0F)));
}

} // namespace csVisOpenGL
