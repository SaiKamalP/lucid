#pragma once

#include "utils/boxed_ptr.h"
#include <concepts>

template <typename T> class non_owning {
  public:
    non_owning() : mPtr(nullptr) {}

    explicit non_owning(T *ptr) : mPtr(ptr) {}

    template <typename U>
        requires std::derived_from<U, T>
    void operator=(boxed_ptr<U> &boxedPtr) {
        mPtr = static_cast<T *>(boxedPtr.get());
    }

    T *operator->() { return mPtr; }
    const T *operator->() const { return mPtr; }

    T &operator*() { return *mPtr; }
    const T &operator*() const { return *mPtr; }

    T *get() { return mPtr; }
    const T *get() const { return mPtr; }

    explicit operator bool() const { return mPtr != nullptr; }

    void reset(T *ptr = nullptr) { mPtr = ptr; }

  private:
    T *mPtr;
};
