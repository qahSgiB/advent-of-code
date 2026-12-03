#include <algorithm>
#include <fstream>
#include <iterator>
#include <print>
#include <ranges>
#include <string>
#include <sstream>
#include <tuple>
#include <vector>



int main() {
    std::ifstream input_file("inp.txt");
    auto input_file_r = std::ranges::subrange(std::istreambuf_iterator<char>(input_file), std::istreambuf_iterator<char>());

    size_t size = 0;
    std::vector<bool> forest;

    for (auto [i, b] : input_file_r | std::views::enumerate) {
        if (b == '\n') {
            if (size == 0) {
                size = i;
            }
        } else {
            forest.push_back(b == '#');
        }
    }

    size_t count = 0;

    for (size_t y : std::views::iota(0uz, size)) {
        for (size_t x : std::views::iota(0uz, size)) {
            if (!forest[y * size + x]) {
                continue;
            }

            size_t max_d = std::min(size - y, size - x);

            for (size_t d : std::views::iota(1uz, max_d)) {
                bool right = forest[y * size + x + d];
                bool bottom = forest[(y + d) * size + x];
                bool right_bottom = forest[(y + d) * size + x + d];

                if (right && bottom && right_bottom) {
                    count += 1;
                }
            }
        }
    }

    std::println("a {}", count);

    std::vector<std::tuple<size_t, size_t>> trees; 

    for (size_t y : std::views::iota(0uz, size)) {
        for (size_t x : std::views::iota(0uz, size)) {
            if (forest[y * size + x]) {
                trees.emplace_back(x, y);
            }
        }
    }

    size_t count_b = 0;
    ssize_t ssize = static_cast<ssize_t>(size);

    for (auto [tree1, p1] : trees | std::views::enumerate) {
        auto [ux1, uy1] = p1;
        ssize_t x1 = static_cast<ssize_t>(ux1);
        ssize_t y1 = static_cast<ssize_t>(uy1);

        for (auto [ux2, uy2] : trees | std::views::drop(tree1 + 1)) {
            ssize_t x2 = static_cast<ssize_t>(ux2);
            ssize_t y2 = static_cast<ssize_t>(uy2);

            ssize_t dx = x2 - x1;
            ssize_t dy = y2 - y1;
            
            ssize_t r1_x = x1 + dy;
            ssize_t r1_y = y1 - dx;
            ssize_t r2_x = x2 + dy;
            ssize_t r2_y = y2 - dx;

            if (r1_x >= 0 && r1_x < ssize && r1_y >= 0 && r1_y < ssize && r2_x >= 0 && r2_x < ssize && r2_y >= 0 && r2_y < ssize) {
                if (forest[r1_y * size + r1_x] && forest[r2_y * size + r2_x]) {
                    count_b += 1;
                }
            }

            ssize_t l1_x = x1 - dy;
            ssize_t l1_y = y1 + dx;
            ssize_t l2_x = x2 - dy;
            ssize_t l2_y = y2 + dx;

            if (l1_x >= 0 && l1_x < ssize && l1_y >= 0 && l1_y < ssize && l2_x >= 0 && l2_x < ssize && l2_y >= 0 && l2_y < ssize) {
                if (forest[l1_y * size + l1_x] && forest[l2_y * size + l2_x]) {
                    count_b += 1;
                }
            }
        }
    }

    std::println("b {}", count_b / 4);

    return 0;
}