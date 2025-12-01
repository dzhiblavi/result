#pragma once

#include "result/pipe/with.h"

#include <exception>
#include <print>

namespace result {

namespace pipe {

namespace {

template <typename T, typename E>
std::string errorMessage(const Result<T, E>&) {
    return "";
}

template <typename T, std::formattable<char> E>
std::string errorMessage(const Result<T, E>& result) {
    return std::format("{}", result.error());
}

}  // namespace

template <typename... Args>
struct Expect {
    // Pipe
    template <typename T, typename E>
    T pipe(Result<T, E> result) {
#ifndef NDEBUG
        if (!result.has_value()) [[unlikely]] {
            result = std::move(with).pipe(std::move(result));
            std::println(stderr, "expect failed: {}", errorMessage(result));
            std::terminate();
        }
#endif
        return *std::move(result);
    }

    With<Args...> with;
};

struct Unwrap {
    // Pipe
    template <typename T, typename E>
    T pipe(Result<T, E> result) const {
#ifndef NDEBUG
        if (!result.has_value()) [[unlikely]] {
            std::println(stderr, "unwrap failed: {}", errorMessage(result));
            std::terminate();
        }
#endif
        return *std::move(result);
    }
};

}  // namespace pipe

// Result<T, E> -> T
template <typename... Args>
pipe::Expect<Args...> expect(std::format_string<Args...> fmt, Args&&... args) {
    return pipe::Expect(pipe::With(std::move(fmt), std::forward<Args>(args)...));
}

inline constexpr pipe::Unwrap unwrap = {};

}  // namespace result
