#include "ing/socket.h"

#include <etest/etest2.h>

using namespace ing;

int main() {
    etest::Suite s{};

    s.add_test("Socket::Socket(&&)", [](etest::IActions &a) {
        Socket s1{Domain::ipv4, Type::udp};
        Socket s2{std::move(s1)};
        a.expect_eq(s1.close(), -1); // NOLINT(bugprone-use-after-move)
        a.expect_eq(s2.close(), 0);
    });

    s.add_test("Socket::operator=(Socket &&)", [](etest::IActions &a) {
        Socket s1{Domain::ipv4, Type::udp};
        Socket s2 = std::move(s1);
        a.expect_eq(s1.close(), -1); // NOLINT(bugprone-use-after-move)
        a.expect_eq(s2.close(), 0);
    });

    s.add_test("resolve", [](etest::IActions &a) {
        const auto ips = resolve("localhost");
        a.require(!ips.empty());
        if (std::holds_alternative<IpAddrV4>(ips.at(0))) {
            a.expect_eq(std::get<IpAddrV4>(ips.at(0)).ip, IpAddrV4::localhost().ip);
        } else {
            a.expect_eq(std::get<IpAddrV6>(ips.at(0)).ip, IpAddrV6::localhost().ip);
        }
    });

    return s.run();
}
