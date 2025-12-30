#ifndef LEXER_H
#define LEXER_H

#include "Token.h"
#include <vector>
#include <cctype>
#include <stdexcept>

class Lexer {
private:
    std::string source;
    size_t position;
    int line;
    int column;
    
    char currentChar() {
        if (position >= source.length()) return '\0';
        return source[position];
    }
    
    void advance() {
        if (currentChar() == '\n') {
            line++;
            column = 1;
        } else {
            column++;
        }
        position++;
    }
    
    void skipWhitespace() {
        while (std::isspace(currentChar())) {
            advance();
        }
    }
    
    Token readNumber() {
        int startColumn = column;
        std::string num;
        while (std::isdigit(currentChar())) {
            num += currentChar();
            advance();
        }
        return Token(TokenType::NUMBER, num, line, startColumn);
    }
    
    Token readIdentifierOrKeyword() {
        int startColumn = column;
        std::string id;
        while (std::isalnum(currentChar()) || currentChar() == '_') {
            id += currentChar();
            advance();
        }
        
        // Check for keywords
        if (id == "int") {
            return Token(TokenType::INT, id, line, startColumn);
        } else if (id == "print") {
            return Token(TokenType::PRINT, id, line, startColumn);
        }
        
        return Token(TokenType::IDENTIFIER, id, line, startColumn);
    }
    
public:
    Lexer(const std::string& source) 
        : source(source), position(0), line(1), column(1) {}
    
    std::vector<Token> tokenize() {
        std::vector<Token> tokens;
        
        while (position < source.length()) {
            skipWhitespace();
            
            if (position >= source.length()) break;
            
            char c = currentChar();
            
            if (std::isdigit(c)) {
                tokens.push_back(readNumber());
            }
            else if (std::isalpha(c) || c == '_') {
                tokens.push_back(readIdentifierOrKeyword());
            }
            else if (c == '+') {
                tokens.push_back(Token(TokenType::PLUS, "+", line, column));
                advance();
            }
            else if (c == '-') {
                tokens.push_back(Token(TokenType::MINUS, "-", line, column));
                advance();
            }
            else if (c == '*') {
                tokens.push_back(Token(TokenType::MULTIPLY, "*", line, column));
                advance();
            }
            else if (c == '/') {
                tokens.push_back(Token(TokenType::DIVIDE, "/", line, column));
                advance();
            }
            else if (c == '=') {
                tokens.push_back(Token(TokenType::ASSIGN, "=", line, column));
                advance();
            }
            else if (c == ';') {
                tokens.push_back(Token(TokenType::SEMICOLON, ";", line, column));
                advance();
            }
            else if (c == '(') {
                tokens.push_back(Token(TokenType::LPAREN, "(", line, column));
                advance();
            }
            else if (c == ')') {
                tokens.push_back(Token(TokenType::RPAREN, ")", line, column));
                advance();
            }
            else {
                throw std::runtime_error("Invalid character at line " + 
                    std::to_string(line) + ", column " + std::to_string(column));
            }
        }
        
        tokens.push_back(Token(TokenType::END_OF_FILE, "", line, column));
        return tokens;
    }
};

#endif