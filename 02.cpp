#include <algorithm>
#include <array>
#include <deque>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <sstream>
#include <tuple>
#include <vector>

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>

#define ASSERT_EQ(a, b)                                                        \
  do {                                                                         \
    __typeof__(a) _a = (a);                                                    \
    __typeof__(b) _b = (b);                                                    \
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

namespace {

std::string input_real =
    "vvbbyobvroovbrvbyvrbbovobrybvbrvoyorrvbrvroybyoyyvyvrooyoyrobrrrboyvorybyb"
    "yvbobyoyyvboybbrrobvboyorrovyyobrybovbovrvbvbvvbboyrbvyrbvvoybybvbrobyvvrv"
    "ovooyyboovybbvyrbovrvyvvbvvvvbrboborvrbbvvbybovoryoboobyvvyvbvryyoooorbovb"
    "ovorbrbrybrovbrbbyvrbbvbbyvboororrbobbyororryrovbobbovobyroybryvvybbbrybvo"
    "byvoyyrrbrvbroovryoybroybvybbbbryvoborbvbboovboovrrvvbbyorbboyvroorobyobyo"
    "vyrboboyvbvyrvroyyvyvvovrvvvbbvbbbbvbobvvrbroyooryobvoyvyovroyybvyyyoovvbo"
    "rbobyrorrbrryvyyyvovvvyvbbyrrvoybobyrobobbobvyovvryvvbbobrrbrbyybooorbboyb"
    "brryvvrbbbovyyvvbboobbrvrvobvyvvvrvbrrvvyobyvvrbboyoobobyvyybvoyoobrbvbrrv"
    "rbrvbyyyyvrrbyovovvbobyoobvoyrryrryorvrvvbboboyyvobrvybvovovbryyyoobrvrybb"
    "ryrrbrorvvrvoorbboyooyrvboyooooyoyrorboybbbbbbyvvrrrovbyybvryoryovvvrbbbbr"
    "brryooryryobvbvvvybbbbrrrrbbooobrbyobybbboyoryrvobryboyvbryorrbryoyrrvoyyv"
    "bvoyvbvyoyvrbooorvbryoooorvrobobbbrybyvyovvoyyyvoboybyorrooyyvvvobyoybovvb"
    "orrvyvvbbyvybryooobyvyobbyrbv";

decltype(input_real) input_test;
//    auto &input = input_test;
auto &input = input_real;

ll viewpoints_map(char pos) {
  switch (pos) {
  case 'r':
    return 0;
  case 'o':
    return 1;
  case 'y':
    return 2;
  case 'g':
    return 3;
  case 'b':
    return 4;
  case 'v':
    return 5;
  }
  assert(0);
  return -1;
}

constexpr std::string_view viewpoints = "roygbv";

ll distance(char current, char next) {
  auto vpn = viewpoints_map(next);
  auto vpc = viewpoints_map(current);
  if (vpn <= vpc) {
    vpn += viewpoints.size();
  }
  return vpn - vpc;
}

char distance_to_viewpoint(char current, ll expected) {
  ll current_pos = viewpoints_map(current);
  ll target_pos = (current_pos + expected) % viewpoints.size();
  return viewpoints[target_pos];
}

ll distance0(const std::string &program) {
  ll result = 0;
  char current_pos = 'r';
  for (ll i = 0; i < program.size(); i++) {
    char next_pos = program[i];
    ll s = distance(current_pos, next_pos);
    result += s;
    current_pos = next_pos;
  }
  return result;
}

ll distance1_naive(std::string program) {
  std::sort(program.begin(), program.end());
  ll result = 0;

  do {
    ll current_result = distance0(program);
    if (current_result > result) {
      result = current_result;
    }
  } while (std::next_permutation(program.begin(), program.end()));
  return result;
}

ll distance1(const std::string &program) {
  std::map<char, ll> budget;
  for (char c : program) {
    budget[c]++;
  }
  // std::string total_program;
  ll total_distance = 0;
  char current = 'r';
  while (!budget.empty()) {
    for (ll expected = viewpoints.size(); expected >= 0; expected--) {
      char next_candidate = distance_to_viewpoint(current, expected);
      if (auto it = budget.find(next_candidate); it != budget.end()) {
        auto &chars_left = it->second;
        chars_left--;
        if (chars_left == 0) {
          budget.erase(it);
        }
        total_distance += expected;
        // total_program += next_candidate;
        current = next_candidate;
        break;
      }
    }
  }

  // myprint(total_program);
  return total_distance;
}
} // namespace

int main02() {
  ll result0 = 0;
  ll result1 = 0;

  ASSERT_EQ(16, distance0("obbvb"));
  ASSERT_EQ(11, distance0("roygbv"));
  ASSERT_EQ(30, distance0("vbgyor"));
  ASSERT_EQ(35, distance0("vvvvvv"));

  ASSERT_EQ(32, distance1_naive("rybryb"));
  ASSERT_EQ(32, distance1("rybryb"));

  result0 = distance0(input);
  myprint(result0);
  ASSERT_EQ(3341, result0);

  result1 = distance1(input);
  myprint(result1);
  ASSERT_EQ(5497, result1);
  return 0;
}
