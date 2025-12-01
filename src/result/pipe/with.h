#pragma once

#include "result/types.h"

#include <format>

namespace result {

namespace pipe {

template <typename... Args>
struct With {
 public:
    With(std::format_string<Args...> fmt, Args&&... args)
        : fmt_{fmt}
        , args_{std::forward<Args>(args)...} {}

    // Pipe
    template <typename T>
    Result<T, std::string> pipe(Result<T, std::string> result) {
        return std::move(result).or_else([this](std::string err) -> Result<T, std::string> {
            auto with_message = std::apply(
                [this](auto&&... args) {
                    return std::format(std::move(fmt_), std::forward<Args>(args)...);
                },
                std::move(args_));

            return error(std::format("{}: {}", with_message, std::move(err)));
        });
    }

 private:
    std::format_string<Args...> fmt_;
    std::tuple<Args...> args_;
};

}  // namespace pipe

// Result<T, string> -> Result<T, string>
template <typename... Args>
pipe::With<Args...> with(std::format_string<Args...> fmt, Args&&... args) {
    return pipe::With(std::move(fmt), std::forward<Args>(args)...);
}

}  // namespace result
