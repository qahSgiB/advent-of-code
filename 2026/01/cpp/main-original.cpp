#include <print>
#include <array>
#include <fstream>
#include <sstream>
#include <string>



int main() {
    std::ifstream input_file("inp.txt");
    std::ostringstream input_ss;
    input_ss << input_file.rdbuf();

    std::string input = input_ss.str();

    std::array<size_t, 1000> counter;

    for (uint16_t n = 0; n < 1000; n++) {
        counter[n] = 0;
    }

    for (size_t index = 0; index < input.size(); index += 4) {
        uint16_t c1 = static_cast<uint16_t>(input[index] - '0');
        uint16_t c2 = static_cast<uint16_t>(input[index + 1] - '0');
        uint16_t c3 = static_cast<uint16_t>(input[index + 2] - '0');

        uint16_t n = c1 * 100 + c2 * 10 + c3;

        counter[n] += 1;
    }

    uint16_t top = 0;
    size_t top_count = counter[0];

    for (uint16_t n = 0; n < 1000; n++) {
        size_t n_count = counter[n];

        if (n_count > top_count) {
            top = n;
            top_count = n_count;
        }
    }

    uint16_t top2 = 0;
    size_t top2_count = counter[0];

    if (top == 0) {
        top2 = 1;
        top2_count = counter[top2];
    }

    for (uint16_t n = 0; n < 1000; n++) {
        if (n == top) { continue; }

        size_t n_count = counter[n];

        if (n_count > top2_count) {
            top2 = n;
            top2_count = n_count;
        }
    }

    uint16_t top3 = 0;
    size_t top3_count = counter[0];

    if (top == 0 || top2 == 0) {
        top3 = 1;
        top3_count = counter[top3];

        if (top == 1 || top2 == 1) {
            top3 = 2;
            top3_count = counter[top3];
        }
    }

    for (uint16_t n = 0; n < 1000; n++) {
        if (n == top || n == top2) { continue; }

        size_t n_count = counter[n];

        if (n_count > top3_count) {
            top3 = n;
            top3_count = n_count;
        }
    }

    std::println("vysledok {}", top * top2 * top3);

    for (uint16_t n = 0; n < 1000; n++) {
        size_t& n_count = counter[n];
        if (n_count == 0) {
            n_count = UINT16_MAX;
        }
    }

    uint16_t bottom = 0;
    size_t bottom_count = counter[0];

    for (uint16_t n = 0; n < 1000; n++) {
        size_t n_count = counter[n];

        if (n_count < bottom_count) {
            bottom = n;
            bottom_count = n_count;
        }
    }

    uint16_t bottom2 = 0;
    size_t bottom2_count = counter[0];

    if (bottom == 0) {
        bottom2 = 1;
        bottom2_count = counter[bottom2];
    }

    for (uint16_t n = 0; n < 1000; n++) {
        if (n == bottom) { continue; }

        size_t n_count = counter[n];

        if (n_count < bottom2_count) {
            bottom2 = n;
            bottom2_count = n_count;
        }
    }

    uint16_t bottom3 = 0;
    size_t bottom3_count = counter[0];

    if (bottom == 0 || bottom2 == 0) {
        bottom3 = 1;
        bottom3_count = counter[bottom3];

        if (bottom == 1 || bottom2 == 1) {
            bottom3 = 2;
            bottom3_count = counter[bottom3];
        }
    }

    for (uint16_t n = 0; n < 1000; n++) {
        if (n == bottom || n == bottom2) { continue; }

        size_t n_count = counter[n];

        if (n_count < bottom3_count) {
            bottom3 = n;
            bottom3_count = n_count;
        }
    }

    std::println("vysledok {}", bottom * bottom2 * bottom3);

    return 0;
}