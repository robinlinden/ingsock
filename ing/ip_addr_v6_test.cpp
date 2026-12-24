#include "ing/socket.h"

#include <etest/etest2.h>

#include <sstream>
#include <string>

using namespace ing;

int main() {
    etest::Suite s{};

    s.add_test("IpAddrV6::parse", [](etest::IActions &a) {
        using namespace std::literals;
        a.expect_eq(IpAddrV6::localhost().ip, IpAddrV6::parse("::1"s).ip);
        a.expect_eq(IpAddrV6::any().ip, IpAddrV6::parse("::"s).ip);
    });

    s.add_test("IpAddrV6::localhost", [](etest::IActions &a) {
        std::array<std::byte, 16> localhost{};
        localhost[15] = static_cast<std::byte>(1);
        a.expect_eq(IpAddrV6::localhost().ip, localhost);
    });

    s.add_test("IpAddrV6::any", [](etest::IActions &a) {
        a.expect_eq(IpAddrV6::any().ip, std::array<std::byte, 16>{}); //
    });

    s.add_test("IpAddrV6::ostream", [](etest::IActions &a) {
        using namespace std::literals;
        std::stringstream ss;
        ss << IpAddrV6::localhost();
        a.expect_eq(ss.str(), "::1"s);
    });

    return s.run();
}
