#pragma once
#include "token.hpp"

class Literal;  // LoxObject value;
class Variable; // Token name;
class Unary;    // Token op; Expr* right;
class Binary;   // Token op; Expr* left; Expr* right;
class Grouping; // Expr* expression;
class Assign;   // Token name; Expr* right;
class AND;      // Expr* left; Expr* right;
class OR;       // Expr* left; Expr* right;
class Call;     // Expr* callee; Token paren; std::vector<Expr*> arguments;
class Get;      // Expr* object, Token name
class Set;      // Expr object, Token name, Expr value
class This;     // Token keyword
class Super;    // Token keyword, Token method

class ExprVisitor
{
public:
    virtual void visitLiteral(Literal& expr) = 0;
    virtual void visitVariable(Variable& expr) = 0;
    virtual void visitUnary(Unary& expr) = 0;
    virtual void visitBinary(Binary& expr) = 0;
    virtual void visitGrouping(Grouping& expr) = 0;
    virtual void visitAssign(Assign& expr) = 0;
    virtual void visitAND(AND& expr) = 0;
    virtual void visitOR(OR& expr) = 0;
    virtual void visitCall(Call& expr) = 0;
    virtual void visitGet(Get& expr) = 0;
    virtual void visitSet(Set& expr) = 0;
    virtual void visitThis(This& expr) = 0;
    virtual void visitSuper(Super& expr) = 0;

    virtual ~ExprVisitor() = default;
};


// ============================================================
// -------------------- EXPRESSION CLASS
// ============================================================
class Expr
{
public:
    virtual void accept(ExprVisitor &visitor) = 0;
    virtual ~Expr() = default;
};

class Literal : public Expr
{
public:
    LoxObject value;

    Literal(LoxObject value)
    {
        this->value = value;
    }

    void accept(ExprVisitor &visitor) override
    {
        visitor.visitLiteral(*this);
    }
};

class Variable : public Expr
{
public:
    Token name;

    Variable(Token name)
    {
        this->name = name;
    }

    void accept(ExprVisitor &visitor) override
    {
        visitor.visitVariable(*this);
    }
};

class Unary: public Expr
{
public:
    Token op;
    Expr* right;

    Unary(Token op, Expr* right)
    {
        this->op = op;
        this->right = right;
    }

    void accept(ExprVisitor &visitor) override
    {
        visitor.visitUnary(*this);
    }
};

class Binary: public Expr
{
public:
    Token op;
    Expr* left;
    Expr* right;


    Binary(Expr* left, Token op, Expr* right)
    {
        this->left = left;
        this->op = op;
        this->right = right;
    }

    void accept(ExprVisitor &visitor) override
    {
        visitor.visitBinary(*this);
    }
};

class Grouping : public Expr
{
public:
    Expr* expression;

    Grouping(Expr* expression)
    {
        this->expression = expression;
    }

    void accept(ExprVisitor &visitor) override
    {
        visitor.visitGrouping(*this);
    }
};


class Assign: public Expr
{
public:
    Token name;
    Expr* right;

    Assign(Token name, Expr* right)
    {
        this->name = name;
        this->right = right;
    }


    void accept(ExprVisitor& visitor) override
    {
        visitor.visitAssign(*this);
    }

};


class AND: public Expr
{
public:
    Expr* left;
    Expr* right;

    AND(Expr* left, Expr* right)
    {
        this->left = left;
        this->right = right;
    }

    void accept(ExprVisitor& visitor) override
    {
        visitor.visitAND(*this);
    }
};

class OR: public Expr
{
public:
    Expr* left;
    Expr* right;

    OR(Expr* left, Expr* right)
    {
        this->left = left;
        this->right = right;
    }

    void accept(ExprVisitor& visitor) override
    {
        visitor.visitOR(*this);
    }
};


class Call : public Expr
{
public:
    Expr* callee;
    Token paren;
    std::vector<Expr*> arguments;

    Call(Expr* callee, Token paren, std::vector<Expr*> arguments)
    {
        this->callee = callee;
        this->paren = paren;
        this->arguments = arguments;
    }

    void accept(ExprVisitor& visitor)
    {
        visitor.visitCall(*this);
    }
};


class Get : public Expr
{
public:
    Expr* object;
    Token name;

    Get(Expr* object, Token name)
    {
        this->object = object;
        this->name = name;
    }

    void accept(ExprVisitor& visitor)
    {
        visitor.visitGet(*this);
    }
};

class Set : public Expr
{
public:
    Expr* object;
    Token name;
    Expr* value;

    Set(Expr* object, Token name, Expr* value)
    {
        this->object = object;
        this->name = name;
        this->value = value;
    }

    void accept(ExprVisitor& visitor)
    {
        visitor.visitSet(*this);
    }
};


class This : public Expr
{
public:
    Token keyword;

    This(Token keyword)
    {
        this->keyword = keyword;
    }

    void accept(ExprVisitor& visitor)
    {
        visitor.visitThis(*this);
    }
};

class Super : public Expr
{
public:
    Token keyword;
    Token method;

    Super(Token keyword, Token method)
    {
        this->keyword = keyword;
        this->method = method;
    }

    void accept(ExprVisitor& visitor)
    {
        visitor.visitSuper(*this);
    }
};







