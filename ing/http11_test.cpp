#include "ing/http11.h"

#include <etest/etest2.h>

#include <array>

using namespace ing::http11;

int main() {
    etest::Suite s{};

    s.add_test("get: without headers", [](etest::IActions &a) {
        a.expect_eq(Request::get("/index.html", {}), "GET /index.html HTTP/1.1\r\n\r\n"); //
    });

    s.add_test("get: with headers", [](etest::IActions &a) {
        constexpr auto headers = std::to_array<Header>({
            {"Host", "example.com"},
            {"Accept", "text/html"},
        });

        a.expect_eq(
            Request::get("/index.html?lang=en", headers),
            "GET /index.html?lang=en HTTP/1.1\r\n"
            "Host: example.com\r\n"
            "Accept: text/html\r\n"
            "\r\n");
    });

    s.add_test("head: with headers", [](etest::IActions &a) {
        a.expect_eq(Request::head("/status", {}), "HEAD /status HTTP/1.1\r\n\r\n");
    });

    s.add_test("head: with headers", [](etest::IActions &a) {
        constexpr auto headers = std::to_array<Header>({{"Host", "example.com"}});

        a.expect_eq(
            Request::head("/status", headers),
            "HEAD /status HTTP/1.1\r\n"
            "Host: example.com\r\n"
            "\r\n");
    });

    return s.run();
}
