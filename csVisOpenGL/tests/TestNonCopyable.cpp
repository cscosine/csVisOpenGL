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

template <typename T> constexpr bool kIsNotCopyable = !std::is_copy_constructible_v<T> && !std::is_copy_assignable_v<T>;

static_assert(kIsNotCopyable<Vao>);
static_assert(kIsNotCopyable<TexturesManager>);
static_assert(kIsNotCopyable<ShaderFactory>);
static_assert(kIsNotCopyable<Shader>);
static_assert(kIsNotCopyable<Renderer>);
static_assert(kIsNotCopyable<Frame>);

} // namespace
} // namespace csVisOpenGL
