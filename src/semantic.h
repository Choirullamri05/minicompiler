#ifndef SEMANTIC_ANALYZER_H
#define SEMANTIC_ANALYZER_H

#include "AST.h"
#include <set>
#include <stdexcept>

class SemanticAnalyzer : public ASTVisitor {
private:
    std::set<std::string> declaredVariables;
    
public:
    void visit(NumberExpression& node) override {
        // Numbers are always valid
    }
    
    void visit(IdentifierExpression& node) override {
        // Check if variable is declared
        if (declaredVariables.find(node.name) == declaredVariables.end()) {
            throw std::runtime_error("Semantic Error: Variable '" + node.name + 
                "' used before declaration");
        }
    }
    
    void visit(BinaryExpression& node) override {
        // Recursively check left and right operands
        node.left->accept(*this);
        node.right->accept(*this);
    }
    
    void visit(DeclarationStatement& node) override {
        // Check if variable already declared
        if (declaredVariables.find(node.varName) != declaredVariables.end()) {
            throw std::runtime_error("Semantic Error: Variable '" + node.varName + 
                "' already declared");
        }
        
        // Add to declared variables
        declaredVariables.insert(node.varName);
    }
    
    void visit(AssignmentStatement& node) override {
        // Check if variable is declared
        if (declaredVariables.find(node.varName) == declaredVariables.end()) {
            throw std::runtime_error("Semantic Error: Variable '" + node.varName + 
                "' not declared before assignment");
        }
        
        // Check the expression
        node.expression->accept(*this);
    }
    
    void visit(PrintStatement& node) override {
        // Check the expression
        node.expression->accept(*this);
    }
    
    void visit(Program& node) override {
        // Visit all statements
        for (auto& stmt : node.statements) {
            stmt->accept(*this);
        }
    }
    
    void analyze(Program& program) {
        declaredVariables.clear();
        program.accept(*this);
    }
};

#endif