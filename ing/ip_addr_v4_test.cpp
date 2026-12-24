#include "ing/socket.h"

#include <etest/etest2.h>

#include <sstream>
#include <string>

using namespace ing;

int main() {
    etest::Suite s{};

    s.add_test("IpAddrV4::parse", [](etest::IActions &a) {
        using namespace std::literals;
        a.expect_eq(IpAddrV4::localhost().ip, IpAddrV4::parse("127.0.0.1"s).ip);
        a.expect_eq(IpAddrV4(10, 65, 100, 93).ip, IpAddrV4::parse("10.65.100.93"s).ip);
        a.expect_eq(IpAddrV4(0, 0, 0, 0).ip, IpAddrV4::parse("0.0.0.0"s).ip);
    });

    s.add_test("IpAddrV4::localhost", [](etest::IActions &a) {
        a.expect_eq(IpAddrV4::localhost().ip, IpAddrV4(127, 0, 0, 1).ip);
    });

    s.add_test("IpAddrV4::any", [](etest::IActions &a) {
        a.expect_eq(IpAddrV4::any().ip, IpAddrV4(0, 0, 0, 0).ip);
    });

    s.add_test("IpAddrV4::ostream", [](etest::IActions &a) {
        using namespace std::literals;
        std::stringstream ss;
        ss << IpAddrV4::localhost();
        a.expect_eq(ss.str(), "127.0.0.1"s);
    });

    return s.run();
}
