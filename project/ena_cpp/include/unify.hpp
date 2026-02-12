#pragma once

#include <stdint.h>

#include <expected>
#include <optional>
#include <utility>
#include <vector>

#include "backing_vec.hpp"
namespace ena {

struct NoError {
  NoError() = delete;
  NoError(const NoError&) = delete;
};

template <typename T>
struct UnifyError {
  T value1;
  T value2;
};

template <typename T>
class UnifyKey {
  using Self = T;
  using Value = typename T::Value;

 public:
  virtual uint32_t index() = 0;
  virtual K& from_index() = 0;
  virtual const char* tag() = 0;
  virtual std::optional<std::pair<Self&, Self&>> order_roots(Self& a,
                                                             Value& a_value,
                                                             Self& b,
                                                             Value& b_value) {
    return std::nullopt;
  }
};

template <typename T>
concept EqUnifyValue = std::equality_comparable<T> && std::copyable<T>;

template <typename T>
class UnifyValue {
  using Error = typename T::Error;
  using Self = T;

 public:
  virtual std::expected<Self, Error> unify_values(Self& value1,
                                                  Self& value2) = 0;
};

template <EqUnifyValue T>
class EqUnifyValueImpl : public UnifyValue<T> {
 public:
  using Error = UnifyError<T>;

  std::expected<Self, Error> unify_values(Self& value1, Self& value2);
};

template <typename T>
requires std::derived_from<T, UnifyKey<T>> class VarValue {
  using Value = typename T::Value;

 private:
  T parent;
  Value value;
  uint32_t rank;

 public:
  VarValue<T> new_var(T key, Value value) { return VarValue{key, value, 0}; }
  VarValue<T> new_instance(T parent, Value value, uint32_t rank) {
    return VarValue{parent, value, rank};
  }

  void redirect(T to) { parent = to; }

  void root(uint32_t rank, Value value) {
    this->rank = rank;
    this->value = value;
  }
};

template <typename S>
requires std::derived_from<S, UnificationStoreBase> class UnificationTable {
  template <typename K>
  using UnificationStorage = std::vector<VarValue<K>>;
  template <typename K>
  using UnificationTableStorage = UnificationTable<In>;

 private:
  S values;
};

};  // namespace ena
