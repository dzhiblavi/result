#include <result/result.h>

#include <catch2/catch_all.hpp>

namespace result {

TEST_CASE("pipe/discard/ok") {
    Result<int, std::string> r = ok<std::string>(10);
    Result<Unit, std::string> u = r | discard;
    CHECK(u.has_value());
}

TEST_CASE("pipe/discard/error") {
    Result<int, std::string> r = error("abacaba");
    Result<Unit, std::string> u = r | discard;
    CHECK(!u.has_value());
    CHECK(u.error() == "abacaba");
}

}  // namespace result
