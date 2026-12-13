#include "template.h"

using namespace std;

#define ASSERT_EQ(a, b)                                                        \
  do {                                                                         \
    auto _a = (a);                                                             \
    auto _b = (b);                                                             \
    if (_a != _b) {                                                            \
      std::cout << "LINE " << __LINE__ << ": " << _a << " != " << _b           \
                << std::endl;                                                  \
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
using Command = std::vector<std::string_view>;
Command input_real[] = {
    Command{"acc", "acc", "+", "1576963111"},
    Command{"acc", "96439996292302", "-", "acc", "acc", ">", "48128091031971"},
    Command{"acc", "-20218240528829", "-", "acc"},
    Command{"acc", "acc", "+", "12114969411595", "acc", ">", "3292468498447"},
    Command{"acc", "acc", "+", "-446"},
    Command{"acc", "acc", "+", "2535545119375", "acc", ">", "52074266952714"},
    Command{"acc", "-5567726000145", "-", "acc"},
    Command{"acc", "-5567726000786", "-", "acc", "acc", "<", "-2988581651317"},
    Command{"acc", "acc", "+", "808"},
    Command{"acc", "60154444256612", "-", "acc"},
    Command{"acc", "acc", "+", "2905187491942", "acc", ">", "20374297796260"},
    Command{"acc", "63059631748727", "-", "acc", "acc", ">", "31512255614992"},
    Command{"acc", "29420431389934", "-", "acc"},
    Command{"acc", "acc", "+", "2095028259998", "acc", ">", "18031218086286"},
    Command{"acc", "31515459650209", "-", "acc", "acc", ">", "15695645154315"},
    Command{"acc", "acc", "+", "-505"},
    Command{"acc", "13616136811717", "-", "acc"},
    Command{"acc", "acc", "+", "-559579726423", "acc", "<", "9201594421251"},
    Command{"acc", "acc", "+", "-778"},
    Command{"acc", "13056557082966", "-", "acc", "acc", ">", "6489341319164"},
    Command{"acc", "acc", "+", "152938517414", "acc", ">", "504263942900"},
    Command{"acc", "acc", "+", "-369"},
    Command{"acc", "acc", "+", "617322605797", "acc", ">", "770680733166"},
    Command{"acc", "acc", "+", "-903"},
    Command{"acc", "acc", "+", "-4894249744560", "acc", ">", "2339647675581"},
    Command{"acc", "-230467698691", "-", "acc"},
    Command{"acc", "acc", "+", "2442778774776", "acc", "<", "-119607124849"},
    Command{"acc", "2212311076256", "-", "acc", "acc", ">", "1107853299396"},
    Command{"acc", "acc", "+", "-537"},
    Command{"acc", "990936925969", "-", "acc", "acc", ">", "498142296169"},
    Command{"acc", "acc", "+", "-7540658265", "acc", "<", "-21985345781"},
    Command{"acc", "acc", "+", "39765583664", "acc", ">", "269193290452"},
    Command{"acc", "acc", "+", "-63643445669", "acc", "<", "128646198753"},
    Command{"acc", "356661670521", "-", "acc", "acc", ">", "176826608379"},
    Command{"acc", "-339866093", "-", "acc"},
    Command{"acc", "acc", "+", "175294897167", "acc", "<", "-733158682"},
    Command{"acc", "acc", "+", "14014919425", "acc", ">", "55440846721"},
    Command{"acc", "188969949541", "-", "acc", "acc", ">", "94470330514"},
    Command{"acc", "95148792866", "-", "acc", "acc", ">", "47562533929"},
    Command{"acc", "48222827440", "-", "acc"},
    Command{"acc", "acc", "+", "-23373551674", "acc", ">", "24120936099"},
    Command{"acc", "acc", "+", "124"},
    Command{"acc", "acc", "+", "-905260180", "acc", "<", "8419036441"},
    Command{"acc", "acc", "+", "-815"},
    Command{"acc", "23944014806", "-", "acc", "acc", ">", "11948702449"},
    Command{"acc", "11776635804", "-", "acc"},
    Command{"acc", "acc", "+", "-1154933035", "acc", "<", "10304876997"},
    Command{"acc", "acc", "+", "-558"},
    Command{"acc", "10621702514", "-", "acc", "acc", ">", "5330694790"},
    Command{"acc", "3984209733", "-", "acc", "acc", ">", "2004999897"},
    Command{"acc", "acc", "+", "-1637127256", "acc", ">", "340586579"},
    Command{"acc", "acc", "+", "70661840", "acc", ">", "-1291473845"},
    Command{"acc", "-823139568", "-", "acc"},
    Command{"acc", "acc", "+", "21547632", "acc", ">", "-816016485"},
    Command{"acc", "-801591968", "-", "acc"},
    Command{"acc", "-801592093", "-", "acc", "acc", "<", "-400796046"},
    Command{"acc", "acc", "+", "-70921081", "acc", "<", "-270892657"},
    Command{"acc", "-44404347", "-", "acc", "acc", "<", "-22202173"},
    Command{"acc", "405110607", "-", "acc", "acc", ">", "202555303"},
    Command{"acc", "180352321", "-", "acc"},
    Command{"acc", "acc", "+", "-9546262", "acc", "<", "46709861"},
    Command{"acc", "acc", "+", "12059875", "acc", ">", "25595224"},
    Command{"acc", "182864621", "-", "acc"},
    Command{"acc", "182864117", "-", "acc", "acc", ">", "91432058"},
    Command{"acc", "acc", "+", "-9402232", "acc", "<", "-31749748"},
    Command{"acc", "acc", "+", "656"},
    Command{"acc", "55458555", "-", "acc"},
    Command{"acc", "acc", "+", "11900492", "acc", ">", "18962482"},
    Command{"acc", "acc", "+", "-6382134", "acc", "<", "-34532403"},
    Command{"acc", "acc", "+", "-72323572", "acc", ">", "30527451"},
    Command{"acc", "acc", "+", "-24"},
    Command{"acc", "-11345996", "-", "acc"},
    Command{"acc", "acc", "+", "-815"},
    Command{"acc", "acc", "+", "-3890905", "acc", "<", "-10078179"},
    Command{"acc", "acc", "+", "1609985", "acc", ">", "14590215"},
    Command{"acc", "acc", "+", "39171977", "acc", "<", "-6912829"},
    Command{"acc", "25543515", "-", "acc"},
    Command{"acc", "acc", "+", "-19798928", "acc", ">", "12749561"},
    Command{"acc", "acc", "+", "-224461", "acc", "<", "-634769"},
    Command{"acc", "acc", "+", "398"},
    Command{"acc", "acc", "+", "-10014815", "acc", ">", "2719420"},
    Command{"acc", "-4493567", "-", "acc"},
    Command{"acc", "acc", "+", "-807800", "acc", "<", "-6251382"},
    Command{"acc", "acc", "+", "-286"},
    Command{"acc", "-5301027", "-", "acc", "acc", "<", "-2650513"},
    Command{"acc", "155494", "-", "acc"},
    Command{"acc", "155315", "-", "acc", "acc", ">", "77657"},
    Command{"acc", "acc", "+", "303"},
    Command{"acc", "-2573031", "-", "acc"},
    Command{"acc", "acc", "+", "10"},
    Command{"acc", "-2573613", "-", "acc", "acc", "<", "-1286806"},
    Command{"acc", "-1209294", "-", "acc"},
    Command{"acc", "acc", "+", "28289", "acc", ">", "-1286663"},
    Command{"acc", "-1172909", "-", "acc"},
    Command{"acc", "acc", "+", "936"},
    Command{"acc", "acc", "+", "137705", "acc", ">", "-273351"},
    Command{"acc", "-1034245", "-", "acc", "acc", "<", "-517122"},
    Command{"acc", "acc", "+", "-29479", "acc", "<", "215354"},
    Command{"acc", "-304014", "-", "acc"},
    Command{"acc", "acc", "+", "10433", "acc", ">", "75826"},
    Command{"acc", "acc", "+", "-23339", "acc", "<", "-168371"},
    Command{"acc", "acc", "+", "410717", "acc", "<", "-157884"},
    Command{"acc", "93537", "-", "acc"},
    Command{"acc", "acc", "+", "-8961", "acc", "<", "227304"},
    Command{"acc", "acc", "+", "-693"},
    Command{"acc", "acc", "+", "-24995", "acc", "<", "-53373"},
    Command{"acc", "57990", "-", "acc"},
    Command{"acc", "57103", "-", "acc", "acc", "<", "28552"},
    Command{"acc", "acc", "+", "-19265", "acc", "<", "108276"},
    Command{"acc", "261409", "-", "acc", "acc", ">", "130704"},
    Command{"acc", "acc", "+", "586"},
    Command{"acc", "141163", "-", "acc", "acc", ">", "70581"},
    Command{"acc", "acc", "+", "-5319", "acc", "<", "9873"},
    Command{"acc", "acc", "+", "-32768", "acc", ">", "37813"},
    Command{"acc", "42253", "-", "acc"},
    Command{"acc", "acc", "+", "-608"},
    Command{"acc", "40431", "-", "acc", "acc", ">", "20215"},
    Command{"acc", "23734", "-", "acc"},
    Command{"acc", "acc", "+", "-283"},
    Command{"acc", "22651", "-", "acc"},
    Command{"acc", "22447", "-", "acc", "acc", ">", "11223"},
    Command{"acc", "acc", "+", "-395"},
    Command{"acc", "14227", "-", "acc"},
    Command{"acc", "acc", "+", "-427"},
    Command{"acc", "14056", "-", "acc"},
    Command{"acc", "acc", "+", "471"},
    Command{"acc", "acc", "+", "-4096", "acc", ">", "7459"},
    Command{"acc", "10823", "-", "acc", "acc", ">", "5411"},
    Command{"acc", "8017", "-", "acc"},
    Command{"acc", "acc", "+", "-413"},
    Command{"acc", "5483", "-", "acc"},
    Command{"acc", "acc", "+", "-506"},
    Command{"acc", "acc", "+", "1024", "acc", "<", "1761"},
    Command{"acc", "acc", "+", "-512", "acc", ">", "2272"},
    Command{"acc", "4813", "-", "acc"},
    Command{"acc", "5593", "-", "acc", "acc", ">", "2796"},
    Command{"acc", "acc", "+", "-964"},
    Command{"acc", "3644", "-", "acc"},
    Command{"acc", "acc", "+", "-508"},
    Command{"acc", "3046", "-", "acc"},
    Command{"acc", "acc", "+", "943"},
    Command{"acc", "5115", "-", "acc", "acc", ">", "2557"},
    Command{"acc", "acc", "+", "-64", "acc", ">", "2493"},
    Command{"acc", "5650", "-", "acc"},
    Command{"acc", "acc", "+", "-32", "acc", ">", "3188"},
    Command{"acc", "acc", "+", "-939"},
    Command{"acc", "4481", "-", "acc"},
    Command{"acc", "acc", "+", "651"},
    Command{"acc", "acc", "+", "16", "acc", "<", "2899"},
    Command{"acc", "6252", "-", "acc"},
    Command{"acc", "acc", "+", "833"},
    Command{"acc", "7612", "-", "acc"},
    Command{"acc", "6867", "-", "acc", "acc", ">", "3433"},
    Command{"acc", "acc", "+", "-483"},
    Command{"acc", "5580", "-", "acc"},
    Command{"acc", "acc", "+", "-691"},
    Command{"acc", "acc", "+", "4", "acc", "<", "1943"},
    Command{"acc", "3844", "-", "acc"},
    Command{"acc", "acc", "+", "-494"},
    Command{"acc", "acc", "+", "-2", "acc", ">", "1405"},
    Command{"acc", "3225", "-", "acc"},
    Command{"acc", "acc", "+", "-269"},
    Command{"acc", "2193", "-", "acc"},
    Command{"acc", "acc", "+", "1", "acc", "<", "642"},
    Command{"acc", "acc", "+", "773"},
    Command{"acc", "3395", "-", "acc"},
    Command{"acc", "acc", "+", "46"}};

Command input_test[] = {Command{"acc", "acc", "+", "48", "acc", "<", "460"},
                        Command{"acc", "1538", "-", "acc"},
                        Command{"acc", "2109", "-", "acc", "acc", ">", "1055"},
                        Command{"acc", "acc", "+", "513"},
                        Command{"acc", "acc", "+", "-8", "acc", ">", "1554"},
                        Command{"acc", "3937", "-", "acc"},
                        Command{"acc", "4773", "-", "acc", "acc", ">", "2385"},
                        Command{"acc", "acc", "+", "1", "acc", ">", "2380"},
                        Command{"acc", "4765", "-", "acc", "acc", "<", "2382"},
                        Command{"acc", "acc", "+", "-1", "acc", "<", "2384"},
                        Command{"acc", "4769", "-", "acc", "acc", "<", "2385"},
                        Command{"acc", "acc", "+", "-359"}};

ll add(ll arg0, ll arg1) { return arg0 + arg1; }
ll sub(ll arg0, ll arg1) { return arg0 - arg1; }

using op = decltype(&add);

bool always(ll, ll) { return true; }
bool gt(ll arg0, ll arg1) { return arg0 > arg1; }
bool lt(ll arg0, ll arg1) { return arg0 < arg1; }

using cond = decltype(&gt);

ll perform(ll ack, const Command &cmd) {
  assert(cmd.size() == 4 || cmd.size() == 7);
  ll arg0 = (cmd[1] == "acc" ? ack : std::stoll(std::string(cmd[1]), NULL, 10));
  ll arg1 = (cmd[3] == "acc" ? ack : std::stoll(std::string(cmd[3]), NULL, 10));
  ll arg2;

  op operation = nullptr;
  if (cmd[2] == "+") {
    operation = add;
  } else if (cmd[2] == "-") {
    operation = sub;
  } else {
    assert(false);
  }

  cond condition = always;
  if (cmd.size() == 7) {
    assert(cmd[4] == "acc");
    arg2 = std::stoll(std::string(cmd[6]), NULL, 10);
    if (cmd[5] == ">") {
      condition = gt;
    } else if (cmd[5] == "<") {
      condition = lt;
    } else {
      assert(false);
    }
  }

  if (condition(ack, arg2)) {
    return operation(arg0, arg1);
  }

  return ack;
}

ll perform_all(ll ack, Command input[], size_t nr) {

  for (size_t i = 0; i < nr; ++i) {
    std::cout << i << ": ";
    for (auto &part : input[i]) {
      std::cout << part << " ";
    }

    std::cout << ack << " -> ";
    ack = perform(ack, input[i]);
    std::cout << ack << std::endl;
  }
  return ack;
}

std::ostream *default_out = &std::cout;
std::ostringstream oss;
std::ostream *dev_null = &oss;

struct CommandNode {
  ll index;

  std::optional<ll> min_value;
  std::optional<ll> max_value;
  ll increment = 0;
  bool invert_ack = false;

  CommandNode(ll idx, Command cmd) {
    index = idx;

    if (cmd[2] == "+") {
      if (cmd[1] != "acc") {
        increment = std::stoll(std::string(cmd[1]), NULL, 10);
      } else if (cmd[3] != "acc") {
        increment = std::stoll(std::string(cmd[3]), NULL, 10);
      } else {
        assert(false);
      }
    } else if (cmd[2] == "-") {
      if (cmd[1] != "acc") {
        increment = std::stoll(std::string(cmd[1]), NULL, 10);
        invert_ack = true;
      } else if (cmd[3] != "acc") {
        increment = -std::stoll(std::string(cmd[3]), NULL, 10);
      } else {
        assert(false);
      }
    }
    if (cmd.size() == 7) {
      if (cmd[5] == ">") {
        min_value = std::stoll(std::string(cmd[6]), NULL, 10) + 1;
      } else if (cmd[5] == "<") {
        max_value = std::stoll(std::string(cmd[6]), NULL, 10) - 1;
      } else {
        assert(false);
      }
    }
  }

  ll perform_all(ll acc, span<CommandNode> all,
                 std::ostream *out = default_out) {

    for (ll i = index; i < all.size(); ++i) {
      auto &node = all[i];
      acc = node.process(acc, out);
    }
    return acc;
  }

  ll process_unchecked(ll input, std::ostream *out = default_out) {
    ll operand = input;
    if (invert_ack) {
      operand = -operand;
    }
    ll result = operand + increment;
    return result;
  }
  ll process(ll input, std::ostream *out = default_out) {
    *out << "NODE " << index << ": input: " << input << " -> ";
    if (!can_process(input)) {
      *out << input << " (cannot process)" << std::endl;
      return input;
    }

    ll operand = input;
    *out << "increment: " << increment << ", "
         << "operand: " << operand << ", ";
    ;
    if (invert_ack) {
      *out << "invert_ack: " << invert_ack << ", ";
      operand = -operand;
    }
    ll result = process_unchecked(input, out);
    *out << "result: "
         << ", ";
    *out << result << std::endl;
    return result;
  }

  ll get_input(ll desired_output) {
    auto diff = desired_output - increment;
    if (invert_ack) {
      diff = -diff;
    }
    return diff;
  }

  bool can_process(ll input) {
    if (min_value && input < *min_value) {
      return false;
    }
    if (max_value && input > *max_value) {
      return false;
    }

    ll output = process_unchecked(input, dev_null);
    ll derived_input = get_input(output);
    ASSERT_EQ(input, derived_input);

    return true;
  }

  struct CalcOption {
    ll node_index;
    ll node_index_expected_output;
    auto operator<=>(const CalcOption &other) const = default;
  };

  std::vector<CalcOption> output_options;

  static std::set<ll> get_program_input(ll final_node_idx, ll final_node_output,
                                        span<CommandNode> all,
                                        std::map<ll, ll> &calc_results_cache) {

    std::set<ll> results;
    std::deque<CalcOption> options;
    std::set<CalcOption> visited;
    options.push_back({final_node_idx, final_node_output});

    do {

      auto current_option = options.front();
      options.pop_front();

      if (auto [it, inserted] = visited.insert(current_option); !inserted) {
        continue;
      }

      ll current_node_output = current_option.node_index_expected_output;
      auto &current_node = all[current_option.node_index];

      ll node_input = current_node.get_input(current_node_output);
      if (current_node.index == 0) {
        if (auto it = calc_results_cache.find(node_input);
            it != calc_results_cache.end()) {
          if (it->second == final_node_output) {
            results.insert(node_input);
          }
        }
        if (current_node.perform_all(node_input, all, dev_null) ==
            final_node_output) {
          results.insert(node_input);
        }
        continue;
      }

      // look at the previous command line IDX-1
      // there are 3 options
      // a) IDX-1 cannot produce the required input because
      //    the recalculated input for IDX-1 is out of the input range.
      //    We have to skip it and find someone above who can.
      // b) IDX-1 can produce the required input. Recalculated input matches
      //    the range.
      // c) IDX-1 received input == IDX input and it slipped through
      //    (again because it is out of range). We have to find someone
      //    above who has produced this output.

      auto find_preceding_with_output = [&](ll start_idx,
                                            ll output) -> std::optional<ll> {
        for (ll idx = start_idx; idx >= 0; --idx) {
          auto &node = all[idx];
          ll input = node.get_input(output);
          options.push_back({idx, output});
          // if (node.can_process(input)) {
          //   return idx;
          // }
        }
        return std::nullopt;
      };

      ll preceding_idx = current_node.index - 1;
      auto &preceding_node = all[preceding_idx];

      // a) & b)
      ll preceding_output = node_input;
      ll preceding_input = preceding_node.get_input(preceding_output);
      // if (preceding_node.can_process(preceding_input)) {
      options.push_back({preceding_idx, preceding_input});
      options.push_back({preceding_idx, preceding_output});
      // } else {
      // auto maybe_idx =
      // find_preceding_with_output(preceding_idx, preceding_output);
      // if (maybe_idx.has_value()) {
      //   options.push_back({maybe_idx.value(), preceding_output});
      // }
      // }
      // c)
      // if (!preceding_node.can_process(node_input)) {
      // auto maybe_idx =
      options.push_back({preceding_idx, node_input});
      // find_preceding_with_output(preceding_idx, node_input);
      // if (maybe_idx.has_value()) {
      // options.push_back({maybe_idx.value(), node_input});
      // }
      // }

    } while (!options.empty());

    return results;
  }

  bool can_be_final(ll desired_output, span<CommandNode> all) {
    auto required_input = get_input(desired_output);
    std::cout << "\tRequired input for desired output " << desired_output
              << ": " << required_input << std::endl;
    if (!can_process(required_input)) {
      std::cout << "\tCannot process required input: " << required_input
                << std::endl;
      return false;
    }
    bool can_block_following = false;
    if (index == all.size() - 1) {
      std::cout << "\tNode " << index
                << " is the last node, can block following." << std::endl;
      can_block_following = true;
    } else {
      for (ll following_idx = index + 1; following_idx < all.size();
           ++following_idx) {
        if (all[following_idx].can_process(desired_output)) {
          std::cout << "\tNode " << index << " cannot block following node "
                    << following_idx << std::endl;
          can_block_following = false;
          break;
        }
      }
    }
    if (!can_block_following) {
      return false;
    }

    return true;
  }
};

std::ostream &operator<<(std::ostream &os, const CommandNode &node) {
  os << "increment: " << node.increment << ", invert_ack: " << node.invert_ack;
  if (node.min_value) {
    os << ", min_value: " << *node.min_value;
  }
  if (node.max_value) {
    os << ", max_value: " << *node.max_value;
  }
  return os;
}

std::ostream &operator<<(std::ostream &os, const Command &nodes) {
  for (auto &part : nodes) {
    os << part << " ";
  }
  return os;
}

ll part2(Command input[], size_t nr) {
  std::vector<CommandNode> nodes;
  for (ll idx = 0; idx < nr; ++idx) {
    CommandNode node(idx, input[idx]);
    std::cout << input[idx] << " -> " << node << std::endl;
    nodes.push_back(node);
  }

  std::cout << "-------verify nodes------------" << std::endl;
  ll verify = nodes[0].perform_all(2026, std::span<CommandNode>(nodes));
  std::cout << " verify: " << verify << std::endl;
  std::cout << "-------------------------------" << std::endl;

  ll expected_result = 2026;
  ll nr_solutions = 0;
  std::map<ll, ll> calc_results_cache;

  for (ll idx = 0; idx < nodes.size(); ++idx) {
    auto &node = nodes[idx];
    std::cout << "Node " << idx << ": " << std::endl;
    auto can_be_final = node.can_be_final(expected_result, nodes);
    std::cout << " can be final: " << can_be_final;
    if (can_be_final) {
      std::cout << std::endl << " program input: ";

      auto maybe_outputs = CommandNode::get_program_input(
          idx, expected_result, nodes, calc_results_cache);
      for (auto &maybe_output : maybe_outputs) {
        std::cout << maybe_output << " ";
      }
      std::cout << std::endl;
      nr_solutions += maybe_outputs.size();
    }
  }
  return nr_solutions;
}

} // namespace

int main() {
  ll result0 = 0;
  ll result1 = 0;

  ll result0_test = perform_all(2026, input_test, std::size(input_test));
  myprint(result0_test);
  ASSERT_EQ(result0_test, 3545);

  // result0 = perform_all(2026, input_real, std::size(input_real));
  // ASSERT_EQ(result0, 27248337);

  ll result1_test = part2(input_test, std::size(input_test));
  // ASSERT_EQ(result1_test, 40);

  result1 = part2(input_real, std::size(input_real));
  myprint(result0);
  myprint(result1);
  return 0;
}
