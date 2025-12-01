#pragma once

#include <expected>
#include <optional>
#include <variant>

namespace result {

using Unit = std::monostate;
inline constexpr Unit unit = {};

template <typename T, typename E>
using Result = std::expected<T, E>;

template <typename E>
using Status = Result<Unit, E>;

template <typename T>
using Maybe = std::optional<T>;

}  // namespace result
