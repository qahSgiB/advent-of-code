#include <algorithm>
#include <charconv>
#include <fstream>
#include <functional>
#include <iterator>
#include <optional>
#include <print>
#include <ranges>
#include <tuple>
#include <unordered_set>
#include <vector>



enum class op_type { append, mul, div, replace, oct, bksp };

struct op {
    op_type type;
    size_t a;
    size_t b;
};



size_t load(const char* start, const char* end) {
    size_t n;
    std::from_chars_result fcr = std::from_chars(start, end, n);
    if (fcr.ec != std::errc{} || fcr.ptr != end) { throw std::logic_error("error 1"); }

    return n;
}

size_t apply(size_t n, op o) {
    switch (o.type) {
        case op_type::append: {
            return n * 10 + o.a;
        }
        case op_type::mul: {
            return n * o.a;
        }
        case op_type::div: {
            return n / o.a;
        }
        case op_type::bksp: {
            return n / 10;
        }
        case op_type::oct: {
            size_t shift = 1;
            size_t r = 0;

            while (n > 0) {
                r += (n % 8) * shift;
                n /= 8;
                shift *= 10;
            }

            return r;
        }
        case op_type::replace: {
            if (n == 0 && o.a == 0) {
                return o.b;
            }

            size_t shift = 1;
            size_t r = 0;

            while (n > 0) {
                size_t digit = n % 10;
                r += ((digit == o.a) ? o.b : digit) * shift;
                n /= 10;
                shift *= 10;
            }

            return r;
        }
    }

    return 0;
}



int main() {
    std::ifstream input_file("inp.txt");
    auto input_file_r = std::ranges::subrange(std::istreambuf_iterator<char>(input_file), std::istreambuf_iterator<char>());

    std::vector<op> ops;

    std::ranges::for_each(input_file_r | std::views::lazy_split(' '), [&ops](auto op_it) {
        std::string op_s(std::from_range, op_it | std::views::drop(1));
        if (op_s.back() == '\n') {
            op_s.pop_back();
        }

        op_s.pop_back();


        if (op_s == "bksp") {
            ops.emplace_back(op_type::bksp, 0, 0);
        } else if (op_s == "oct") {
            ops.emplace_back(op_type::oct, 0, 0);
        } else if (op_s[0] == '*') {
            ops.emplace_back(op_type::mul, load(op_s.data() + 1, op_s.data() + op_s.size()), 0);
        } else if (op_s[0] == '/') {
            ops.emplace_back(op_type::div, load(op_s.data() + 1, op_s.data() + op_s.size()), 0);
        } else {
            size_t n;
            char* end = op_s.data() + op_s.size();
            std::from_chars_result fcr = std::from_chars(op_s.data(), end, n);
            if (fcr.ec != std::errc{}) { throw std::logic_error("error 1"); }

            if (fcr.ptr == end) {
                ops.emplace_back(op_type::append, n, 0);
            } else {
                const char* cont = fcr.ptr;

                if (end - cont < 3 || cont[0] != '-' || cont[1] != '>') { throw std::logic_error("error 2"); }
                cont += 2;

                ops.emplace_back(op_type::replace, n, load(cont, op_s.data() + op_s.size()));
            }
        }
    });

    {
        std::unordered_set<size_t> nums{ 0 };
        std::unordered_set<size_t> next_nums{ 0 };
        std::unordered_set<size_t> new_nums;

        for (size_t _ : std::views::iota(0, 3)) {
            new_nums = std::views::cartesian_product(next_nums, ops)
                | std::views::transform([](auto no) { return apply(std::get<0>(no), std::get<1>(no)); })
                | std::views::cache_latest
                | std::views::filter([&nums](size_t n) { return !nums.contains(n); })
                | std::ranges::to<std::unordered_set<size_t>>();

            nums.insert_range(new_nums);
            next_nums = std::move(new_nums);
        }

        size_t count = std::ranges::fold_left_first(nums, std::plus{}).value();

        std::println("a {}", count);
    }

    {
        std::unordered_set<size_t> nums{ 0 };
        std::unordered_set<size_t> next_nums{ 0 };
        std::unordered_set<size_t> new_nums;

        while (next_nums.size() > 0) {
            new_nums = std::views::cartesian_product(next_nums, ops)
                | std::views::transform([](auto no) { return apply(std::get<0>(no), std::get<1>(no)); })
                | std::views::cache_latest
                | std::views::filter([&nums](size_t n) { return n < 10000 && !nums.contains(n); })
                | std::ranges::to<std::unordered_set<size_t>>();

            nums.insert_range(new_nums);
            next_nums = std::move(new_nums);
        }

        size_t count = std::ranges::fold_left_first(nums, std::plus{}).value();

        std::println("b {}", count);
    }

    return 0;
}