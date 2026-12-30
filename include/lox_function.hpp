#pragma once
#include "lox_callable.hpp"
#include "token.hpp"


class FunctionStmt;

class LoxFunction : public LoxCallable
{
private:
    FunctionStmt* declaration;
    Environment* closure;

public:
    LoxFunction(FunctionStmt* declaration, Environment* closure);
    LoxFunction* bind(LoxInstance* instance);

    int arity() override;

    LoxObject call(
        Interpreter& interpreter,
        const std::vector<LoxObject>& arguments
    ) override;

    String toString() override;
};

