#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iterator>
#include <print>
#include <ranges>
#include <tuple>
#include <vector>



struct connect {
    size_t count;
    std::array<size_t, 4> ns;

    void add(size_t n) {
        if (neighbors(n)) { return; }

        ns[count] = n;
        count += 1;
    }

    bool neighbors(size_t n) {
        return std::ranges::any_of(ns | std::views::take(count), [n](size_t cn) { return cn == n; });
    }
};



std::tuple<size_t, const char*> load(const char* start, const char* end) {
    size_t n;
    std::from_chars_result fcr = std::from_chars(start, end, n);
    if (fcr.ec != std::errc{}) { throw std::logic_error("error 1"); }

    return std::tuple(n, fcr.ptr);
}



int main() {
    std::vector<connect> cs;

    connect c_empty {
        .count = 0uz,
        .ns = { 0uz, 0uz, 0uz, 0uz },
    };

    std::ifstream input_file("inp.txt");
    // std::ifstream input_file("test_inp.txt");
    auto input_file_r = std::ranges::subrange(std::istreambuf_iterator<char>(input_file), std::istreambuf_iterator<char>());

    std::ranges::for_each(input_file_r
        | std::views::lazy_split('\n')
        | std::views::transform([](auto line_r) { return std::string(std::from_range, line_r); })
        | std::views::cache_latest
        | std::views::filter([](auto line) { return !line.empty(); }), // TODO: this may unnecessarily copy the `line` string
        [&cs, &c_empty](std::string& line_r) {
            const char* start = line_r.data();
            const char* end = line_r.data() + line_r.size();
            
            size_t from_id;
            connect c = c_empty;

            std::tie(from_id, start) = load(start, end);
            start += 1;

            size_t i = 0;
            while (true) {
                size_t n;
                std::tie(n, start) = load(start, end);
                c.ns[i] = n - 1;
                if (start == end) { break; }

                start += 1;
                i += 1;
            }

            from_id -= 1;
            c.count = i + 1;

            if (cs.size() < from_id + 1) {
                cs.resize(from_id + 1, c_empty);
            }
            cs[from_id] = c;
        }
    );

    for (auto [from_id, c] : cs | std::views::enumerate) {
        for (size_t n : c.ns | std::views::take(c.count)) {
            cs[n].add(from_id);
        }
    }

    std::vector<connect> new_cs;
    std::vector<size_t> reid;
    size_t next_id = 0;

    for (auto [from_id, c] : cs | std::views::enumerate) {
        if (c.count > 0) {
            new_cs.push_back(c);
            reid.push_back(next_id);
            next_id += 1;
        } else {
            reid.push_back(SIZE_MAX);
        }
    }

    for (connect& c : new_cs) {
        for (size_t& n : c.ns | std::views::take(c.count)) {
            n = reid[n];
        }
    }

    cs = std::move(new_cs);

    size_t size2 = cs.size();
    size_t size = static_cast<size_t>(std::sqrt(size2));
    std::vector<size_t> grid(size2, SIZE_MAX);
    std::vector<size_t> used(size2, false);

    auto find_id = [&cs](auto cond) {
        return std::get<0>(*std::ranges::find_if(cs | std::views::enumerate, [&cond](auto idc) { return cond(std::get<0>(idc), std::get<1>(idc)); }));
    };

    auto find_and_set_id = [&find_id, &cs, &grid, &used](size_t i, auto cond) {
        size_t id = find_id(cond);
        grid[i] = id;
        used[id] = true;
    };

    auto find_and_set_id_nc = [&find_and_set_id, &used](size_t i, size_t count, size_t n) {
        find_and_set_id(i, [&used, count, n](size_t id, connect c) { return !used[id] && c.count == count && c.neighbors(n); });
    };

    auto fill_diagonal = [&find_and_set_id, &grid, &used, &find_id, size](size_t x, size_t y, size_t count) {
        for (size_t _ : std::views::iota(0uz, count)) {
            size_t tn_id = grid[(y - 1) * size + x];
            size_t ln_id = grid[y * size + x - 1];
            find_and_set_id(y * size + x, [&used, tn_id, ln_id](size_t id, connect c) { return !used[id] && c.neighbors(tn_id) && c.neighbors(ln_id); });

            x -= 1;
            y += 1;
        }
    };

    find_and_set_id(0, [](size_t _, connect c) { return c.count == 2; });

    for (size_t i : std::views::iota(1uz, size - 1)) {
        find_and_set_id_nc(i, 3, grid[i - 1]);
        find_and_set_id_nc(i * size, 3, grid[(i - 1) * size]);
        fill_diagonal(i - 1, 1, i - 1);
    }

    find_and_set_id_nc(size - 1, 2, grid[size - 2]);
    find_and_set_id_nc((size - 1) * size, 2, grid[(size - 2) * size]);
    fill_diagonal(size - 2, 1, size - 2);

    size_t middle_i = size / 2;
    size_t middle = grid[middle_i * size + middle_i];

    std::println("a {}", middle + 1);

    for (size_t i : std::views::iota(1uz, size - 1)) {
        find_and_set_id_nc(size * i + size - 1, 3, grid[size * i - 1]);
        find_and_set_id_nc(size * (size - 1) + i, 3, grid[size * (size - 1) + i - 1]);
        fill_diagonal(size - 2, i + 1, size - 2 - i);
    }

    find_and_set_id(size2 - 1, [&used](size_t id, connect _) { return !used[id]; });

    for (size_t y : std::views::iota(0uz, size)) {
        for (size_t x : std::views::iota(0uz, size)) {
            size_t n = grid[y * size + x];
            std::print("{:4} ", (n == SIZE_MAX) ? 0 : n + 1);
        }
        std::println("");
    }

    ssize_t target_x0 = 47;
    ssize_t target_y0 = 30;
    ssize_t target_x1 = 29;
    ssize_t target_y1 = 59;
    size_t target = 2025;
    // ssize_t target_x0 = 11;
    // ssize_t target_y0 = 20;
    // ssize_t target_x1 = 10;
    // ssize_t target_y1 = 22;
    // size_t target = 6;

    size_t index0 = std::ranges::find(grid, 0) - grid.begin();
    ssize_t x0 = static_cast<ssize_t>(index0 % size);
    ssize_t y0 = static_cast<ssize_t>(index0 / size);
    size_t index1 = std::ranges::find(grid, 1) - grid.begin();
    ssize_t x1 = static_cast<ssize_t>(index1 % size);
    ssize_t y1 = static_cast<ssize_t>(index1 / size);

    ssize_t target_dx = target_x1 - target_x0;
    ssize_t target_dy = target_y1 - target_y0;
    ssize_t dx = x1 - x0;
    ssize_t dy = y1 - y0;

    bool rotate = false;

    if (std::abs(target_dx) != std::abs(dx)) {
        rotate = true;
        ssize_t tt = target_dy;
        target_dy = target_dx;
        target_dx = -tt;
    }

    ssize_t flip_x = target_dx == dx ? 1 : -1;
    ssize_t flip_y = target_dy == dy ? 1 : -1;

    size_t index2026 = std::ranges::find(grid, reid[target]) - grid.begin();
    ssize_t x2026 = static_cast<ssize_t>(index2026 % size);
    ssize_t y2026 = static_cast<ssize_t>(index2026 / size);

    size_t dx2026 = x2026 - x0;
    size_t dy2026 = y2026 - y0;

    if (rotate) {
        size_t tt = dy2026;
        dy2026 = dx2026;
        dx2026 = -tt;
    }

    dx2026 *= flip_x;
    dy2026 *= flip_y;

    size_t target_x2026 = target_x0 + dx2026;
    size_t target_y2026 = target_y0 + dy2026;

    std::println("b {},{}", target_x2026, target_y2026);

    return 0;
}