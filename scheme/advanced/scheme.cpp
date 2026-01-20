#include "scheme.h"
#include "object.h"
#include "tokenizer.h"
#include "parser.h"
#include "error.h"
#include "function.h"

#include <sstream>
#include <iostream>

Interpreter::Interpreter() {
    global_scope_ = std::make_shared<Scope>();

    global_scope_->Define("+", std::make_shared<ArithmeticFunc>(ArithmeticOp::ADD));
    global_scope_->Define("-", std::make_shared<ArithmeticFunc>(ArithmeticOp::SUB));
    global_scope_->Define("*", std::make_shared<ArithmeticFunc>(ArithmeticOp::MUL));
    global_scope_->Define("/", std::make_shared<ArithmeticFunc>(ArithmeticOp::DIV));

    global_scope_->Define("=", std::make_shared<ComparisonFunc>(ComparisonOp::EQUAL));
    global_scope_->Define("<", std::make_shared<ComparisonFunc>(ComparisonOp::LESS));
    global_scope_->Define(">", std::make_shared<ComparisonFunc>(ComparisonOp::GREATER));
    global_scope_->Define("<=", std::make_shared<ComparisonFunc>(ComparisonOp::LESS_EQUAL));
    global_scope_->Define(">=", std::make_shared<ComparisonFunc>(ComparisonOp::GREATER_EQUAL));

    global_scope_->Define("max", std::make_shared<MaxFunc>());
    global_scope_->Define("min", std::make_shared<MinFunc>());
    global_scope_->Define("abs", std::make_shared<AbsFunc>());

    global_scope_->Define("number?", std::make_shared<TypeFunc>(Type::IS_NUMBER));
    global_scope_->Define("boolean?", std::make_shared<TypeFunc>(Type::IS_BOOLEAN));
    global_scope_->Define("pair?", std::make_shared<TypeFunc>(Type::IS_PAIR));
    global_scope_->Define("null?", std::make_shared<TypeFunc>(Type::IS_NULL));
    global_scope_->Define("list?", std::make_shared<TypeFunc>(Type::IS_LIST));
    global_scope_->Define("symbol?", std::make_shared<TypeFunc>(Type::IS_SYMBOL));

    global_scope_->Define("not", std::make_shared<NotFunc>());
    global_scope_->Define("cons", std::make_shared<ConsFunc>());
    global_scope_->Define("car", std::make_shared<CarFunc>());
    global_scope_->Define("cdr", std::make_shared<CdrFunc>());
    global_scope_->Define("list", std::make_shared<ListFunc>());
    global_scope_->Define("list-ref", std::make_shared<ListRefFunc>());
    global_scope_->Define("list-tail", std::make_shared<ListTailFunc>());
}

std::string Interpreter::Run(const std::string& in) {
    std::stringstream ss(in);
    Tokenizer tokenizer(&ss);
    auto ast = Read(&tokenizer);
    if (ast == nullptr) {
        return "";
    }
    auto solved = ast->AlculationOn(this, global_scope_);
    return ::Serialization(solved);
}
