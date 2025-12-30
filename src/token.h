#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum class TokenType {
    // Keywords
    INT,
    PRINT,
    
    // Identifiers and Literals
    IDENTIFIER,
    NUMBER,
    
    // Operators
    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,
    ASSIGN,
    
    // Punctuation
    SEMICOLON,
    LPAREN,
    RPAREN,
    
    // Special
    END_OF_FILE,
    INVALID
};

class Token {
public:
    TokenType type;
    std::string value;
    int line;
    int column;
    
    Token(TokenType type, const std::string& value, int line, int column)
        : type(type), value(value), line(line), column(column) {}
    
    std::string toString() const {
        std::string typeStr;
        switch(type) {
            case TokenType::INT: typeStr = "INT"; break;
            case TokenType::PRINT: typeStr = "PRINT"; break;
            case TokenType::IDENTIFIER: typeStr = "IDENTIFIER"; break;
            case TokenType::NUMBER: typeStr = "NUMBER"; break;
            case TokenType::PLUS: typeStr = "PLUS"; break;
            case TokenType::MINUS: typeStr = "MINUS"; break;
            case TokenType::MULTIPLY: typeStr = "MULTIPLY"; break;
            case TokenType::DIVIDE: typeStr = "DIVIDE"; break;
            case TokenType::ASSIGN: typeStr = "ASSIGN"; break;
            case TokenType::SEMICOLON: typeStr = "SEMICOLON"; break;
            case TokenType::LPAREN: typeStr = "LPAREN"; break;
            case TokenType::RPAREN: typeStr = "RPAREN"; break;
            case TokenType::END_OF_FILE: typeStr = "EOF"; break;
            default: typeStr = "INVALID"; break;
        }
        return typeStr + "(" + value + ")";
    }
};

#endif