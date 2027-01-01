#pragma once
#include "stmt.hpp"

class Parser
{
private:
	std::vector<Token> tokens;
	std::size_t current;

public:
	Parser(std::vector<Token> tokens);
	Expr* parse();
	std::vector<Stmt*> sParse();

private:
	bool isAtEnd();
	bool check(TokenType tk);
	bool match(std::initializer_list<TokenType> tks);
	Token consume(TokenType type, const std::string& message);
	Token peek();
	Token previous();
	Token advance();
	FunctionStmt* function(const std::string& kind);

	// ===================== Expression
	// expression	  → assigment;
	// assignment     → ( call "." )? IDENTIFIER "=" assignment | logic_or ;
	// logic_or       → logic_and ( "or" logic_and )* ;
	// logic_and      → equality ( "and" equality )* ;
	// .......
	// unary          → ( "!" | "-" ) unary | call ;
	// call           → primary ( "(" arguments? ")" | "." IDENTIFIER )* ;
	// arguments      → expression ( "," expression )* ;
	// .......
	// primary        → "true" | "false" | "nil" | "this"
    // 					| NUMBER | STRING | IDENTIFIER | "(" expression ")"
    //    				| "super" "." IDENTIFIER ;
	Expr* expression();
	Expr* assignment();
	Expr* logic_or();
	Expr* logic_and();
	Expr* equality();
	Expr* comparison();
	Expr* term();
	Expr* factor();
	Expr* unary();
	Expr* call();
	Expr* finishCall(Expr* callee);
	Expr* primary();

	// ==================== Statements
	// program     → declaration* EOF ;
	// declaration → classDecl | funcDecl | varDecl | statement ;
	// classDecl   → "class" IDENTIFIER ( "<" IDENTIFIER )? "{" function* "}" ;
	// funDecl     → "fun" function ;
	// function    → IDENTIFIER "(" parameters? ")" block ;
	// parameters  → IDENTIFIER ( "," IDENTIFIER )* ;
	// statement   → exprStmt | printStmt | block | ifStmt | whileStmt | returnStmt;
	// returnStmt  → "return" expression? ";" ;
	// block       → "{" declaration* "}" ;
	// ifStmt      → "if" "(" expression ")" statement ( "else" statement )? ;
	// whileStmt   → "while" "(" expression ")" statement ;
	Stmt* declaration();
	Stmt* classDeclaration();
	Stmt* functionDeclaration();
	Stmt* varDeclaration();
	Stmt* statement();
	Stmt* printStatement();
	Stmt* expressionStatement();
	Stmt* blockStatement();
	Stmt* ifStatement();
	Stmt* whileStatement();
	Stmt* returnStatement();
};














