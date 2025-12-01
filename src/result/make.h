#pragma once

#include "result/types.h"

#include <format>

namespace result {

template <typename... Args>
auto error(std::format_string<Args...> fmt, Args&&... args) {
    return std::unexpected(std::format(fmt, std::forward<Args>(args)...));
}

inline auto error(std::string s) {
    return std::unexpected(std::move(s));
}

template <typename E, typename T>
Result<T, E> ok(T&& value) {
    return Result<T, E>(std::forward<T>(value));
}

template <typename E>
inline Result<Unit, E> ok() {
    return Result<Unit, E>();
}

}  // namespace result
