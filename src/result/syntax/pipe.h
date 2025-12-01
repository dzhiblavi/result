#pragma once

#include "result/result.h"

template <typename T, typename E, typename P>
auto operator|(result::Result<T, E> result, P pipe) {
    return std::move(pipe).pipe(std::move(result));
}
