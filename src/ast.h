#ifndef AST_H
#define AST_H

#include <string>
#include <vector>
#include <memory>

// Forward declarations
class ASTVisitor;

// Base AST Node
class ASTNode {
public:
    virtual ~ASTNode() = default;
    virtual void accept(ASTVisitor& visitor) = 0;
};

// Expression Nodes
class Expression : public ASTNode {
public:
    virtual ~Expression() = default;
};

class NumberExpression : public Expression {
public:
    int value;
    
    NumberExpression(int value) : value(value) {}
    void accept(ASTVisitor& visitor) override;
};

class IdentifierExpression : public Expression {
public:
    std::string name;
    
    IdentifierExpression(const std::string& name) : name(name) {}
    void accept(ASTVisitor& visitor) override;
};

class BinaryExpression : public Expression {
public:
    enum Operator { ADD, SUB, MUL, DIV };
    
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;
    Operator op;
    
    BinaryExpression(std::unique_ptr<Expression> left, 
                     Operator op,
                     std::unique_ptr<Expression> right)
        : left(std::move(left)), right(std::move(right)), op(op) {}
    
    void accept(ASTVisitor& visitor) override;
};

// Statement Nodes
class Statement : public ASTNode {
public:
    virtual ~Statement() = default;
};

class DeclarationStatement : public Statement {
public:
    std::string varName;
    
    DeclarationStatement(const std::string& varName) : varName(varName) {}
    void accept(ASTVisitor& visitor) override;
};

class AssignmentStatement : public Statement {
public:
    std::string varName;
    std::unique_ptr<Expression> expression;
    
    AssignmentStatement(const std::string& varName, 
                        std::unique_ptr<Expression> expression)
        : varName(varName), expression(std::move(expression)) {}
    
    void accept(ASTVisitor& visitor) override;
};

class PrintStatement : public Statement {
public:
    std::unique_ptr<Expression> expression;
    
    PrintStatement(std::unique_ptr<Expression> expression)
        : expression(std::move(expression)) {}
    
    void accept(ASTVisitor& visitor) override;
};

// Program Node
class Program : public ASTNode {
public:
    std::vector<std::unique_ptr<Statement>> statements;
    
    void accept(ASTVisitor& visitor) override;
};

// Visitor Interface
class ASTVisitor {
public:
    virtual ~ASTVisitor() = default;
    virtual void visit(NumberExpression& node) = 0;
    virtual void visit(IdentifierExpression& node) = 0;
    virtual void visit(BinaryExpression& node) = 0;
    virtual void visit(DeclarationStatement& node) = 0;
    virtual void visit(AssignmentStatement& node) = 0;
    virtual void visit(PrintStatement& node) = 0;
    virtual void visit(Program& node) = 0;
};

// Implementation of accept methods
inline void NumberExpression::accept(ASTVisitor& visitor) {
    visitor.visit(*this);
}

inline void IdentifierExpression::accept(ASTVisitor& visitor) {
    visitor.visit(*this);
}

inline void BinaryExpression::accept(ASTVisitor& visitor) {
    visitor.visit(*this);
}

inline void DeclarationStatement::accept(ASTVisitor& visitor) {
    visitor.visit(*this);
}

inline void AssignmentStatement::accept(ASTVisitor& visitor) {
    visitor.visit(*this);
}

inline void PrintStatement::accept(ASTVisitor& visitor) {
    visitor.visit(*this);
}

inline void Program::accept(ASTVisitor& visitor) {
    visitor.visit(*this);
}

#endif