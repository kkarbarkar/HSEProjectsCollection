#pragma once

#include "scope.h"
#include <string>
#include <map>
#include <memory>

class Interpreter {
public:
    Interpreter();
    std::string Run(const std::string& in);

private:
    std::shared_ptr<Scope> global_scope_;
};
