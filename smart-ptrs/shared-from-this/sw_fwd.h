#pragma once

#include <exception>

// Instead of std::bad_weak_ptr
class BadWeakPtr : public std::exception {};

template <typename T>
class SharedPtr;

template <typename T>
class WeakPtr;

class ControlBlock {
public:
    virtual void OnZeroStrong() = 0;
    virtual void* GetRawPtr() = 0;
    virtual const void* GetRawPtr() const = 0;

    void IncrementStrong() {
        ++strong_;
    }

    void IncrementWeak() {
        ++weak_;
    }

    void DecrementStrong() {
        --strong_;
        if (strong_ == 0) {
            OnZeroStrong();
            DecrementWeak();
        }
    }

    void DecrementWeak() {
        --weak_;
        if (weak_ == 0 && strong_ == 0) {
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
    int weak_ = 1;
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
