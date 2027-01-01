#pragma once
#include<iostream>
#include <string>
#include <vector>
#include <variant>
#include <unordered_map>
#include <iomanip>
#include "utils.hpp"

class LoxCallable;
class LoxClass;
class LoxInstance;

using String = std::string;
using Nil = std::monostate;
using LoxObject = std::variant<
    Nil,
    double,
    String,
    bool,
    LoxCallable*,
    LoxInstance*
>;

enum class ErrorType {
    SCANNER,
    PARSER,
    RESOLVER,
    RUNTIME,
    INTERNAL
};

enum class TokenType {
    // single character
    LEFT_PAREN, RIGHT_PAREN, LEFT_BRACE, RIGHT_BRACE,
    COMMA, DOT, SEMICOLON, SLASH, STAR,

    // one or double character
    NOT, NOT_EQUAL,
    EQUAL, EQUAL_EQUAL,
    GREATER, GREATER_EQUAL,
    LESS, LESS_EQUAL,
    PLUS, PLUS_PLUS,
    MINUS, MINUS_MINUS,

    // Literals
    IDENTIFIER, STRING, NUMBER,

    // Keywords
    AND, CLASS, ELSE, FALSE, FUN, FOR, IF, NIL, OR,
    PRINT, RETURN, SUPER, THIS, TRUE, VAR, WHILE,

    END_OF_FILE
};

enum class FunctionType {
    NONE,
    FUNCTION,
    METHOD,
    INITIALIZER
};

enum class ClassType {
    NONE,
    CLASS,
    SUBCLASS
};

using KeywordMap = std::unordered_map<std::string, TokenType>;
inline const KeywordMap KEYWORDS = {
    {"and",   TokenType::AND},
    {"class", TokenType::CLASS},
    {"else",  TokenType::ELSE},
    {"false", TokenType::FALSE},
    {"true", TokenType::TRUE},
    {"for", TokenType::FOR},
    {"fun",   TokenType::FUN},
    {"if",    TokenType::IF},
    {"nil",   TokenType::NIL},
    {"or",   TokenType::OR},
    {"print",   TokenType::PRINT},
    {"return",   TokenType::RETURN},
    {"super",   TokenType::SUPER},
    {"this",   TokenType::THIS},
    {"var",   TokenType::VAR},
    {"while",   TokenType::WHILE}
};


struct Token
{
    TokenType type;
    std::string lexeme;
    LoxObject literal;
    int line;
};

Token getToken(TokenType tk, std::string lexeme);
std::string tokenTypeToString(TokenType type);
std::ostream& operator<<(std::ostream& os, TokenType type);
std::ostream& operator<<(std::ostream& os, const LoxObject& obj);
void printToken(Token tk);

[[noreturn]] void printError(ErrorType type, const String& msg, int line);


