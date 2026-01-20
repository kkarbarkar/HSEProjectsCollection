#pragma once

#include "sw_fwd.h"  // Forward declaration

#include <cstddef>  // std::nullptr_t

struct Tag {};

class ESFTBase {
public:
    virtual ~ESFTBase() = default;
};

// Look for usage examples in tests and seminar
template <typename T>
class EnableSharedFromThis : public ESFTBase {
    WeakPtr<T> weak_this_;

    template <typename Y>
    friend class SharedPtr;

public:
    SharedPtr<T> SharedFromThis() {
        if (weak_this_.Expired()) {
            throw BadWeakPtr();
        }
        return weak_this_.Lock();
    };
    SharedPtr<const T> SharedFromThis() const {
        if (weak_this_.Expired()) {
            throw BadWeakPtr();
        }
        return weak_this_.Lock();
    };

    WeakPtr<T> WeakFromThis() noexcept {
        return weak_this_;
    };
    WeakPtr<const T> WeakFromThis() const noexcept {
        return WeakPtr<const T>(weak_this_);
    };
};

// https://en.cppreference.com/w/cpp/memory/shared_ptr
template <typename T>
class SharedPtr {
public:
    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    SharedPtr() : ptr_(nullptr), block_(nullptr){};
    SharedPtr(std::nullptr_t) : ptr_(nullptr), block_(nullptr){};
    explicit SharedPtr(T* ptr) : ptr_(ptr), block_(new ControlBlockPointer<T>(ptr)) {
        if (block_ != nullptr) {
            block_->IncrementStrong();
        }
        InitWeakThis(ptr);
    };
    template <typename Y>
    explicit SharedPtr(Y* ptr)
        : ptr_(static_cast<T*>(ptr)), block_(new ControlBlockPointer<Y>(ptr)) {
        if (block_ != nullptr) {
            block_->IncrementStrong();
        }
        InitWeakThis(ptr);
    };

    SharedPtr(const SharedPtr& other) : ptr_(other.ptr_), block_(other.block_) {
        if (block_ != nullptr) {
            block_->IncrementStrong();
        }
    };
    template <typename Y>
    SharedPtr(const SharedPtr<Y>& other) : ptr_(other.ptr_), block_(other.block_) {
        if (block_ != nullptr) {
            block_->IncrementStrong();
        }
    };

    SharedPtr(SharedPtr&& other) : ptr_(other.ptr_), block_(other.block_) {
        other.ptr_ = nullptr;
        other.block_ = nullptr;
    };
    template <typename Y>
    SharedPtr(SharedPtr<Y>&& other) : ptr_(other.ptr_), block_(other.block_) {
        other.ptr_ = nullptr;
        other.block_ = nullptr;
    }

    // Aliasing constructor
    // #8 from https://en.cppreference.com/w/cpp/memory/shared_ptr/shared_ptr
    template <typename Y>
    SharedPtr(const SharedPtr<Y>& other, T* ptr) : ptr_(ptr), block_(other.block_) {
        if (block_ != nullptr) {
            block_->IncrementStrong();
        }
    };

    // Promote `WeakPtr`
    // #11 from https://en.cppreference.com/w/cpp/memory/shared_ptr/shared_ptr
    explicit SharedPtr(const WeakPtr<T>& other) : ptr_(nullptr), block_(other.block_) {
        if (other.Expired() || block_ == nullptr) {
            throw BadWeakPtr();
        }
        block_->IncrementStrong();
        ptr_ = static_cast<T*>(block_->GetRawPtr());
    };

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s

    SharedPtr& operator=(const SharedPtr& other) {
        if (this != &other) {
            SharedPtr curr(other);
            Swap(curr);
        }
        return *this;
    };
    SharedPtr& operator=(SharedPtr&& other) {
        if (this != &other) {
            SharedPtr curr(std::move(other));
            Swap(curr);
        }
        return *this;
    };

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~SharedPtr() {
        if (block_ != nullptr) {
            block_->DecrementStrong();
        }
    };

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    void Reset() {
        SharedPtr curr;
        Swap(curr);
    };
    void Reset(T* ptr) {
        SharedPtr curr(ptr);
        Swap(curr);
    };
    template <typename Y>
    void Reset(Y* ptr) {
        SharedPtr curr(ptr);
        Swap(curr);
    };
    void Swap(SharedPtr& other) {
        std::swap(ptr_, other.ptr_);
        std::swap(block_, other.block_);
    };

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Observers

    T* Get() const {
        return ptr_;
    };
    T& operator*() const {
        return *ptr_;
    };
    T* operator->() const {
        return ptr_;
    };
    size_t UseCount() const {
        if (block_ != nullptr) {
            return block_->GetStrongCount();
        }
        return 0;
    };
    explicit operator bool() const {
        return Get() != nullptr;
    };

private:
    template <typename Y>
    void InitWeakThis(EnableSharedFromThis<Y>* e) {
        e->weak_this_ = SharedPtr<Y>(*this, static_cast<Y*>(ptr_));
    }
    void InitWeakThis(...) {
    }

    SharedPtr(ControlBlock* block, Tag) : block_(block) {
        if (block_ != nullptr) {
            block_->IncrementStrong();
            ptr_ = static_cast<T*>(block_->GetRawPtr());
        }
    }

    template <typename Y>
    friend class WeakPtr;

    template <typename Y>
    friend class SharedPtr;

    template <typename Y, typename... Args>
    friend SharedPtr<Y> MakeShared(Args&&... args);

    T* ptr_ = nullptr;
    ControlBlock* block_;
};

template <typename T, typename U>
inline bool operator==(const SharedPtr<T>& left, const SharedPtr<U>& right) {
    return left.Get() == right.Get();
};

// Allocate memory only once
template <typename T, typename... Args>
SharedPtr<T> MakeShared(Args&&... args) {
    ControlBlockEmbedded<T>* block = new ControlBlockEmbedded<T>(std::forward<Args>(args)...);
    SharedPtr<T> curr(block, Tag{});
    curr.InitWeakThis(static_cast<T*>(block->GetRawPtr()));
    return curr;
};
