#include <algorithm>
#include <charconv>
#include <fstream>
#include <iterator>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>



class union_find {
    // (parent, rank)
    std::vector<std::pair<size_t, size_t>> tree;

public:
    union_find(size_t count) : tree(std::from_range, std::views::iota(0uz, count) | std::views::transform([](size_t i) { return std::pair(i, 0); })) {}

    size_t find(size_t n) {
        if (tree[n].first == n) {
            return n;
        }

        size_t root = n;
        while (true) {
            size_t parent = tree[root].first;
            if (root == parent) { break; }
            root = parent;
        }

        size_t i = n;
        while (i != root) {
            size_t& parent = tree[root].first;
            i = parent;
            parent = root;
        }

        return root;
    }

    size_t join(size_t a, size_t b) {
        size_t a_root = find(a);
        size_t b_root = find(b);

        if (a_root == b_root) {
            return a_root;
        }

        auto& [ar_parent, ar_rank] = tree[a_root];
        auto& [br_parent, br_rank] = tree[b_root];

        if (ar_rank < br_rank) {
            ar_parent = b_root;
            return b_root;
        } else if (ar_rank == br_rank) {
            ar_parent = b_root;
            br_rank += 1;
            return b_root;
        } else {
            br_parent = a_root;
            return a_root;
        }
    }
};


enum class inst_type_t { at, from, between };

template<typename T>
struct inst_at_t {
    T id;
    int32_t x;
    int32_t y;
};

template<typename T>
struct inst_from_t {
    T id;
    int32_t dx;
    int32_t dy;
    T from;
};

template<typename T>
struct inst_between_t {
    T id;
    T a;
    T b;

    bool contains(T o) {
        return id == o || a == o || b == o;
    }
};

template<typename T>
struct inst_t {
    using VT = std::variant<inst_at_t<T>, inst_from_t<T>, inst_between_t<T>>;
    VT data;

    inst_type_t type() const {
        size_t index = data.index();
        if (index == 0) { return inst_type_t::at; }
        else if (index == 1) { return inst_type_t::from; }
        else { return inst_type_t::between; }
    }

    inst_at_t<T>& get_at() { return std::get<0>(data); }
    inst_from_t<T>& get_from() { return std::get<1>(data); }
    inst_between_t<T>& get_between() { return std::get<2>(data); }

    const inst_at_t<T>& get_at() const { return std::get<0>(data); }
    const inst_from_t<T>& get_from() const { return std::get<1>(data); }
    const inst_between_t<T>& get_between() const { return std::get<2>(data); }

    static inst_t<T> make_at(T id, int32_t x, int32_t y) {
        return inst_t { .data = VT(std::in_place_index<0>, std::move(id), x, y), };
    }

    static inst_t<T> make_from(T id, int32_t dx, int32_t dy, T from) {
        return inst_t { .data = VT(std::in_place_index<1>, std::move(id), dx, dy, std::move(from)), };
    }

    static inst_t<T> make_between(T id, T a, T b) {
        return inst_t { .data = VT(std::in_place_index<2>, std::move(id), std::move(a), std::move(b)), };
    }
};

using inst_s_t = inst_t<std::string>;
using inst_n_t = inst_t<size_t>;


struct pos_t { int32_t x; int32_t y; };

bool operator==(pos_t a, pos_t b) {
    return a.x == b.x && a.y == b.y;
}



std::tuple<int32_t, const char*> load(const char* start, const char* end) {
    if (*start == '+') {
        start += 1;
    }

    int32_t n;
    std::from_chars_result fcr = std::from_chars(start, end, n);
    if (fcr.ec != std::errc{}) { throw std::logic_error("error 1"); }

    return std::tuple(n, fcr.ptr);
}



int main() {
    std::ifstream input_file("inp.txt");
    // std::ifstream input_file("test_inp.txt");
    auto input_file_r = std::ranges::subrange(std::istreambuf_iterator<char>(input_file), std::istreambuf_iterator<char>());

    std::vector<inst_s_t> insts_s = input_file_r
        | std::views::lazy_split('\n')
        | std::views::transform([](auto line_r) { return std::string(std::from_range, line_r); })
        | std::views::cache_latest
        | std::views::filter([](std::string& line) { return !line.empty(); })
        | std::views::transform([&insts_s](std::string& line) {
            auto start = line.begin();
            auto cont = std::ranges::find(line, ' ');

            std::string name(start, cont);

            cont += 4;

            const char* cont_p = &(*cont);
            char* end_p = &(*line.end());

            char cont_c = *cont;
            if (cont_c == 'a') {
                cont_p += 3;

                int32_t x;
                std::tie(x, cont_p) = load(cont_p, end_p);
                cont_p += 1;
                int32_t y = std::get<0>(load(cont_p, end_p));

                return inst_s_t::make_at(std::move(name), x, y);
            } else if (cont_c == 'b') {
                cont += 8;
                auto cont2 = std::ranges::find(cont, line.end(), ' ');
                std::string a(cont, cont2);
                cont2 += 5;
                std::string b(cont2, line.end());

                return inst_s_t::make_between(std::move(name), std::move(a), std::move(b));
            } else {
                int32_t x;
                std::tie(x, cont_p) = load(cont_p, end_p);
                cont_p += 1;
                int32_t y;
                std::tie(y, cont_p) = load(cont_p, end_p);
                cont_p += 6;
                std::string from(cont_p, end_p - cont_p);
                return inst_s_t::make_from(std::move(name), x, y, std::move(from));
            }
        })
        | std::ranges::to<std::vector<inst_s_t>>();

    /// # First reindexing ("reid")
    /// Converting string names from the input to numerical IDs.
    /// IDs are assigned sequentially.

    /// ## Construct reid map `reid`

    std::unordered_map<std::string_view, size_t> reid;
    size_t next_id = 0;
    
    auto reid_add = [&reid, &next_id](std::string_view name) {
        bool inserted = std::get<1>(reid.emplace(name, next_id));
        if (inserted) {
            next_id += 1;
        }
    };

    for (const inst_s_t& inst : insts_s) {
        inst_type_t t = inst.type();
        if (t == inst_type_t::at) {
            const auto& at = inst.get_at();
            reid_add(at.id);
        } else if (t == inst_type_t::from) {
            const auto& from = inst.get_from();
            reid_add(from.id);
            reid_add(from.from);
        } else if (t == inst_type_t::between) {
            const auto& between = inst.get_between();
            reid_add(between.id);
            reid_add(between.a);
            reid_add(between.b);
        }
    }

    size_t count_big = next_id;

    /// ## Apply the reid map `reid`

    /// Instructions are split into two containers, one for `from` and `between` instructions and separate one for `at` instructions.
    /// `at` instructions are used only once at the beginning and then they are no longer useful.
    std::vector<inst_n_t> insts;
    std::vector<inst_at_t<size_t>> insts_at;

    for (const auto& inst_s : insts_s) {
        inst_type_t t = inst_s.type();
        if (t == inst_type_t::at) {
            const inst_at_t at = inst_s.get_at();
            insts_at.push_back({
                .id = reid[at.id],
                .x = at.x,
                .y = at.y,
            });
        } else if (t == inst_type_t::from) {
            const inst_from_t<std::string>& from = inst_s.get_from();
            insts.push_back(inst_n_t::make_from(reid[from.id], from.dx, from.dy, reid[from.from]));
        } else {
            const inst_between_t<std::string>& between = inst_s.get_between();
            insts.push_back(inst_n_t::make_between(reid[between.id], reid[between.a], reid[between.b]));
        }
    }

    /// # Second reindexing
    /// If we have two between instructions of form "a - m - b" and "a - n - b", we know that the points m and n have to lie on exactly same spot.
    /// This reindexing finds these points and join them into one point (so after this reindexing there will be less points then before).
    /// To do this we create disjoint sets of points, where one set contains points which have to lie on a same spot.
    /// These disjoint sets are created using `union_find` structure.

    union_find reid2(count_big);

    for (auto [inst_1, inst_2] : std::views::cartesian_product(insts, insts)) {
        inst_type_t type_1 = inst_1.type();
        inst_type_t type_2 = inst_2.type();

        if (type_1 != inst_type_t::between || type_2 != inst_type_t::between) {
            continue;
        }

        inst_between_t between_1 = inst_1.get_between();
        inst_between_t between_2 = inst_2.get_between();

        if (between_1.a == between_2.a && between_1.b == between_2.b && between_1.id != between_2.id) {
            reid2.join(between_1.id, between_2.id);
        } else if (between_1.b == between_2.a && between_1.a == between_2.b && between_1.id != between_2.id) {
            reid2.join(between_1.id, between_2.id);
        } else if (between_1.a == between_2.a && between_1.id == between_2.id && between_1.b != between_2.b) {
            reid2.join(between_1.b, between_2.b);
        } else if (between_1.a == between_2.b && between_1.id == between_2.id && between_1.b != between_2.a) {
            reid2.join(between_1.b, between_2.a);
        } else if (between_1.b == between_2.b && between_1.id == between_2.id && between_1.a != between_2.a) {
            reid2.join(between_1.a, between_2.a);
        } else if (between_1.b == between_2.a && between_1.id == between_2.id && between_1.a != between_2.b) {
            reid2.join(between_1.a, between_2.b);
        }
    }

    /// # Third reindexing
    /// After second reindexing we have disjoint sets of same points and each set has a representant.
    /// We could just apply the second reindexing but then the new ids would be sequential becaouse the representant are not sequential.
    /// Now we reindex the representants, so they are sequential.

    /// ## Construct reid map `reid3`

    std::vector<size_t> reid3(count_big, SIZE_MAX);
    size_t next_id3 = 0;

    for (size_t id : std::views::iota(0uz, count_big)) {
        size_t id2 = reid2.find(id);
        size_t& id3 = reid3[id2];

        if (id3 == SIZE_MAX) {
            id3 = next_id3;
            next_id3 += 1;
        }

        reid3[id] = id3;
    }

    size_t count = next_id3;

    /// ## Apply the reid map `reid3`

    for (inst_n_t& inst : insts) {
        if (inst.type() == inst_type_t::from) {
            inst_from_t<size_t>& from = inst.get_from();
            from.id = reid3[from.id];
            from.from = reid3[from.from];
        } else {
            inst_between_t<size_t>& between = inst.get_between();
            between.id = reid3[between.id];
            between.a = reid3[between.a];
            between.b = reid3[between.b];
        }
    }

    /// # Now we apply the one needed special rule
    ///
    /// Suppose we have following four instructions:
    ///  - between `q - a - r`
    ///  - from `q -> k` with offset vector `qk`
    ///  - from `r -> l` with offset vector `rl`
    ///  - between `k - m - l`
    /// and we know only the position of point a.
    /// By just applying the instructions by one it is not possible to compute the position of point m.
    /// But the positions of the point m can still be computed in following way:
    /// Let's call the unknown offset vector between points a and q `aq`.
    /// q = a + aq
    /// k = q + qk = a + aq + qk
    /// r = a - aq
    /// l = r + rl = a - aq + rl
    /// m = (k + l) / 2 = (a + aq + qk + a - aq + rl) / 2 = a + (qk + rl) / 2
    /// m = a + (qk + rl) / 2
    /// We can see that the position of m could be determined only by values a, qk and rl, which are all known values.
    /// Note that it is still not possible to compute positions of points q, r, k, l, but as we saw we can compute the position of point m without them.
    ///
    /// There are other rules which compute positions of points which otherwise couldn't be computed by individual application of the instructions.
    /// But this is one alone is enough for the solution.
    ///
    /// I initially tried some rules which I randomly thought of but none od them worked.
    /// Then I started manually exploring the input (by constructing a backward dependency graph from X).
    /// Which led me to this rule.
    ///
    /// This rule is not needed for solution of the first part.
    /// The first part can be solved just by individually applying the instructions.
    ///
    /// To utilize this special rule we find all combinations of four instructions which satisfy our instructions structure as described above.
    /// Based on then we create a new `from` rule `a -> m` with offset vector accorind to the above calculation.
    ///
    /// To efficiently find all suitable combinations of four instructions, we create a map mapping a point to instructions relevant to it.
    /// By relevant instructions we mean all instructions which use the point in their specification.
    /// Without this map we would need to iterate over all possible combinations of four rules which would have complexity O(|instructions|^4).

    /// ## Create the relevent instructions mapping

    std::vector<std::pair<std::vector<inst_from_t<size_t>>, std::vector<inst_between_t<size_t>>>> insts_map(count);

    for (inst_n_t inst : insts) {
        if (inst.type() == inst_type_t::from) {
            inst_from_t<size_t> from = inst.get_from();
            insts_map[from.id].first.push_back(from);
            insts_map[from.from].first.push_back(from);
        } else {
            inst_between_t<size_t> between = inst.get_between();
            insts_map[between.id].second.push_back(between);
            insts_map[between.a].second.push_back(between);
            insts_map[between.b].second.push_back(between);
        }
    }

    /// ## Create the new rules

    std::vector<inst_n_t> insts_square;

    for (size_t id : std::views::iota(0uz, count)) {
        for (inst_between_t<size_t> between1 : insts_map[id].second) {
            for (auto [from1, from2] : std::views::cartesian_product(insts_map[between1.a].first, insts_map[between1.b].first)) {
                bool forward1 = (between1.a == from1.id);
                bool forward2 = (between1.b == from2.id);
                size_t c1 = forward1 ? from1.from : from1.id;
                size_t d1 = forward2 ? from2.from : from2.id;

                for (inst_between_t<size_t> between2 : insts_map[c1].second) {
                    if ((c1 == between2.a && d1 == between2.b) || (c1 == between2.b && d1 == between2.a)) {
                        int32_t dx1 = forward1 ? -from1.dx : from1.dx;
                        int32_t dx2 = forward2 ? -from2.dx : from2.dx;
                        int32_t dx = (dx1 + dx2) / 2;

                        int32_t dy1 = forward1 ? -from1.dy : from1.dy;
                        int32_t dy2 = forward2 ? -from2.dy : from2.dy;
                        int32_t dy = (dy1 + dy2) / 2;

                        insts_square.push_back(inst_n_t::make_from(between2.id, dx, dy, id));
                    }
                }
            }
        }
    }

    insts.append_range(std::move(insts_square));

    /// # Apply all `at` rules

    pos_t pos_empty { .x = INT32_MAX, .y = INT32_MAX };
    std::vector<pos_t> poss(count, pos_empty);

    for (inst_at_t<size_t> at : insts_at) {
        poss[reid3[at.id]] = {
            .x = at.x,
            .y = at.y,
        };
    }

    /// # Apply all of the instructions in loop while something is still changing

    bool did_something = true;

    while (did_something) {
        did_something = false;

        for (inst_n_t inst : insts) {
            if (inst.type() == inst_type_t::from) {
                inst_from_t<size_t> from = inst.get_from();
                pos_t& pos = poss[from.id];
                pos_t& o_pos = poss[from.from];

                if (pos == pos_empty && o_pos != pos_empty) {
                    pos.x = o_pos.x + from.dx;
                    pos.y = o_pos.y + from.dy;
                    did_something = true;
                } else if (pos != pos_empty && o_pos == pos_empty) {
                    o_pos.x = pos.x - from.dx;
                    o_pos.y = pos.y - from.dy;
                    did_something = true;
                }
            } else {
                inst_between_t<size_t> between = inst.get_between();
                pos_t& pos = poss[between.id];
                pos_t& a_pos = poss[between.a];
                pos_t& b_pos = poss[between.b];

                if (pos == pos_empty && a_pos != pos_empty && b_pos != pos_empty) {
                    pos.x = (a_pos.x + b_pos.x) / 2;
                    pos.y = (a_pos.y + b_pos.y) / 2;
                    did_something = true;
                } else if (pos != pos_empty && a_pos == pos_empty && b_pos != pos_empty) {
                    a_pos.x = 2 * pos.x - b_pos.x;
                    a_pos.y = 2 * pos.y - b_pos.y;
                    did_something = true;
                } else if (pos != pos_empty && a_pos != pos_empty && b_pos == pos_empty) {
                    b_pos.x = 2 * pos.x - a_pos.x;
                    b_pos.y = 2 * pos.y - a_pos.y;
                    did_something = true;
                }
            }
        }
    }

    /// # Output

    pos_t shovel_pos = poss[reid3[reid["SHOVEL"]]];
        
    std::println("a {},{}", shovel_pos.x, shovel_pos.y);

    pos_t x_pos = poss[reid3[reid["X"]]];
        
    std::println("b {},{}", x_pos.x, x_pos.y);

    return 0;
}