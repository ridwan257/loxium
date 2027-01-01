#include "parser.hpp"
#include "stmt.hpp"
#include "token.hpp"
#include <vector>

Parser::Parser(std::vector<Token> tokens)
{
	this->tokens = tokens;
	this->current = 0;
}

Expr *Parser::parse()
{
    Expr* expr = expression();

    if (!isAtEnd())
    {
        std::cerr << "Unexpected token: " << peek().lexeme << std::endl;
        std::exit(EXIT_FAILURE);
    }

    return expr;
}

bool Parser::isAtEnd()
{
	return current >= tokens.size() || 
		   tokens[current].type == TokenType::END_OF_FILE;
}

bool Parser::check(TokenType tk)
{
	if(isAtEnd()) return false;

	return tokens[current].type == tk;
}

bool Parser::match(std::initializer_list<TokenType> tks)
{
	for(TokenType ttype : tks)
	{
		if(check(ttype))
		{
			advance();
			return true;
		}
	}

	return false;
}

Token Parser::consume(TokenType type, const std::string& message)
{
    if (check(type))
    {
        return advance();
    }

    std::cerr << "[Line " << peek().line << "] Error: "
              << message << std::endl;

    std::exit(EXIT_FAILURE);
}

Token Parser::peek()
{
	return tokens.at(current);
}

Token Parser::previous()
{
	if(current == 0) throw std::logic_error("No previous token.");;

	return tokens.at(current - 1);
}

Token Parser::advance()
{
	if(isAtEnd()) return peek();

	return tokens[current++];
}

FunctionStmt* Parser::function(const std::string& kind)
{
	Token name = consume(TokenType::IDENTIFIER, "Expect " + kind + " name.");
	consume(TokenType::LEFT_PAREN, "Expect '(' after function name.");

	std::vector<Token> parameters;
    if(!check(TokenType::RIGHT_PAREN))
    {
        do {
            parameters.push_back(
                consume(TokenType::IDENTIFIER, "Expect parameter name.")
            );
        } while(match({TokenType::COMMA}));
    }

    consume(TokenType::RIGHT_PAREN, "Expect ')' after parameters.");
    consume(TokenType::LEFT_BRACE, "Expect '{' before function body.");

    BlockStmt* block = dynamic_cast<BlockStmt*>(blockStatement());
    std::vector<Stmt*> body = std::move(block->statements);
    delete block;

    return new FunctionStmt(name, parameters, std::move(body));
}

// ======================================= Expression
Expr* Parser::expression()
{
	return assignment();
}

Expr* Parser::assignment()
{

	Expr* left = logic_or();

	if(match({TokenType::EQUAL}))
	{
		Expr* right = assignment();
		Variable* var = dynamic_cast<Variable*>(left);
		
		if(var != nullptr)
		{
			Token name = var->name;
			return new Assign(name, right);
		} 
		else if(Get *get = dynamic_cast<Get*>(left))
		{
			return new Set(get->object, get->name, right);
		}
		else
		{
			printError(
				ErrorType::PARSER,
				"Invalid assignment target.",
				peek().line
			);
		}
	}

	return left;
}

Expr *Parser::logic_or()
{
    Expr* left = logic_and();

    while(match({TokenType::OR}))
    {
        Token op = previous();
        Expr* right = logic_and();
        left = new OR(left, right);
    }

    return left;
}

Expr *Parser::logic_and()
{
    Expr* left = equality();

    while(match({TokenType::AND}))
    {
        Token op = previous();
        Expr* right = equality();
        left = new AND(left, right);
    }

    return left;
}

Expr* Parser::equality()
{
	Expr* left = comparison();

	while(match({TokenType::NOT_EQUAL, TokenType::EQUAL_EQUAL}))
	{
		Token op = previous();

		Expr* right = comparison();
		
		left = new Binary(left, op, right);
	}

	return left;
}

Expr* Parser::comparison()
{
	Expr* left = term();

	while(match({TokenType::GREATER, TokenType::GREATER_EQUAL, 
				 TokenType::LESS, TokenType::LESS_EQUAL}))
	{
		Token op = previous();
		Expr* right = term();

		left = new Binary(left, op, right);
	}

	return left;
}

Expr* Parser::term()
{
	Expr* left = factor();

	while(match({TokenType::PLUS, TokenType::MINUS}))
	{
		Token op = previous();

		Expr* right = factor();
		
		left = new Binary(left, op, right);
	}

	return left;
}

Expr* Parser::factor()
{
	Expr* left = unary();

	while(match({TokenType::SLASH, TokenType::STAR}))
	{
		Token op = previous();

		Expr* right = unary();
		
		left = new Binary(left, op, right);
	}

	return left;
}

Expr* Parser::unary()
{
	Expr* right;

	if(match({TokenType::NOT, TokenType::MINUS}))
	{
		Token op = previous();
		right = unary();

		return new Unary(op, right);
	}

	right = call();

	return right;
}

Expr* Parser::call()
{
	Expr* expr = primary();

	while(true)
	{
		if(match({TokenType::LEFT_PAREN}))
		{
			expr =  finishCall(expr);
		}
		else if(match({TokenType::DOT}))
		{
			Token name = consume(TokenType::IDENTIFIER,
				"Expect property name after '.'.");
			expr = new Get(expr, name);	
		}
		else
		{
			break;
		}
	}
	return expr;
}

Expr* Parser::finishCall(Expr* callee)
{
	std::vector<Expr*> arguments;

	if(!check(TokenType::RIGHT_PAREN))
	{
		do {
		arguments.push_back(expression());
		} while(match({TokenType::COMMA}));
	}

	Token tk = consume(TokenType::RIGHT_PAREN, "Expect ')' after arguments.");

	return new Call(callee, tk, arguments);
}


Expr* Parser::primary()
{
	if(match({TokenType::TRUE}))
		return new Literal(true);

	if(match({TokenType::FALSE}))
		return new Literal(false);
	
	if(match({TokenType::NIL}))
		return new Literal(Nil{});

	if(match({TokenType::NUMBER, TokenType::STRING}))
	{
		Token tk = previous();
		return new Literal(tk.literal);
	}

	if(match({TokenType::LEFT_PAREN}))
	{
		Expr* expr = expression();
		consume(TokenType::RIGHT_PAREN, "Except ) after expression");
		return new Grouping(expr);
	}

	if (match({TokenType::THIS}))
	{
		return new This(previous());
	}

	if(match({TokenType::SUPER}))
	{
		Token keyword = previous();
		consume(TokenType::DOT, "Expect '.' after 'super'.");
		Token method = consume(TokenType::IDENTIFIER, "Expect superclass method name.");
		
		return new Super(keyword, method);
	}

	if(match({TokenType::IDENTIFIER}))
	{
		return new Variable(previous());
	} 

	std::cerr << "[Line " << peek().line << "] "
          << "Expect expression. Found: " << peek().lexeme
          << std::endl;

	std::exit(EXIT_FAILURE);
}

// ==================================================
// --------------- statement parser
// ==================================================
std::vector<Stmt*> Parser::sParse()
{
    std::vector<Stmt*> stmt_vector;

	while(!isAtEnd())
	{
		Stmt* stmt = declaration();
		stmt_vector.push_back(stmt);
	}

	return stmt_vector;
}

Stmt* Parser::declaration()
{
	if(match({TokenType::VAR}))
	{
		return varDeclaration();
	}

	if(match({TokenType::FUN}))
	{
		return functionDeclaration();
	}

	if(match({TokenType::CLASS}))
	{
		return classDeclaration();
	}

	return statement();
}

Stmt* Parser::classDeclaration()
{
	Token name = consume(TokenType::IDENTIFIER, "Must be Class name");
	
	Variable* superclass = nullptr;
	if(match({TokenType::LESS}))
	{
		Token var = consume(TokenType::IDENTIFIER, "Expect Superclass name.");
		superclass = new Variable(var);
	}

	consume(TokenType::LEFT_BRACE, "Expect '{' after class name");
	
	std::vector<FunctionStmt*> methods;
	while(!check(TokenType::RIGHT_BRACE) && !isAtEnd())
	{
		methods.push_back(function("method"));
	}

	consume(TokenType::RIGHT_BRACE, "Expect '}' after class body.");

	return  new ClassStmt(name, superclass, methods);
}


Stmt* Parser::functionDeclaration()
{
    return function("function");
}

Stmt* Parser::varDeclaration()
{
	Token name = consume(TokenType::IDENTIFIER, "Expect <variable> after let");
	VarStmt* var = new VarStmt(name); 

	if(match({TokenType::EQUAL}))
	{
		var->expr = expression();
	}
	consume(TokenType::SEMICOLON, "Except ; after statement");

	return var;
}

Stmt *Parser::statement()
{
    if(match({TokenType::PRINT}))
	{
		return printStatement();
	}

	if(match({TokenType::LEFT_BRACE}))
	{
		return blockStatement();
	}

	if(match({TokenType::IF}))
	{
		return ifStatement();
	}

	if(match({TokenType::WHILE}))
	{
		return whileStatement();
	}

	if(match({TokenType::RETURN}))
	{
		return returnStatement();
	}

	return expressionStatement();
}

Stmt *Parser::expressionStatement()
{
	Expr* expr = expression();
	consume(TokenType::SEMICOLON, "Except ; after statement");
	return new ExpressionStmt(expr);
}

Stmt *Parser::blockStatement()
{
	std::vector<Stmt*> statements;

	while(!check(TokenType::RIGHT_BRACE) && !isAtEnd())
	{
		Stmt* stmt =  declaration();
		statements.push_back(stmt);
	}

	consume(TokenType::RIGHT_BRACE, "Expect } after block");

	return new BlockStmt(statements);
}

Stmt *Parser::ifStatement()
{
    consume(TokenType::LEFT_PAREN, "Expect ( after if");
	Expr* condition = expression();
	consume(TokenType::RIGHT_PAREN, "Expect ')' after if condition."); 

	Stmt* thenBranch = statement();
	Stmt* elseBranch = nullptr;

	if(match({TokenType::ELSE}))
	{
		elseBranch = statement();
	}

	return new IfStmt(condition, thenBranch, elseBranch);
}

Stmt *Parser::whileStatement()
{
    consume(TokenType::LEFT_PAREN, "Expect ( after while");
	Expr* condition = expression();
	consume(TokenType::RIGHT_PAREN, "Expect ')' after while condition."); 

	Stmt* body = statement();

	return new WhileStmt(condition, body);
}

Stmt *Parser::printStatement()
{
    Expr* expr = expression();
	consume(TokenType::SEMICOLON, "Except ; after statement");
	return new PrintStmt(expr);
}

Stmt* Parser::returnStatement()
{
    Token keyword = previous();

    Expr* value = nullptr;

    if(!check(TokenType::SEMICOLON))
    {
    	value = expression();
    }

    consume(TokenType::SEMICOLON, "Expect ; after return.");

    return new ReturnStmt(keyword, value);
}




















