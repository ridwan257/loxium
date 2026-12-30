
#include "native_function.hpp"
#include "interpreter.hpp"
#include "token.hpp"


int HeapSize::arity()
{
    return 0;
}

LoxObject HeapSize::call(
    Interpreter& interpreter,
    const std::vector<LoxObject>& arguments)
{
    return static_cast<double>(interpreter.getHeapSize());
}