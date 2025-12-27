#pragma once

#include "utils/boxed_ptr.h"

namespace Lucid {
template <class T> class Clonable {
  public:
    virtual boxed_ptr<T> clone() const = 0;
};
} // namespace Lucid
