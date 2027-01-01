#pragma once

#include "token.hpp"
#include "utils.hpp"
#include "lox_function.hpp"
#include "lox_callable.hpp"


class LoxClass : public LoxCallable
{
private:
	String m_name;
	LoxClass* m_superclass;
	HashMap<String, LoxFunction*> m_methods;

public:
	LoxClass(String name);
	LoxClass(String name, LoxClass* superclass, HashMap<String, LoxFunction*> methods);

	String getName();
	LoxFunction* findMethod(String name);

	static LoxClass* asLoxClass(const LoxObject& object);

	String toString() override;
	int arity() override;
	LoxObject call(Interpreter& interpreter, const std::vector<LoxObject>& arguments) override;
};