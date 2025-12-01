#pragma once

#include "result/types.h"

#include <exception>

namespace result {

template <typename F, typename... Args>
requires(!std::same_as<void, std::invoke_result_t<F, Args...>>)
Result<std::invoke_result_t<F, Args...>, std::exception_ptr> fromTry(F func, Args&&... args) {
    try {
        co_return std::invoke(std::move(func), std::forward<Args>(args)...);
    } catch (...) {
        co_return std::unexpected(std::current_exception());
    }
}

template <typename F, typename... Args>
requires(std::same_as<void, std::invoke_result_t<F, Args...>>)
Status<std::exception_ptr> fromTry(F func, Args&&... args) {
    try {
        std::invoke(std::move(func), std::forward<Args>(args)...);
        co_return unit;
    } catch (...) {
        co_return std::unexpected(std::current_exception());
    }
}

}  // namespace result
