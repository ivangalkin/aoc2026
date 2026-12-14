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

namespace {

const std::string EXAMPLE = R"(Room "T":

92tt9
2929t
TTt2T
ttt29
99t9t

##.##
##..#
..#..
#...#
##.##


Room "t":

t9tt9
9t2tt
t9t9t
tt22t
9tt29

##.##
##..#
..#..
#..##
##.##


Room "9":

92229
ttt9t
t2ttt
t9t29
9tt9t

##.##
###.#
..#..
#.###
##.##


Room "2":

92299
222t2
222t2
9t222
29229

##.##
#..##
..#..
##..#
##.##
)";

using RoomId = char;
using RoomPlan = std::vector<std::string>;
enum Exit { NORTH, EAST, SOUTH, WEST };
constexpr std::array<Exit, 4> ALL_EXITS{{NORTH, EAST, SOUTH, WEST}};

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

// {i j Exit}
using RoomExitPos = std::tuple<ll, ll, Exit>;
using AllRoomExits = std::array<RoomExitPos, 4>;

struct Room {
  RoomId room_id;
  RoomPlan recursive_room_plan;
  RoomPlan mundane_room_plan;

  ll room_height;
  ll room_width;

  bool is_mundane_wall(ll i, ll j) const {
    assert(i >= 0 && i < room_width && j >= 0 && j < room_height);
    return recursive_room_plan[j][i] == '#';
  }

  ll count_non_walls() const {
    ll count = 0;
    for (ll j = 0; j < room_height; ++j) {
      for (ll i = 0; i < room_width; ++i) {
        if (!is_mundane_wall(i, j)) {
          ++count;
        }
      }
    }
    return count;
  }

  AllRoomExits get_exits() const {
    ASSERT_EQ(room_height % 2, 1);
    for (ll j = 0; j < room_height; ++j) {
      char expected_char = (j == room_height / 2) ? '.' : '#';
      ASSERT_EQ(mundane_room_plan[j][0], expected_char);
      ASSERT_EQ(mundane_room_plan[j][room_width - 1], expected_char);
    }
    ASSERT_EQ(room_width % 2, 1);
    for (ll i = 0; i < room_width; ++i) {
      char expected_char = (i == room_width / 2) ? '.' : '#';
      ASSERT_EQ(mundane_room_plan[0][i], expected_char);
      ASSERT_EQ(mundane_room_plan[room_height - 1][i], expected_char);
    }

    return AllRoomExits{{{0, room_height / 2, WEST},
                         {room_width / 2, 0, NORTH},
                         {room_width - 1, room_height / 2, EAST},
                         {room_width / 2, room_height - 1, SOUTH}}};
  }

  friend std::ostream &operator<<(std::ostream &os, const Room &room) {
    os << "Room \"" << room.room_id << "\":\n";
    for (const auto &line : room.recursive_room_plan) {
      os << line << "\n";
    }
    os << "\n";
    for (const auto &line : room.mundane_room_plan) {
      os << line << "\n";
    }
    return os;
  }

  auto operator<=>(const Room &o) const { return room_id <=> o.room_id; }
};

struct Rooms {
  std::vector<Room> rooms;

  void parse(const std::string &str) {
    std::istringstream iss{str};
    parse(iss);
  }

  void parse(std::filesystem::path path) {
    std::ifstream ifs{path};
    parse(ifs);
  }

  void parse(std::istream &is) {

    Room current_room;
    constexpr std::string_view room_start_marker = "Room \"";

    auto add_current_room = [&]() {
      if (!current_room.recursive_room_plan.empty()) {
        ASSERT_EQ(current_room.recursive_room_plan.size(),
                  current_room.mundane_room_plan.size());

        current_room.room_height = current_room.recursive_room_plan.size();
        current_room.room_width = current_room.recursive_room_plan[0].size();
        for (ll j = 0; j < current_room.room_height; ++j) {
          ASSERT_EQ(current_room.recursive_room_plan[j].size(),
                    current_room.room_width);
          ASSERT_EQ(current_room.mundane_room_plan[j].size(),
                    current_room.room_width);
        }

        rooms.push_back(current_room);

        current_room.room_id = '?';
        current_room.room_height = 0;
        current_room.room_width = 0;
        current_room.mundane_room_plan.clear();
        current_room.recursive_room_plan.clear();
      }
    };

    RoomPlan *current_plan = nullptr;
    for (std::string line; std::getline(is, line);) {
      if (line.starts_with(room_start_marker)) {
        add_current_room();

        current_room.room_id = line.at(room_start_marker.size());
        ASSERT_EQ(line.at(room_start_marker.size() + 1), '"');

        current_plan = nullptr;
        continue;
      }
      if (!line.empty()) {
        current_plan->push_back(line);
      } else if (current_plan == nullptr) {
        current_plan = &current_room.recursive_room_plan;
      } else if (current_plan == &current_room.recursive_room_plan) {
        current_plan = &current_room.mundane_room_plan;
      }
    }
    add_current_room();

    std::sort(rooms.begin(), rooms.end());
  }

  [[nodiscard]] Room &get_room(RoomId room_id) {
    auto it =
        std::lower_bound(rooms.begin(), rooms.end(), room_id,
                         [](const Room &a, RoomId b) { return a.room_id < b; });
    if (it != rooms.end() && it->room_id == room_id) {
      return *it;
    }
    throw std::out_of_range("Room not found");
  }
};

constexpr ll INF = 0x3f3f3f3f3f3f3f3f;

// Coordinate of a vertex in the room is not really needed, TOC is enough to
// locate it. However that's the code which I always use for generating the graph
// out of the room layout.
struct Vertex {
  ll id;
  std::tuple<ll, ll> coord;
};

void addEdgeOneDirection(vector<pair<ll, ll>> adj[], ll u, ll v, ll wt) {
  adj[u].push_back(make_pair(v, wt));
}

void addEdge(vector<pair<ll, ll>> adj[], ll u, ll v, ll wt) {
  adj[u].push_back(make_pair(v, wt));
  adj[v].push_back(make_pair(u, wt));
}

struct MundaneRoomMapCtx {
  const Room *room;

  std::vector<Vertex> vertexes;
  std::map<std::tuple<ll, ll>, Vertex *> toc;

  std::unique_ptr<std::vector<pair<ll, ll>>[]> adj;

  Vertex *get_exit(RoomExitPos exit) {
    auto [i, j, _] = exit;
    return toc.at({i, j});
  }
};

std::unique_ptr<MundaneRoomMapCtx> create_mundane_context(Room *room) {
  auto ctx = std::make_unique<MundaneRoomMapCtx>();
  ctx->room = room;
  ASSERT_EQ(room->room_height % 2, 1);
  ASSERT_EQ(room->room_width % 2, 1);
  return ctx;
}

void generate_graph(std::unique_ptr<MundaneRoomMapCtx> &ctx) {
  ll count = ctx->room->count_non_walls();

  ctx->vertexes.resize(count);
  ll id = 0;

  for (ll j = 0; j < ctx->room->room_height; j++) {
    for (ll i = 0; i < ctx->room->room_width; i++) {
      if (!ctx->room->is_mundane_wall(i, j)) {
        Vertex *v = &ctx->vertexes[id];
        v->coord = {i, j};
        v->id = id;
        ctx->toc[{i, j}] = v;
        id++;
      }
    }
  }

  ll adj_number = ctx->vertexes.size() * ctx->vertexes.size();
  ctx->adj = std::make_unique<std::vector<pair<ll, ll>>[]>(adj_number);
}

void connect_graph(std::unique_ptr<MundaneRoomMapCtx> &ctx) {
  const RoomPlan &room_plan = ctx->room->mundane_room_plan;
  for (ll v1_idx = 0; v1_idx < ctx->vertexes.size() - 1; v1_idx++) {
    for (ll v2_idx = v1_idx + 1; v2_idx < ctx->vertexes.size(); v2_idx++) {
      auto &v1 = ctx->vertexes[v1_idx];
      auto &v2 = ctx->vertexes[v2_idx];
      auto [x1, y1] = v1.coord;
      auto [x2, y2] = v2.coord;
      if (x1 == x2) {
        bool found_stone = false;
        for (ll y = std::min(y1, y2); y <= std::max(y1, y2); y++) {
          if (room_plan.at(y).at(x1) == '#') {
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
          if (room_plan.at(y1).at(x) == '#') {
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

struct RecursiveRoomMapCtx {
  Room *room;

  std::vector<Vertex> vertexes;
  std::map<RoomExitPos, Vertex *> toc;

  std::unique_ptr<std::vector<pair<ll, ll>>[]> adj;
};

std::unique_ptr<RecursiveRoomMapCtx> create_recursive_context(Room *room) {
  auto ctx = std::make_unique<RecursiveRoomMapCtx>();
  ctx->room = room;
  return ctx;
}

void generate_graph(std::unique_ptr<RecursiveRoomMapCtx> &ctx) {
  // This took quite a while to figure out, but recursive expansion
  // can be considered a sort of fractal or zoom-in on previous layout.

  // E.g. the physical (mundane) layout has walls, meaning that
  // the path from one exit to another exit respects this topology.
  // If we do a recursive expansion, the new grid still has the very same
  // physical layout as original (width x height) grid but scaled up to
  // (width * width) x (height * height). Both holes and walls are scaled
  // the same way.

  // On the first iteration cost of moving inside of room 'T'
  // is determined by the mundane layout. On the second iteration we run the
  // the very same shape but cost of every step equals the cost determined by
  // the previous iteration.

  // E.g. here we don't need vertex on every cell of the recursive room plan.
  // We know that they match with the physical layout and walls don't have
  // any connections.

  ll count = ctx->room->count_non_walls();
  // Nr of vertexes per non-wall cell is 4 (one for each exit).
  ctx->vertexes.resize(count * 4);

  ll id = 0;
  for (ll j = 0; j < ctx->room->room_height; j++) {
    for (ll i = 0; i < ctx->room->room_width; i++) {
      if (ctx->room->is_mundane_wall(i, j)) {
        continue;
      }
      for (Exit e : ALL_EXITS) {
        Vertex *v = &ctx->vertexes[id];
        v->coord = {i, j};
        v->id = id;
        ctx->toc[{i, j, e}] = v;
        id++;
      }
    }
  }

  ll adj_number = ctx->vertexes.size() * ctx->vertexes.size();
  ctx->adj = std::make_unique<std::vector<pair<ll, ll>>[]>(adj_number);
}

// Key used to map the distance (value) required to move in the room (RoomId)
// between two exits (Exit, Exit).
using PhysicalRoomPathKey = std::tuple<RoomId, Exit, Exit>;

void connect_graph(
    std::unique_ptr<RecursiveRoomMapCtx> &ctx,
    const std::map<PhysicalRoomPathKey, ll> &physical_room_paths) {

  // The grid connection is straightforward: each cell connects its own exits.
  // If those exits have neighboring cells, we connect the neighboring exits.
  // The price of passing between exits adds one more step.

  // The trick is to update the destance between the room's exits every
  // iteration. All paths always have the same shape regarless of iteration but
  // the single steps become more expensive because the cell got expanded during
  // the previous run. We update the map with prices every iteration and
  // pass it to the next iteration.

  // So we don't really have to run Dijkstra (remember that all passes are the
  // same and are already known from the mundane room layout). If we would know
  // the exact path (exact cells we step through) we could update their costs
  // directly. But for the sake of simplicity we just update the weights and
  // rerun the algorithm.

  constexpr auto get_neighbors_exit =
      [](ll i, ll j, Exit exit) -> std::tuple<ll, ll, Exit> {
    if (exit == Exit::NORTH) {
      return {i, j - 1, Exit::SOUTH};
    } else if (exit == Exit::SOUTH) {
      return {i, j + 1, Exit::NORTH};
    } else if (exit == Exit::EAST) {
      return {i + 1, j, Exit::WEST};
    } else if (exit == Exit::WEST) {
      return {i - 1, j, Exit::EAST};
    }
    assert(false);
    return {i, j, exit};
  };

  for (ll j = 0; j < ctx->room->room_height; j++) {
    for (ll i = 0; i < ctx->room->room_width; i++) {

      auto referenced_room_id = ctx->room->recursive_room_plan.at(j).at(i);
      // connect to neighboring room's corresponding exit if it exists
      // cost = 1 (one additional door / passage)
      for (auto current_exit : ALL_EXITS) {
        auto [n_from_i, n_from_j, n_from_exit] =
            get_neighbors_exit(i, j, current_exit);
        if (auto neighbor_from_it =
                ctx->toc.find({n_from_i, n_from_j, n_from_exit});
            neighbor_from_it != ctx->toc.end()) {
          // it's enought to add the edge only once because the neigbor
          // will be visited too
          addEdgeOneDirection(ctx->adj.get(),
                              ctx->toc[{i, j, current_exit}]->id,
                              neighbor_from_it->second->id, 1);
        }
      }

      for (ll exit_from_idx = 0; exit_from_idx < ALL_EXITS.size() - 1;
           exit_from_idx++) {
        auto exit_from = ALL_EXITS[exit_from_idx];

        for (ll exit_to_idx = exit_from_idx + 1; exit_to_idx < ALL_EXITS.size();
             exit_to_idx++) {
          auto exit_to = ALL_EXITS[exit_to_idx];
          // connect own exits within the same room
          auto distance_between_own_exits =
              physical_room_paths.at({referenced_room_id, exit_from, exit_to});
          if (distance_between_own_exits != INF) {
            addEdge(ctx->adj.get(), ctx->toc[{i, j, exit_from}]->id,
                    ctx->toc[{i, j, exit_to}]->id,
                    physical_room_paths.at(
                        {referenced_room_id, exit_from, exit_to}));
          }
        }
      }
    }
  }
}

// https://www.geeksforgeeks.org/dijkstras-shortest-path-algorithm-using-priority_queue-stl/
using namespace std;

// iPair ==> Integer Pair
typedef pair<ll, ll> iPair;

// Prints shortest paths from src to all other vertices
ll shortestPath(std::unique_ptr<std::vector<pair<ll, ll>>[]> &adj, ll V, ll src,
                ll target) {
  // Create a priority queue to store vertices that
  // are being preprocessed. This is weird syntax in C++.
  // Refer below link for details of this syntax
  // http://geeksquiz.com/implement-min-heap-using-stl/
  priority_queue<iPair, vector<iPair>, greater<iPair>> pq;

  // Create a vector for distances and initialize all
  // distances as infinite (INF)
  vector<ll> dist(V, INF);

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
    ll u = pq.top().second;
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
  //        for (ll i = 0; i < V; ++i)
  //            printf("%d \t\t %d\n", i, dist[i]);

  return dist[target];
}

// See the comments above about the mapping between physical room paths and
// recursive room paths. De-facto we rerun the same Dijkstra as in the mundane
// room plans but the costs got updated in each iteration.
//
// Alternative approach:
// 1. find the exact path between all exits inside of every room based on
// mundane room layout (for every IDx EXITy to EXITz)
// 2. non-expanded length in T (WEST to EAST) == sum snippets (ID0 EXIT0 to
// EXIT1), (ID1 EXIT2 to EXIT3) etc.
// 3. do the expansion: the desired shape of T traversal still includes all
// those ID0, ID1 in the same order and the same relative position (because the
// physical layout didn't change, e.g. walls expanded to walls)
//    Difference: now it's not a single step (like in step 1, step through the
//    mundane room layout) but we have to step the same shape through the
//    recursive layout and collect path steps (ID0 EXIT0 to EXIT1), (ID1 EXIT0
//    to EXIT1) as a chain of recursive references.
// 4. Every such a snippet was already calculated at step 1. We sum physical
// steps together for every (IDx EXITy to EXITz) snippet.
// 5. Next expansions still have the same snippets but the cost must be updated
// based on the previously calculated physical steps. etc.
//
// Improvement: we know
// exact paths at the first step and just re-sum them for every iteration. In
// contrast to my approach: calculates the Dijkstra on every iteration: first
// with mundane room layout (where cost of a stap == 1), after that over
// recursive layout (cost changed from 1 to whatever was calculated for (IDx
// EXITy to EXITz) before). Search over recursive layout with updated costs runs
// 8 times.

ll calculate_distance_on_recursive_rooms(
    Rooms &rooms, const std::map<PhysicalRoomPathKey, ll> &physical_room_paths,
    ll nr_iterations) {

  auto expanded_physical_room_paths = physical_room_paths;
  std::map<PhysicalRoomPathKey, ll> new_expanded_physical_room_paths;

  for (ll iteration = 0; iteration <= nr_iterations; ++iteration) {
    for (Room &room : rooms.rooms) {
      auto ctx = create_recursive_context(&room);
      generate_graph(ctx);
      connect_graph(ctx, expanded_physical_room_paths);

      auto exits = room.get_exits();
      for (ll i = 0; i < exits.size() - 1; ++i) {
        for (ll j = i + 1; j < exits.size(); ++j) {
          auto src_pos = exits[i];
          auto dst_pos = exits[j];
          auto src_exit = std::get<2>(src_pos);
          auto dst_exit = std::get<2>(dst_pos);

          // skip recursive calculation if the physical path is known to be
          // non-existent (INF)
          if (physical_room_paths.at({room.room_id, src_exit, dst_exit}) ==
              INF) {
            new_expanded_physical_room_paths[{room.room_id, src_exit,
                                              dst_exit}] = INF;
            new_expanded_physical_room_paths[{room.room_id, dst_exit,
                                              src_exit}] = INF;
            continue;
          }

          auto src_vertex_id = ctx->toc[src_pos]->id;
          auto dst_vertex_id = ctx->toc[dst_pos]->id;
          auto distance = shortestPath(ctx->adj, ctx->vertexes.size(),
                                       src_vertex_id, dst_vertex_id);

          new_expanded_physical_room_paths[{room.room_id, src_exit, dst_exit}] =
              distance;
          new_expanded_physical_room_paths[{room.room_id, dst_exit, src_exit}] =
              distance;
        }
      }
    }
    expanded_physical_room_paths = new_expanded_physical_room_paths;

    std::cout << "Iteration " << iteration << ": "
              << expanded_physical_room_paths.at({'T', Exit::WEST, Exit::EAST})
              << std::endl;
  }

  return expanded_physical_room_paths.at({'T', Exit::WEST, Exit::EAST});
}

ll calculate_distance_on_mundane_and_recursive_rooms(Rooms &rooms) {

  std::map<PhysicalRoomPathKey, ll> physical_room_paths;

  for (auto &room : rooms.rooms) {
    auto ctx = create_mundane_context(&room);
    generate_graph(ctx);
    connect_graph(ctx);

    auto exits = room.get_exits();
    for (ll i = 0; i < exits.size() - 1; ++i) {
      for (ll j = i + 1; j < exits.size(); ++j) {
        auto src_pos = exits[i];
        auto dst_pos = exits[j];
        auto src_exit = std::get<2>(src_pos);
        auto dst_exit = std::get<2>(dst_pos);
        auto src_vertex_id = ctx->get_exit(src_pos)->id;
        auto dst_vertex_id = ctx->get_exit(dst_pos)->id;
        auto distance = shortestPath(ctx->adj, ctx->vertexes.size(),
                                     src_vertex_id, dst_vertex_id);

        physical_room_paths[{room.room_id, src_exit, dst_exit}] = distance;
        physical_room_paths[{room.room_id, dst_exit, src_exit}] = distance;
      }
    }
  }

  return calculate_distance_on_recursive_rooms(rooms, physical_room_paths, 8);
}

} // namespace

int main() {
  ll result0 = 0;
  ll result1 = 0;

  Rooms rooms_exmaple;
  rooms_exmaple.parse(EXAMPLE);

  result0 = calculate_distance_on_mundane_and_recursive_rooms(rooms_exmaple);
  myprint(result0);
  ASSERT_EQ(result0, 19472200); // Replace 8 with the expected result for the
                                // example input if different

  Rooms rooms_real;
  rooms_real.parse(std::filesystem::path(CMAKE_SOURCE_DIR "/12.txt"));
  result1 = calculate_distance_on_mundane_and_recursive_rooms(rooms_real);
  myprint(result1);
  ASSERT_EQ(result1, 904690662860112);

  return 0;
}
