#pragma once

#include <string>
#include <map>
#include <memory>

class Function;

class Interpreter {
public:
    Interpreter();
    std::string Run(const std::string& in);
    std::shared_ptr<Function> GetFunc(const std::string& name) const;

private:
    std::map<std::string, std::shared_ptr<Function>> functions_;
};
