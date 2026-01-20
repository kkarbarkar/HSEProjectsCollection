#include "scheme.h"
#include "object.h"
#include "tokenizer.h"
#include "parser.h"
#include "error.h"
#include "function.h"

#include <sstream>
#include <iostream>

Interpreter::Interpreter() {
    functions_["+"] = std::make_shared<ArithmeticFunc>(ArithmeticOp::ADD);
    functions_["-"] = std::make_shared<ArithmeticFunc>(ArithmeticOp::SUB);
    functions_["*"] = std::make_shared<ArithmeticFunc>(ArithmeticOp::MUL);
    functions_["/"] = std::make_shared<ArithmeticFunc>(ArithmeticOp::DIV);

    functions_["="] = std::make_shared<ComparisonFunc>(ComparisonOp::EQUAL);
    functions_["<"] = std::make_shared<ComparisonFunc>(ComparisonOp::LESS);
    functions_[">"] = std::make_shared<ComparisonFunc>(ComparisonOp::GREATER);
    functions_["<="] = std::make_shared<ComparisonFunc>(ComparisonOp::LESS_EQUAL);
    functions_[">="] = std::make_shared<ComparisonFunc>(ComparisonOp::GREATER_EQUAL);

    functions_["max"] = std::make_shared<MaxFunc>();
    functions_["min"] = std::make_shared<MinFunc>();
    functions_["abs"] = std::make_shared<AbsFunc>();

    functions_["number?"] = std::make_shared<TypeFunc>(Type::IS_NUMBER);
    functions_["boolean?"] = std::make_shared<TypeFunc>(Type::IS_BOOLEAN);
    functions_["pair?"] = std::make_shared<TypeFunc>(Type::IS_PAIR);
    functions_["null?"] = std::make_shared<TypeFunc>(Type::IS_NULL);
    functions_["list?"] = std::make_shared<TypeFunc>(Type::IS_LIST);
    functions_["symbol?"] = std::make_shared<TypeFunc>(Type::IS_SYMBOL);

    functions_["not"] = std::make_shared<NotFunc>();
    functions_["cons"] = std::make_shared<ConsFunc>();
    functions_["car"] = std::make_shared<CarFunc>();
    functions_["cdr"] = std::make_shared<CdrFunc>();
    functions_["list"] = std::make_shared<ListFunc>();
    functions_["list-ref"] = std::make_shared<ListRefFunc>();
    functions_["list-tail"] = std::make_shared<ListTailFunc>();
}

std::shared_ptr<Function> Interpreter::GetFunc(const std::string& name) const {
    auto func = functions_.find(name);
    if (func != functions_.end()) {
        return func->second;
    }
    return nullptr;
}

std::string Interpreter::Run(const std::string& in) {
    std::stringstream ss(in);
    Tokenizer tokenizer(&ss);
    auto ast = Read(&tokenizer);
    if (ast == nullptr) {
        return "";
    }
    auto solved = ast->AlculationOn(this);
    return ::Serialization(solved);
}
