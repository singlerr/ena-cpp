#pragma once

#include <vector>

namespace ena {

class UnificationStoreBase {};

template <typename T>
struct Delegate {
  T value;
};
template <typename K, typename V, typename L>
class InPlace {};
}  // namespace ena
