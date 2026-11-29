#pragma once

#include <cstdint>
#include <cstddef>

#include <glm/glm.hpp>
#include <imgui/imgui.h>
#include <safetyhook/safetyhook.hpp>

#include <memory>
#include <string>
#include <algorithm>

using byte = std::uint8_t;

using i8 = std::int8_t;
using i16 = std::int16_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

using uptr = std::uintptr_t;
using sptr = std::intptr_t;

using cint_fn = void* (*)(const char* name, int* return_code);

// these are literally the same lol
using QAngle = glm::vec3;
using Vector = glm::vec3;
using matrix3x4 = glm::mat3x4;
using matrix4x4 = glm::mat4x4;

using vec2 = glm::vec2;
using vec3 = glm::vec3;
using vec4 = glm::vec4;

using QWORD = std::uint64_t;

#define singleton(name, target_class) \
  inline auto name = std::make_unique<target_class>();

#define singleton_feature(name, target_class) \
  namespace f { inline target_class name; }