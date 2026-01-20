#include "scope.h"
#include "error.h"

Scope::Scope(std::shared_ptr<Scope> parent) : parent_(parent) {
}

void Scope::Define(const std::string& name, std::shared_ptr<Object> value) {
    values_[name] = value;
}
void Scope::Set(const std::string& name, std::shared_ptr<Object> value) {
    auto curr = shared_from_this();
    while (curr != nullptr) {
        if (auto it = curr->values_.find(name); it != curr->values_.end()) {
            it->second = value;
            return;
        }
        curr = curr->parent_;
    }
    throw NameError("Invalid name for set!");
}

std::shared_ptr<Object> Scope::GetValue(const std::string& name) {
    auto curr = shared_from_this();
    while (curr != nullptr) {
        if (auto it = curr->values_.find(name); it != curr->values_.end()) {
            return it->second;
        }
        curr = curr->parent_;
    }
    return nullptr;
}
