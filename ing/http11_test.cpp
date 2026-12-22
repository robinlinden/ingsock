#include "ing/http11.h"

#include <catch2/catch_test_macros.hpp>

#include <array>

using namespace ing::http11;

TEST_CASE("http11::Request::get") {
    SECTION("without headers") {
        REQUIRE(Request::get("/index.html", {}) == "GET /index.html HTTP/1.1\r\n\r\n");
    }

    SECTION("with headers") {
        constexpr auto headers = std::to_array<Header>({
            {"Host", "example.com"},
            {"Accept", "text/html"},
        });

        REQUIRE(
            Request::get("/index.html?lang=en", headers) == "GET /index.html?lang=en HTTP/1.1\r\n"
                                                            "Host: example.com\r\n"
                                                            "Accept: text/html\r\n"
                                                            "\r\n");
    }
}

TEST_CASE("http11::Request::head") {
    SECTION("without headers") {
        REQUIRE(Request::head("/status", {}) == "HEAD /status HTTP/1.1\r\n\r\n");
    }

    SECTION("with headers") {
        constexpr auto headers = std::to_array<Header>({{"Host", "example.com"}});

        REQUIRE(
            Request::head("/status", headers) == "HEAD /status HTTP/1.1\r\n"
                                                 "Host: example.com\r\n"
                                                 "\r\n");
    }
}
