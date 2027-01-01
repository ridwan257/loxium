#include "resolver.hpp"
#include "stmt.hpp"
#include "token.hpp"

Resolver::Resolver(Interpreter &interpreter) 
    : interpreter(interpreter)
{
    ftype = FunctionType::NONE;
    m_ctype = ClassType::NONE;
}

void Resolver::beginScope()
{
    scopes.emplace_back();
}

void Resolver::endScope()
{
    scopes.pop_back();
}

void Resolver::declare(Token name)
{
    if (scopes.empty()) return;

    auto it = scopes.back().find(name.lexeme);
    if(it != scopes.back().end())
    {
        printError(
            ErrorType::RESOLVER,
            "Already a variable with this name in this scope.",
            name.line
        );
    }
     
    scopes.back().insert({name.lexeme, false});
}

void Resolver::define(Token name)
{
    if (scopes.empty()) return;

    scopes.back()[name.lexeme] = true;
}

void Resolver::resolve(const std::vector<Stmt *>& statements)
{
    for (Stmt* stmt : statements)
    {
        stmt->accept(*this);
    }
    
}

void Resolver::resolveStatement(Stmt* stmt) 
{
    stmt->accept(*this);
}

void Resolver::resolveExpression(Expr* expr) 
{
    expr->accept(*this);
}

void Resolver::resolveLocal(Expr *expr, Token name)
{
    for(int i = scopes.size() - 1; i >= 0; i--)
    {
        if(scopes[i].find(name.lexeme) != scopes[i].end())
        {
            interpreter.resolve(expr, scopes.size() - 1 - i);
            return;
        }
    }
}

void Resolver::resolveFunction(FunctionStmt& stmt, FunctionType type)
{
    FunctionType previous = ftype;

    ftype = type;

    beginScope();
    for(Token tk : stmt.parameters)
    {
        declare(tk);
        define(tk);
    }

    resolve(stmt.body);
    endScope();

    ftype = previous;
}

// Expression
void Resolver::visitLiteral(Literal& expr) 
{
    return;
}

void Resolver::visitVariable(Variable& expr) 
{

    if (!scopes.empty())
    {
        ScopeMap::iterator it = scopes.back().find(expr.name.lexeme);
        if (it != scopes.back().end() && it->second == false)
        {
            printError(
                ErrorType::RESOLVER,
                "Cannot read local variable " + expr.name.lexeme + " in its own initializer.",
                expr.name.line
            );
        }
    }

    resolveLocal(&expr, expr.name);
}

void Resolver::visitUnary(Unary& expr) 
{
    resolveExpression(expr.right);
}

void Resolver::visitBinary(Binary& expr) 
{
    resolveExpression(expr.left);
    resolveExpression(expr.right);
}

void Resolver::visitGrouping(Grouping& expr) 
{
    resolveExpression(expr.expression);
}

void Resolver::visitAssign(Assign& expr) 
{
    resolveExpression(expr.right);
    resolveLocal(&expr, expr.name);
}

void Resolver::visitAND(AND& expr) 
{
    resolveExpression(expr.left);
    resolveExpression(expr.right);
}

void Resolver::visitOR(OR& expr) 
{
    resolveExpression(expr.left);
    resolveExpression(expr.right);
}

void Resolver::visitCall(Call& expr) 
{
    resolveExpression(expr.callee);

    for(Expr* ep : expr.arguments)
    {
        resolveExpression(ep);
    }
}

void Resolver::visitGet(Get& expr)
{
    resolveExpression(expr.object);
}

void Resolver::visitSet(Set& expr)
{
    resolveExpression(expr.object);
    resolveExpression(expr.value);
}

void Resolver::visitThis(This &expr)
{

    if(m_ctype == ClassType::NONE)
    {
        printError(
            ErrorType::RESOLVER,
            "Outsidr Class scope.",
            expr.keyword.line
        );
    }

    resolveLocal(&expr, expr.keyword);
}

void Resolver::visitSuper(Super &expr)
{
     if(m_ctype == ClassType::NONE)
    {
        printError(
            ErrorType::RESOLVER,
            "Cannot use 'super' outside of a class.",
            expr.keyword.line
        );
        return;
    }

    if(m_ctype != ClassType::SUBCLASS)
    {
        printError(
            ErrorType::RESOLVER,
            "Cannot use 'super' in a class with no superclass.",
            expr.keyword.line
        );
        return;
    }

    resolveLocal(&expr, expr.keyword);
}

// Statement
void Resolver::visitExpressionStmt(ExpressionStmt& stmt) 
{
    resolveExpression(stmt.expr);
}

void Resolver::visitPrintStmt(PrintStmt& stmt) 
{
    resolveExpression(stmt.expr);
}

void Resolver::visitVarStmt(VarStmt& stmt) 
{
    declare(stmt.name);
    if(stmt.expr != nullptr)
    {
        resolveExpression(stmt.expr);
    }
    define(stmt.name);
}

void Resolver::visitBlockStmt(BlockStmt& stmt) 
{
    beginScope();
    resolve(stmt.statements);
    endScope();
}

void Resolver::visitIfStmt(IfStmt& stmt) 
{
    resolveExpression(stmt.condition);
    resolveStatement(stmt.thenBranch);
    if(stmt.elseBranch != nullptr) resolveStatement(stmt.elseBranch);
}

void Resolver::visitWhileStmt(WhileStmt& stmt) 
{
    resolveExpression(stmt.condition);
    resolveStatement(stmt.body);
}

void Resolver::visitFunctionStmt(FunctionStmt& stmt) 
{
    declare(stmt.name);
    define(stmt.name);

    resolveFunction(stmt, FunctionType::FUNCTION);
}

void Resolver::visitReturnStmt(ReturnStmt& stmt) 
{

    if(ftype == FunctionType::NONE)
    {
        printError(
            ErrorType::RESOLVER,
            "Outside Function scope.",
            stmt.keyword.line
        );
    }

    if(ftype == FunctionType::INITIALIZER && stmt.value != nullptr)
    {
        printError(
            ErrorType::RESOLVER,
            "'init' method cannot return any value.",
            stmt.keyword.line
        );
    }

    if(stmt.value != nullptr) resolveExpression(stmt.value);
}



void Resolver::visitClassStmt(ClassStmt& stmt)
{
    ClassType prevoius = m_ctype;
    m_ctype = ClassType::CLASS;

    declare(stmt.name);
    define(stmt.name);
    
    if(stmt.superclass != nullptr)
    {
        m_ctype = ClassType::SUBCLASS;

        if(stmt.superclass->name.lexeme == stmt.name.lexeme)
        {
            printError(
                ErrorType::RESOLVER,
                "A class can not inherit from itself.",
                stmt.name.line
            );
        }
        resolveExpression(stmt.superclass);

        beginScope();
        scopes.back()["super"] = true;
    }

    beginScope();
    scopes.back()["this"] = true;

    for (FunctionStmt* method : stmt.methods)
    {
        FunctionType type = FunctionType::METHOD;
        if(method->name.lexeme == "init")
            type = FunctionType::INITIALIZER;

        resolveFunction(*method, type);
    }

    endScope();

    if(stmt.superclass != nullptr) endScope();

    m_ctype = prevoius;
}













