#include "hfpch.h"

// The ONLY translation unit that compiles the imgui backends.
// glad must come first so all GL symbols are defined by it,
// then tell the backend not to include its own GL loader.
#include <glad/glad.h>
#define IMGUI_IMPL_OPENGL_LOADER_CUSTOM
#include "backends/imgui_impl_opengl3.cpp"
#include "backends/imgui_impl_glfw.cpp"
