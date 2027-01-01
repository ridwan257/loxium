#include "lox_instance.hpp"
#include "token.hpp"


LoxInstance::LoxInstance(LoxClass* klass)	
{
	this->m_klass = klass;
}

String LoxInstance::toString()
{
	return "<instance " + m_klass->getName() + ">";
}

LoxObject LoxInstance::get(Interpreter& interpreter, Token name)
{
	if(m_fields.containsKey(name.lexeme))
	{
		return m_fields.get(name.lexeme);
	}
	
	if(name.lexeme == "init")
	{
		printError(
			ErrorType::RUNTIME,
			"'init' method can not be called.",
			name.line
		);
	}

	LoxFunction* method = m_klass->findMethod(name.lexeme);

    if(method != nullptr)
    {
        return method->bind(interpreter, this); 
    }

	printError(
		ErrorType::RUNTIME,
		"Undefined property '" + name.lexeme + "'.",
		name.line
	);
	return Nil{};
}

void LoxInstance::set(Token name, LoxObject value)
{
	// if(!m_fields.containsKey(name.lexeme))
	// {
	// 	printError("Undefined property '" + name.lexeme + "'.", name.line);
	// }

	m_fields.put(name.lexeme, value);
}












