#pragma once

#include "object.h"
#include <vector>

class Function : public Object {
public:
    virtual std::shared_ptr<Object> Func(const std::vector<std::shared_ptr<Object>>& args) = 0;
    std::shared_ptr<Object> AlculationOn(Interpreter* interpreter,
                                         std::shared_ptr<Scope> scope) override {
        return shared_from_this();
    }
    std::string Serialization() override {
        return "function";
    }
};

enum class ArithmeticOp { ADD, SUB, MUL, DIV };

class ArithmeticFunc : public Function {
public:
    explicit ArithmeticFunc(const ArithmeticOp op) : op_(op) {
    }

    std::shared_ptr<Object> Func(const std::vector<std::shared_ptr<Object>>& args) override;

private:
    ArithmeticOp op_;
};

enum class ComparisonOp { EQUAL, LESS, GREATER, LESS_EQUAL, GREATER_EQUAL };

class ComparisonFunc : public Function {
public:
    explicit ComparisonFunc(const ComparisonOp op) : op_(op) {
    }

    std::shared_ptr<Object> Func(const std::vector<std::shared_ptr<Object>>& args) override;

private:
    ComparisonOp op_;
};

enum class Type { IS_NUMBER, IS_BOOLEAN, IS_PAIR, IS_NULL, IS_LIST, IS_SYMBOL };

class TypeFunc : public Function {
public:
    explicit TypeFunc(const Type type) : type_(type) {
    }

    std::shared_ptr<Object> Func(const std::vector<std::shared_ptr<Object>>& args) override;

private:
    Type type_;
};

class MaxFunc : public Function {
public:
    std::shared_ptr<Object> Func(const std::vector<std::shared_ptr<Object>>& args) override;
};

class MinFunc : public Function {
public:
    std::shared_ptr<Object> Func(const std::vector<std::shared_ptr<Object>>& args) override;
};

class AbsFunc : public Function {
public:
    std::shared_ptr<Object> Func(const std::vector<std::shared_ptr<Object>>& args) override;
};

class NotFunc : public Function {
public:
    std::shared_ptr<Object> Func(const std::vector<std::shared_ptr<Object>>& args) override;
};

class ConsFunc : public Function {
public:
    std::shared_ptr<Object> Func(const std::vector<std::shared_ptr<Object>>& args) override;
};

class CarFunc : public Function {
public:
    std::shared_ptr<Object> Func(const std::vector<std::shared_ptr<Object>>& args) override;
};

class CdrFunc : public Function {
public:
    std::shared_ptr<Object> Func(const std::vector<std::shared_ptr<Object>>& args) override;
};

class ListFunc : public Function {
public:
    std::shared_ptr<Object> Func(const std::vector<std::shared_ptr<Object>>& args) override;
};

class ListRefFunc : public Function {
public:
    std::shared_ptr<Object> Func(const std::vector<std::shared_ptr<Object>>& args) override;
};

class ListTailFunc : public Function {
public:
    std::shared_ptr<Object> Func(const std::vector<std::shared_ptr<Object>>& args) override;
};

class LambdaFunc : public Function {
    Interpreter* interpreter_;
    std::vector<std::string> argv_;
    std::vector<std::shared_ptr<Object>> body_;
    std::shared_ptr<Scope> scope_;

public:
    LambdaFunc(Interpreter* interpreter, std::vector<std::string> argv,
               std::vector<std::shared_ptr<Object>> body, std::shared_ptr<Scope> scope);

    std::shared_ptr<Object> Func(const std::vector<std::shared_ptr<Object>>& args) override;
};