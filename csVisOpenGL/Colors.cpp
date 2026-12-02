#include <QColor>
#include <csVisOpenGL/Colors.hpp>

namespace csVisOpenGL {
const Eigen::Vector4f Color::kRed = Eigen::Vector4f(0.96f, 0.26f, 0.21f, 1.0f);
const Eigen::Vector4f Color::kPink = Eigen::Vector4f(0.91f, 0.12f, 0.39f, 1.0f);
const Eigen::Vector4f Color::kPurple = Eigen::Vector4f(0.61f, 0.15f, 0.69f, 1.0f);
const Eigen::Vector4f Color::kDeepPurple = Eigen::Vector4f(0.4f, 0.23f, 0.72f, 1.0f);
const Eigen::Vector4f Color::kIndigo = Eigen::Vector4f(0.25f, 0.32f, 0.71f, 1.0f);
const Eigen::Vector4f Color::kBlue = Eigen::Vector4f(0.13f, 0.59f, 0.95f, 1.0f);
const Eigen::Vector4f Color::kLightBlue = Eigen::Vector4f(0.01f, 0.66f, 0.96f, 1.0f);
const Eigen::Vector4f Color::kCyan = Eigen::Vector4f(0.0f, 0.74f, 0.83f, 1.0f);
const Eigen::Vector4f Color::kTeal = Eigen::Vector4f(0.0f, 0.59f, 0.53f, 1.0f);
const Eigen::Vector4f Color::kGreen = Eigen::Vector4f(0.3f, 0.69f, 0.31f, 1.0f);
const Eigen::Vector4f Color::kLightGreen = Eigen::Vector4f(0.55f, 0.76f, 0.29f, 1.0f);
const Eigen::Vector4f Color::kLime = Eigen::Vector4f(0.8f, 0.86f, 0.22f, 1.0f);
const Eigen::Vector4f Color::kYellow = Eigen::Vector4f(1.0f, 0.92f, 0.23f, 1.0f);
const Eigen::Vector4f Color::kAmber = Eigen::Vector4f(1.0f, 0.76f, 0.03f, 1.0f);
const Eigen::Vector4f Color::kOrange = Eigen::Vector4f(1.0f, 0.6f, 0.0f, 1.0f);
const Eigen::Vector4f Color::kDeepOrange = Eigen::Vector4f(1.0f, 0.34f, 0.13f, 1.0f);

const Eigen::Vector4f Color::kWhite = Eigen::Vector4f(1.0f, 1.0f, 1.0f, 1.0f);
const Eigen::Vector4f Color::kBlack = Eigen::Vector4f(0.0f, 0.0f, 0.0f, 1.0f);

const Eigen::Vector4f Color::kPalette[16] = {
    Eigen::Vector4f(0.96f, 0.26f, 0.21f, 1.0f), Eigen::Vector4f(0.91f, 0.12f, 0.39f, 1.0f),
    Eigen::Vector4f(0.61f, 0.15f, 0.69f, 1.0f), Eigen::Vector4f(0.4f, 0.23f, 0.72f, 1.0f),
    Eigen::Vector4f(0.25f, 0.32f, 0.71f, 1.0f), Eigen::Vector4f(0.13f, 0.59f, 0.95f, 1.0f),
    Eigen::Vector4f(0.01f, 0.66f, 0.96f, 1.0f), Eigen::Vector4f(0.0f, 0.74f, 0.83f, 1.0f),
    Eigen::Vector4f(0.0f, 0.59f, 0.53f, 1.0f),  Eigen::Vector4f(0.3f, 0.69f, 0.31f, 1.0f),
    Eigen::Vector4f(0.55f, 0.76f, 0.29f, 1.0f), Eigen::Vector4f(0.8f, 0.86f, 0.22f, 1.0f),
    Eigen::Vector4f(1.0f, 0.92f, 0.23f, 1.0f),  Eigen::Vector4f(1.0f, 0.76f, 0.03f, 1.0f),
    Eigen::Vector4f(1.0f, 0.6f, 0.0f, 1.0f),    Eigen::Vector4f(1.0f, 0.34f, 0.13f, 1.0f)};

const Eigen::Vector4f ColorDark::kRed = Eigen::Vector4f(0.72f, 0.11f, 0.11f, 1.0f);
const Eigen::Vector4f ColorDark::kPink = Eigen::Vector4f(0.53f, 0.05f, 0.31f, 1.0f);
const Eigen::Vector4f ColorDark::kPurple = Eigen::Vector4f(0.29f, 0.08f, 0.55f, 1.0f);
const Eigen::Vector4f ColorDark::kDeepPurple = Eigen::Vector4f(0.19f, 0.11f, 0.57f, 1.0f);
const Eigen::Vector4f ColorDark::kIndigo = Eigen::Vector4f(0.1f, 0.14f, 0.49f, 1.0f);
const Eigen::Vector4f ColorDark::kBlue = Eigen::Vector4f(0.05f, 0.28f, 0.63f, 1.0f);
const Eigen::Vector4f ColorDark::kLightBlue = Eigen::Vector4f(0.0f, 0.34f, 0.61f, 1.0f);
const Eigen::Vector4f ColorDark::kCyan = Eigen::Vector4f(0.0f, 0.38f, 0.39f, 1.0f);
const Eigen::Vector4f ColorDark::kTeal = Eigen::Vector4f(0.0f, 0.3f, 0.25f, 1.0f);
const Eigen::Vector4f ColorDark::kGreen = Eigen::Vector4f(0.11f, 0.37f, 0.13f, 1.0f);
const Eigen::Vector4f ColorDark::kLightGreen = Eigen::Vector4f(0.2f, 0.41f, 0.12f, 1.0f);
const Eigen::Vector4f ColorDark::kLime = Eigen::Vector4f(0.51f, 0.47f, 0.09f, 1.0f);
const Eigen::Vector4f ColorDark::kYellow = Eigen::Vector4f(0.96f, 0.5f, 0.09f, 1.0f);
const Eigen::Vector4f ColorDark::kAmber = Eigen::Vector4f(1.0f, 0.44f, 0.0f, 1.0f);
const Eigen::Vector4f ColorDark::kOrange = Eigen::Vector4f(0.9f, 0.32f, 0.0f, 1.0f);
const Eigen::Vector4f ColorDark::kDeepOrange = Eigen::Vector4f(0.75f, 0.21f, 0.05f, 1.0f);

const Eigen::Vector4f ColorDark::kPalette[16] = {
    Eigen::Vector4f(0.72f, 0.11f, 0.11f, 1.0f), Eigen::Vector4f(0.53f, 0.05f, 0.31f, 1.0f),
    Eigen::Vector4f(0.29f, 0.08f, 0.55f, 1.0f), Eigen::Vector4f(0.19f, 0.11f, 0.57f, 1.0f),
    Eigen::Vector4f(0.1f, 0.14f, 0.49f, 1.0f),  Eigen::Vector4f(0.05f, 0.28f, 0.63f, 1.0f),
    Eigen::Vector4f(0.0f, 0.34f, 0.61f, 1.0f),  Eigen::Vector4f(0.0f, 0.38f, 0.39f, 1.0f),
    Eigen::Vector4f(0.0f, 0.3f, 0.25f, 1.0f),   Eigen::Vector4f(0.11f, 0.37f, 0.13f, 1.0f),
    Eigen::Vector4f(0.2f, 0.41f, 0.12f, 1.0f),  Eigen::Vector4f(0.51f, 0.47f, 0.09f, 1.0f),
    Eigen::Vector4f(0.96f, 0.5f, 0.09f, 1.0f),  Eigen::Vector4f(1.0f, 0.44f, 0.0f, 1.0f),
    Eigen::Vector4f(0.9f, 0.32f, 0.0f, 1.0f),   Eigen::Vector4f(0.75f, 0.21f, 0.05f, 1.0f)};

const Eigen::Vector4f ColorLight::kRed = Eigen::Vector4f(0.9f, 0.45f, 0.45f, 1.0f);
const Eigen::Vector4f ColorLight::kPink = Eigen::Vector4f(0.94f, 0.38f, 0.57f, 1.0f);
const Eigen::Vector4f ColorLight::kPurple = Eigen::Vector4f(0.73f, 0.41f, 0.78f, 1.0f);
const Eigen::Vector4f ColorLight::kDeepPurple = Eigen::Vector4f(0.58f, 0.46f, 0.8f, 1.0f);
const Eigen::Vector4f ColorLight::kIndigo = Eigen::Vector4f(0.47f, 0.53f, 0.8f, 1.0f);
const Eigen::Vector4f ColorLight::kBlue = Eigen::Vector4f(0.39f, 0.71f, 0.96f, 1.0f);
const Eigen::Vector4f ColorLight::kLightBlue = Eigen::Vector4f(0.31f, 0.76f, 0.97f, 1.0f);
const Eigen::Vector4f ColorLight::kCyan = Eigen::Vector4f(0.3f, 0.82f, 0.88f, 1.0f);
const Eigen::Vector4f ColorLight::kTeal = Eigen::Vector4f(0.3f, 0.71f, 0.67f, 1.0f);
const Eigen::Vector4f ColorLight::kGreen = Eigen::Vector4f(0.51f, 0.78f, 0.52f, 1.0f);
const Eigen::Vector4f ColorLight::kLightGreen = Eigen::Vector4f(0.68f, 0.84f, 0.51f, 1.0f);
const Eigen::Vector4f ColorLight::kLime = Eigen::Vector4f(0.86f, 0.91f, 0.46f, 1.0f);
const Eigen::Vector4f ColorLight::kYellow = Eigen::Vector4f(1.0f, 0.95f, 0.46f, 1.0f);
const Eigen::Vector4f ColorLight::kAmber = Eigen::Vector4f(1.0f, 0.84f, 0.31f, 1.0f);
const Eigen::Vector4f ColorLight::kOrange = Eigen::Vector4f(1.0f, 0.72f, 0.3f, 1.0f);
const Eigen::Vector4f ColorLight::kDeepOrange = Eigen::Vector4f(1.0f, 0.54f, 0.4f, 1.0f);

const Eigen::Vector4f ColorLight::kPalette[16] = {
    Eigen::Vector4f(0.9f, 0.45f, 0.45f, 1.0f),  Eigen::Vector4f(0.94f, 0.38f, 0.57f, 1.0f),
    Eigen::Vector4f(0.73f, 0.41f, 0.78f, 1.0f), Eigen::Vector4f(0.58f, 0.46f, 0.8f, 1.0f),
    Eigen::Vector4f(0.47f, 0.53f, 0.8f, 1.0f),  Eigen::Vector4f(0.39f, 0.71f, 0.96f, 1.0f),
    Eigen::Vector4f(0.31f, 0.76f, 0.97f, 1.0f), Eigen::Vector4f(0.3f, 0.82f, 0.88f, 1.0f),
    Eigen::Vector4f(0.3f, 0.71f, 0.67f, 1.0f),  Eigen::Vector4f(0.51f, 0.78f, 0.52f, 1.0f),
    Eigen::Vector4f(0.68f, 0.84f, 0.51f, 1.0f), Eigen::Vector4f(0.86f, 0.91f, 0.46f, 1.0f),
    Eigen::Vector4f(1.0f, 0.95f, 0.46f, 1.0f),  Eigen::Vector4f(1.0f, 0.84f, 0.31f, 1.0f),
    Eigen::Vector4f(1.0f, 0.72f, 0.3f, 1.0f),   Eigen::Vector4f(1.0f, 0.54f, 0.4f, 1.0f)};
} // namespace csVisOpenGL
