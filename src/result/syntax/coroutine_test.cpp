#include <result/result.h>

#include <catch2/catch_all.hpp>

namespace result {

TEST_CASE("coroutine/co_return/ok") {
    auto coro = [] -> Result<int, std::string> { co_return 10; };
    Result<int, std::string> r = coro();
    REQUIRE(r.has_value());
    CHECK(r.value() == 10);
}

TEST_CASE("coroutine/co_return/error") {
    auto coro = [] -> Result<int, std::string> { co_return error("hello"); };
    Result<int, std::string> r = coro();
    REQUIRE(!r.has_value());
    CHECK(r.error() == "hello");
}

TEST_CASE("coroutine/co_await/ok") {
    auto child = [] -> Result<int, std::string> { co_return 10; };
    auto coro = [&] -> Result<Unit, std::string> {
        co_await child();
        co_return unit;
    };

    Result<Unit, std::string> r = coro();
    REQUIRE(r.has_value());
}

TEST_CASE("coroutine/co_await/error") {
    auto child = [] -> Result<int, std::string> { co_return error("hello"); };
    auto coro = [&] -> Result<Unit, std::string> {
        co_await child();
        co_return unit;
    };

    Result<Unit, std::string> r = coro();
    REQUIRE(!r.has_value());
    CHECK(r.error() == "hello");
}

}  // namespace result
