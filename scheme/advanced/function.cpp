#include "function.h"
#include "error.h"
#include "scope.h"

#include <algorithm>
#include <cmath>
#include <vector>

std::shared_ptr<Object> ArithmeticFunc::Func(const std::vector<std::shared_ptr<Object>>& args) {
    switch (op_) {
        case ArithmeticOp::ADD: {
            if (args.empty()) {
                return std::make_shared<Number>(0);
            }
            int sum = 0;
            for (const auto& arg : args) {
                auto num = As<Number>(arg);
                if (!num) {
                    throw RuntimeError("Invalid argument for sum");
                }
                sum += num->GetValue();
            }
            return std::make_shared<Number>(sum);
        }

        case ArithmeticOp::SUB: {
            if (args.empty()) {
                throw RuntimeError("Not enough args for sub");
            }
            auto num = As<Number>(args[0]);
            if (!num) {
                throw RuntimeError("Invalid argument for sub");
            }
            int diff = num->GetValue();
            if (args.size() == 1) {
                return std::make_shared<Number>(-diff);
            }
            for (size_t i = 1; i < args.size(); ++i) {
                num = As<Number>(args[i]);
                if (!num) {
                    throw RuntimeError("Invalid argument for sub");
                }
                diff -= num->GetValue();
            }
            return std::make_shared<Number>(diff);
        }

        case ArithmeticOp::MUL: {
            if (args.empty()) {
                return std::make_shared<Number>(1);
            }
            int prod = 1;
            for (const auto& arg : args) {
                auto num = As<Number>(arg);
                if (!num) {
                    throw RuntimeError("Invalid argument for mul");
                }
                prod *= num->GetValue();
            }
            return std::make_shared<Number>(prod);
        }

        case ArithmeticOp::DIV: {
            if (args.empty()) {
                throw RuntimeError("Not enough args for div");
            }
            auto num = As<Number>(args[0]);
            if (!num) {
                throw RuntimeError("Invalid argument for div");
            }
            int quotient = num->GetValue();
            for (size_t i = 1; i < args.size(); ++i) {
                num = As<Number>(args[i]);
                if (!num) {
                    throw RuntimeError("Invalid argument for div");
                }
                quotient /= num->GetValue();
            }
            return std::make_shared<Number>(quotient);
        }
    }

    throw RuntimeError("Undefined arithmetic operation");
}

std::shared_ptr<Object> ComparisonFunc::Func(const std::vector<std::shared_ptr<Object>>& args) {
    if (args.empty()) {
        return std::make_shared<Symbol>("#t");
    }

    for (size_t i = 0; i < args.size() - 1; ++i) {
        auto num1 = As<Number>(args[i]);
        auto num2 = As<Number>(args[i + 1]);
        if (!num1 || !num2) {
            throw RuntimeError("Invalid argument for comparison");
        }
        int curr = num1->GetValue();
        int next = num2->GetValue();
        bool flag = false;

        switch (op_) {
            case ComparisonOp::EQUAL:
                flag = (curr == next);
                break;
            case ComparisonOp::LESS:
                flag = (curr < next);
                break;
            case ComparisonOp::GREATER:
                flag = (curr > next);
                break;
            case ComparisonOp::LESS_EQUAL:
                flag = (curr <= next);
                break;
            case ComparisonOp::GREATER_EQUAL:
                flag = (curr >= next);
                break;
        }

        if (!flag) {
            return std::make_shared<Symbol>("#f");
        }
    }

    return std::make_shared<Symbol>("#t");
}

std::shared_ptr<Object> TypeFunc::Func(const std::vector<std::shared_ptr<Object>>& args) {
    if (args.size() != 1) {
        throw RuntimeError("Invalid amount of args for predicate");
    }
    const auto& obj = args[0];
    bool flag = false;

    switch (type_) {
        case Type::IS_NUMBER:
            flag = Is<Number>(obj);
            break;

        case Type::IS_BOOLEAN: {
            auto symb = As<Symbol>(obj);
            flag = (symb && (symb->GetName() == "#t" || symb->GetName() == "#f"));
            break;
        }

        case Type::IS_PAIR:
            flag = (obj != nullptr && Is<Cell>(obj));
            break;

        case Type::IS_NULL:
            flag = (obj == nullptr);
            break;

        case Type::IS_LIST:
            flag = (obj == nullptr || IsProperList(obj));
            break;

        case Type::IS_SYMBOL: {
            auto symb = As<Symbol>(obj);
            flag = (symb && symb->GetName() != "#t" && symb->GetName() != "#f");
            break;
        }
    }

    return std::make_shared<Symbol>(flag ? "#t" : "#f");
}

std::shared_ptr<Object> MaxFunc::Func(const std::vector<std::shared_ptr<Object>>& args) {
    if (args.empty()) {
        throw RuntimeError("Not enough args for max");
    }
    auto num = As<Number>(args[0]);
    if (!num) {
        throw RuntimeError("Invalid argument for max");
    }
    int max = num->GetValue();
    for (size_t i = 1; i < args.size(); ++i) {
        num = As<Number>(args[i]);
        if (!num) {
            throw RuntimeError("Invalid argument for max");
        }
        max = std::max(max, num->GetValue());
    }
    return std::make_shared<Number>(max);
}

std::shared_ptr<Object> MinFunc::Func(const std::vector<std::shared_ptr<Object>>& args) {
    if (args.empty()) {
        throw RuntimeError("Not enough args for min");
    }
    auto num = As<Number>(args[0]);
    if (!num) {
        throw RuntimeError("Invalid argument for min");
    }
    int min = num->GetValue();
    for (size_t i = 1; i < args.size(); ++i) {
        num = As<Number>(args[i]);
        if (!num) {
            throw RuntimeError("Invalid argument for max");
        }
        min = std::min(min, num->GetValue());
    }
    return std::make_shared<Number>(min);
}

std::shared_ptr<Object> AbsFunc::Func(const std::vector<std::shared_ptr<Object>>& args) {
    if (args.size() != 1) {
        throw RuntimeError("Not enough args for abs");
    }
    auto num = As<Number>(args[0]);
    if (!num) {
        throw RuntimeError("Invalid argument for abs");
    }
    return std::make_shared<Number>(std::abs(num->GetValue()));
}

std::shared_ptr<Object> NotFunc::Func(const std::vector<std::shared_ptr<Object>>& args) {
    if (args.size() != 1) {
        throw RuntimeError("Not enough args for not");
    }
    const auto& arg = args[0];
    auto symb = As<Symbol>(arg);
    bool is_false = (symb && symb->GetName() == "#f");
    return std::make_shared<Symbol>(is_false ? "#t" : "#f");
}

std::shared_ptr<Object> ConsFunc::Func(const std::vector<std::shared_ptr<Object>>& args) {
    if (args.size() != 2) {
        throw RuntimeError("Not enough args for cons");
    }
    return std::make_shared<Cell>(args[0], args[1]);
}

std::shared_ptr<Object> CarFunc::Func(const std::vector<std::shared_ptr<Object>>& args) {
    if (args.size() != 1) {
        throw RuntimeError("Not enough args for car");
    }
    auto cell = As<Cell>(args[0]);
    if (!cell) {
        throw RuntimeError("Invalid args for car");
    }
    return cell->GetFirst();
}

std::shared_ptr<Object> CdrFunc::Func(const std::vector<std::shared_ptr<Object>>& args) {
    if (args.size() != 1) {
        throw RuntimeError("Not enough args for cdr");
    }
    auto cell = As<Cell>(args[0]);
    if (!cell) {
        throw RuntimeError("Invalid args for cdr");
    }
    return cell->GetSecond();
}

std::shared_ptr<Object> ListFunc::Func(const std::vector<std::shared_ptr<Object>>& args) {
    if (args.empty()) {
        return nullptr;
    }
    std::shared_ptr<Object> list = nullptr;
    for (int i = args.size() - 1; i >= 0; --i) {
        list = std::make_shared<Cell>(args[i], list);
    }

    return list;
}

std::shared_ptr<Object> ListRefFunc::Func(const std::vector<std::shared_ptr<Object>>& args) {
    if (args.size() != 2) {
        throw RuntimeError("Not enough args for list-ref");
    }
    auto list = args[0];
    auto num = As<Number>(args[1]);
    if (!num) {
        throw RuntimeError("Invalid index for list-ref");
    }

    int idx = num->GetValue();
    if (idx < 0) {
        throw RuntimeError("Invalid negative index for list-ref");
    }

    auto curr = list;
    for (int i = 0; i < idx; ++i) {
        auto cell = As<Cell>(curr);
        if (!cell) {
            throw RuntimeError("Index out of range in list-ref");
        }
        curr = cell->GetSecond();
    }

    auto cell = As<Cell>(curr);
    if (!cell) {
        throw RuntimeError("Index out of range in list-ref");
    }

    return cell->GetFirst();
}

std::shared_ptr<Object> ListTailFunc::Func(const std::vector<std::shared_ptr<Object>>& args) {
    if (args.size() != 2) {
        throw RuntimeError("Not enough args for list-tail");
    }
    auto list = args[0];
    auto num = As<Number>(args[1]);
    if (!num) {
        throw RuntimeError("Invalid index for list-tail");
    }

    int idx = num->GetValue();
    if (idx < 0) {
        throw RuntimeError("Invalid negative index for list-tail");
    }

    auto curr = list;
    for (int64_t i = 0; i < idx; ++i) {
        auto cell = As<Cell>(curr);
        if (!cell) {
            throw RuntimeError("Index out of range in list-tail");
        }
        curr = cell->GetSecond();
    }

    return curr;
}

LambdaFunc::LambdaFunc(Interpreter* interpreter, std::vector<std::string> argv,
                       std::vector<std::shared_ptr<Object>> body, std::shared_ptr<Scope> scope)
    : interpreter_(interpreter), argv_(std::move(argv)), body_(std::move(body)), scope_(scope){};

std::shared_ptr<Object> LambdaFunc::Func(const std::vector<std::shared_ptr<Object>>& args) {
    if (args.size() != argv_.size()) {
        throw RuntimeError("Not enough args for lambda");
    }

    auto new_scope = std::make_shared<Scope>(scope_);
    for (size_t i = 0; i < argv_.size(); ++i) {
        new_scope->Define(argv_[i], args[i]);
    }

    std::shared_ptr<Object> res = nullptr;
    for (const auto& arg : body_) {
        res = arg->AlculationOn(interpreter_, new_scope);
    }

    return res;
}