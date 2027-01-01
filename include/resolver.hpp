#pragma once

#include "expr.hpp"
#include "stmt.hpp"
#include "interpreter.hpp"
#include "token.hpp"


using ScopeMap = std::unordered_map<String, bool>;

class Resolver: public ExprVisitor, public StmtVisitor
{
private:
    Interpreter& interpreter;
    std::vector<ScopeMap> scopes;
    FunctionType ftype;
    ClassType m_ctype;

public:
    Resolver(Interpreter& interpreter);

    void beginScope();
    void endScope();
    void declare(Token name);
    void define(Token name);


    void resolve(const std::vector<Stmt*>& statements);
    void resolveStatement(Stmt* stmt);
    void resolveExpression(Expr* expr);
    void resolveLocal(Expr* expr, Token name);
    void resolveFunction(FunctionStmt& stmt, FunctionType type);


    // Expression
    void visitLiteral(Literal& expr) override;
    void visitVariable(Variable& expr) override;
    void visitUnary(Unary& expr) override;
    void visitBinary(Binary& expr) override;
    void visitGrouping(Grouping& expr) override;
    void visitAssign(Assign& expr) override;
    void visitAND(AND& expr) override;
    void visitOR(OR& expr) override;
    void visitCall(Call& expr) override;
    void visitGet(Get& expr) override;
    void visitSet(Set& expr) override;
    void visitThis(This& expr) override;
    void visitSuper(Super& expr) override;
        
    // Statement
    void visitExpressionStmt(ExpressionStmt& stmt) override;
    void visitPrintStmt(PrintStmt& stmt) override;
    void visitVarStmt(VarStmt& stmt) override;
    void visitBlockStmt(BlockStmt& stmt) override;
    void visitIfStmt(IfStmt& stmt) override;
    void visitWhileStmt(WhileStmt& stmt) override;
    void visitFunctionStmt(FunctionStmt& stmt) override;
    void visitReturnStmt(ReturnStmt& stmt) override;
    void visitClassStmt(ClassStmt& stmt) override;

};