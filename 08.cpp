#include "template.h"

using namespace std;

#define ASSERT_EQ(a, b)                                                        \
  do {                                                                         \
    auto _a = (a);                                                             \
    auto _b = (b);                                                             \
    if (_a != _b) {                                                            \
      std::cout << _a << " != " << _b << std::endl;                            \
      assert(0);                                                               \
    }                                                                          \
  } while (0)

inline void print_u128_dec(std::ostream &os, __uint128_t v) {
  if (v == 0) {
    os << '0';
    return;
  }
  char buf[40];
  int i = 40;
  while (v > 0) {
    buf[--i] = '0' + static_cast<char>(v % 10);
    v /= 10;
  }
  os.write(buf + i, 40 - i);
}

#define myprint(arg)                                                           \
  do {                                                                         \
    [](const auto &value) {                                                    \
      std::cout << #arg << " = ";                                              \
      if constexpr (std::is_same_v<std::decay_t<decltype(value)>,              \
                                   __uint128_t>) {                             \
        print_u128_dec(std::cout, value);                                      \
      } else {                                                                 \
        std::cout << value;                                                    \
      }                                                                        \
      std::cout << std::endl;                                                  \
    }(arg);                                                                    \
  } while (0)

using ll = int64_t;

struct Point {
  ll x, y;
  auto operator<=>(const Point &) const = default;
  Point operator+(Point o) const { return {x + o.x, y + o.y}; }
};

namespace std {
template <> struct hash<Point> {
  size_t operator()(Point p) const noexcept {
    return hash<ll>{}(p.x) ^ (hash<ll>{}(p.y) << 1);
  }
};
} // namespace std

constexpr std::array<Point, 4> DIRS4{{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}};

namespace {

    struct Input {
      std::string Seed = "tgvndjps";
      ll Password_start = 1404;
      ll Password_length = 16;
    };

    Input example = {"abcde", 60, 8};

    // very naive approach to generate the password
    // used for part 1 and debugging of part 2
    // total length = 2 * step - 1 at each step or something
    std::string get_passwort_naive(Input input,
                                   std::string *debug_output = nullptr) {
      std::string password = input.Seed;
      ll step = 1;
      while(password.size() < input.Password_start -1 + input.Password_length) {
        std::string step_part;
        for (ll idx = 0; idx < step; ++idx) {
          step_part += password.at(step - 1 + idx);
        }
        std::reverse(step_part.begin(), step_part.end());
        // std::cout << step_part << std::endl;
        password += step_part;

        // here I printed the growth of the password at each step
        // in order to verify the index-to-step and index-to-previous-index
        // logic see assert_password_backtracking()

        step++;
      }
      if (debug_output) {
        *debug_output = password;
      }
      return password.substr(input.Password_start -1, input.Password_length);
    }

    // optimized version of get_passwort_naive
    // still allocates memory for every step but trims unused parts of the
    // string didn't work obviously since you need 14142136 steps with binomial
    // growth
    std::string get_passwort(Input input) {
      std::string password = input.Seed;
      ll step = 1;
      ll virtual_length = password.size();
      ll virtual_last_erased_index = 0;
      ll virtual_extraction_start_idx = input.Password_start - 1;
      ll virtual_required_length = virtual_extraction_start_idx + input.Password_length + 1;

      while(virtual_length <= virtual_required_length) {
        ll virtual_start_index = step - 1;
        ll virtual_end_index = virtual_start_index + step - 1;

        // did we reach the virtual index [input.Password_start -1]? we cannot
        // trim virtual string anymore otherwise we can trim everything before
        // virtual_start_index otherwise remove everything before
        // virtual_start_index (1 element)

        ll virtual_first_useful_index = std::min(virtual_extraction_start_idx, virtual_start_index);
          for (; virtual_last_erased_index< virtual_first_useful_index; virtual_last_erased_index++) {
            password.erase(password.begin());
          }

          for (ll virtual_index = virtual_end_index;
               virtual_index >= virtual_start_index; --virtual_index) {
            ll actual_index = virtual_index - virtual_last_erased_index;
            password.push_back(password.at(actual_index));
            // std::cout << password.at(actual_index);
          }

        // std::cout << step_part << std::endl;
          virtual_length += step;
          step++;
      }

      return password.substr(virtual_extraction_start_idx - virtual_last_erased_index, input.Password_length);
    }

    struct LoopMemory {
      std::string _last_element;
      ll _potential_loop_start = -1;
      ll _offset = -1;
      ll _loops = 0;
    };

    struct LoopHandler {
      std::unique_ptr<LoopMemory[]> _memory;
      ll _global_offset = -1;

      std::optional<std::tuple<std::string, ll>>
      add(const std::string_view &elem, ll position) {

        if (!_memory) {
          _memory.reset(new LoopMemory[elem.size()]);
          _global_offset = position;
        }

        ll memory_index = (position - _global_offset) % elem.size();
        auto &mem = _memory[memory_index];

        // first call
        if (mem._last_element.empty()) {
          mem._last_element = std::string(elem);
          mem._potential_loop_start = position;
          return std::nullopt;
        }

        if (mem._last_element == elem) {
          mem._loops++;
          if (mem._loops == 5) {
            return std::make_tuple(mem._last_element,
                                   mem._potential_loop_start);
          }
          return std::nullopt;
        }

        mem._last_element = std::string(elem);
        mem._potential_loop_start = position;
        mem._loops = 0;
        return std::nullopt;
      }
    };

    // unsuccessful attempt at loop detection for part 2
    // pathetic attempt to avoid math
    auto part2_loop_detection(Input input) {
      std::string lorem = "Duis aute irure dolor in reprehenderit in voluptate "
                          "velit esse cillum dolore eu fugiat nulla pariatur.";

      auto get_test_result = [&](ll start, ll length) {
        std::string result = "bldod238s600961-3";
        while (result.size() < start + length) {
          result += lorem;
        }
        return result.substr(start, length);
      };

      constexpr ll MAX_LENGTH = 2000;
      std::array<LoopHandler, MAX_LENGTH> loop_analyzers;

      for (ll password_start = 1; password_start <= 100000000000060;
           password_start++) {
        Input temp_input = input;
        temp_input.Password_start = password_start;
        temp_input.Password_length = MAX_LENGTH;
        std::string result = get_passwort(temp_input);

        for (ll len = 3; len < MAX_LENGTH; len++) {
          auto &handler = loop_analyzers[len - 1];

          // std::string result = get_test_result(password_start, analyzed_len);
          if (auto loop = handler.add(std::string_view(result).substr(0, len),
                                      password_start)) {
            auto [loop_result, loop_tag] = *loop;
            std::cout << "Loop detected: " << loop_result << " with tag "
                      << loop_tag << std::endl;
            return 0;
          }
        }
      }
      return 0;
    }

    // here we go: I remembered the triage number and binominal coefficient
    // for every length we can calculate the required number of steps to reach
    // that length from now on it got (almost) easy not sure if __uint128_t is
    // really necessary here

    // we need 100000000000060 pos + 8 char
    // every step adds <step> characters to the password
    // we need to simulate the password growth until we reach the required
    // position and length given the formula sum = 1 + 2 + 3 + ... + step = step
    // * (step + 1) / 2 8 (start seed) + steps  >= 100000000000060 + 8
    // 100000000000060 >= steps (step + 1) / 2
    // steps^2 + step - 2 * 100000000000060 <= 0
    // ax^2 + bx + c = 0
    // a = 1, b = 1, c = -2 * 100000000000060
    // x = (-b +|- sqrt(b^2 - 4ac)) / 2a
    // solve the quadratic equation: step = (-1 + sqrt(1 + 8 * 100000000000060))
    // / 2

    __uint128_t total_len_at_calculation_step(Input input, __uint128_t step) {
      __uint128_t len_at_step =
          (__uint128_t)step * (step + 1) / 2 + input.Seed.size();
      return len_at_step;
    }

    ll get_calculation_step(Input input, ll c_string_idx) {

      // no calculation required
      if (c_string_idx < input.Seed.size()) {
        return 0;
      }

      ll required_string_len = c_string_idx + 1;
      ll required_generated_part = required_string_len - input.Seed.size();
      assert(required_generated_part >= 0);
      ll amount_of_steps = (-1 + (sqrt(1 + 8 * required_generated_part))) / 2;

      // not very elegant iterative approach to workaround the floating rounding
      bool previos_is_smaller = false;
      for (ll step = std::max<ll>(0, amount_of_steps - 1);
           step < amount_of_steps + 2; step++) {

        __uint128_t len_at_step = total_len_at_calculation_step(input, step);
        if (c_string_idx >= (__uint128_t)len_at_step) {
          previos_is_smaller = true;
          continue;
        }

        assert(previos_is_smaller);
        return step;
      }
      assert(false);
      return -1;
    }

    ll get_char_dependency_idx(Input input, __uint128_t c_string_idx) {

      // we know that every step X gets its characters starting from index X (X
      // - 1 in null-terminated addressing) we need to know the offset inside of
      // the portion generated by step X

      __uint128_t calculation_step_with_idx =
          get_calculation_step(input, c_string_idx);
      assert(calculation_step_with_idx > 0);

      // we have to access the original seed, this is only possible by step 1
      if (calculation_step_with_idx - 1 == 0) {
        return 0;
      }

      auto generated_portion_at_this_step = calculation_step_with_idx;
      auto total_len_before_this_step =
          total_len_at_calculation_step(input, calculation_step_with_idx) -
          generated_portion_at_this_step;
      auto offset = c_string_idx - total_len_before_this_step;

      // we know that the portion was reversed
      // the last index of current portion is the first index of the previous
      // portion if current offset == x, the offset in the previous portion is
      // (generated_portion_at_this_step - 1 - x)

      ll inverted_offset = generated_portion_at_this_step - 1 - offset;
      ll first_index_to_copy_from = calculation_step_with_idx - 1;

      return first_index_to_copy_from + inverted_offset;
    }

    // take the fully generated string and compare every step of backtracking
    // for every symbol in the final passwort the backtracked character must be
    // the same
    std::string assert_password_backtracking(Input input) {
      std::string password;
      std::string fully_generated_string;
      std::string expected_result =
          get_passwort_naive(input, &fully_generated_string);
      std::string tracked_result;
      for (ll i = 0; i < input.Password_length; i++) {

        ll idx_in_passwort = input.Password_start - 1 + i;
        ll idx = idx_in_passwort;
        while (idx >= input.Seed.size()) {
          idx = get_char_dependency_idx(input, idx);
          ASSERT_EQ(fully_generated_string[idx_in_passwort],
                    fully_generated_string.at(idx));
        }
        tracked_result.push_back(fully_generated_string.at(idx));
      }
      return tracked_result;
    }

    // part 2: solution
    std::string get_password_backtracking(Input input) {
      std::string password;
      for (ll i = 0; i < input.Password_length; i++) {
        ll idx = input.Password_start - 1 + i;
        while (idx >= input.Seed.size()) {
          idx = get_char_dependency_idx(input, idx);
        }
        password.push_back(input.Seed.at(idx));
      }
      return password;
    }
}

int main() {
    ll result0 = 0;
    ll result1 = 0;
    Input input1;

    std::string password_example = get_passwort_naive(example);
    std::cout << "password_example = " << password_example << std::endl;
    ASSERT_EQ(password_example, "dceacbed");
    ASSERT_EQ(get_passwort(example), "dceacbed");
    ASSERT_EQ(assert_password_backtracking(example), "dceacbed");
    ASSERT_EQ(get_password_backtracking(example), "dceacbed");

    std::string password_input1 = get_passwort_naive(input1);
    std::cout << "password_input1 = " << password_input1 << std::endl;
    ASSERT_EQ(password_input1, "gvdnvpjdntspjdgd");
    ASSERT_EQ(get_passwort(input1), "gvdnvpjdntspjdgd");
    ASSERT_EQ(assert_password_backtracking(input1), "gvdnvpjdntspjdgd");
    ASSERT_EQ(get_password_backtracking(input1), "gvdnvpjdntspjdgd");

    ASSERT_EQ(get_calculation_step(input1, 8), 1);
    ASSERT_EQ(get_calculation_step(input1, 28), 6);
    ASSERT_EQ(get_calculation_step(input1, 59), 10);
    ASSERT_EQ(get_calculation_step(input1, 59 + 5), 11);
    ASSERT_EQ(get_calculation_step(input1, 100000000000060 - 1), 14142136);
    ASSERT_EQ(get_calculation_step(input1, 100000000000060 - 1 + 8), 14142136);

    ASSERT_EQ(get_char_dependency_idx(input1, 8), 0);

    Input example2 = example;
    example2.Password_start += 100000000000000;
    ASSERT_EQ(get_password_backtracking(example2), "edebcaac");

    Input input2 = input1;
    input2.Password_start += 100000000000000;
    auto passwort_input2 = get_password_backtracking(input2);
    std::cout << "passwort_input2 = " << passwort_input2 << std::endl;
    ASSERT_EQ(passwort_input2, "pjndgvtsppvntspj");

    return 0;
}
