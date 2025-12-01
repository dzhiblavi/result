#include <result/result.h>

#include <catch2/catch_all.hpp>

namespace result {

TEST_CASE("pipe/with/ok") {
    Result<int, std::string> r = ok<std::string>(10);
    Result<int, std::string> u = r | with("test_message");
    REQUIRE(u.has_value());
    CHECK(u.value() == 10);
}

TEST_CASE("pipe/with/error") {
    Result<int, std::string> r = error("error");
    Result<int, std::string> u = r | with("test message");
    REQUIRE(!u.has_value());
    CHECK(u.error() == "test message: error");
}

}  // namespace result
