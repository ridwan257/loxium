#pragma once
#include "expr.hpp"
#include "token.hpp"
#include <vector>

class PrintStmt;       // Expr* expr;
class ExpressionStmt;  // Expr* expr;
class VarStmt;         // Token name; Expr* expr;
class BlockStmt;       // std::vector<Stmt*> statements;
class IfStmt;          // Expr* condition; Stmt* thenBranch; Stmt* elseBranch;
class WhileStmt;       // Expr* condition; Stmt* body;
class FunctionStmt;    // Token name; std::vector<Token> parameters; std::vector<Stmt*> body;
class ReturnStmt;      // Token keyword; Expr* value;
class ClassStmt;           // Token name; List<Function> methods

class StmtVisitor
{
public:
    virtual void visitExpressionStmt(ExpressionStmt& stmt) = 0;
    virtual void visitPrintStmt(PrintStmt& stmt) = 0;
    virtual void visitVarStmt(VarStmt& stmt) = 0;
    virtual void visitBlockStmt(BlockStmt& stmt) = 0;
    virtual void visitIfStmt(IfStmt& stmt) = 0;
    virtual void visitWhileStmt(WhileStmt& stmt) = 0;
    virtual void visitFunctionStmt(FunctionStmt& stmt) = 0;
    virtual void visitReturnStmt(ReturnStmt& stmt) = 0;
    virtual void visitClassStmt(ClassStmt& stmt) = 0;
    
    virtual ~StmtVisitor() = default;
};


// =========================================================
// ------------- Define Statement Classes
// =========================================================
class Stmt
{
public:
    virtual void accept(StmtVisitor& visitor) = 0;
    virtual ~Stmt() = default;
};



class ExpressionStmt : public Stmt
{
public:
    Expr* expr;

    ExpressionStmt(Expr* expr)
    {
        this->expr = expr;
    }

    void accept(StmtVisitor& visitor) override
    {
        visitor.visitExpressionStmt(*this);
    }
};

class PrintStmt: public Stmt
{
public:
    Expr* expr;

    PrintStmt(Expr* expr)
    {
        this->expr = expr;
    }

    void accept(StmtVisitor& visitor) override
    {
        visitor.visitPrintStmt(*this);
    }
};

class VarStmt: public Stmt
{
public:
    Token name;
    Expr* expr;

    VarStmt(Token name)
    {   
        this->name = name;
        this->expr = nullptr;
    }

    VarStmt(Token name, Expr* expr)
    {   
        this->name = name;
        this->expr = expr;
    }

    void accept(StmtVisitor& visitor) override
    {
        visitor.visitVarStmt(*this);
    }
};

class BlockStmt: public Stmt
{
public:
    std::vector<Stmt*> statements;

    BlockStmt(std::vector<Stmt*> statements)
    {
        this->statements = statements;
    }

    void accept(StmtVisitor& visitor) override
    {
        visitor.visitBlockStmt(*this);
    }
};

class IfStmt: public Stmt
{
public:
    Expr* condition;
    Stmt* thenBranch;
    Stmt* elseBranch;

    IfStmt(Expr* condition, Stmt* thenBranch, Stmt* elseBranch)
    {
        this->condition = condition;
        this->thenBranch = thenBranch;
        this->elseBranch = elseBranch;
    }

    void accept(StmtVisitor& visitor) override
    {
        visitor.visitIfStmt(*this);
    }
};


class WhileStmt: public Stmt
{
public:
    Expr* condition;
    Stmt* body;

    WhileStmt(Expr* condition, Stmt* body)
    {
        this->condition = condition;
        this->body = body;
    }

    void accept(StmtVisitor& visitor) override
    {
        visitor.visitWhileStmt(*this);
    }
};

class FunctionStmt: public Stmt
{
public:
    Token name;
    std::vector<Token> parameters;
    std::vector<Stmt*> body;

    FunctionStmt(Token name, std::vector<Token> parameters, std::vector<Stmt*> body)
    {
        this->name = name;
        this->parameters = parameters;
        this->body = body;
    }

    void accept(StmtVisitor& visitor) override
    {
        visitor.visitFunctionStmt(*this);
    }
};

class ReturnStmt : public Stmt
{
public:
    Token keyword;
    Expr* value;

    ReturnStmt(Token keyword, Expr* value)
    {
        this->keyword = keyword;
        this->value = value;
    }

    void accept(StmtVisitor& visitor) override
    {
        visitor.visitReturnStmt(*this);
    }

};

class ClassStmt : public Stmt
{
public:
    Token name;
    Variable* superclass;
    std::vector<FunctionStmt*> methods;

    ClassStmt(Token name, Variable* superclass, std::vector<FunctionStmt*> methods)
    {
        this->name = name;
        this->superclass = superclass;
        this->methods = methods;
    }

    void accept(StmtVisitor& visitor)
    {
        visitor.visitClassStmt(*this);
    }
};









