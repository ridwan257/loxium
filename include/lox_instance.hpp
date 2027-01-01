#pragma once

#include "token.hpp"
#include "lox_class.hpp"
#include "utils.hpp"
#include "interpreter.hpp"


class LoxInstance
{
private:
	LoxClass* m_klass;
	HashMap<String, LoxObject> m_fields;

public:
	LoxInstance(LoxClass* klass);

	String toString();
	LoxObject get(Interpreter& interpreter, Token name);
	void set(Token name, LoxObject value);
};