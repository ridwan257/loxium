#include "lox_class.hpp"
#include "token.hpp"
#include "lox_instance.hpp"

LoxClass::LoxClass(String name)
{
	this->m_name = name;
}

LoxClass::LoxClass(String name, HashMap<String, LoxFunction *> methods)
{
	this->m_name = name;
	this->m_methods = methods;
}

String LoxClass::getName()
{
    return m_name;
}

LoxFunction *LoxClass::findMethod(String name)
{
	if(m_methods.containsKey(name))
		return m_methods.get(name);
	
	return nullptr;
}

String LoxClass::toString()
{
	return "<class " + m_name + ">";
}


int LoxClass::arity()
{
	LoxFunction* initializer = findMethod("init");
	
	if(initializer == nullptr) return 0;

	return initializer->arity();
}

LoxObject LoxClass::call(
	Interpreter &interpreter, const std::vector<LoxObject> &arguments
)
{
	LoxInstance* instance = new LoxInstance(this);

	LoxFunction* initializer = findMethod("init");

	if(initializer != nullptr)
	{
		initializer->bind(instance)->call(interpreter, arguments);
	}


	return instance;
}



