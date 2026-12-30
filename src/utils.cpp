#include <token.hpp>
#include <iomanip>

std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::LEFT_PAREN:    return "LEFT_PAREN";
        case TokenType::RIGHT_PAREN:   return "RIGHT_PAREN";
        case TokenType::LEFT_BRACE:    return "LEFT_BRACE";
        case TokenType::RIGHT_BRACE:   return "RIGHT_BRACE";
        case TokenType::COMMA:         return "COMMA";
        case TokenType::DOT:           return "DOT";
        case TokenType::SEMICOLON:     return "SEMICOLON";
        case TokenType::SLASH:         return "SLASH";
        case TokenType::STAR:          return "STAR";

        case TokenType::NOT:           return "NOT";
        case TokenType::NOT_EQUAL:     return "NOT_EQUAL";
        case TokenType::EQUAL:         return "EQUAL";
        case TokenType::EQUAL_EQUAL:   return "EQUAL_EQUAL";
        case TokenType::GREATER:       return "GREATER";
        case TokenType::GREATER_EQUAL: return "GREATER_EQUAL";
        case TokenType::LESS:          return "LESS";
        case TokenType::LESS_EQUAL:    return "LESS_EQUAL";
        case TokenType::PLUS:          return "PLUS";
        case TokenType::PLUS_PLUS:     return "PLUS_PLUS";
        case TokenType::MINUS:         return "MINUS";
        case TokenType::MINUS_MINUS:   return "MINUS_MINUS";

        case TokenType::IDENTIFIER:    return "IDENTIFIER";
        case TokenType::STRING:        return "STRING";
        case TokenType::NUMBER:        return "NUMBER";

        case TokenType::AND:           return "AND";
        case TokenType::CLASS:         return "CLASS";
        case TokenType::ELSE:          return "ELSE";
        case TokenType::FALSE:         return "FALSE";
        case TokenType::FUN:           return "FUN";
        case TokenType::FOR:           return "FOR";
        case TokenType::IF:            return "IF";
        case TokenType::NIL:           return "NIL";
        case TokenType::OR:            return "OR";
        case TokenType::PRINT:         return "PRINT";
        case TokenType::RETURN:        return "RETURN";
        case TokenType::SUPER:         return "SUPER";
        case TokenType::THIS:          return "THIS";
        case TokenType::TRUE:          return "TRUE";
        case TokenType::VAR:           return "VAR";
        case TokenType::WHILE:         return "WHILE";

        case TokenType::END_OF_FILE:   return "END_OF_FILE";
    }
    return "UNKNOWN";
}

std::ostream& operator<<(std::ostream& os, TokenType type) {
    return os << tokenTypeToString(type);
}

std::ostream& operator<<(std::ostream& os, const LoxObject& obj) {
    if (std::holds_alternative<std::monostate>(obj)) {
        os << "";
    } else if (std::holds_alternative<double>(obj)) {
        os << std::get<double>(obj);
    } else if (std::holds_alternative<std::string>(obj)) {
        os << std::get<std::string>(obj);
    }
    return os;
}

void printToken(Token tk)
{
    std::cout << std::right << std::setw(11) << tk.type << "  ->  " << tk.lexeme << "  ->  " <<
                 tk.literal << "  ->  " << tk.line << std::endl;
}