#pragma once
#include "token.hpp"

bool isDigit(char c);
bool isAlpha(char c);
bool isAlphaNumeric(char c);

class Scanner
{
private:
    std::string source;
    std::vector<Token> tokens;
    std::size_t start;
    std::size_t current;
    int line;
public:
    Scanner(std::string source);
    std::vector<Token> scanTokens();

private:
    bool isAtEnd() const;
    char advance();
    char peek() const;
    char peekNext() const;
    bool match(char next);
    void consumeString();
    void consumeNumber();
    void consumeIdentifier();
    void addToken(TokenType type, LoxObject literal = std::monostate{});
    void scanToken();  
};



