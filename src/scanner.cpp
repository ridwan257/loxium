#include "scanner.hpp"



bool isDigit(char c)
{
    return c >= '0' && c <= '9';
}

bool isAlpha(char c)
{
    return (c >= 'a' && c <= 'z') || 
           (c >= 'A' && c <= 'Z') ||
           (c == '_');
}

bool isAlphaNumeric(char c)
{
    return isDigit(c) || isAlpha(c);
}



Scanner::Scanner(std::string source)
{
    this->source = source;
    this->start = 0;
    this->current = 0;
    this->line = 1;
}

std::vector<Token> Scanner::scanTokens()
{   
    while(!isAtEnd())
    {
        start = current;
        scanToken();
    }

    tokens.push_back(Token{TokenType::END_OF_FILE, "", std::monostate{}, line});
    return tokens;
}

bool Scanner::isAtEnd() const
{
    return current >= source.size();
}

char Scanner::advance()
{   
    if(isAtEnd()) return '\0';

    return source[current++]; 
}

char Scanner::peek() const
{
    if(isAtEnd()) return '\0';

    return source[current];
}

char Scanner::peekNext() const
{
    if(current + 1 >= source.size()) return '\0';

    return source[current + 1];
}

bool Scanner::match(char next)
{   
    if(isAtEnd()) return false;

    if(source[current] != next) return false;

    current++;
    return true;
}

void Scanner::addToken(TokenType type, LoxObject literal)
{
    // default argument of literal  = std::monostate{}
    std::string lexeme = source.substr(start, current - start);

    switch (type)
    {
    case TokenType::TRUE:
        literal = true;
        break;
    case TokenType::FALSE:
        literal = false;
        break;
    default:
        break;
    }

    tokens.push_back(Token{type, lexeme, literal, line});
}

void Scanner::consumeString()
{
    while(peek() != '"' && !isAtEnd())
    {
        if(peek() == '\n') line++;
        advance();
    }

    if(isAtEnd())
    {
       std::cerr <<  "Unterminated string at : " << line << std::endl;
       exit(1);
    }

    advance();

    std::string value = source.substr(start+1, current-start-2);

    addToken(TokenType::STRING, value);
}

void Scanner::consumeNumber()
{
    while(isDigit(peek())) advance();
    
    if(peek() == '.' && isDigit(peekNext()))
    {
        advance();
        while(isDigit(peek())) advance();
    }

    addToken(TokenType::NUMBER, std::stod(source.substr(start, current-start)));
}

void Scanner::consumeIdentifier()
{
    while(isAlphaNumeric(peek())) advance();

    std::string text = source.substr(start, current-start);

    TokenType type = TokenType::IDENTIFIER;
    KeywordMap::const_iterator it = KEYWORDS.find(text);

    if(it != KEYWORDS.end())
    {
        type = it->second;
    }

    addToken(type);
}

void Scanner::scanToken()
{
    char c = advance();

    switch (c)
    {
    case '(':
        addToken(TokenType::LEFT_PAREN); break;
    case ')':
        addToken(TokenType::RIGHT_PAREN); break;
    case '{':
        addToken(TokenType::LEFT_BRACE); break;
    case '}':
        addToken(TokenType::RIGHT_BRACE); break;
    case ',':
        addToken(TokenType::COMMA); break;
    case '.':
        addToken(TokenType::DOT); break;
    case ';':
        addToken(TokenType::SEMICOLON); break;
    case '*':
        addToken(TokenType::STAR); break;
    case '!':
        addToken(match('=') ? TokenType::NOT_EQUAL : TokenType::NOT); break;
    case '=':
        addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL); break;
    case '<':
        addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS); break;
    case '>':
        addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER); break;
    case '-':
        // addToken(match('-') ? TokenType::MINUS_MINUS : TokenType::MINUS); break;
        addToken(TokenType::MINUS); break;
    case '+':
        // addToken(match('+') ? TokenType::PLUS_PLUS : TokenType::PLUS); break;
        addToken(TokenType::PLUS); break;
    case '/':
        if(match('/')) {
            while(peek() != '\n' && !isAtEnd()) advance();
        } else {
            addToken(TokenType::SLASH);
        }
        break;
    case ' ':
    case '\r':
    case '\t':
        break;
    case '\n':
        line++;
        break;
    case '"': consumeString(); break;    
    default:
        if(isDigit(c))
        {
            consumeNumber();
        }
        else if(isAlpha(c))
        {
            consumeIdentifier();
        }
        else
        {
            std::cerr <<  "Unexpected character at : " << line << std::endl;
            exit(1); 
        }
    }




}
