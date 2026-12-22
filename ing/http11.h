#ifndef ING_HTTP11_H_
#define ING_HTTP11_H_

#include <cassert>
#include <format>
#include <iterator>
#include <span>
#include <string>
#include <string_view>
#include <utility>

namespace ing::http11 {

using Header = std::pair<std::string_view, std::string_view>;
using Headers = std::span<Header const>;

class Request {
  public:
    static constexpr auto get(std::string_view target, Headers headers) -> std::string {
        return make_request("GET", target, headers);
    }

    static constexpr auto head(std::string_view target, Headers headers) -> std::string {
        return make_request("HEAD", target, headers);
    }

  private:
    static constexpr auto
    make_request(std::string_view method, std::string_view target, Headers headers) -> std::string {
        auto buf = std::format("{} {} HTTP/1.1\r\n", method, target);
        auto ins = std::back_inserter(buf);

        for (auto const &[name, value] : headers) {
            std::format_to(ins, "{}: {}\r\n", name, value);
        }

        buf.append("\r\n");
        return buf;
    }
};

} // namespace ing::http11

#endif
