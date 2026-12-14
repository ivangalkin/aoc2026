#pragma once

#include <algorithm>
#include <array>
#include <deque>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <math.h>
#include <memory>
#include <numeric>
#include <optional>
#include <queue>
#include <set>
#include <span>
#include <sstream>
#include <string.h>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// #include <bits/stdc++.h>

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>

#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <utility>

// clang-format off
// Smallest unsigned integer that can represent values in [0, N].
template <size_t N>
using smallest_size_t
= std::conditional_t<(N <= std::numeric_limits<uint8_t>::max()),  uint8_t,
    std::conditional_t<(N <= std::numeric_limits<uint16_t>::max()), uint16_t,
    std::conditional_t<(N <= std::numeric_limits<uint32_t>::max()), uint32_t,
    std::conditional_t<(N <= std::numeric_limits<uint64_t>::max()), uint64_t,
                   size_t>>>>;
// clang-format on

template <typename T, std::size_t Capacity> class StaticVector {
public:
  using value_type = T;
  using size_type = smallest_size_t<Capacity>;
  using iterator = T *;
  using const_iterator = const T *;

  constexpr StaticVector() noexcept = default;

  constexpr StaticVector(std::initializer_list<T> init) {
    if (init.size() > Capacity) {
      throw std::length_error("StaticVector capacity exceeded");
    }
    for (const auto &item : init) {
      storage_[size_++] = item;
    }
  }

  constexpr void push_back(const T &value) {
    if (size_ >= Capacity) {
      throw std::length_error("StaticVector capacity exceeded");
    }
    storage_[size_++] = value;
  }

  constexpr void push_back(T &&value) {
    if (size_ >= Capacity) {
      throw std::length_error("StaticVector capacity exceeded");
    }
    storage_[size_++] = std::move(value);
  }

  template <typename... Args> constexpr T &emplace_back(Args &&...args) {
    if (size_ >= Capacity) {
      throw std::length_error("StaticVector capacity exceeded");
    }
    storage_[size_] = T(std::forward<Args>(args)...);
    return storage_[size_++];
  }

  constexpr void pop_back() noexcept {
    if (size_ > 0) {
      --size_;
    }
  }

  constexpr void clear() noexcept { size_ = 0; }

  [[nodiscard]] constexpr T &operator[](size_type idx) noexcept {
    assert(idx < size_);
    return storage_[idx];
  }
  [[nodiscard]] constexpr const T &operator[](size_type idx) const noexcept {
    assert(idx < size_);
    return storage_[idx];
  }

  [[nodiscard]] constexpr T &front() noexcept {
    assert(size_ > 0);
    return storage_[0];
  }
  [[nodiscard]] constexpr const T &front() const noexcept {
    assert(size_ > 0);
    return storage_[0];
  }
  [[nodiscard]] constexpr T &back() noexcept {
    assert(size_ > 0);
    return storage_[size_ - 1];
  }
  [[nodiscard]] constexpr const T &back() const noexcept {
    assert(size_ > 0);
    return storage_[size_ - 1];
  }

  [[nodiscard]] constexpr T *data() noexcept { return storage_; }
  [[nodiscard]] constexpr const T *data() const noexcept { return storage_; }

  [[nodiscard]] constexpr size_type size() const noexcept { return size_; }
  [[nodiscard]] constexpr size_type capacity() const noexcept {
    return Capacity;
  }
  [[nodiscard]] constexpr bool empty() const noexcept { return size_ == 0; }

  [[nodiscard]] constexpr iterator begin() noexcept { return storage_; }
  [[nodiscard]] constexpr iterator end() noexcept { return storage_ + size_; }
  [[nodiscard]] constexpr const_iterator begin() const noexcept {
    return storage_;
  }
  [[nodiscard]] constexpr const_iterator end() const noexcept {
    return storage_ + size_;
  }

private:
  T storage_[Capacity]{};
  size_type size_{0};
};

template <typename T, std::size_t Capacity>
using inplace_vector = StaticVector<T, Capacity>;

void print_i128_dec(std::ostream &os, __int128_t v) {
  if (v == 0) {
    os << '0';
    return;
  }
  if (v < 0) {
    os << '-';
    v = -v;
  }
  char buf[40];
  int i = 40;
  while (v > 0) {
    buf[--i] = '0' + static_cast<char>(v % 10);
    v /= 10;
  }
  os.write(buf + i, 40 - i);
}

void print_u128_dec(std::ostream &os, __uint128_t v) {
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

namespace std {
ostream &operator<<(ostream &os, __int128_t v) {
  print_i128_dec(os, v);
  return os;
}
ostream &operator<<(ostream &os, __uint128_t v) {
  print_u128_dec(os, v);
  return os;
}

namespace detail {

// Boost-style hash combine (well-known mixing constant for 64-bit / 32-bit
// size_t)
inline void hash_combine(std::size_t &seed, std::size_t value) noexcept {
  seed ^= value + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
}

} // namespace detail

struct TupleHash {
  template <typename... Ts>
  std::size_t operator()(const std::tuple<Ts...> &tup) const noexcept {
    std::size_t seed = 0;
    std::apply(
        [&seed](const auto &...elems) {
          (detail::hash_combine(
               seed, std::hash<std::decay_t<decltype(elems)>>{}(elems)),
           ...);
        },
        tup);
    return seed;
  }
};
} // namespace std