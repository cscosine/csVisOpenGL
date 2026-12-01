// The classes owning OpenGL names or Qt OpenGL objects are not copyable: a copy would delete the same names twice.
// Checked at compile time.

#include <csVisOpenGL/Frame.hpp>
#include <csVisOpenGL/Renderer.hpp>
#include <csVisOpenGL/Shader.hpp>
#include <csVisOpenGL/ShaderFactory.hpp>
#include <csVisOpenGL/TexturesManager.hpp>
#include <csVisOpenGL/Vao.hpp>

#include <type_traits>

namespace csVisOpenGL {
namespace {

template <typename T> constexpr bool isNotCopyable = !std::is_copy_constructible_v<T> && !std::is_copy_assignable_v<T>;

static_assert(isNotCopyable<Vao>);
static_assert(isNotCopyable<TexturesManager>);
static_assert(isNotCopyable<ShaderFactory>);
static_assert(isNotCopyable<Shader>);
static_assert(isNotCopyable<Renderer>);
static_assert(isNotCopyable<Frame>);

} // namespace
} // namespace csVisOpenGL
