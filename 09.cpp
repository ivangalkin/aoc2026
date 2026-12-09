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
  using CoordT = int16_t;
  CoordT x, y;
  template <typename T, typename U>
  constexpr Point(T t, U u)
      : x(static_cast<CoordT>(t)), y(static_cast<CoordT>(u)) {}
  auto operator<=>(const Point &) const = default;
  Point operator+(const Point &o) const { return {x + o.x, y + o.y}; }
  Point operator-(const Point &o) const { return {x - o.x, y - o.y}; }
  friend std::ostream &operator<<(std::ostream &os, const Point &p) {
    return os << "(" << p.x << ", " << p.y << ")";
  }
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

constexpr std::string_view input_real[] = {
    "#......#...........--.........#....F.......#.....#.......F.F.........F...."
    "....F.....F..7.......#..#....#...7......7..#..#.....-...-...-.#...",
    "...--.......J.L-...-.|.|.7..-...|.|..7F7.J...F......J|.||...|.-.-.-7..|.."
    "L--7....J....|...L.7.....7.|.L...7....FJ|L.L..L...-.-..-..F.L......",
    "......F-..7.7.#..-.........F.#.....F......J.7.#.F.|....||.....F..-..-..J.."
    ".FJ|.J....|..L.|.-..#.F-..|...#...|...-....J..||...#F7.......7L.|.",
    "#LJ..-...#.J..7....|.-..--.......|....-7....|....#...-...JL.F..|L.|F-....-"
    "....L..|.|..|....-7.........L......F.7....F...L.........-.|.#..|..",
    "...-..-.|....7..--J..-J|..#.|.|...|.|....F....-....L..#L...-JF..7..J...|.."
    "..JL.#....J.JL....JL....J..L...7|||.#.......J..F..FJ|.-.-..|.-J..|",
    "L....L.7..F.#L-....F-...J..J.J.......7..|..7.J..|...-.....L.......-......"
    "L.......|.7....-.L-........#..........7.7..-..J.....-.L...7........",
    ".-.J..#.|..##....#...-...J..F....L7L..|.....F7.7.|...7|.L......L7.-.F.LJ.."
    ".J.7#L..#..F7#....#|....7F...#..|L7.J..|.L..F.L.-......J..|..--.L7",
    ".......J..L.....#..#..7.-.#........F.|.|.|.7..-.|...|...7#.L.......|..-."
    "7F.F....J..|...F.|.L..LJ.J...|...L.....L....7.J.....|F--.#|L.|.F....",
    "F.-..-J..-.|L.......-.....FJ.J..-J..7..........F..|..|.F.......|#.J.-..7.."
    "...7||....7.......-......|..|.7.........-.....--.L....J.....L.L..|",
    "........F....J..L7.L...7||..F..L...#.-7..F..L...#|..F...#|.J#.....--....#."
    "J.F...|.7#..7#.L...|L..L..-..#..|F....|L..F..#....#FJL.JF..-.#.-J.",
    "#L.L.F.|...-....F..7......F...F7.L7.-.......F.J........L.....7.7....7.|.."
    "L...7L....7.......|...7..F...|.7...-.|L...J.FJ..........-J#.......|",
    "........F.-..-.L.F..F...7..-.......L..-7..|.....7...F.|..-..|.#.7.J..|.JL."
    "|.#...F7....F7.J#...J.FJ...7.|.L.......L-.J..L..JLJ..#....#.7.F...",
    "L...|.7#.-........|...-.....J.J||..#F-......7|.......#....7#...7....#.7..."
    "....#..LJ#....J..F.L....JL..||L....F.#|......#.....JF....L...|...|",
    ".J.J..|.-...-..7F..|.-...|.......7L7L..||.F-....L.|...JL......|...J|.7|.F."
    "#.....L..#..L.#.|.7...7L.......F.|...F...--7#..-.|...LJ.7.J..J#..|",
    "L-.....L-.|..--...7.#..7.|F.#|.......|..L...FJL..#...J..-.#L7|..-..LJ....."
    "7..L..--..JF........-...7#|..#..F...|...-..L..-...J.7....J........",
    "...JL.|.....-......L.......L..LJ.-JF...|..-J..7...J.J..F...7..F......---."
    "F.#.-....#...L..J|.7F...-.......|.--...JL.7L.J..#.F.J..F...|...JFJ|",
    "L.....|......-7.--..L..L.|L.-.-.....#||......#...J........||..|.|.7.7..-.."
    "F...|F..F.#...7.....#F...|..F.F.#...F.......#..FJ.7..#.|.L..#.....",
    "..F.#.|F-..|F..|.-...J.-...-....J..7...J...|..J.-..L.#.FJF...|....|..L..F."
    "....J.-......7.....J..||...7...F.||..F7.-7.|.....7..L.....7|.....|",
    ".|........L..7..L..7L.#...L..|.........F.F-..L...-7.7......|..J..........."
    "-..F....|..L...F.||.....7.....|.....|...7...JF.-JL.|.J|..7|....F..",
    "|...L7...F7.......J...7.7|.7..F..F...7......JF.......L.F.FJ.|....|..F--.|."
    "....----...-.F...J.|..##.........|F-.|.7..--..#...F..7.L....F....7",
    ".||....7#.|...-..#...7.F.....L.L..-...JF.|....7..F....|.7..|...-..F7|....-"
    ".-...--...L...L...J..-..7F.....||...#.7.|...7...7..7.....7..|..F..",
    "|...-7...J...L..|...7.|.7..J..-....J.7..#.L.|#.F.......F..J|L....L.......-"
    ".......7F-7F.F..L-..F..|.....L7..|...7.|...F.........7..F..F.LJ..J",
    "..F....7L....F.....7...-....F...J.--.J.....F..J..7#.|...#L7...L.F.F-...J.."
    "F-...--...........J..LJ.|..-7.....L.J.J..|.J#...|.|...7#L7|.......",
    "|L..JF-..J.|...J..7......|.|..L...-.-..|....F..........JF...J..J.|....F.."
    "L...L...#.L...7FJL...L...|.J..|...|.-.-..7....|.....|L-.....J..|..J",
    "L......#L7...-...7..-.--.....L.F.L.7.-..|.FJ.7...7L..7...||.....J..#.|.7F."
    ".....-..J..7F.L7..J..|.7..7.......L.-....7..J|..|.|...#.-.........",
    ".7F.|..F..L....--..7.7....F.-.|..F.JL.......#.7.J...-.F.|....7.7.-....#.."
    "F..J.7..L..#..#...7....#...JFJL.J.|...J..#..#...-...LJL.F..J..-.7..",
    "..|L.L.....LJ.7.-.J.....J.J#......#..|..LJF..7|....L...F.|.F..F...7....F.."
    ".J.-...7#F.|L..7....|..|....-......-.7.J.7.......-.-..|.--....-..|",
    ".|L....#F...-J....F7F.-...--.F.F7..........FJ.....#..|....JL...F....J....-"
    "-..-..F...|..|F...|..F.|...#....F...-.#.J..|...JF.7....F....F7.7|.",
    "|..7|.F..L.F..--J.......--..-.L...|F.#|.7.J..||.-.F.........-J...F......#."
    "....||.#.7|....F7L..JL..L.F...L7.F...-.....J.....F..|F7L......||.|",
    ".|..|..|.7...-....||F..7#..#....|...F7...#.-.....#.--....|#...|F..L..|...."
    "||.L......|.F-7|...-......||.|..........J|...F..F.FJ....--..J.....",
    "|.J|..|.F..#..F..|..|.JL..L..L.....L..|.F...-7.......#..7...F...#...7|.|"
    "L7..L..L7..7...F...#..#F.JL7|.|.|.--.-..|...J.|..|.#.-..J...F..-.F..",
    ".....|...7|....L..|..-...7F-.....7..7|...L-...|.-J|.|.-..FJ|...|.7F...|..."
    "F..-....-J..7....F....7....L.|....-.............|.7..L.F.|.7..L..J",
    ".JL...|....L........F.F.....-......#.|.LJ.7.L7.......L..7.#..|F.|..L.|.7F."
    "..F.FJF...||.FJ.#...J#.|F.....|.--....7...-.|.#|.|.|....L......#..",
    "#....|..L7L.F.7..||...J|..JL.-.F..-.J.......#L.F.L.||....L.|.....|L..|#..."
    "7..|...-7L...|.....|..|.....|F...-.....7..-..L......|..|.-....J.J.",
    "....F.|.#..J.7.....-....F...#...--.--7F.F.........#....L-..|..|........7##"
    "..|.#|.....|.||#.7FJ...|..L....--.--..F....7..LJ.-.|..-........J..",
    "..-7.#....L.....J.#..-.|.F..F.L...#......L..J..|...|.|....|..J.F.|..|.|..."
    "J.....L...|.....F....|||...|||...-....L..L..F......JF-..L.......J#",
    ".7....|.L7.J.F.-........J....F..JL.L...J|.J..#F...|..J.|||....J.#..L.|..."
    "J..|.|#..|#.||....#FJ....L....|#F..--.......J.FJL.-....#|..-.F.F7F.",
    "|....L.L..L.L....F.F.......L.J...7L--J...|.....F....#.....F....L..7......"
    "7L.||.....F...7|.L.....J.7.|.|.F.F-.--.L..L--....-...-.......JF....",
    "L.......F....7.-..#|..7...F....7.J...F.L...|.|..|.L..J..||.F....7...-.L..."
    "......L.#...#....JF.|F.-.....|.........F......F..7...7.F.7...J.-.J",
    ".-...L....L7|.#..L......F7.--7..L.JF....-.#....#....J....|...||...7#....--"
    "J..-JL.....|.J|....7.......7..#F.J#.J.....#.J..L..F.-J..#.F...L.-.",
    ".--.|.J.7...J...F.F.7.7...#...L.....-....L..7.L.L.L7F.#.7.F......F...FJF.-"
    "7.-.7....J|.|........#.J..-.F......-...L.-..-......#..7..L........",
    "#.7F.|........F-.......-.|F.|..--....7.....-...L....J###.J.-..|...#L7...-."
    ".F.-.L..7....L...#..J...J|.7.7F...-..#..7..7..--..L-....L...F.L7.|",
    ".......F.L..|....J||.......7.F....--..F.L.F...J..7....#.--.-.|.|.L.....F."
    "JL.F7.7..JL.J.FJ...#..L.-..|.#...J...#..#.J#.....7.7........J..F.|.",
    "...7.7.....7|.-........-....L..J....JL.F.#L.-.FJ#.7.7.....F...|.|.-.#.|.7."
    "...|..L....-..#.-.....-.J..|.7...-....L.....J....#..|F.F....FJ....",
    "F.....F.-....L.7..-...F.L.-..F..--.-.....-...|...7.|...|....|#.......J.#.."
    "L......-..|..L.-..L..7....|.|..7....7...L.L-.J..-..J.....L.....J|.",
    "...|.#.....LJ...|L...F..........-.-.---.F.7...7.7...|...|..L..J.7#.F-...7."
    "......L7.|....-.-...F.|FJ|.........#...-.J.....F.L..LJ.-J........|",
    "F.-.L..L.L...L-...#...7F-.7.7|.-...7#...J#...7.|...F.F.L..J.-J...F....J|.."
    "..-.|..J..F....7...L.F......-7.F....7...7..#L.L.........-.L.|...L.",
    ".7...-J......--JF..J.F......|.F...#....--.....L..F....F..#......7..F.#...."
    "JF....L-.7...||...7...#||.......#L-....J.J#....#.|..F7.......-.-..",
    "#L.F...L...-...-.#....-.|F7|.....-....-...#L.F...J...L....J..|...#..#...7."
    ".||.7.......L..7....||.J..-.-..7...|.7..-...F....J#.....|.....F7..",
    ".....7..-..-.-..-.#F7#.-....7#L..--.-..7F...#.FJ..L-..F..J..#...7...7....."
    "L..F.FJ.|L7..-....-..||.J.....J...J...F-...J...J....7L.J|F.|....J#",
    ".-..J.--.......7..F.....F..-...L.....F7...7..J....7...|#L........|...-.-."
    "L.#.....|......F..L..-.....L.L..-...-....7.-....#..||......#..|...#",
    "F.F.--...--.--..L...7.-..F..#||..L-....-....F7.7.....|...L.7..|.J..-....-."
    "L..7.#|......J|...J....-.F...7.--.L..L.-.#..##F.#|L.F-.L7F-7..LJ..",
    "||......7......-...J......7.....L.#..-..7..L........J..7..#....F..|#|..|#."
    ".L..J...-......LJL.J..L--J.7#.......L...-.....J.......L...........",
    "....--.||.F.-.-.7....J|.|#....-.....-.--..L-.7F...--.||.....||..L........#"
    "..JF......F..J......|..F.-J..-.J..--.-J...|.J|..-.J.7...7|.7..|.J.",
    "L7.7.--....F...7...J.-..|.--......-.....#|..-.|....-.....FJ....|...L.J.-.."
    ".L.|.7..7#.--..L.-7.....-..F-.-..7..F.#|.-....|..#.7.-.|..F....L..",
    "....|F.#.7..#L.|.#..#....|..-.F.-J..7L....L..-...L..7.7.-........F-.-.7.-"
    "J....|.-......-......|.F..7..#..J...L......F7.7......-....-..7.JF.7",
    "....J|.....7..........-..|........L7.7.--..F.7.7.....|...#.7..F7#....7...."
    "L.7..#....L-..|L...L...L..-......F....-.......-.F7...J.F...|....7.",
    "#L.....F.F..J.-..-.7|..L..J..-.L.|#....-.#..F.|.....-.....7......||.J.F..."
    ".-..L..7.#..#...L-..-.-..7..F...7..--...7.|...7......#|.F.L..J|..|",
    ".....-.....-..F--.........F.7..-..--J.F..7..L..-.-..F.......J..FJ....J.|.."
    "L.7..J...F.L..FJ...-.#....|L...J.7...7F....#..L...F.#..L....F...F.",
    "L...-..J....L....7F....J...F...........|..#..L.....-.#..7.J...|L.7....|..."
    "7F...#..J.7.....L...L...L-......#.......7L..J......L-..7.J#.......",
    "..7..7...F...#F.-..F.J..|.|.....J..FJF..J..|L.-.---...L-.F..|#.....F...F.."
    "..--..7#..L.#.7...|...7...7L..JL..7|L.-....|......-..-......-.....",
    "..|....FJ......-...........FJ|....7...L...|.....-.....F.#.-..F7F.F..F.|..."
    "....|....|.....|.F.#F-..J|......-7|......|..L-.LJL-.-..-..L.......",
    ".J..J|....|.7.-.-.F7.-...||......FJF7.---...|.7..#.7.-..7...-J....FJ...#|."
    "L.F....F......J...F.......LJ..F.....J#F.#.F7.....7...--..-.--..-.7",
    "..L.FJ..L..#...-.L..J......7L-.L....L..-..-.....L.J......||...|.7..##..F.."
    ".#.....|.-..-..|L..|...---..F....L.#...L......-7#....-.F.........J",
    "F.....#..-..7F-.J......-..#.....-.-...J.7...L..7...LJL..F..J..J#......#..."
    "....J.-...-..-...-J.#.7.7....F..#....F..-..L.....|F.F.L....-7F....",
    ".......7#..J...F.JL.LJF..|..7.-....F......#.......J......F..L....7.L....-."
    ".7.7.-...F......7....JLJ....#L.-...L........L...J.||.....-........",
    "..|..L..........#.........L......|L.|..--..7F.-.#..L...FJ.....|..J.--..7.."
    "..-...-....--..|.J..7...-.7.....-...JL-.JL.L.7L.#L......-..J.J#.J#",
    "L...7...L.7....-..|.|.7F......-.L..7.--...F........7F..|.-J..#..F......||."
    ".....-..F.L.......|...|..-.LJ.L-..7..-....-.-..7.7.-..--.|..-.....",
    "..--.....7....-.L..J.#....7..-.F........7.L.J...7.7.L.....7..7.|.|.|L.J.."
    "L..L.-......--..-.....J..|...7.-.-7..L.#F.F.#....||.7.-.......-7...",
    "...7.7..|.....-J....|.--..J.F...#.7F..7F...-...J.-.|...7...L......|..#.7.."
    ".F.#.7.7......-..F7L..-7.|.|...-..7...-...|..L....-....-.7...-...7",
    "..#.J..L.#|..F...F...J..F....-7|..L..7..##F.-...--...|..F.L.-7|.J.J...J..."
    "..|...-.|..#F..-....J.......#....#.|.7..F..|..-.F....-....F...-..J",
    "F....#..F.J.-.L.#..L.....F......|.....F........J......|............|#...#."
    ".7|L.-...#..JF..7.L..-J|...-.L-.-.|.#..|.......L.|.|...F.F.L.-....",
    "|F-...J..7..F7....L.JL-.7...|..7..#..L.F.|.J#......|..JL.F.L.#.|F....#|..."
    "7...F.--...F..L..J.....|.J..L...-J....J.F7.-.-..7L...J......-.J...",
    ".L..-..J...#|.......F.....J.L-..J...-.7....-..--..L.....#|..-.||.-...7.-.."
    "|..JL.--.-..LJ..-.JL-...7....7F.F.L...........#|....F.--J.|..#..|.",
    "|..F.7L.JF....7.7.#..L.#F.....J...L-...7F...F...7F...F-......J..#.....F.."
    "J..L.......-..........F...L.-J..L...|F.....7.J.-.F.J..#.--J.J..||..",
    ".|.J#.....#...||....|..-.F.FJ...#.....#......F-7|..7...7......F7...-J..--."
    "..---.L.....7.F..J.F...|#.7..F-..-....F..F...-...-.-......--.....#",
    "|....-.|.|.--...#F...|F..J#L...-.J...-.|L-..-....-....|.#.F.....L.-..|#..."
    "...F.#..-7.-......J.-......JL.....--.|.....L-.....7.7F...L........",
    ".JL.7..|..|..F.|....#L.|.....J..-.|...JL-..-.-..-7.-J......-J..J...F...."
    "LJ.J....L..L....7.F......F.-.-....JF..J..#F7..7...J..J....L.F.F.|...",
    "...#....||....L...J#..#.|L7L..--....-J...L..7.......F.L7.-....F7L7..-.7.."
    "7...7.J..J..J|.L....-.7.JF.7...7....#..#..|.|..7.-.F.L-.....#.7..-.",
    ".F....|...|.F....F...........F..-.--.7.....|..L.L-...-......7#.....-.-.L.."
    ".....#...L....F.-...-......J...J....J.7..........#.L......7....-..",
    "..7....|.-...7F..JF-..|.JL.JL.#.-....J#.F..|.-..-...F..7.7.J...|.7..7...J."
    "..--..LJ..JL.|....-...-.F...LJ..#F.J.7L-J..-.-....J......-.|.L...#",
    "L.....-...7|#..L.-J.7|.#.7........-7#...|#F......F.|........FJ....J#..|.-."
    "7....|...F..|.#F-....|...F....J...........7...F7.7..L7....-.L-.J..",
    ".JF-.....-J..L.....J......L.---.....7.|......7|...L.F-.L...|.7.7...#F....."
    "...|L..F..7.......F7F.|.-.#.J...7.JL.L.F.#......J....|L.|..-..-.-.",
    ".....FJ....F......F.F.7....#...-.J.-.....-.......-.7.....-....#.||...L..|"
    "LJ....F..F.|.7||.....J#........L......7....F.L.J...J|.....JL....-.7",
    "L...F....-..FJ..#....#L.-.....-...-...L.L.L..#F.L.7....-..J#F.F...|....|.."
    ".7.F.....|.|||...-.-...FJ..F.7.7LJ.....F.J.L...J...........F.|F...",
    ".....#.--.7|..7|.7.7#..#.J.L-J.-.-.--....L..7......#.J#.-...J..7.|..||#."
    "FJ......L.|.L..|F.L7.7......7.#L...-..-.7L-...J....--..-.L.....J.--.",
    ".7...7...7|.....J........7|..#....-....|..L...F.F.7.......JL....|......J|."
    "J.J........#......J.-.-.|#..F...-........F.....|...-............F.",
    "........||.J..F..-..F..L-..J|..F..--.J...L...-.#.....J...F...|...F..J||..."
    "-...7.F.L.L..7.....#..-....#.-.-.7....|.LJ.L..J...7...J.JL.L..J..#",
    "...L-.....#....L.....#.7....||L..L........-.L.-..L-....7L.|.....|.-....L."
    "7...|.....|F.|....-J....-J...7.7...7.J#.......-..7|.....L..........",
    "F...F.L.7...L.-...7.....|...|L-....L...-.|...7..7...J....7.FJ....#..|.|..."
    "....7....|.#.-.7..FJ..F.-..J.....-.#..F..|L....J..-.F7..7F........",
    "...L.............F....-.J#........L.-.-....L......-..7.J..|..-..-.J....L.."
    ".-.F......|.-........7......F.F...F..||||....|.........J...JL.L.-.",
    "L-.-..F7F.F...-.L..-.F--...F.7.7.7......--.....|F..-..L....#F....7......-."
    "L.7..J...7...||F......#....L..J....LJ.....|L..J.-.-.JL..7.7....F.#",
    "..-.-........F.F.7..#...-.7.7.....JLJ..-.-.F.|...L..7#..F7..|...-...J.J..#"
    "...|.7F.F....L..F.|F...F.......-..-..F.-.........-.-.....|.||.....",
    "..7F..||.|.L......F...7#.7...LJ.J....|F7..L.#.J.J..|.........|L-..7....7|."
    "..|.F.L..7|...-..F..|.|L.|L.--..-..7..-..-J.--.-..-.#.-.#|.J.|....",
    "F-.|..|......-.....#......J.#...-J.J...........#....7.|..|.|....-....L7.."
    "L7..|..7.....J...|.-J..|........-..-.|..F..--....7F..-J.J....L..JL.",
    ".......||.|...-.-JF.F.F.F...F..7....7#|..J|FJ......#....-..||.7...-....F.#"
    "L...#F...L.F.-...7..J..|F.....F......|..-.........L-....J.J..--..|",
    "#F.L.|...|.F..F-...|.-....J#.......-..........|...-...7..7...J.J#....|#..."
    "..|...F..7.|#..F7....||....|.-..-.-.L.L..F.L.7.|.7F.#..-....-....|",
    "....|..L..|L.J...-7.F...L......L..-.#.F..-.7.......J.|..-..L..#..||.F..J.|"
    ".|...J.F..J...|..L.....7..7..F.L...7.7F...|......L....-.-.J..F.|..",
    "..J|..-.#.....7.-.....7...L7|.J.....-...-.7|F...-.F...#..#....F.L..J.7L..."
    "..L.....7..JL7.JL..JF.-....#F.L..-.J...|.|.....F..--J......JL.L.L.",
    ".|..|....#.....J...-7|...F.....J..L..--.......|...........|.F-.F....F..J."
    "J|....||..L7..L...JL.|#..J....F-..-......L.L.7F.....--..--.7..#....",
    "|....#.........F.LJ....7...7|.-.-...-....J#.JL..|..-.7.L.|.|..-..-...7|..."
    "..|.7.........|.#....7.-..|L-...-..L..--....L..-.F-.7......|......",
    ".J|...#.-7...J..#.7...#.JL.....#..-..-.....#...J..F..........#.7..-.7..|#"
    "L.|.J.7#.J..|F.|L.L....#......#......|...-.7.-......7..F.F.#.F...L.",
    "....||.7#...7.J|...-.#.7.....J..J..7..L..7.F.F...J...7.|..|......J....J|.."
    "#.....-J..J..#..J..||F..L...J.7FJ|.J..F7.7.....L..F.|.J.J....-...J",
    ".|....|...-...-..........|....7..|#.....7...7|F7..7.7|...F..7.7...JL....|."
    ".F.7.7...F..|.J.......|......J.....7...||.#L.F7....#.....F.-...L-.",
    "|..LJL..-......--J..F.F.7..-.-..|..--.J..F.#.....7....|...7..#..J......J.."
    "J...#...J.|..L..J.||...F.|.L-.|L....JF......#.....-.---...........",
    "L....F7|.-.||.-....L...#L.....7..|......|...|..L.|.||..|L......L..7..L..|."
    ".F....L....|......|...F......J..7....J....-..JL..-.-....L-.J|.|L7#",
    "..-...|...L.L..--.-.-.7....FJ..|....J|.J.J......J....JL...|..L7..|..F....."
    "..#|.....7...J.J.........L7.L.....-....L.7........-.|.............",
    ".....|..F..7..F......7....-......|.7..F....F.L.L..|....#.7...7.|..|.....F."
    "...J.-J.F..|......|..LJL.....|.|.....L7...J.7|F...-J.F7F-.7|.J..F.",
    "F.|...F........F-.-.|....F.7.7L.L.#..#|F.F..--......7F..7..F....J#L.F--..."
    "J|.7....J#|....J||......J.#.....|||.F...............L...-...F....#",
    ".-..-.|..-.7.7.JF....#L...#....#....L....|.7...L7.|||..|.-..F....#......F."
    "..#...L.....7.|....-.L...J....F....|..F...|......-.J...-.L...L..7#",
    "F....#..7.....J...|..F..J.......JLJ..J.J..F.|..7.....F.......|F...J.#.J..."
    "J|..|L-.JL...|.L......7.--J..F...|..#..7...7L...7.-...F.L.J.7.J...",
    ".--.L.-..J.-.F..F.....-....F..7L...L.....J.....L7..||..---..||.L.7...7.J|."
    "...7......|.#.L.L..JL.....F.#...|..F....-.7....-.|.J||.L.-...L.|FJ",
    "........-.-...|.|...-..-.-.....#..|..--...-.|#|......|...7F...L.#..FJ....#"
    ".|..F7.--....J..........-.|#......L.L7...F.|......L.......-J|FJ...",
    "L7.-J....F........#..F..7..|..|F.-.......7.....L.7|.||#.....|.F..-..F7..."
    "7......L....7.....7.7.L...7...|..#..F......#.F....7.-.--..-..|...7|",
    "..F...F..J#.J.7..#..............F....J.J..|L.|..-..|...--.|..L.FJF.F.|...."
    ".|L.#..F7.-.#..|..F...JF...F-....F..----.-.L...7....-.......J.J...",
    "|....FJ....#...JL..L.--.7.J...7.J#....L.......|..F..LJL..7|.|.....|.#.."
    "7FJ....##......##...7.#.J.......7.7|.........J.7.7..F.|.J..|.L..J.JF.",
    "...L...F.|L......-.....7.....F.F...F...J#.|..|.-.............L-...||......"
    ".-J...--.F7.7.....|.-..F-...F.#..L.|.#|....J....-....-.L......J..#",
    ".FJ..#..#..|F..J|.J.7.J|..-...-..JF.#.|F...F.L..##.F.7.-.7F.|.......L..|F."
    "-.-.|........J|L...L7.7.F......F.......--.F.F..F..-.F...7.J....L-.",
    "|.FJL..L......7....F.#..F.F7.-....|F...|F...7...7...#..--...|.7F.#..FJ..L."
    "...|.#|..L.......|.-.....7|.F.L.|.-7.J#.-..|.7|..L..L7.....F....-.",
    ".....F..7..F...J..J.........|...-...L.F..|.#|....L...|...#...#..#.....||.."
    ".-..L..J....L-..FJL.F.|.F........#..L......|F..J.F.|....|||..||..7",
    "F..J..|.|.7..F.F...-J..|......LJ...7..........7#....J..7....J.J.7...#..|.."
    "..7..J..JL....|.J....#.J.7|.||.|.....J|..L...-7F..7.J.7F...|..|...",
    ".|..F.....|F....F.F......L.F.|....|.J.7#FJ.|.-........|.7||..J...F.|.--.F."
    ".....F.F7...JL...JF7......|...|...L.F...F..JF...........7.L..|..-7",
    "|.....-JL..J#.-..#..--.|L...#...|...............7|.||F.#....L.|.|...L...."
    "F7..|..F.......7......7.7.|.#FJ.|...#..7...-.....7|.-.-.F......|...",
    "...F.L......#F..|..|.......|..FJ.L.L.7.J.J#..FJF........7..L.|....7F...|L."
    "..7..|..L....-..J.#.....J.|...J.F7L.L..J..-.F-7...L.-...-.L....|.J",
    "F.|.L.J...7.-..L.......|.F..|.........-.L..#LJ...J.J........|..F-..JL.-..-"
    "7.....F....--....|..-J.-.L.........L-....-.F....7..-.F...#..L...-.",
    "|..L...-......L.F..|#........-.....7...J...-...F....J.7.J.....#.-........."
    "...F-.....F-.-.#...-...-...-.F.|........F...#..7...7..#....F7.|...",
    "..-.-J..-...#L..J......J..LJ#...-...J....|F.|...#.-..7...L.7F..-.J.L.LJ."
    "FJ.......|......###F....L.7.-...#.-..J.|.7...-.|..JL.J|...7F.....|.|",
    ".|....--.J.#..L..-7|L7...#..F....J.-....||....-..7.J||F.L.F..#L.-..F--.J.."
    "..7|..|....F7..#..L..J..J#...L.....7..7...7....-.....FJ...-.|.|.|.",
    "...-.-..-.|F...-.....|F.J....F.#L...|..|..|..F....|....|.J..|..-.-....-.|."
    ".-.....|L...|F.....7..|#....J.-.-....#.F...|..F.F7.JLJ#....J...|.|",
    "F......L.|..7F....J.J..#....7.#...|..F...|.#....7#.|#........|...7..|#...."
    "....L....7....#...7.||....7......#.7..J.7.J..7......-..||.L..|.||.",
    "...7..L...JF...J...L..-7.....|..L.....-...L.L..7.....|L-7...-...-..|...FJ."
    "F..L.|L.7L.#.L.#|..L...|F......J....|......J#...|..7.7|...7...|..|",
    "F.-.|..#....-J#.J.|.7..|#L.L..L7.7.LJ#..|..L7..|.J..J.........J.....F.|.."
    "L.......#L.L..........J....|....F--.L.#|..-........J....7.-..-...|.",
    ".--7.J...........J....|.F-...|........|..#.......F.L.|....J|.|..--...#...."
    "#L.|..........J..F-.|.......|.......F.JF...-.||LJ..|||F..7...JF..|",
    "#.7.-.F.7....L-....L.7.....JF....|F.FJ|.F-.J.||.J..F...|......L-.7......-"
    "J..#...F..FJ....-....|.-.||......F-..|.......#......J.|.7F..F....||",
    ".......#.-.7.-.7..F.7L..-.F..#.L............J....7..F.|...L..7..#..|.7...."
    "J.7|...L...L7.7..-...7.....7|.|..7..||.L.-...F.L.-....7..7..L.....",
    "..F.......-...7..F.#...L........J||....-.JL..7#L..J......-........-...7..."
    ".F...|..F7|...J....L.....|........|...L.F..-..|....L.#..#.F.....J.",
    "#L.L.LJ.F....F.F..7.J|..-.|..|....L-..|.....F...J...-.F....-..7LJ....7.|.."
    "|.#.......|.#..|..F..||.....|.-..#....-J|.L.-.L.L...-..7.J..L.#L..",
    "..............-....|.......#....J.7....L7L.|.#L-...L.....F..-.J...FJF....|"
    "...-.7|.-J......FJ.|..J.J..L....L....|.....F.7.7...-..7.L.......7#",
    "..F.F..7.F.J.F--.J|.|.-.||.F-....7..F-..J...L..FJ...F.F..|.7....|...L--.|."
    ".......L..JF..|....|L7.J.7..FJ|..J.-...|.7....|.....|..L.....7L...",
    "#...............................-.......#.........#..........#....#......."
    "#..#..L.J.......#................#...........L..J..J......#......."};

constexpr std::string_view input_test[] = {"...#..", "......", "F...F.",
                                           "L..7..", "......", "...#.."};

constexpr std::string_view input_test2[] = {
    "..........", ".|.F..|...", "..|....-..", "...L.F-..J", "L...#...-.",
    ".....-...|", "..7#L..|..", "|.........", "..||..-.-.", ".........."};

enum Connections {
  LEFT,
  RIGHT,
  UP,
  DOWN,
};

std::ostream &operator<<(std::ostream &os, const Connections &c) {
  switch (c) {
  case LEFT:
    os << "LEFT";
    break;
  case RIGHT:
    os << "RIGHT";
    break;
  case UP:
    os << "UP";
    break;
  case DOWN:
    os << "DOWN";
    break;
  }
  return os;
}

Connections get_opposite(Connections c) {
  switch (c) {
  case LEFT:
    return RIGHT;
  case RIGHT:
    return LEFT;
  case UP:
    return DOWN;
  case DOWN:
    return UP;
  }
  assert(false);
  return LEFT; // Should never reach here
}

struct TravelStep {
  Point this_position;
  char this_tile;
};

using TravelPath = std::vector<TravelStep>;

struct GRID {
  template <typename T> GRID(T &&array) {
    HEIGHT = std::size(std::forward<T>(array));
    WIDTH = std::size(std::forward<T>(array)[0]);
    _grid = std::make_unique<char[]>(HEIGHT * WIDTH);
    for (ll j = 0; j < HEIGHT; ++j) {
      for (ll i = 0; i < WIDTH; ++i) {
        _grid[j * WIDTH + i] = array[j][i];
      }
    }
  }

  GRID() = default;

  static int grid_memcmp(const GRID &a, const GRID &b) {
    assert(a.HEIGHT == b.HEIGHT && a.WIDTH == b.WIDTH);
    assert(a._grid && b._grid);
    return memcmp(a._grid.get(), b._grid.get(),
                  a.HEIGHT * a.WIDTH * sizeof(char));
  }

  static void grid_memcpy(GRID &dest, const GRID &source) {
    assert(dest.HEIGHT == source.HEIGHT && dest.WIDTH == source.WIDTH);
    assert(dest._grid && source._grid);
    memcpy(dest._grid.get(), source._grid.get(),
           dest.HEIGHT * dest.WIDTH * sizeof(char));
  }

  GRID clone() const {
    GRID new_grid;
    new_grid._grid = std::make_unique<char[]>(HEIGHT * WIDTH);
    new_grid.HEIGHT = HEIGHT;
    new_grid.WIDTH = WIDTH;
    grid_memcpy(new_grid, *this);
    return new_grid;
  }

  char getTile(ll j, ll i) const {
    if (j < 0 || j >= HEIGHT || i < 0 || i >= WIDTH) {
      return '#';
    }
    return _grid[j * WIDTH + i];
  }

  char getTile(Point p) const { return getTile(p.y, p.x); }

  void setTile(ll j, ll i, char value) {
    assert(j >= 0 && j < HEIGHT && i >= 0 && i < WIDTH);
    _grid[j * WIDTH + i] = value;
  }

  void setTile(Point p, char value) { setTile(p.y, p.x, value); }

  void print() const {
    for (ll j = 0; j < HEIGHT; ++j) {
      for (ll i = 0; i < WIDTH; ++i) {
        std::cout << getTile(j, i);
      }
      std::cout << "\n";
    }
  }

  void prettyPrint() const {
    for (ll j = 0; j < HEIGHT; ++j) {
      for (ll i = 0; i < WIDTH; ++i) {
        char c = getTile(j, i);
        switch (c) {
        case '|':
          std::cout << "│";
          break;
        case '-':
          std::cout << "─";
          break;
        case 'L':
          std::cout << "└";
          break;
        case 'J':
          std::cout << "┘";
          break;
        case 'F':
          std::cout << "┌";
          break;
        case '7':
          std::cout << "┐";
          break;
        default:
          std::cout << c;
          break;
        }
      }
      std::cout << "\n";
    }
  }

  GRID mergePath(const TravelPath &path) const {
    GRID new_grid = clone();
    for (const auto &step : path) {
      new_grid.setTile(step.this_position.y, step.this_position.x,
                       step.this_tile);
    }
    return new_grid;
  }

  ll countBlocks() const {
    assert(_grid);
    ll count = 0;
    for (ll idx = 0; idx < HEIGHT * WIDTH; ++idx) {
      if (_grid[idx] == '#') {
        ++count;
      }
    }
    return count;
  }

  ll HEIGHT = 0;
  ll WIDTH = 0;
  std::unique_ptr<char[]> _grid;
};

std::optional<Connections>
required_connections(char tile, const Point &tile_point,
                     const Point &source_of_request) {

  auto request_placement = [&]() {
    if (tile_point.x == source_of_request.x) {
      return (source_of_request.y < tile_point.y) ? UP : DOWN;
    } else if (tile_point.y == source_of_request.y) {
      return (source_of_request.x < tile_point.x) ? LEFT : RIGHT;
    }
    assert(false); // Diagonal requests are not allowed
  };

  auto who_is_asking = request_placement();

  assert(tile != '.');
  switch (tile) {
  case 'L': {
    switch (who_is_asking) {
    case RIGHT:
      return LEFT;
    case UP:
      return DOWN;
    default:
      return std::nullopt;
    }
  }
  case 'J': {
    switch (who_is_asking) {
    case LEFT:
      return RIGHT;
    case UP:
      return DOWN;
    default:
      return std::nullopt;
    }
  }
  case 'F':
    switch (who_is_asking) {
    case RIGHT:
      return LEFT;
    case DOWN:
      return UP;
    default:
      return std::nullopt;
    }
  case '7':
    switch (who_is_asking) {
    case LEFT:
      return RIGHT;
    case DOWN:
      return UP;
    default:
      return std::nullopt;
    }
  case '|':
    switch (who_is_asking) {
    case UP:
      return DOWN;
    case DOWN:
      return UP;
    default:
      return std::nullopt;
    }
  case '-':
    switch (who_is_asking) {
    case LEFT:
      return RIGHT;
    case RIGHT:
      return LEFT;
    default:
      return std::nullopt;
    }
  case '#':
    return std::nullopt;
  default:
    assert(false);
    std::nullopt;
  }
  assert(false);
  return std::nullopt;
}

bool compatible_connections(char first_tile, char second_tile,
                            const Point &first, const Point &second) {
  std::optional<Connections> required_by_option =
      required_connections(first_tile, first, second);
  std::optional<Connections> required_by_request =
      required_connections(second_tile, second, first);

  if (required_by_option.has_value() != required_by_request.has_value())
    return false;
  if (!required_by_option.has_value())
    return true;

  auto required_by_option_opposite = get_opposite(*required_by_option);
  return *required_by_request == required_by_option_opposite;
}

bool is_compatible_tile(const GRID &grid, char maybe_tile, Point maybe_position,
                        ll min_nr_of_verifications = 2) {
  int direction_checked = 0;
  for (Point direction : DIRS4) {
    Point existing_position = maybe_position + direction;
    char existing_tile = grid.getTile(existing_position);
    if (existing_tile == '.')
      continue;
    direction_checked++;
    bool result = compatible_connections(maybe_tile, existing_tile,
                                         maybe_position, existing_position);
    if (!result) {
      return false;
    }
  }
  return direction_checked >= min_nr_of_verifications;
}

std::set<char> get_compatible_tiles(const GRID &grid, const Point &new_position,
                                    ll min_nr_of_verifications = 2) {
  std::set<char> result;
  ASSERT_EQ(grid.getTile(new_position), '.');
  for (char maybe_tile : {'|', '-', 'F', '7', 'L', 'J'}) {

    bool compatible = is_compatible_tile(grid, maybe_tile, new_position,
                                         min_nr_of_verifications);
    if (compatible) {
      result.insert(maybe_tile);
    }
  }

  return result;
}

ll calculate_sum(const GRID &grid) {
  auto score = [](char c) {
    switch (c) {
    case '|':
      return 2;
    case '-':
      return 3;
    case 'F':
      return 5;
    case '7':
      return 7;
    case 'L':
      return 11;
    case 'J':
      return 13;
    default:
      return 0;
    }
  };

  ll sum = 0;
  for (ll j = 0; j < grid.HEIGHT; ++j) {
    ll j_inc = j + 1;
    for (ll i = 0; i < grid.WIDTH; ++i) {
      ll i_inc = i * 1000;
      ll value = score(grid.getTile(j, i)) * (j_inc + i_inc);
      sum += value;
    }
  }
  myprint(sum);
  return sum;
}

ll part1(const GRID &grid, GRID *result_state = nullptr) {

  GRID previous_state = grid.clone();
  GRID state = grid.clone();

  myprint(grid.HEIGHT * grid.WIDTH);

  // std::cout << "Initial state:\n";
  // for (const auto& row : state) {
  //     std::cout << row << "\n";
  // }

  ll iterations = 0;
  do {
    GRID::grid_memcpy(previous_state, state);

    for (ll j = 0; j < grid.HEIGHT; ++j) {
      for (ll i = 0; i < grid.WIDTH; ++i) {

        Point point{i, j};
        if (state.getTile(point) != '.')
          continue;

        std::set<char> compatible_tiles = get_compatible_tiles(state, point);
        if (compatible_tiles.size() == 1) {
          state.setTile(point, *compatible_tiles.begin());
        }
      }
    }

    ++iterations;
  } while (GRID::grid_memcmp(previous_state, state) != 0);

  std::cout << "Iterations: " << iterations << "\n";
  if (result_state) {
    GRID::grid_memcpy(*result_state, state);
  }
  return calculate_sum(state);
}

/**
 * TODO: grid is too large to find continuous paths efficiently
 * We have to split into the areas with holes (which are disconnected from each other)
 * and solve them separately.
 */
GRID complete_path(const GRID &input) {
  ll expected_length = input.HEIGHT * input.WIDTH - input.countBlocks();

  auto prepare_next_steps = [](const GRID &grid, const Point &previous_point,
                               const Point &current_point) {
    std::vector<TravelStep> next_steps;
    auto current_tile = grid.getTile(current_point);
    for (auto where_to_go_next : DIRS4) {
      Point maybe_next_point = current_point + where_to_go_next;
      if (maybe_next_point == previous_point)
        continue;
      if (!required_connections(current_tile, current_point, maybe_next_point)
               .has_value())
        continue;

      auto maybe_next_tile = grid.getTile(maybe_next_point);
      if (maybe_next_tile == '#') {
        continue;
      } else if (maybe_next_tile != '.') {
        // verify that what we've built so far is consistent
        if (compatible_connections(current_tile, maybe_next_tile, current_point,
                                   maybe_next_point)) {
          next_steps.push_back(TravelStep{maybe_next_point, maybe_next_tile});
        } else {
          continue;
        }

      } else {
        for (char maybe_next_tile : {'|', '-', 'F', '7', 'L', 'J'}) {
          if (compatible_connections(current_tile, maybe_next_tile,
                                     current_point, maybe_next_point)) {
            bool surrounding_matches = true;
            for (auto surrounding_of_maybe_next : DIRS4) {
              Point surrounding_point =
                  maybe_next_point + surrounding_of_maybe_next;
              auto surrounding_tile = grid.getTile(surrounding_point);
              if (surrounding_tile == '.')
                continue;
              if (!compatible_connections(maybe_next_tile, surrounding_tile,
                                          maybe_next_point,
                                          surrounding_point)) {
                surrounding_matches = false;
                break;
              }
            }
            if (surrounding_matches) {
              next_steps.push_back(
                  TravelStep{maybe_next_point, maybe_next_tile});
            }
          }
        }
      }
    }
    return next_steps;
  };

  // find 2 points as a start
  std::deque<Point> points;
  Point current_point{0, 0};
  Point direction = {1, 0};
  auto start_condition = [&]() {
    if (points.size() != 2)
      return false;
    auto previous_tile = input.getTile(points.front());
    auto current_tile = input.getTile(points.back());
    return previous_tile != '.' && current_tile != '.' && current_tile != '#' &&
           previous_tile != '#';
  };

  do {
    if (points.size() == 2) {
      points.pop_front();
    }
    points.push_back(current_point);
    current_point = current_point + direction;
  } while (!start_condition());

  std::deque<TravelPath> queue;
  auto next_steps = prepare_next_steps(input, points.front(), points.back());
  for (auto &&step : next_steps) {
    queue.push_back(TravelPath{{step}});
  }
  std::cout << "Initial next steps: " << next_steps.size() << std::endl;

  do {
    const auto path = std::move(queue.back());
    queue.pop_back();

    auto last_step = path.back();

    if (path.size() == expected_length) {
      std::cout << "found" << std::endl;
      return input.mergePath(path);
    }

    GRID merged_grid = input.mergePath(path);
    auto previous_point = (++path.rbegin())->this_position;
    auto next_steps = prepare_next_steps(merged_grid, previous_point,
                                         last_step.this_position);

    if (next_steps.empty()) {
      continue;
    }

    for (auto &step : next_steps) {
      auto visited = std::find_if(path.begin(), path.end(),
                                  [&](const TravelStep &existing_step) {
                                    return existing_step.this_position ==
                                           step.this_position;
                                  }) != path.end();
      if (visited) {
        continue;
      }

      auto new_path = path;
      new_path.push_back(step);
      queue.push_back(std::move(new_path));
    }
  } while (!queue.empty());

  std::cout << "Queue is empty, returning input." << std::endl;
  return input.clone();
}

ll part2(const GRID &input) {
  auto complete = complete_path(input);
  std::cout << "Complete path:" << std::endl;
  complete.prettyPrint();
  return calculate_sum(complete);
}

} // namespace

int main() {
  ll result0 = 0;
  ll result1 = 0;

  GRID output_test1(input_test);
  GRID output_test2(input_test2);

  auto result0_test1 = part1(GRID(input_test), &output_test1);
  output_test1.prettyPrint();

  auto result0_test2 = part1(GRID(input_test2), &output_test2);
  output_test2.prettyPrint();
  ASSERT_EQ(290521, result0_test1);

  GRID output_real(input_real);
  result0 = part1(GRID(input_real), &output_real);

  // part 2

  output_test1.prettyPrint();

  auto result1_test1 = part2(output_test1);

  ASSERT_EQ(662985, result1_test1);
  auto result1_test2 = part2(output_test2);
  ASSERT_EQ(2663193, result1_test2);

  output_real.prettyPrint();
  result1 = part2(output_real);

  myprint(result0);
  myprint(result1);
  return 0;
}
