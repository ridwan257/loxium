#pragma once
#include "token.hpp"

using VarMap = std::unordered_map<String, LoxObject>;

class Environment
{
private:
    Environment* enclosing;
    VarMap values;
    
public:
    Environment() { enclosing = nullptr; }
    Environment(Environment* outer) { enclosing = outer; }

    VarMap getValues() { return values; }

    void dump() const
    {
        std::cout << "Address: " << static_cast<const void*>(this) << std::endl;
        if(enclosing != nullptr)
            std::cout << "Enclosing: " << static_cast<const void*>(enclosing) 
                << std::endl;
        
        for (const auto& [name, value] : values)
        {
            std::cout << name << " = " << value << std::endl;
        }
    }

    inline void define(String name, LoxObject value)
    {
        values.insert_or_assign(name, value);
    }

    inline LoxObject get(Token name)
    {
        VarMap::iterator it = values.find(name.lexeme);

        if(it != values.end())
        {
            return it->second;
        }

        if(enclosing != nullptr)
        {
            return enclosing->get(name);
        }

        printError(
            ErrorType::RUNTIME,
            "Undefined variable '" + name.lexeme + "'.",
            name.line
        );
    }

    inline LoxObject getAt(int distance, Token name)
    {
        Environment* en = this;
        for(int i = 0; i < distance; i++)
        {
            en = en->enclosing;
        }

        VarMap::iterator it = en->values.find(name.lexeme);
        if(it == en->values.end())
        {
            printError(
                ErrorType::INTERNAL,
                "Resolved variable '" + name.lexeme +
                "' not found at lexical distance " +
                std::to_string(distance) + ".",
                name.line
            );
        }

        return it->second;
    }

    inline void assignAt(int distance, Token name, LoxObject value)
    {
        Environment* en = this;
        for(int i = 0; i < distance; i++)
        {
            en = en->enclosing;
        }

        VarMap::iterator it = en->values.find(name.lexeme);
        if(it == en->values.end())
        {
            std::cerr << "[Line " << name.line << "]:" <<
                "Variable " + name.lexeme + " not defined!" << std::endl;
        
            std::exit(1);
        }

        en->values[name.lexeme] = value;
    }

    void assign(const Token& name, const LoxObject& value)
    {
        VarMap::iterator it = values.find(name.lexeme);

        if(it != values.end())
        {
            it->second = value;
            return;
        }

        if(enclosing != nullptr)
        {
            enclosing->assign(name, value);
            return;
        }

        std::cerr << "[Line " << name.line << "]:" <<
                 "Variable " + name.lexeme + " not defined!" << std::endl;
        
        std::exit(1);
    }
};