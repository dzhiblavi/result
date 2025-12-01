#pragma once

#include "result/detail/ReturnedObjectHolder.h"
#include "result/make.h"

#include <cassert>
#include <coroutine>
#include <exception>

namespace result::detail {

template <typename T, typename E>
struct ResultPromiseBase {
    ResultPromiseBase() = default;

    auto get_return_object() noexcept { return ReturnedObjectHolder{&owner}; }
    auto initial_suspend() noexcept { return std::suspend_never{}; }
    auto final_suspend() noexcept { return std::suspend_never{}; }
    [[noreturn]] void unhandled_exception() noexcept { std::terminate(); }

    ReturnedObjectHolder<Result<T, E>>* owner = nullptr;
};

template <typename T, typename E>
struct ResultPromise : ResultPromiseBase<T, E> {
    ResultPromise() = default;

    void return_value(T x) {
        assert(this->owner);
        this->owner->assign(std::move(x));
    }

    void return_value(Result<T, E> x) {
        assert(this->owner);
        this->owner->assign(std::move(x));
    }
};

template <typename E>
struct ResultPromise<void, E> : ResultPromiseBase<void, E> {
    ResultPromise() = default;

    void return_value(Result<void, E> x) {
        assert(this->owner);
        this->owner->assign(std::move(x));
    }
};

template <typename T, typename E>
class ResultAwaitable {
 public:
    explicit ResultAwaitable(Result<T, E> result) : result_{std::move(result)} {}

    bool await_ready() const { return result_.has_value(); }

    T await_resume() {
        assert(result_.has_value());
        return *std::move(result_);
    }

    template <typename U>
    void await_suspend(std::coroutine_handle<ResultPromise<U, E>> caller) {
        assert(!result_.has_value());
        auto* owner = caller.promise().owner;
        assert(owner);
        owner->assign(error(std::move(result_.error())));
    }

 private:
    Result<T, E> result_;
};

}  // namespace result::detail

template <typename T, typename E>
auto operator co_await(result::Result<T, E> o) {
    return ::result::detail::ResultAwaitable<T, E>{std::move(o)};
}

namespace std {

template <typename T, typename E, typename... Args>
struct coroutine_traits<::result::Result<T, E>, Args...> {
    using promise_type = ::result::detail::ResultPromise<T, E>;
};

}  // namespace std
