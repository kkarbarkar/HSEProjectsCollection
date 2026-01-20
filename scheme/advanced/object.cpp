#include "object.h"
#include "error.h"
#include "scheme.h"
#include "function.h"

#include <sstream>

std::shared_ptr<Object> Number::AlculationOn(Interpreter* interpreter,
                                             std::shared_ptr<Scope> scope) {
    return shared_from_this();
}

std::string Number::Serialization() {
    return std::to_string(value_);
}

std::shared_ptr<Object> Symbol::AlculationOn(Interpreter* interpreter,
                                             std::shared_ptr<Scope> scope) {
    if (name_ == "#t" || name_ == "#f") {
        return shared_from_this();
    }
    if (auto value = scope->GetValue(name_)) {
        return value;
    }
    throw NameError("Undefined symbol");
}

std::string Symbol::Serialization() {
    return name_;
}

std::shared_ptr<Object> Cell::AlculationOn(Interpreter* interpreter, std::shared_ptr<Scope> scope) {
    if (const auto symbol = As<Symbol>(first_obj_)) {
        const std::string name = symbol->GetName();

        if (name == "define") {
            auto args = ListToVector(second_obj_);
            if (args.empty()) {
                throw SyntaxError("Invalid define call");
            }
            if (auto symb = As<Symbol>(args[0])) {
                if (args.size() != 2) {
                    throw SyntaxError("Invalid define call");
                }
                auto new_value = args[1]->AlculationOn(interpreter, scope);
                scope->Define(symb->GetName(), new_value);
                return nullptr;
            }
            if (auto cell = As<Cell>(args[0])) {
                if (args.size() < 2) {
                    throw SyntaxError("Invalid define call");
                }
                auto func = As<Symbol>(cell->GetFirst());
                if (!func) {
                    throw SyntaxError("Invalid func name");
                }

                auto argv_obj = cell->GetSecond();
                std::vector<std::string> argv;
                if (argv_obj != nullptr) {
                    auto curr = argv_obj;
                    while (curr) {
                        auto curr_cell = As<Cell>(curr);
                        if (!curr_cell) {
                            throw SyntaxError("Invalid args for lambda");
                        }
                        auto symb = As<Symbol>(curr_cell->GetFirst());
                        if (!symb) {
                            throw SyntaxError("Invalid args for lambda");
                        }
                        argv.push_back(symb->GetName());
                        curr = curr_cell->GetSecond();
                    }
                }

                std::vector<std::shared_ptr<Object>> body;
                for (size_t i = 1; i < args.size(); ++i) {
                    body.push_back(args[i]);
                }

                auto lambda = std::make_shared<LambdaFunc>(interpreter, argv, body, scope);
                scope->Define(func->GetName(), lambda);
                return nullptr;
            }
            throw SyntaxError("Invalid define call");
        }

        if (name == "set!") {
            auto args = ListToVector(second_obj_);
            if (args.size() != 2) {
                throw SyntaxError("Invalid set! call");
            }
            auto symb = As<Symbol>(args[0]);
            auto new_value = args[1]->AlculationOn(interpreter, scope);
            scope->Set(symb->GetName(), new_value);
            return nullptr;
        }

        if (name == "set-car!") {
            auto args = ListToVector(second_obj_);
            if (args.size() != 2) {
                throw SyntaxError("Invalid set! call");
            }
            auto pair = args[0]->AlculationOn(interpreter, scope);
            auto cell = As<Cell>(pair);
            if (!cell) {
                throw RuntimeError("Invalid args for set-car!");
            }
            auto new_value = args[1]->AlculationOn(interpreter, scope);
            cell->SetFirst(new_value);
            return nullptr;
        }

        if (name == "set-cdr!") {
            auto args = ListToVector(second_obj_);
            if (args.size() != 2) {
                throw SyntaxError("Invalid set! call");
            }
            auto pair = args[0]->AlculationOn(interpreter, scope);
            auto cell = As<Cell>(pair);
            if (!cell) {
                throw RuntimeError("Invalid args for set-cdr!");
            }
            auto new_value = args[1]->AlculationOn(interpreter, scope);
            cell->SetSecond(new_value);
            return nullptr;
        }

        if (name == "if") {
            auto args = ListToVector(second_obj_);
            if (args.size() != 2 && args.size() != 3) {
                throw SyntaxError("Invalid set! call");
            }

            auto condition = args[0];
            auto true_branch = args[1];
            auto false_branch = (args.size() == 3) ? args[2] : nullptr;
            auto res = condition->AlculationOn(interpreter, scope);

            bool is_true = true;
            if (auto flag = As<Symbol>(res)) {
                if (flag->GetName() == "#f") {
                    is_true = false;
                }
            }

            if (is_true) {
                return true_branch->AlculationOn(interpreter, scope);
            } else if (false_branch) {
                return false_branch->AlculationOn(interpreter, scope);
            }
            return nullptr;
        }

        if (name == "lambda") {
            auto args = ListToVector(second_obj_);
            if (args.size() < 2) {
                throw SyntaxError("Invalid lambda call");
            }

            auto argv_obj = args[0];
            std::vector<std::string> argv;
            if (argv_obj != nullptr) {
                auto curr = argv_obj;
                while (curr) {
                    auto cell = As<Cell>(curr);
                    if (!cell) {
                        throw SyntaxError("Invalid args for lambda");
                    }
                    auto symb = As<Symbol>(cell->GetFirst());
                    if (!symb) {
                        throw SyntaxError("Invalid args for lambda");
                    }
                    argv.push_back(symb->GetName());
                    curr = cell->GetSecond();
                }
            }

            std::vector<std::shared_ptr<Object>> body;
            for (size_t i = 1; i < args.size(); ++i) {
                body.push_back(args[i]);
            }

            auto lambda = std::make_shared<LambdaFunc>(interpreter, argv, body, scope);
            return lambda;
        }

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
                    res = cell->GetFirst()->AlculationOn(interpreter, scope);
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
                    res = cell->GetFirst()->AlculationOn(interpreter, scope);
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
    }

    if (first_obj_ == nullptr) {
        throw RuntimeError("Invalid function call");
    }
    auto func_obj = first_obj_->AlculationOn(interpreter, scope);
    if (!func_obj) {
        throw RuntimeError("Invalid function call");
    }
    auto func = As<Function>(func_obj);
    if (!func) {
        throw RuntimeError("Invalid cell");
    }

    auto args = ListToVector(second_obj_);
    std::vector<std::shared_ptr<Object>> calculated;
    for (auto& arg : args) {
        if (arg) {
            calculated.push_back(arg->AlculationOn(interpreter, scope));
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

void Cell::SetFirst(std::shared_ptr<Object> value) {
    first_obj_ = value;
}
void Cell::SetSecond(std::shared_ptr<Object> value) {
    second_obj_ = value;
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