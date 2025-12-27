#pragma once

#include <atomic>
#include <cassert>
#include <cstddef>
#include <type_traits>
#include <utility>

template <class T> class shared_boxed_ptr {
    struct ControlBlock {
        std::atomic<size_t> ref_count{1};
        T *ptr;

        explicit ControlBlock(T *p) : ptr(p) {}
        ~ControlBlock() { delete ptr; }
    };

    ControlBlock *mControl{nullptr};

    template <class> friend class shared_boxed_ptr;

    // very sus method(bool is used as a decoy to call a this constructor)
    shared_boxed_ptr(ControlBlock *controlBlock, bool)
        : mControl(controlBlock) {
        if (mControl) {
            mControl->ref_count.fetch_add(1);
        }
    }

  public:
    shared_boxed_ptr() : mControl(nullptr) {}

    shared_boxed_ptr(T *ptr) {
        if (ptr) {
            mControl = new ControlBlock(ptr);
        } else {
            mControl = nullptr;
        }
    }

    template <class U,
              class = std::enable_if_t<std::is_convertible_v<U *, T *>>>
    shared_boxed_ptr(U *ptr) {
        if (ptr) {
            mControl = new ControlBlock((T *)ptr);
        } else {
            mControl = nullptr;
        }
    }

    // Making a copy of const shared ptrs would just leak const
    template <class U,
              class = std::enable_if_t<std::is_convertible_v<U *, T *>>>
    shared_boxed_ptr(const shared_boxed_ptr<U> &) = delete;
    template <class U,
              class = std::enable_if_t<std::is_convertible_v<U *, T *>>>
    shared_boxed_ptr(const shared_boxed_ptr<U> &&) = delete;

    template <class U,
              class = std::enable_if_t<std::is_convertible_v<U *, T *>>>
    shared_boxed_ptr(shared_boxed_ptr<U> &other) {
        if (other.mControl) {
            mControl = other.mControl;
            mControl->ref_count.fetch_add(1);
        } else {
            mControl = nullptr;
        }
    }

    template <class U,
              class = std::enable_if_t<std::is_convertible_v<U *, T *>>>
    shared_boxed_ptr(shared_boxed_ptr<U> &&other) : mControl(nullptr) {
        std::swap(mControl, other.mControl);
    }

    ~shared_boxed_ptr() { release(); }

    template <class U,
              class = std::enable_if_t<std::is_convertible_v<U *, T *>>>
    shared_boxed_ptr &operator=(const shared_boxed_ptr<U> &other) = delete;

    template <class U,
              class = std::enable_if_t<std::is_convertible_v<U *, T *>>>
    shared_boxed_ptr &operator=(const shared_boxed_ptr<U> &&other) = delete;

    template <class U,
              class = std::enable_if_t<std::is_convertible_v<U *, T *>>>
    shared_boxed_ptr &operator=(shared_boxed_ptr<U> &other) {
        if (mControl == other.mControl) {
            return *this;
        }

        release();

        if (other.mControl) {
            mControl = other.mControl;
            mControl->ref_count.fetch_add(1);
        } else {
            mControl = nullptr;
        }

        return *this;
    }

    template <class U,
              class = std::enable_if_t<std::is_convertible_v<U *, T *>>>
    shared_boxed_ptr &operator=(shared_boxed_ptr<U> &&other) {
        if (mControl == other.mControl) {
            return *this;
        }

        release();
        std::swap(mControl, other.mControl);

        return *this;
    }

    T *get() { return mControl ? mControl->ptr : nullptr; }
    const T *get() const { return mControl ? mControl->ptr : nullptr; }

    T *operator->() {
        assert(mControl);
        return mControl ? mControl->ptr : nullptr;
    }
    const T *operator->() const {
        assert(mControl);
        return mControl ? mControl->ptr : nullptr;
    }

    T &operator*() {
        assert(mControl);
        return *mControl->ptr;
    }
    const T &operator*() const {
        assert(mControl);
        return *mControl->ptr;
    }

    explicit operator bool() const { return mControl; }

    shared_boxed_ptr<T> clone() { return *this; }

    const shared_boxed_ptr<T> clone() const {
        // very sus method(bool is used as a decoy to call a different
        // constructor)
        return shared_boxed_ptr<T>(mControl, true);
    }

    template <class> friend class shared_boxed_ptr;

  private:
    void release() noexcept {
        if (mControl) {
            if (mControl->ref_count.fetch_sub(1, std::memory_order_acq_rel) ==
                1) {
                delete mControl;
            }
            mControl = nullptr;
        }
    }
};

template <typename T, class... Args>
shared_boxed_ptr<T> make_shared_boxed(Args &&...args) {
    return shared_boxed_ptr<T>(new T(std::forward<Args>(args)...));
}
