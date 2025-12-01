#include <result/result.h>

#include <catch2/catch_all.hpp>

namespace result {

TEST_CASE("exception/value/ok") {
    Result<int, std::exception_ptr> r = fromTry([] { return 10; });
    REQUIRE(r.has_value());
    CHECK(r.value() == 10);
}

TEST_CASE("exception/void/ok") {
    Result<Unit, std::exception_ptr> r = fromTry([] {});
    REQUIRE(r.has_value());
}

TEST_CASE("exception/value/error") {
    Result<int, std::exception_ptr> r = fromTry([] -> int { throw std::runtime_error("a"); });
    CHECK(!r.has_value());
}

TEST_CASE("exception/void/error") {
    Result<Unit, std::exception_ptr> r = fromTry([] { throw std::runtime_error("a"); });
    CHECK(!r.has_value());
}

}  // namespace result
