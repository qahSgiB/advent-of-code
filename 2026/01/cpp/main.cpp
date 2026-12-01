#include <algorithm>
#include <array>
#include <charconv>
#include <compare>
#include <fstream>
#include <print>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>



using namespace std::literals;



int main() {
    std::ifstream input_file("inp.txt");
    std::ostringstream input_ss;
    input_ss << input_file.rdbuf();
    std::string input = input_ss.str();

    std::array<size_t, 1000> counter;
    std::ranges::fill(counter, 0);

    std::ranges::for_each(input | std::views::split("\n"sv), [&counter](auto line) {
        std::string_view s(line);
        if (s.size() == 0) { return; }

        uint16_t n;
        std::from_chars_result fcr = std::from_chars(s.begin(), s.end(), n);
        if (fcr.ec != std::errc{} || fcr.ptr != s.end()) { throw std::logic_error("error 1"); }

        counter[n] += 1;
    });

    auto top3 = [&counter](std::strong_ordering cmp) {
        using EL = std::tuple<uint16_t, size_t>;
        auto max_by_second = [cmp](EL top, EL el) { return (std::get<1>(el) <=> std::get<1>(top)) == cmp ? el : top; };

        auto [top, _3] = std::ranges::fold_left_first(counter | std::views::enumerate, max_by_second).value();
        
        auto [top2, _] = std::ranges::fold_left_first(
            counter
                | std::views::enumerate
                | std::views::filter([top](EL el) { return std::get<0>(el) != top; }),
            max_by_second
        ).value();

        auto [top3, _2] = std::ranges::fold_left_first(
            counter
                | std::views::enumerate
                | std::views::filter([top, top2](EL el) { return std::get<0>(el) != top && std::get<0>(el) != top2; }),
            max_by_second
        ).value();

        return static_cast<uint32_t>(top) * top2 * top3;
    };

    uint32_t max = top3(std::strong_ordering::greater);
    std::println("a {}", max);
    
    std::ranges::for_each(counter | std::views::filter([](size_t n) { return n == 0; }), [](size_t& n) { n = SIZE_MAX; });

    uint32_t min = top3(std::strong_ordering::less);
    std::println("b {}", min);

    return 0;
}