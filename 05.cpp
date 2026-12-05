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

using Command = std::tuple<char, ll, ll>;

std::string command_to_string(const Command &c) {
  auto [cmd, param0, param1] = c;
  std::stringstream ss;
  ss << "[";
  if (cmd == 'a') {
    ss << param0;
  } else if (cmd == 'r') {
    ss << param0 << "->" << param1;
  } else if (cmd == 'm') {
    ss << "*" << param0;
  } else if (cmd == 'd') {
    ss << "/" << param0;
  } else if (cmd == 'o') {
    ss << "oct";
  } else if (cmd == 'b') {
    ss << "bksp";
  }
  ss << "]";
  return ss.str();
}

ll process_command(Command c, ll value) {
  auto [cmd, param0, param1] = c;
  ll result;
  if (cmd == 'b') {
    result = value / 10;
  } else if (cmd == 'a') {
    result = (value == 0) ? param0 : (value * 10 + param0);
  } else if (cmd == 'r') {
    auto as_string = std::to_string(value);
    for (auto &c : as_string) {
      if (c - '0' == param0) {
        c = '0' + param1;
      }
    }
    result = std::stoll(as_string);
  } else if (cmd == 'd') {
    result = value / param0;
  } else if (cmd == 'o') {
    (std::stringstream() << std::oct << value << std::dec) >> result;
  } else if (cmd == 'm') {
    result = value * param0;
  } else {
    assert(0);
  }
  // std::cout << "cmd=" << cmd << " param0=" << param0 << " param1=" << param1
  // << " value=" << value << " result=" << result << std::endl;
  return result;
}

ll permutate_and_run_batch(const auto &cmds, ll max_batch_size) {

  std::set<ll> all_results;
  std::deque<std::vector<ll>> queue;

  for (ll i = 0; i < cmds.size(); ++i) {
    queue.push_back({i});
  }

  while (!queue.empty()) {
    auto batch = queue.front();
    queue.pop_front();

    ll batch_result = 0;
    for (const auto &c : batch) {
      batch_result = process_command(cmds[c], batch_result);
    }

    all_results.insert(batch_result);

    if (batch.size() < max_batch_size) {
      for (ll i = 0; i < cmds.size(); ++i) {
        auto new_batch = batch;
        new_batch.push_back(i);
        queue.push_back(std::move(new_batch));
      }
    }
  }
  ll sum = 0;
  for (auto r : all_results) {
    sum += r;
  }
  return sum;
}

std::vector<std::string> permutate_param1_and_param0(const std::string &prefix,
                                                     const std::string &s,
                                                     ll param0, ll param1) {
  std::vector<std::string> result;
  std::string current_string = prefix;

  char target_char = '0' + param1;
  char original_char = '0' + param0;

  for (ll remaining = prefix.size(); remaining < s.size(); ++remaining) {
    auto c = s[remaining];
    if (c == target_char) {

      auto nested_param1 = permutate_param1_and_param0(
          current_string + original_char, s, param0, param1);
      result.insert(result.end(), nested_param1.begin(), nested_param1.end());
      auto nested_param0 = permutate_param1_and_param0(
          current_string + target_char, s, param0, param1);
      result.insert(result.end(), nested_param0.begin(), nested_param0.end());
      return result;
    } else {
      current_string.push_back(c);
    }
  }
  if (current_string.size() == s.size()) {
    result.push_back(current_string);
  }
  return result;
}

enum VerificationResult { VERIFIED, IMPOSSIBLE };

struct VerificationJob {
  std::vector<ll> values;
  std::vector<Command> commands;
};

// Given a 4-digit combination, verify if there exists a sequence of commands
// that can produce it. The backtracking and tracing the intire sequence is not
// needed. We can terminate at any intermediate step if it's already confirmed.
// BUT the deriving of all possible previous states turns out to be very tricky.
// So I had to trace the entire calculation sequence to ensure correctness.
// Nevertheless, the runtime remains manageable for 4-digit combinations.
//
// Also chose a hard way to find all possible previous states.
// One could just apply every command on every potential previous state in a
// range from [0, 9999]. Instead, I do a reverse-calculation of process().
// facepalm.jpg
std::optional<VerificationJob>
verify_4_digit_combination(std::map<ll, VerificationJob> &seen_verifications,
                           const std::vector<Command> &cmds,
                           ll requires_verification) {
  assert(requires_verification >= 0);
  assert(requires_verification <= 9999);

  std::deque<VerificationJob> queue;
  VerificationJob initial_job;
  initial_job.values.push_back(requires_verification);
  queue.push_back(initial_job);

  std::set<ll> loop_prevent;

  do {
    auto job = queue.front();
    queue.pop_front();

    assert(!job.values.empty());
    const ll value_under_test = job.values.back();

    if (auto it = seen_verifications.find(requires_verification);
        it != seen_verifications.end()) {

      return it->second;
    }

    if (auto [it, inserted] = loop_prevent.insert(value_under_test);
        !inserted) {
      continue;
    }

    // reverse process() for every cmd, generate all possible previous states
    // that could lead to value_under_test if Command is applied
    for (const auto [cmd, param0, param1] : cmds) {
      auto add_new_job = [&](ll possible_value) {
        if (possible_value <= 9999 && possible_value != value_under_test) {

          // this assertion ensures that the reverse calculation is correct
          ASSERT_EQ(process_command({cmd, param0, param1}, possible_value),
                    value_under_test);

          VerificationJob new_job = job;
          new_job.values.push_back(possible_value);
          new_job.commands.push_back({cmd, param0, param1});
          queue.push_back(std::move(new_job));
        }
      };

      if (cmd == 'b') {
        // anything <job.value_under_test>[0-9] can lead to
        // requires_verification after backspace
        for (ll last_digit = 0; last_digit < 10; ++last_digit) {
          auto possible_value = value_under_test * 10 + last_digit;
          add_new_job(possible_value);
        }
      } else if (cmd == 'a') {
        // We reached the start state on 0 + param0.

        // Due to buggy code I decided that it's the only trusworthy
        // verification. Actually one could just check that any previous state
        // leads to the desired value. In the beginning of do-while we can check
        // that any value in job.values is present in seen_verifications.
        if (value_under_test == param0) {
          job.values.push_back(0);
          job.commands.push_back({cmd, param0, param1});
          seen_verifications[requires_verification] = job;
          return job;
        }

        // anything which was concatenated with param0 at the end can lead to
        // value_under_test
        if (value_under_test % 10 == param0) {
          add_new_job(value_under_test / 10);
        }
      } else if (cmd == 'm') {
        // anything that was multiplied by param0 and resulted in
        // value_under_test
        if (value_under_test % param0 == 0) {
          add_new_job(value_under_test / param0);
        }
      } else if (cmd == 'd') {
        // anything that was divided by param0 and produced value_under_test
        for (ll reminder = 0; reminder < param0; reminder++) {
          auto possible_value = value_under_test * param0 + reminder;
          ASSERT_EQ(possible_value / param0, value_under_test);
          add_new_job(possible_value);
        }
      } else if (cmd == 'o') {
        // if value_under_test has a valid octal representation, the decimal
        // form of value_under_test can lead to value_under_test
        ll temp = value_under_test;
        ll decimal = 0;
        ll place = 1;
        while (temp > 0) {
          ll digit = temp % 10;
          if (digit > 7) {
            break;
          }
          decimal = decimal + digit * place;
          place *= 8;
          temp /= 10;
        }

        if (temp == 0) {
          add_new_job(decimal);
        }
      } else if (cmd == 'r') {
        // anything that can lead to value_under_test by replacing param0 with
        // param1
        const std::string s = std::to_string(value_under_test);
        ;
        bool contains_param0 = s.contains('0' + param0);
        bool contains_param1 = s.contains('0' + param1);
        // replacement must be complete and consistent (if took place)
        if (contains_param1 && !contains_param0) {
          // tricky part: every param1 could be originally either param0 or
          // param1
          auto possible_strings =
              permutate_param1_and_param0("", s, param0, param1);
          for (auto &possible_string : possible_strings) {
            ll possible_value = std::stoll(possible_string);
            // string-to-ll conversion might produce wrong result because of
            // leading zeros, verify with applying the command
            if (process_command({cmd, param0, param1}, possible_value) ==
                value_under_test) {
              add_new_job(possible_value);
            }
          }
        }
      }
    }

  } while (!queue.empty());

  //   impossible_values.insert(requires_verification);
  return std::nullopt;
}

ll verify_every_combination(const auto &cmds) {
  std::map<ll, VerificationJob> seen_verifications{
      {0, VerificationJob{{0}, {}}}};

  ll sum = 0;
  // Go through all 4-digit combinations from 1 to 9999 and verify, whether
  // there is a combination of commands that leads the desired combination.
  for (ll requires_verification = 1; requires_verification <= 9999;
       ++requires_verification) {

    auto result = verify_4_digit_combination(seen_verifications, cmds,
                                             requires_verification);

    if (result.has_value()) {
      // Bunch of assertions & debugging code for needlessly complicated
      // backtracking

      auto commands = result->commands;
      ll check_value = 0;
      auto promised_value_it = result->values.rbegin();
      promised_value_it++;
      for (auto it = commands.rbegin(); it != commands.rend(); ++it) {
        auto &cmd = *it;
        std::cout << command_to_string(cmd);
        check_value = process_command(cmd, check_value);
        std::cout << "(" << check_value << "){" << *promised_value_it << "}";
        ++promised_value_it;
      }
      std::cout << " expected " << requires_verification << ", got "
                << check_value
                << (requires_verification == check_value ? " (ok)" : " (fail)")
                << std::endl;
      ASSERT_EQ(check_value, requires_verification);
      sum += requires_verification;
    }
  }

  return sum;
}
} // namespace

int main(int argc, char **argv) {
  ll result0 = 0;
  ll result1 = 0;

  ASSERT_EQ(permutate_param1_and_param0("", "19293949", 0, 9).size(), 16);

  // [bksp] [2] [9] [0->4] [*9] [/2] [oct] [*6] [1->9]
  std::vector<Command> commands{{{'b', 0, 0},
                                 {'a', 2, 0},
                                 {'a', 9, 0},
                                 {'r', 0, 4},
                                 {'m', 9, 0},
                                 {'d', 2, 0},
                                 {'o', 0, 0},
                                 {'m', 6, 0},
                                 {'r', 1, 9}}};
  // [9] [*9] [/2] [1->9] [oct] [bksp]
  std::vector<Command> example0{{{'a', 9, 0},
                                 {'m', 9, 0},
                                 {'d', 2, 0},
                                 {'r', 1, 9},
                                 {'o', 0, 0},
                                 {'b', 0, 0}}};

  ASSERT_EQ(4268, permutate_and_run_batch(example0, 3));

  result0 = permutate_and_run_batch(commands, 3);
  ASSERT_EQ(20445, result0);
  myprint(result0);

  ASSERT_EQ(35332647, verify_every_combination(example0));

  result1 = verify_every_combination(commands);
  ASSERT_EQ(40091834, result1);
  myprint(result1);

  return 0;
}
