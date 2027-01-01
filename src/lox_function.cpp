#include "lox_function.hpp"
#include "stmt.hpp"
#include "lox_return.hpp"
#include "interpreter.hpp"


LoxFunction::LoxFunction(FunctionStmt* declaration, Environment* closure)
{
	this->declaration = declaration;
	this->closure = closure;
}

LoxFunction* LoxFunction::bind(Interpreter& interpreter, LoxInstance* instance)
{
	Environment *environment = interpreter.createEnvironment(closure);
	environment->define("this", instance);
	return new LoxFunction(declaration, environment);
}

String LoxFunction::toString()
{
	return "<fun " + declaration->name.lexeme + ">";
}

int LoxFunction::arity()
{
	return declaration->parameters.size();
}

LoxObject LoxFunction::call(Interpreter& interpreter, const std::vector<LoxObject>& arguments)
{
	Environment* local = interpreter.createEnvironment(closure);;

	for(std::size_t i=0; i < declaration->parameters.size(); i++)
	{
		local->define(declaration->parameters[i].lexeme, arguments[i]);
	}

	try
	{
	    interpreter.executeBlock(declaration->body, local);
	}
	catch(const LoxReturn& returned)
	{
	    return returned.value;
	}

	return Nil{};
}








