#pragma once

#include "sw_fwd.h"  // Forward declaration

#include <cstddef>  // std::nullptr_t
#include <type_traits>
#include <utility>

class ControlBlock {
public:
    virtual void OnZeroStrong() = 0;
    virtual void* GetRawPtr() = 0;
    virtual const void* GetRawPtr() const = 0;

    void IncrementStrong() {
        ++strong_;
    }

    void DecrementStrong() {
        --strong_;
        if (strong_ == 0) {
            OnZeroStrong();
            delete this;
        }
    }

    virtual ~ControlBlock() {
    }

    int GetStrongCount() const {
        return strong_;
    };

private:
    int strong_ = 0;
};

template <typename T>
class ControlBlockPointer : public ControlBlock {
public:
    ControlBlockPointer(T* ptr = nullptr) : ptr_(ptr) {
    }

    virtual void OnZeroStrong() override {
        delete ptr_;
    }

    virtual void* GetRawPtr() override {
        return static_cast<void*>(ptr_);
    }

    virtual const void* GetRawPtr() const override {
        return static_cast<const void*>(ptr_);
    }

private:
    T* ptr_ = nullptr;
};

template <typename T>
class ControlBlockEmbedded : public ControlBlock {
public:
    template <typename... Args>
    ControlBlockEmbedded(Args&&... args) {
        new (&storage_) T(std::forward<Args>(args)...);
    }

    void OnZeroStrong() override {
        reinterpret_cast<T*>(&storage_)->~T();
    }

    virtual void* GetRawPtr() override {
        return static_cast<void*>(&storage_);
    }

    virtual const void* GetRawPtr() const override {
        return static_cast<const void*>(&storage_);
    }

private:
    std::aligned_storage_t<sizeof(T), alignof(T)> storage_;
};

struct Tag {};

// https://en.cppreference.com/w/cpp/memory/shared_ptr
template <typename T>
class SharedPtr {
public:
    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    SharedPtr() : ptr_(nullptr), block_(nullptr){};
    SharedPtr(std::nullptr_t) : ptr_(nullptr), block_(nullptr){};
    template <typename Y = T>
    explicit SharedPtr(Y* ptr) : ptr_(ptr), block_(new ControlBlockPointer<Y>(ptr)) {
        if (block_ != nullptr) {
            block_->IncrementStrong();
        }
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
        if (this == &other) {
            return *this;
        }
        SharedPtr curr(other);
        Swap(curr);
        return *this;
    };
    SharedPtr& operator=(SharedPtr&& other) {
        if (this == &other) {
            return *this;
        }
        SharedPtr curr(std::move(other));
        Swap(curr);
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
    template <typename Y = T>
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
    return SharedPtr<T>(block, Tag{});
};

// Look for usage examples in tests
template <typename T>
class EnableSharedFromThis {
public:
    SharedPtr<T> SharedFromThis();
    SharedPtr<const T> SharedFromThis() const;

    WeakPtr<T> WeakFromThis() noexcept;
    WeakPtr<const T> WeakFromThis() const noexcept;
};
