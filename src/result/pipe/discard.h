#pragma once

#include "result/make.h"

namespace result {

namespace pipe {

struct Discard {
    // Pipe
    template <typename T, typename E>
    Status<E> pipe(Result<T, E> result) const {
        return std::move(result).and_then([](auto) { return ok<E>(); });
    }
};

}  // namespace pipe

// Result<T, E> -> Status<E> == Result<Unit, E>
inline constexpr pipe::Discard discard = {};

}  // namespace result
