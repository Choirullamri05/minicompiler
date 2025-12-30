#ifndef PARSER_H
#define PARSER_H

#include "Token.h"
#include "AST.h"
#include <vector>
#include <memory>
#include <stdexcept>

class Parser {
private:
    std::vector<Token> tokens;
    size_t position;
    
    Token currentToken() {
        if (position >= tokens.size()) {
            return tokens.back(); // Return EOF
        }
        return tokens[position];
    }
    
    void advance() {
        if (position < tokens.size()) {
            position++;
        }
    }
    
    void expect(TokenType type) {
        if (currentToken().type != type) {
            throw std::runtime_error("Unexpected token at line " + 
                std::to_string(currentToken().line) + 
                ": expected " + std::to_string(static_cast<int>(type)) +
                ", got " + currentToken().toString());
        }
        advance();
    }
    
    // Statement ::= Declaration | Assignment | PrintStmt
    std::unique_ptr<Statement> parseStatement() {
        if (currentToken().type == TokenType::INT) {
            return parseDeclaration();
        } else if (currentToken().type == TokenType::PRINT) {
            return parsePrintStatement();
        } else if (currentToken().type == TokenType::IDENTIFIER) {
            return parseAssignment();
        }
        throw std::runtime_error("Invalid statement at line " + 
            std::to_string(currentToken().line));
    }
    
    // Declaration ::= "int" Identifier ";"
    std::unique_ptr<Statement> parseDeclaration() {
        expect(TokenType::INT);
        
        if (currentToken().type != TokenType::IDENTIFIER) {
            throw std::runtime_error("Expected identifier at line " + 
                std::to_string(currentToken().line));
        }
        
        std::string varName = currentToken().value;
        advance();
        
        expect(TokenType::SEMICOLON);
        
        return std::make_unique<DeclarationStatement>(varName);
    }
    
    // Assignment ::= Identifier "=" Expression ";"
    std::unique_ptr<Statement> parseAssignment() {
        std::string varName = currentToken().value;
        advance();
        
        expect(TokenType::ASSIGN);
        
        auto expr = parseExpression();
        
        expect(TokenType::SEMICOLON);
        
        return std::make_unique<AssignmentStatement>(varName, std::move(expr));
    }
    
    // PrintStmt ::= "print" Expression ";"
    std::unique_ptr<Statement> parsePrintStatement() {
        expect(TokenType::PRINT);
        
        auto expr = parseExpression();
        
        expect(TokenType::SEMICOLON);
        
        return std::make_unique<PrintStatement>(std::move(expr));
    }
    
    // Expression ::= Term (("+"|"-") Term)*
    std::unique_ptr<Expression> parseExpression() {
        auto left = parseTerm();
        
        while (currentToken().type == TokenType::PLUS || 
               currentToken().type == TokenType::MINUS) {
            
            BinaryExpression::Operator op;
            if (currentToken().type == TokenType::PLUS) {
                op = BinaryExpression::ADD;
            } else {
                op = BinaryExpression::SUB;
            }
            advance();
            
            auto right = parseTerm();
            left = std::make_unique<BinaryExpression>(std::move(left), op, std::move(right));
        }
        
        return left;
    }
    
    // Term ::= Factor (("*"|"/") Factor)*
    std::unique_ptr<Expression> parseTerm() {
        auto left = parseFactor();
        
        while (currentToken().type == TokenType::MULTIPLY || 
               currentToken().type == TokenType::DIVIDE) {
            
            BinaryExpression::Operator op;
            if (currentToken().type == TokenType::MULTIPLY) {
                op = BinaryExpression::MUL;
            } else {
                op = BinaryExpression::DIV;
            }
            advance();
            
            auto right = parseFactor();
            left = std::make_unique<BinaryExpression>(std::move(left), op, std::move(right));
        }
        
        return left;
    }
    
    // Factor ::= Number | Identifier | "(" Expression ")"
    std::unique_ptr<Expression> parseFactor() {
        if (currentToken().type == TokenType::NUMBER) {
            int value = std::stoi(currentToken().value);
            advance();
            return std::make_unique<NumberExpression>(value);
        }
        else if (currentToken().type == TokenType::IDENTIFIER) {
            std::string name = currentToken().value;
            advance();
            return std::make_unique<IdentifierExpression>(name);
        }
        else if (currentToken().type == TokenType::LPAREN) {
            advance(); // consume '('
            auto expr = parseExpression();
            expect(TokenType::RPAREN);
            return expr;
        }
        
        throw std::runtime_error("Unexpected token in expression at line " + 
            std::to_string(currentToken().line));
    }
    
public:
    Parser(const std::vector<Token>& tokens) 
        : tokens(tokens), position(0) {}
    
    std::unique_ptr<Program> parse() {
        auto program = std::make_unique<Program>();
        
        while (currentToken().type != TokenType::END_OF_FILE) {
            program->statements.push_back(parseStatement());
        }
        
        return program;
    }
};

#endif