#include "object.h"
#include "error.h"
#include "scheme.h"
#include "function.h"

#include <sstream>

std::shared_ptr<Object> Number::AlculationOn(Interpreter* interpreter) {
    return shared_from_this();
}

std::string Number::Serialization() {
    return std::to_string(value_);
}

std::shared_ptr<Object> Symbol::AlculationOn(Interpreter* interpreter) {
    if (name_ == "#t" || name_ == "#f") {
        return shared_from_this();
    }
    if (auto func = interpreter->GetFunc(name_)) {
        return func;
    }
    throw NameError("Undefined symbol");
}

std::string Symbol::Serialization() {
    return name_;
}

std::shared_ptr<Object> Cell::AlculationOn(Interpreter* interpreter) {
    const auto symbol = As<Symbol>(first_obj_);
    if (!symbol) {
        throw RuntimeError("Invalid cell");
    }

    const std::string name = symbol->GetName();
    if (name == "quote") {
        auto args = ListToVector(second_obj_);
        if (args.size() != 1) {
            throw SyntaxError("Invalid quote call");
        }
        return args[0];
    }

    if (name == "and") {
        auto curr = second_obj_;
        std::shared_ptr<Object> res = std::make_shared<Symbol>("#t");

        while (curr) {
            auto cell = As<Cell>(curr);
            if (!cell) {
                break;
            }
            if (auto first = cell->GetFirst()) {
                res = cell->GetFirst()->AlculationOn(interpreter);
            } else {
                res = nullptr;
            }
            auto symb = As<Symbol>(res);
            if (symb && symb->GetName() == "#f") {
                return res;
            }
            curr = cell->GetSecond();
        }

        return res;
    }

    if (name == "or") {
        auto curr = second_obj_;
        if (!curr) {
            return std::make_shared<Symbol>("#f");
        }
        std::shared_ptr<Object> res;

        while (curr != nullptr) {
            auto cell = As<Cell>(curr);
            if (!cell) {
                break;
            }
            if (auto first = cell->GetFirst()) {
                res = cell->GetFirst()->AlculationOn(interpreter);
            } else {
                res = nullptr;
            }
            auto symb = As<Symbol>(res);
            if (!symb || symb->GetName() != "#f") {
                return res;
            }
            curr = cell->GetSecond();
        }

        return res;
    }

    auto func = As<Function>(first_obj_->AlculationOn(interpreter));
    if (!func) {
        throw RuntimeError("Invalid cell");
    }

    auto args = ListToVector(second_obj_);
    std::vector<std::shared_ptr<Object>> calculated;
    for (auto& arg : args) {
        if (arg) {
            calculated.push_back(arg->AlculationOn(interpreter));
        } else {
            calculated.push_back(nullptr);
        }
    }
    return func->Func(calculated);
}

std::string Cell::Serialization() {
    std::stringstream ss;
    ss << "(" << ::Serialization(first_obj_);

    auto curr = second_obj_;
    while (curr) {
        auto cell = As<Cell>(curr);
        if (cell) {
            ss << " " << ::Serialization(cell->GetFirst());
            curr = cell->GetSecond();
        } else {
            ss << " . " << ::Serialization(curr);
            break;
        }
    }
    ss << ")";

    return ss.str();
}

std::string Serialization(const std::shared_ptr<Object>& obj) {
    if (obj == nullptr) {
        return "()";
    }
    return obj->Serialization();
}

bool IsProperList(const std::shared_ptr<Object>& obj) {
    std::shared_ptr<Object> curr = obj;
    while (curr) {
        std::shared_ptr<Cell> cell = As<Cell>(curr);
        if (!cell) {
            return false;
        }
        curr = cell->GetSecond();
    }
    return true;
}

std::vector<std::shared_ptr<Object>> ListToVector(const std::shared_ptr<Object>& list) {
    std::vector<std::shared_ptr<Object>> vector;
    std::shared_ptr<Object> curr = list;
    while (curr) {
        std::shared_ptr<Cell> cell = As<Cell>(curr);
        if (!cell) {
            throw RuntimeError("Not convert to cell");
        }
        vector.push_back(cell->GetFirst());
        curr = cell->GetSecond();
    }
    return vector;
}