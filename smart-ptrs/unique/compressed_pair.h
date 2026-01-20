#pragma once

#include <type_traits>
#include <utility>

template <typename T, int serial, bool is_ebo = std::is_empty_v<T> && !std::is_final_v<T>>
class CompressedPairItem {
public:
    CompressedPairItem() = default;

    template <typename... Args>
    explicit CompressedPairItem(Args&&... args) : Item_(std::forward<Args>(args)...) {
    }

    T& GetItem() {
        return Item_;
    }

    const T& GetItem() const {
        return Item_;
    }

    T Item_;
};

template <typename T, int serial>
class CompressedPairItem<T, serial, true> : public T {
public:
    CompressedPairItem() = default;

    template <typename... Args>
    explicit CompressedPairItem(Args&&... args) : T(std::forward<Args>(args)...) {
    }

    T& GetItem() {
        return *this;
    }

    const T& GetItem() const {
        return *this;
    }
};

template <typename U, typename V>
class CompressedPair : private CompressedPairItem<U, 0>, private CompressedPairItem<V, 1> {
public:
    CompressedPair() = default;

    template <typename T>
    explicit CompressedPair(T&& first)
        : CompressedPairItem<U, 0>(std::forward<T>(first)), CompressedPairItem<V, 1>() {
    }

    template <typename T1, typename T2>
    CompressedPair(T1&& first, T2&& second)
        : CompressedPairItem<U, 0>(std::forward<T1>(first)),
          CompressedPairItem<V, 1>(std::forward<T2>(second)) {
    }

    U& GetFirst() {
        return CompressedPairItem<U, 0>::GetItem();
    }

    const U& GetFirst() const {
        return CompressedPairItem<U, 0>::GetItem();
    }

    V& GetSecond() {
        return CompressedPairItem<V, 1>::GetItem();
    }

    const V& GetSecond() const {
        return CompressedPairItem<V, 1>::GetItem();
    }
};