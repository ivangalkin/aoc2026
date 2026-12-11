#pragma once

#include <algorithm>
#include <array>
#include <deque>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <math.h>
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