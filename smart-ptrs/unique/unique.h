#pragma once

#include "compressed_pair.h"

#include <cstddef>  // std::nullptr_t

template <typename T>
class DefaultDeleter {
public:
    DefaultDeleter() = default;

    template <typename U>
    explicit DefaultDeleter(const DefaultDeleter<U>&) {
    }

    template <typename U>
    DefaultDeleter& operator=(DefaultDeleter<U>&&) noexcept {
        return *this;
    };

    void operator()(T* ptr) const {
        static_assert(sizeof(T) > 0);
        if (ptr != nullptr) {
            static_assert(!std::is_void_v<T>);
            delete ptr;
        }
    }
};

template <typename T>
class DefaultDeleter<T[]> {
public:
    DefaultDeleter() = default;

    template <typename U>
    explicit DefaultDeleter(const DefaultDeleter<U>&) {
    }

    template <typename U>
    DefaultDeleter& operator=(DefaultDeleter<U>&&) noexcept {
        return *this;
    };

    void operator()(T* ptr) const {
        static_assert(sizeof(T) > 0);
        if (ptr != nullptr) {
            static_assert(!std::is_void_v<T>);
            delete[] ptr;
        }
    }
};

// Primary template
template <typename T, typename Deleter = DefaultDeleter<T>>
class UniquePtr {
public:
    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    explicit UniquePtr(T* ptr = nullptr) {
        obj_.GetFirst() = ptr;
    };

    UniquePtr(T* ptr, Deleter deleter) : obj_(ptr, std::forward<Deleter>(deleter)){};

    UniquePtr(UniquePtr&& other) noexcept : obj_(other.Release(), std::move(other.GetDeleter())){};

    template <typename U, typename D>
    UniquePtr(UniquePtr<U, D>&& other) noexcept
        : obj_(other.Release(), std::move(other.GetDeleter())){};

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s

    UniquePtr& operator=(UniquePtr&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        Reset(other.Release());
        GetDeleter() = std::move(other.GetDeleter());
        return *this;
    };

    template <typename U, typename D>
    UniquePtr& operator=(UniquePtr<U, D>&& other) noexcept {
        Reset(other.Release());
        GetDeleter() = std::move(other.GetDeleter());
        return *this;
    };

    UniquePtr& operator=(std::nullptr_t) {
        Reset();
        return *this;
    };

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~UniquePtr() {
        Reset();
    };

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    T* Release() {
        T* old = obj_.GetFirst();
        obj_.GetFirst() = nullptr;
        return old;
    };
    void Reset(T* ptr = nullptr) {
        T* old = obj_.GetFirst();
        obj_.GetFirst() = ptr;
        if (old != nullptr) {
            obj_.GetSecond()(old);
        }
    };
    void Swap(UniquePtr& other) {
        std::swap(obj_, other.obj_);
    };

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Observers

    T* Get() const {
        return obj_.GetFirst();
    };

    Deleter& GetDeleter() {
        return obj_.GetSecond();
    };
    const Deleter& GetDeleter() const {
        return obj_.GetSecond();
    };
    explicit operator bool() const {
        return Get() != nullptr;
    };

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Single-object dereference operators

    template <typename U = T>
    std::enable_if_t<!std::is_void_v<U>, U&> operator*() const {
        return *Get();
    }

    T* operator->() const {
        return Get();
    }

private:
    CompressedPair<T*, Deleter> obj_;
};

// Specialization for arrays
template <typename T, typename Deleter>
class UniquePtr<T[], Deleter> {
public:
    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;

    explicit UniquePtr(T* ptr = nullptr) {
        obj_.GetFirst() = ptr;
    };

    UniquePtr(UniquePtr&& other) noexcept : obj_(other.Release(), std::move(other.GetDeleter())){};

    template <typename U, typename D>
    UniquePtr(UniquePtr<U, D>&& other) noexcept
        : obj_(other.Release(), std::move(other.GetDeleter())){};

    template <typename U, typename D>
    UniquePtr& operator=(UniquePtr<U, D>&& other) noexcept {
        Reset(other.Release());
        GetDeleter() = std::move(other.GetDeleter());
        return *this;
    };
    UniquePtr& operator=(std::nullptr_t) {
        Reset();
        return *this;
    };

    ~UniquePtr() {
        Reset();
    };

    T* Release() {
        T* old = obj_.GetFirst();
        obj_.GetFirst() = nullptr;
        return old;
    };
    void Reset(T* ptr = nullptr) {
        T* old = obj_.GetFirst();
        obj_.GetFirst() = ptr;
        if (old != nullptr) {
            obj_.GetSecond()(old);
        }
    };
    void Swap(UniquePtr& other) {
        std::swap(obj_, other.obj_);
    };

    T* Get() const {
        return obj_.GetFirst();
    };

    Deleter& GetDeleter() {
        return obj_.GetSecond();
    };
    const Deleter& GetDeleter() const {
        return obj_.GetSecond();
    };
    explicit operator bool() const {
        return Get() != nullptr;
    };

    T& operator[](int ind) {
        return Get()[ind];
    }
    T& operator[](int ind) const {
        return Get()[ind];
    }

private:
    CompressedPair<T*, Deleter> obj_;
};
