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

#define myprint(arg)                                                           \
  do {                                                                         \
    std::cout << "" #arg << " = " << arg << std::endl;                         \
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


    std::string get_passwort_naive(Input input) {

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
        step++;
      }
      return password.substr(input.Password_start -1, input.Password_length);
    }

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

        // did we reach the virtual index [input.Password_start -1], we cannot trim virtual string anymore
        // otherwise we can trim everything before virtual_start_index

        ll virtual_first_useful_index = std::min(virtual_extraction_start_idx, virtual_start_index);
          for (; virtual_last_erased_index< virtual_first_useful_index; virtual_last_erased_index++) {
            password.erase(password.begin());
          }

        std::string step_part;
        for (ll virtual_index = virtual_start_index; virtual_index <= virtual_end_index; ++virtual_index) {
          ll actual_index = virtual_index- virtual_last_erased_index;
          step_part += password.at(actual_index);
        }

        std::reverse(step_part.begin(), step_part.end());
        // std::cout << step_part << std::endl;

        password += step_part;
        step++;
        virtual_length += step_part.size();
      }

      return password.substr(virtual_extraction_start_idx - virtual_last_erased_index, input.Password_length);
    }

     std::string get_passwort_o(Input input) {
      std::deque<char> password = std::deque<char>(input.Seed.begin(), input.Seed.end());
      ll step = 1;
      ll virtual_length = password.size();
      ll virtual_last_erased_index = 0;
      ll virtual_extraction_start_idx = input.Password_start - 1;
      ll virtual_required_length = virtual_extraction_start_idx + input.Password_length + 1;

      while(virtual_length <= virtual_required_length) {
        ll virtual_start_index = step - 1;
        ll virtual_end_index = virtual_start_index + step - 1;

        // did we reach the virtual index [input.Password_start -1], we cannot trim virtual string anymore
        // otherwise we can trim everything before virtual_start_index

        ll virtual_first_useful_index = std::min(virtual_extraction_start_idx, virtual_start_index);
          for (; virtual_last_erased_index< virtual_first_useful_index; virtual_last_erased_index++) {
            password.pop_front();
          }

        for (ll virtual_index = virtual_end_index; virtual_index >= virtual_start_index; --virtual_index) {
          ll actual_index = virtual_index- virtual_last_erased_index;
          password.push_back(password.at(actual_index));
          // std::cout << password.at(actual_index);
        }
        // std::cout << std::endl;
        virtual_length += step;

        step++;
      }

      std::ostringstream oss;
      for (ll i = 0; i < input.Password_length; i++) {
          char c = password.at(virtual_extraction_start_idx - virtual_last_erased_index + i);
          oss << c;
      }
      return oss.str();
    }
}

int main() {
    ll result0 = 0;
    ll result1 = 0;

    std::string password_example = get_passwort_naive(example);
    std::cout << "password_example = " << password_example << std::endl;
    ASSERT_EQ(password_example, "dceacbed");
    ASSERT_EQ(get_passwort(example), "dceacbed");
    ASSERT_EQ(get_passwort_o(example), "dceacbed");

    std::string password_real = get_passwort_naive(Input{});
    std::cout << "password_real = " << password_real << std::endl;
    ASSERT_EQ(password_real, "gvdnvpjdntspjdgd");
     ASSERT_EQ(get_passwort(Input{}), "gvdnvpjdntspjdgd");
     ASSERT_EQ(get_passwort_o(Input{}), "gvdnvpjdntspjdgd");

    Input input2 = Input{};
    input2.Password_start = 100000000000000;
    input2.Password_length = 8;
    input2.Password_start = 100000000000060;

    // std::string password_input2 = get_passwort_o(input2);
    // std::cout << "password_input2 = " << password_input2 << std::endl;

    return 0;
}
