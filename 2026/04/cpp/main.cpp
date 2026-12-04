#include <algorithm>
#include <fstream>
#include <iterator>
#include <print>
#include <ranges>
#include <tuple>
#include <vector>



template<typename R>
size_t find_code_min_inst(R code_r, std::vector<char>& try_inst) {
    size_t code_length = std::ranges::size(code_r);

    size_t min_length = code_length;

    for (size_t try_length : std::views::iota(1uz, code_length)) {
        try_inst.append_range(code_r | std::views::take(try_length));

        bool try_works = true;

        for (auto repeat_r : code_r | std::views::drop(try_length) | std::views::chunk(try_length)) {
            for (std::tuple<char&, char&> tc : std::views::zip(try_inst, repeat_r)) {
                auto [try_c, code_c] = tc;

                if (try_c == '?') {
                    try_c = code_c;
                } else if (code_c != '?' && code_c != try_c) {
                    try_works = false;
                    break;
                }
            };

            if (!try_works) {
                break;
            }
        };

        try_inst.clear();

        if (try_works) {
            min_length = try_length;
            break;
        }
    }

    return min_length;
}



int main() {
    std::ifstream input_file("inp.txt");
    auto input_file_r = std::ranges::subrange(std::istreambuf_iterator<char>(input_file), std::istreambuf_iterator<char>());

    std::vector<char> codes;
    std::vector<size_t> code_lengths;

    std::ranges::for_each(input_file_r | std::views::lazy_split('\n'), [&codes, &code_lengths](auto line) {
        size_t old_codes_length = codes.size();

        codes.append_range(line);

        size_t code_length = codes.size() - old_codes_length;

        if (code_length > 0) {
            code_lengths.push_back(code_length);
        }
    });

    std::vector<char> try_inst;

    size_t count = 0;
    auto start_it = codes.begin();

    for (size_t code_length : code_lengths) {
        count += find_code_min_inst(std::ranges::subrange(start_it, start_it + code_length), try_inst);
        start_it += code_length;
    }

    std::println("a {}", count);

    size_t count_b = find_code_min_inst(codes, try_inst);

    std::println("b {}", count_b);

    return 0;
}
