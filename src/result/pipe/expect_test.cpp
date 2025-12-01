#include <result/result.h>

#include <catch2/catch_all.hpp>

namespace result {

TEST_CASE("pipe/expect/ok") {
    Result<int, std::string> r = ok<std::string>(10);
    Result<int, std::string> u = r | expect("test_message");
    REQUIRE(u.has_value());
    CHECK(u.value() == 10);
}

TEST_CASE("pipe/unwrap/ok") {
    Result<int, std::string> r = ok<std::string>(10);
    Result<int, std::string> u = r | unwrap;
    REQUIRE(u.has_value());
    CHECK(u.value() == 10);
}

}  // namespace result
