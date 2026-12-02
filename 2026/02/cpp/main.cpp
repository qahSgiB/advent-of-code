#include <algorithm>
#include <fstream>
#include <functional>
#include <optional>
#include <print>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>



int main() {
    std::ifstream input_file("inp.txt");
    std::ostringstream input_ss;
    input_ss << input_file.rdbuf();
    std::string input = input_ss.str();

    if (input.ends_with('\n')) {
        input.pop_back();
    }

    std::string_view waypoints("roygbv");

    char q_min = *std::ranges::min_element(waypoints);
    char q_max = *std::ranges::max_element(waypoints);
    std::vector<size_t> q_to_num(q_max - q_min + 1, 0);

    for (auto [waypoint_num, waypoint] : std::views::enumerate(waypoints)) {
        q_to_num[waypoint - q_min] = waypoint_num;
    }

    size_t waypoint_count = waypoints.size();
    std::vector<size_t> q_next(waypoint_count * waypoint_count);

    for (size_t from_waypoint : std::views::iota(0uz, waypoint_count)) {
        q_next[from_waypoint * waypoint_count + from_waypoint] = 6;

        for (size_t to_waypoint : std::views::iota(from_waypoint + 1, waypoint_count)) {
            q_next[from_waypoint * waypoint_count + to_waypoint] = to_waypoint - from_waypoint;
        }

        for (size_t to_waypoint : std::views::iota(0uz, from_waypoint)) {
            q_next[from_waypoint * waypoint_count + to_waypoint] = waypoint_count - from_waypoint + to_waypoint;
        }
    }

    size_t position = 0;

    for (char next_waypoint_c : input) {
        size_t next_waypoint = q_to_num[next_waypoint_c - q_min];
        size_t current_waypoint = position % waypoint_count;

        size_t distance = q_next[current_waypoint * 6 + next_waypoint];

        position += distance;
    }

    std::println("a {}", position);

    std::vector<size_t> counter(waypoint_count, 0);

    for (char waypoint_c : input) {
        size_t waypoint = q_to_num[waypoint_c - q_min];
        counter[waypoint] += 1;
    }

    // assumes there is at least one 'r' in the input

    size_t distance = waypoint_count;

    size_t nonzero_distance = std::ranges::fold_left_first(counter | std::views::transform([](size_t count) { return (count > 1) ? count - 1 : 0; }), std::plus{}).value();
    distance += nonzero_distance * waypoint_count;

    distance += (waypoint_count - 1) * (waypoint_count - 1);

    size_t zero_count = std::ranges::count_if(counter | std::views::drop(1), [](size_t count) { return count == 0; });
    distance -= zero_count * waypoint_count;

    std::println("b {}", distance);

    return 0;
}