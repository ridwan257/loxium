#pragma once

#include "expr.hpp"
#include "stmt.hpp"



class ASTPrinter : public ExprVisitor, public StmtVisitor
{
private:
    int depth = 0;
    String prefix = "";


public:
    void print(const std::vector<Stmt*> statements);
    void printStatement(Stmt* statement, bool isLast);
    void printExpression(Expr* expr, bool isLast);
    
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