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

using RoomPlan = std::vector<std::string>;

std::map<char, std::tuple<RoomPlan, RoomPlan>> input_test{

    {'T',
     {{
          "92tt9",
          "2929t",
          "TTt2T",
          "ttt29",
          "99t9t",
      },
      {
          "##.##",
          "##..#",
          "..#..",
          "#...#",
          "##.##",
      }}},
    {'t',
     {{
          "t9tt9",
          "9t2tt",
          "t9t9t",
          "tt22t",
          "9tt29",
      },
      {
          "##.##",
          "##..#",
          "..#..",
          "#..##",
          "##.##",
      }}},
    {'9',
     {{
          "92229",
          "ttt9t",
          "t2ttt",
          "t9t29",
          "9tt9t",
      },
      {
          "##.##",
          "###.#",
          "..#..",
          "#.###",
          "##.##",
      }}},

    {'2',
     {{
          "92299",
          "222t2",
          "222t2",
          "9t222",
          "29229",
      },
      {"##.##", "#..##", "..#..", "##..#", "##.##"}}},
};

struct Room {
  char room_id;
  RoomPlan recursive_room_plan;
  RoomPlan mundane_room_plan;
}

std::map<char,

enum Exit { NORTH, EAST, SOUTH, WEST };

struct Vertex {
  ll id;
  std::tuple<ll, ll> coord;
  std::set<std::tuple<Vertex *, ll>> _connected;
};

struct PhysicalRoomMapCtx {
  RoomPlan input;
  ll height;
  ll width;

  std::array<std::tuple<ll, ll>, 4> exits;

  std::vector<Vertex> vertexes;
  std::map<std::tuple<ll, ll>, Vertex *> toc;

  std::unique_ptr<std::vector<pair<int, int>>[]> adj;
};

std::ostream &operator<<(std::ostream &os, Exit exit) {
  switch (exit) {
  case NORTH:
    os << "NORTH";
    break;
  case EAST:
    os << "EAST";
    break;
  case SOUTH:
    os << "SOUTH";
    break;
  case WEST:
    os << "WEST";
    break;
  }
  return os;
}

std::unique_ptr<PhysicalRoomMapCtx> create_context(RoomPlan input) {
  auto ctx = std::make_unique<PhysicalRoomMapCtx>();
  ctx->height = input.size();
  ctx->width = input.at(0).size();
  ctx->input = std::move(input);
  ctx->exits[NORTH] = {ctx->width / 2, 0};
  ctx->exits[EAST] = {ctx->width - 1, ctx->height / 2};
  ctx->exits[SOUTH] = {ctx->width / 2, ctx->height - 1};
  ctx->exits[WEST] = {0, ctx->height / 2};
  return ctx;
}

void addEdge(vector<pair<int, int>> adj[], int u, int v, int wt) {
  adj[u].push_back(make_pair(v, wt));
  adj[v].push_back(make_pair(u, wt));
}

void generate_graph(std::unique_ptr<PhysicalRoomMapCtx> &ctx) {
  ll count = 0;
  for (ll j = 0; j < ctx->height; j++) {
    for (ll i = 0; i < ctx->width; i++) {
      auto c = ctx->input.at(j).at(i);
      if (c != '#') {
        count++;
      }
    }
  }

  ctx->vertexes.resize(count);
  ll id = 0;

  for (ll j = 0; j < ctx->height; j++) {
    for (ll i = 0; i < ctx->width; i++) {
      auto c = ctx->input.at(j).at(i);
      if (c != '#') {
        Vertex *v = &ctx->vertexes[id];
        v->coord = {i, j};
        v->id = id;
        ctx->toc[{i, j}] = v;
        id++;
      }
    }
  }

  ll vertex = ctx->vertexes.size() * ctx->vertexes.size();
  ctx->adj = std::make_unique<std::vector<pair<int, int>>[]>(vertex);
}

void connect_graph(std::unique_ptr<PhysicalRoomMapCtx> &ctx) {
  for (ll v1_idx = 0; v1_idx < ctx->vertexes.size() - 1; v1_idx++) {
    for (ll v2_idx = v1_idx + 1; v2_idx < ctx->vertexes.size(); v2_idx++) {
      auto &v1 = ctx->vertexes[v1_idx];
      auto &v2 = ctx->vertexes[v2_idx];
      auto [x1, y1] = v1.coord;
      auto [x2, y2] = v2.coord;
      if (x1 == x2) {
        bool found_stone = false;
        for (ll y = std::min(y1, y2); y <= std::max(y1, y2); y++) {
          if (ctx->input.at(y).at(x1) == '#') {
            found_stone = true;
            break;
          }
        }
        if (!found_stone) {
          addEdge(ctx->adj.get(), v1.id, v2.id, abs(y1 - y2));
        }
      } else if (y1 == y2) {
        bool found_stone = false;
        for (ll x = std::min(x1, x2); x <= std::max(x1, x2); x++) {
          if (ctx->input.at(y1).at(x) == '#') {
            found_stone = true;
            break;
          }
        }
        if (!found_stone) {
          addEdge(ctx->adj.get(), v1.id, v2.id, abs(x1 - x2));
        }
      }
    }
  }
}

using RecursiveTOCKey = std::tuple<ll, ll, Exit>;

struct RecursiveRoomMapCtx {
  RoomPlan input;
  ll height;
  ll width;

  std::vector<Vertex> vertexes;
  std::map<RecursiveTOCKey, Vertex *> toc;

  std::unique_ptr<std::vector<pair<int, int>>[]> adj;
};

std::unique_ptr<RecursiveRoomMapCtx> create_recursive_context(RoomPlan input) {
  auto ctx = std::make_unique<RecursiveRoomMapCtx>();
  ctx->height = input.size();
  ctx->width = input.at(0).size();
  ctx->input = std::move(input);
  return ctx;
}

void generate_graph(std::unique_ptr<RecursiveRoomMapCtx> &ctx) {
  ll count = 0;
  count = (ctx->width) * (ctx->height) * 4;
  // for every room we create 4 vertices corresponding to its 4 exits

  ctx->vertexes.resize(count);
  ll id = 0;
  for (ll j = 0; j < ctx->height; j++) {
    for (ll i = 0; i < ctx->width; i++) {
      for (Exit e : {Exit::NORTH, Exit::SOUTH, Exit::EAST, Exit::WEST}) {
        Vertex *v = &ctx->vertexes[id];
        v->coord = {i, j};
        v->id = id;
        ctx->toc[{i, j, e}] = v;
        id++;
      }
    }
  }

  ll vertex = ctx->vertexes.size() * ctx->vertexes.size();
  ctx->adj = std::make_unique<std::vector<pair<int, int>>[]>(vertex);
}
using PhysicalRoomPathKey = std::tuple<char, Exit, Exit>;
using PhysicalRoomPathValue = ll;

void connect_graph(std::unique_ptr<RecursiveRoomMapCtx> &ctx,
                   const std::map<PhysicalRoomPathKey, PhysicalRoomPathValue>
                       &physical_room_paths) {
  for (ll j = 0; j < ctx->height; j++) {
    for (ll i = 0; i < ctx->width; i++) {

      auto room_id = ctx->input.at(j).at(i);

      auto get_neighbor = [](ll i, ll j,
                             Exit exit) -> std::tuple<ll, ll, Exit> {
        if (exit == Exit::NORTH) {
          return {i, j - 1, Exit::SOUTH};
        } else if (exit == Exit::SOUTH) {
          return {i, j + 1, Exit::NORTH};
        } else if (exit == Exit::EAST) {
          return {i + 1, j, Exit::WEST};
        } else if (exit == Exit::WEST) {
          return {i - 1, j, Exit::EAST};
        }
        return {i, j, exit}; // default case, should not happen
      };

      for (auto exit_from :
           {Exit::NORTH, Exit::SOUTH, Exit::EAST, Exit::WEST}) {
        for (auto exit_to :
             {Exit::NORTH, Exit::SOUTH, Exit::EAST, Exit::WEST}) {
          if (exit_from == exit_to)
            continue;

          // connect own exits within the same room
          addEdge(ctx->adj.get(), ctx->toc[{i, j, exit_from}]->id,
                  ctx->toc[{i, j, exit_to}]->id,
                  physical_room_paths.at({room_id, exit_from, exit_to}));

          // connect to neighboring room's corresponding exit if it exists
          // cost = 1
          auto [n_from_i, n_from_j, n_from_exit] =
              get_neighbor(i, j, exit_from);
          if (auto neighbor_from_it =
                  ctx->toc.find({n_from_i, n_from_j, n_from_exit});
              neighbor_from_it != ctx->toc.end()) {
            addEdge(ctx->adj.get(), ctx->toc[{i, j, exit_from}]->id,
                    ctx->toc[{n_from_i, n_from_j, n_from_exit}]->id, 1);
          }

          auto [n_to_i, n_to_j, n_to_exit] = get_neighbor(i, j, exit_to);
          if (auto neighbor_to_it = ctx->toc.find({n_to_i, n_to_j, n_to_exit});
              neighbor_to_it != ctx->toc.end()) {
            addEdge(ctx->adj.get(), ctx->toc[{i, j, exit_to}]->id,
                    ctx->toc[{n_to_i, n_to_j, n_to_exit}]->id, 1);
          }
        }
      }
    }
  }
}

// https://www.geeksforgeeks.org/dijkstras-shortest-path-algorithm-using-priority_queue-stl/
using namespace std;
#define INF 0x3f3f3f3f
// iPair ==> Integer Pair
typedef pair<int, int> iPair;

// Prints shortest paths from src to all other vertices
int shortestPath(std::unique_ptr<std::vector<pair<int, int>>[]> &adj, int V,
                 int src, int target) {
  // Create a priority queue to store vertices that
  // are being preprocessed. This is weird syntax in C++.
  // Refer below link for details of this syntax
  // http://geeksquiz.com/implement-min-heap-using-stl/
  priority_queue<iPair, vector<iPair>, greater<iPair>> pq;

  // Create a vector for distances and initialize all
  // distances as infinite (INF)
  vector<int> dist(V, INF);

  // Insert source itself in priority queue and initialize
  // its distance as 0.
  pq.push(make_pair(0, src));
  dist[src] = 0;

  /* Looping till priority queue becomes empty (or all
  distances are not finalized) */
  while (!pq.empty()) {
    // The first vertex in pair is the minimum distance
    // vertex, extract it from priority queue.
    // vertex label is stored in second of pair (it
    // has to be done this way to keep the vertices
    // sorted distance (distance must be first item
    // in pair)
    int u = pq.top().second;
    pq.pop();

    // Get all adjacent of u.
    for (const auto &[v, weight] : adj[u]) {
      // If there is shorted path to v through u.
      if (dist[v] > dist[u] + weight) {
        // Updating distance of v
        dist[v] = dist[u] + weight;
        pq.push(make_pair(dist[v], v));
      }
    }
  }

  // Print shortest distances stored in dist[]
  //        printf("Vertex Distance from Source\n");
  //        for (int i = 0; i < V; ++i)
  //            printf("%d \t\t %d\n", i, dist[i]);

  return dist[target];

                 }

  void calculate_distance_on_recursive_room(std::map<char, std::tuple<RoomPlan, RoomPlan>> &input, const std::map<PhysicalRoomPathKey, PhysicalRoomPathValue> &physical_room_paths) {

  // for every recursive room store the shortest path from exit <0,ll> (west) to
  // exit <width-1,ll> (east)
  using RecursiveRoomPathKey = std::tuple<char, ll, ll>;
  using RecursiveRoomPathValue = ll;
  std::map<RecursiveRoomPathKey, RecursiveRoomPathValue> recursive_room_paths;
  // shortest path from for every room:  <0,ll> (west) to <width-1,ll> (east),
  // ll distance
  std::map<char, std::tuple<ll, ll, ll>> recursive_room_min_paths_shortest;

  // char room_id = 'T';
  // auto &value = input.at(room_id);

  for (auto &[room_id, value] : input) {
    auto &recursive_room_plan = std::get<0>(value);
    auto recursive_ctx = create_recursive_context(recursive_room_plan);
    generate_graph(recursive_ctx);
    connect_graph(recursive_ctx, physical_room_paths);
    std::vector<RecursiveTOCKey> most_west_exits;
    std::vector<RecursiveTOCKey> most_east_exits;
    std::vector<RecursiveTOCKey> most_north_exits;
    std::vector<RecursiveTOCKey> most_south_exits;

    for (ll j = 0; j < recursive_ctx->height; ++j) {
      most_west_exits.push_back({0, j, Exit::WEST});
      most_east_exits.push_back({recursive_ctx->width - 1, j, Exit::EAST});
    }
    for (ll i = 0; i < recursive_ctx->width; ++i) {
      most_north_exits.push_back({i, 0, Exit::NORTH});
      most_south_exits.push_back({i, recursive_ctx->height - 1, Exit::SOUTH});
    }

    auto find_recursive_exit = [&](const std::vector<RecursiveTOCKey> &exits_from, const std::vector<RecursiveTOCKey> &exits_to) {

      auto from_exit = std::get<2>(exits_from[0]);
      auto to_exit = std::get<2>(exits_to[0]);

      ll min_idx_from;
      ll min_idx_to;
     ll min_path = std::numeric_limits<ll>::max();
     for (ll min_from = 0; min_from < exits_from.size(); ++min_from) {
      for (ll min_to = 0; min_to < exits_to.size(); ++min_to) {
        auto &west_exit_vertex_id =
            recursive_ctx->toc[exits_from[min_from]]->id;
        auto &east_exit_vertex_id =
            recursive_ctx->toc[exits_to[min_to]]->id;
        auto distance =
            shortestPath(recursive_ctx->adj, recursive_ctx->vertexes.size(),
                         west_exit_vertex_id, east_exit_vertex_id);

       if (distance < min_path) {
          min_path = distance;
          min_idx_from = min_from;
          min_idx_to = min_to;
        }
      }
    }
        std::cout << "Room " << room_id << " minimum path from " << from_exit << " exit "
              << min_idx_from << " to " << to_exit << " exit " << min_idx_to
              << " distance: " << min_path << std::endl;
    };

    std::vector<RecursiveTOCKey>* all_possible_exits[] = {&most_west_exits, &most_east_exits, &most_north_exits, &most_south_exits};
    for (ll i = 0; i < 4; ++i) {
      for (ll j = 0; j < 4; ++j) {
        if (i != j) {
          find_recursive_exit(*all_possible_exits[i], *all_possible_exits[j]);
        }
      }
    }


   }
  }


  std::tuple<RoomPlan, RoomPlan> expand(const std::tuple<RoomPlan, RoomPlan> &value, const std::map<char, std::tuple<RoomPlan, RoomPlan>> &original_map) {
    auto& recursive_room_plan = std::get<0>(value);
    auto &physical_room_plan = std::get<1>(value);

    ll ORIGINAL_HEIGHT = std::get<0>(original_map.at('T')).size();
    ll ORIGINAL_WIDTH = std::get<0>(original_map.at('T')).at(0).size();

    ll HEIGHT = recursive_room_plan.size();
    ll WIDTH = recursive_room_plan[0].size();

    RoomPlan new_recursive_room_plan(HEIGHT * ORIGINAL_HEIGHT, std::string(WIDTH*ORIGINAL_WIDTH, '?'));
    RoomPlan new_physical_room_plan(HEIGHT * ORIGINAL_HEIGHT, std::string(WIDTH*ORIGINAL_WIDTH, '?'));

    for (ll j = 0; j < HEIGHT; ++j) {
      for (ll i = 0; i < WIDTH; ++i) {

        auto room_id = recursive_room_plan[j][i];
        auto &[sub_recursive_room_plan, sub_physical_room_plan] = original_map.at(room_id);

        for (ll jj = 0; jj < ORIGINAL_HEIGHT; ++jj) {
          for (ll ii = 0; ii < ORIGINAL_WIDTH; ++ii) {
            new_recursive_room_plan[j * ORIGINAL_HEIGHT + jj][i * ORIGINAL_WIDTH + ii] = sub_recursive_room_plan[jj][ii];
            new_physical_room_plan[j * ORIGINAL_HEIGHT + jj][i * ORIGINAL_WIDTH + ii] = sub_physical_room_plan[jj][ii];
          }
        }

      }
    }

    return std::tuple<RoomPlan, RoomPlan>{std::move(new_recursive_room_plan), std::move(new_physical_room_plan)};
  }

decltype(input_test) input_real;
auto &input = input_test;
// auto &input = input_real;
} // namespace

int main() {
  ll result0 = 0;
  ll result1 = 0;

std::map<PhysicalRoomPathKey, PhysicalRoomPathValue> physical_room_paths;

  for (auto &[room_id, value] : input) {
    auto &physical_room_plan = std::get<1>(value);
    auto ctx = create_context(physical_room_plan);
    generate_graph(ctx);
    connect_graph(ctx);
    constexpr std::array<Exit, 4> exits = {Exit::NORTH, Exit::EAST, Exit::SOUTH,
                                           Exit::WEST};
    for (ll i = 0; i < exits.size(); ++i) {
      for (ll j = 0; j < exits.size(); ++j) {
        if (i == j)
          continue;
        auto src_exit = exits[i];
        auto dst_exit = exits[j];
        auto src_vertex_id = ctx->toc[ctx->exits[src_exit]]->id;
        auto dst_vertex_id = ctx->toc[ctx->exits[dst_exit]]->id;
        auto distance = shortestPath(ctx->adj, ctx->vertexes.size(),
                                     src_vertex_id, dst_vertex_id);

        std::cout << "Room " << room_id << " from " << src_exit << " to "
                  << dst_exit << " distance: " << distance << std::endl;

        physical_room_paths[{room_id, src_exit, dst_exit}] = distance;
      }
    }
  }

  auto room_layout = input;

  // for (ll iteration = 0; iteration < 3; ++iteration) {
    // std::cout << "------------------" << iteration << std::endl;

    calculate_distance_on_recursive_room(room_layout, physical_room_paths);

    // expand room layout for the next iteration

  //   std::map<char, std::tuple<RoomPlan, RoomPlan>> new_room_layout = room_layout;
  //   for (auto &[room_id, value] : room_layout) {
  //     new_room_layout[room_id] = expand(value, input);
  //   }

  //   room_layout = std::move(new_room_layout);
  // }

  myprint(result0);
  myprint(result1);
  return 0;
}
