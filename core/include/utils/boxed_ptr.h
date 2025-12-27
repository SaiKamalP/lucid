#pragma once

#include "utils/shared_boxed_ptr.h"
#include <memory>
#include <utility>

/**
 * This is kind of unique pointer but its not
 * 1. This is a pure owning pointer, it owns only one object and you can't make
 * it point to something else
 * 2. That said, location of the underlying object need not always be same
 * 2.1. In case of move assignment it optimizes by stealing other pointer object
 * 3. Killer feature: It propogates const
 * 3.1. If you cast this pointer to const, underlying object will also become
 * const
 */
template <class T> class boxed_ptr {
    static_assert(!std::is_array_v<T>,
                  "boxed_ptr<T[]> or boxed_ptr<T[N]> is not supported. "
                  "Use std::unique_ptr<T[]> for array types.");

  public:
    boxed_ptr() : mPtr(nullptr) {}
    boxed_ptr(T *ptr) { mPtr = ptr; }
    boxed_ptr(const boxed_ptr<T> &other) = delete;

    template <class U,
              class = std::enable_if_t<std::is_convertible_v<U *, T *>>>
    boxed_ptr(boxed_ptr<U> &&other) noexcept {
        mPtr = other.mPtr;
        other.mPtr = nullptr;
    };

    ~boxed_ptr() noexcept { delete mPtr; }

    boxed_ptr<T> &operator=(const boxed_ptr<T> &other) = delete;

    template <class U,
              class = std::enable_if_t<std::is_convertible_v<U *, T *>>>
    boxed_ptr<T> &operator=(boxed_ptr<U> &&obj) noexcept {
        delete mPtr;
        mPtr = obj.mPtr;
        obj.mPtr = nullptr;
        return *this;
    };

    T &operator*() noexcept { return *mPtr; }

    const T &operator*() const noexcept { return *mPtr; }

    T *operator->() noexcept { return mPtr; }

    const T *operator->() const noexcept { return mPtr; }

    T *get() noexcept { return mPtr; }

    const T *get() const noexcept { return mPtr; }

    /**
     * Gets unique_ptr out underlying object,
     * after this operation, object is no longer owned by this class
     */
    std::unique_ptr<T> moveTo_unique_ptr() {
        return std::unique_ptr<T>(std::exchange(mPtr, nullptr));
    }

    /**
     * Gets shared_boxed_ptr out underlying object,
     * after this operation, object is no longer owned by this class
     */
    shared_boxed_ptr<T> moveTo_shared_boxed_ptr() {
        return shared_boxed_ptr<T>(std::exchange(mPtr, nullptr));
    }

    template <class> friend class boxed_ptr;

  private:
    T *mPtr;
};

template <typename T, class... Args> boxed_ptr<T> make_boxed(Args &&...args) {
    return boxed_ptr(new T(std::forward<Args>(args)...));
}
