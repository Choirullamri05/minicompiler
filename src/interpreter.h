#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "AST.h"
#include <map>
#include <iostream>
#include <stdexcept>

class Interpreter : public ASTVisitor {
private:
    std::map<std::string, int> variables;
    int lastExpressionValue;
    
public:
    void visit(NumberExpression& node) override {
        lastExpressionValue = node.value;
    }
    
    void visit(IdentifierExpression& node) override {
        if (variables.find(node.name) == variables.end()) {
            throw std::runtime_error("Runtime Error: Variable '" + node.name + 
                "' not initialized");
        }
        lastExpressionValue = variables[node.name];
    }
    
    void visit(BinaryExpression& node) override {
        // Evaluate left operand
        node.left->accept(*this);
        int leftValue = lastExpressionValue;
        
        // Evaluate right operand
        node.right->accept(*this);
        int rightValue = lastExpressionValue;
        
        // Perform operation
        switch (node.op) {
            case BinaryExpression::ADD:
                lastExpressionValue = leftValue + rightValue;
                break;
            case BinaryExpression::SUB:
                lastExpressionValue = leftValue - rightValue;
                break;
            case BinaryExpression::MUL:
                lastExpressionValue = leftValue * rightValue;
                break;
            case BinaryExpression::DIV:
                if (rightValue == 0) {
                    throw std::runtime_error("Runtime Error: Division by zero");
                }
                lastExpressionValue = leftValue / rightValue;
                break;
        }
    }
    
    void visit(DeclarationStatement& node) override {
        // Initialize variable with 0
        variables[node.varName] = 0;
    }
    
    void visit(AssignmentStatement& node) override {
        // Evaluate expression
        node.expression->accept(*this);
        
        // Assign to variable
        variables[node.varName] = lastExpressionValue;
    }
    
    void visit(PrintStatement& node) override {
        // Evaluate expression
        node.expression->accept(*this);
        
        // Print the result
        std::cout << lastExpressionValue << std::endl;
    }
    
    void visit(Program& node) override {
        // Execute all statements
        for (auto& stmt : node.statements) {
            stmt->accept(*this);
        }
    }
    
    void execute(Program& program) {
        variables.clear();
        lastExpressionValue = 0;
        program.accept(*this);
    }
};

#endif