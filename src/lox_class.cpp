#include "lox_class.hpp"
#include "token.hpp"
#include "lox_instance.hpp"

LoxClass::LoxClass(String name)
{
	this->m_name = name;
}

LoxClass::LoxClass(String name, LoxClass *superclass, HashMap<String, LoxFunction *> methods)
{
	this->m_name = name;
	this->m_methods = methods;
	this->m_superclass = superclass;
}

String LoxClass::getName()
{
    return m_name;
}

LoxFunction *LoxClass::findMethod(String name)
{
	if(m_methods.containsKey(name))
		return m_methods.get(name);
	

	if(m_superclass != nullptr)
	{
		return m_superclass->findMethod(name);
	}
	  
	return nullptr;
}

LoxClass *LoxClass::asLoxClass(const LoxObject &object)
{
    if(!std::holds_alternative<LoxCallable*>(object))
	{
		return nullptr;
	}

	return dynamic_cast<LoxClass*>(
		std::get<LoxCallable*>(object)
	);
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
		initializer->bind(interpreter, instance)->call(interpreter, arguments);
	}


	return instance;
}



