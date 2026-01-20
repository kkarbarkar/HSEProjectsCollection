#pragma once

#include <string>
#include <memory>
#include <map>

class Object;

class Scope : public std::enable_shared_from_this<Scope> {
    std::map<std::string, std::shared_ptr<Object>> values_;
    std::shared_ptr<Scope> parent_;

public:
    Scope(std::shared_ptr<Scope> parent = nullptr);
    void Define(const std::string& name, std::shared_ptr<Object> value);
    void Set(const std::string& name, std::shared_ptr<Object> value);
    std::shared_ptr<Object> GetValue(const std::string& name);
};