#pragma once

#include <memory>
#include <string>

class Object : public std::enable_shared_from_this<Object> {
public:
    virtual ~Object() = default;
};

class Number : public Object {
public:
    explicit Number(const int value) : value_(value) {
    }
    int GetValue() const {
        return value_;
    }

private:
    int value_;
};

class Symbol : public Object {
public:
    Symbol(const std::string& name) : name_(name) {
    }
    const std::string& GetName() const {
        return name_;
    };

private:
    std::string name_;
};

class Cell : public Object {
public:
    Cell(const std::shared_ptr<Object>& first_obj, const std::shared_ptr<Object>& second_obj)
        : first_obj_(first_obj), second_obj_(second_obj) {
    }
    std::shared_ptr<Object> GetFirst() const {
        return first_obj_;
    }
    std::shared_ptr<Object> GetSecond() const {
        return second_obj_;
    }

private:
    std::shared_ptr<Object> first_obj_;
    std::shared_ptr<Object> second_obj_;
};

///////////////////////////////////////////////////////////////////////////////

// Runtime type checking and conversion.
// This can be helpful: https://en.cppreference.com/w/cpp/memory/shared_ptr/pointer_cast

template <class T>
std::shared_ptr<T> As(const std::shared_ptr<Object>& obj) {
    return std::dynamic_pointer_cast<T>(obj);
}

template <class T>
bool Is(const std::shared_ptr<Object>& obj) {
    return std::dynamic_pointer_cast<T>(obj) != nullptr;
}
