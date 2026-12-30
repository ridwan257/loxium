#pragma once
#include "token.hpp"

class Interpreter;
class Environment;

class LoxCallable
{
public:
    virtual String toString() = 0;

    virtual int arity() = 0;

    virtual LoxObject call(
        Interpreter& interpreter,
        const std::vector<LoxObject>& arguments
    ) = 0;

    virtual ~LoxCallable() = default;
};