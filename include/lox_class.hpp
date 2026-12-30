#pragma once

#include "token.hpp"
#include "utils.hpp"
#include "lox_function.hpp"
#include "lox_callable.hpp"


class LoxClass : public LoxCallable
{
private:
	String m_name;
	HashMap<String, LoxFunction*> m_methods;

public:
	LoxClass(String name);
	LoxClass(String name, HashMap<String, LoxFunction*> methods);

	String getName();
	LoxFunction* findMethod(String name);

	String toString() override;
	int arity() override;
	LoxObject call(Interpreter& interpreter, const std::vector<LoxObject>& arguments) override;
};