#pragma once

#include "sw_fwd.h"  // Forward declaration

// https://en.cppreference.com/w/cpp/memory/weak_ptr
template <typename T>
class WeakPtr {
public:
    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    WeakPtr() noexcept : block_(nullptr){};

    WeakPtr(const WeakPtr& other) : block_(other.block_) {
        if (block_ != nullptr) {
            block_->IncrementWeak();
        }
    };
    template <typename Y>
    WeakPtr(const WeakPtr<Y>& other) : block_(other.block_) {
        if (block_ != nullptr) {
            block_->IncrementWeak();
        }
    }
    WeakPtr(WeakPtr&& other) : block_(other.block_) {
        other.block_ = nullptr;
    };

    // Demote `SharedPtr`
    // #2 from https://en.cppreference.com/w/cpp/memory/weak_ptr/weak_ptr
    WeakPtr(const SharedPtr<T>& other) : block_(other.block_) {
        if (block_ != nullptr) {
            block_->IncrementWeak();
        }
    };
    template <typename Y>
    WeakPtr(const SharedPtr<Y>& other) : block_(other.block_) {
        if (block_ != nullptr) {
            block_->IncrementWeak();
        }
    };

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s

    WeakPtr& operator=(const WeakPtr& other) {
        if (this != &other) {
            WeakPtr curr(other);
            Swap(curr);
        }
        return *this;
    };
    template <typename Y>
    WeakPtr& operator=(const WeakPtr<Y>& other) {
        if (this != &other) {
            WeakPtr curr(other);
            Swap(curr);
        }
        return *this;
    };
    WeakPtr& operator=(WeakPtr&& other) {
        if (this != &other) {
            WeakPtr curr(std::move(other));
            Swap(curr);
        }
        return *this;
    };

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~WeakPtr() {
        if (block_ != nullptr) {
            block_->DecrementWeak();
        }
    };

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    void Reset() {
        WeakPtr curr;
        Swap(curr);
    };
    void Swap(WeakPtr& other) {
        std::swap(block_, other.block_);
    };

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Observers

    size_t UseCount() const {
        if (block_ != nullptr) {
            return block_->GetStrongCount();
        }
        return 0;
    };
    bool Expired() const {
        return UseCount() == 0;
    };
    SharedPtr<T> Lock() const {
        if (Expired()) {
            return SharedPtr<T>();
        }
        return SharedPtr<T>(*this);
    };

private:
    template <typename Y>
    friend class WeakPtr;

    template <typename Y>
    friend class SharedPtr;

    ControlBlock* block_;
};
