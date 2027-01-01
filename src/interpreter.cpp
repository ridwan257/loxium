#include "interpreter.hpp"
#include "lox_instance.hpp"
#include "token.hpp"
#include <variant>
// #include "native_function.hpp"

bool isTruthy(const LoxObject &ob)
{
	if(std::holds_alternative<std::monostate>(ob))
	{
		return false;
	}

	if(std::holds_alternative<bool>(ob))
	{
		return std::get<bool>(ob);
	}

	return true;
} 

// =========================================================
// ------------- Define class methods
// =========================================================
Interpreter::Interpreter()
{
	globals.define("clock", new NativeClock());
	globals.define("heapSize", new HeapSize());
	globals.define("dumpAllEnv", new DumpAllEnv());

}

Interpreter::~Interpreter()
{
	for(Environment* env : environments)
	{
		delete env;
	}
}

Environment* Interpreter::createEnvironment(Environment* enclosing)
{
	Environment* env = new Environment(enclosing);

	environments.push_back(env);

	return env;
}

Environment* Interpreter::getGlobals() { return &globals; }

std::vector<Environment *> Interpreter::getEnvs()
{
    return environments;
}

void Interpreter::resolve(Expr *expr, int i)
{
	locals.insert({expr, i});
}

LoxObject Interpreter::lookUpVariable(Token name, Expr* expr)
{
	auto it = locals.find(expr);

	if(it != locals.end())
	{
		return environment->getAt(it->second, name);
	}
	else
	{
		return globals.get(name);
	}
}

void Interpreter::executeBlock(const std::vector<Stmt*>& statements, Environment* env)
{
	Environment* previous = environment;
	environment = env;

	try
	{
		for(Stmt* statement : statements)
		{
			execute(statement);
		}
	}
	catch(...)
	{
		environment = previous;
		throw;
	}

	environment = previous;
}


// --------------- Expression Evaluation
LoxObject Interpreter::evaluate(Expr *expr)
{
	expr->accept(*this);
	return result;
}

void Interpreter::visitLiteral(Literal& expr)
{
	result = expr.value;
}

void Interpreter::visitVariable(Variable& expr)
{
	result = lookUpVariable(expr.name, &expr);
}

void Interpreter::visitGrouping(Grouping& expr)
{
	result = evaluate(expr.expression);
}

void Interpreter::visitUnary(Unary& expr)
{
	LoxObject right = evaluate(expr.right);

	if(expr.op.type == TokenType::MINUS)
	{
		result = - std::get<double>(right);
		return;
	}

	if(expr.op.type == TokenType::NOT)
	{
		result = !isTruthy(right);
		return;
	}
}

void Interpreter::visitBinary(Binary& expr)
{
	LoxObject left = evaluate(expr.left);
	LoxObject right = evaluate(expr.right);

	switch (expr.op.type)
	{
	case TokenType::PLUS:
		if(std::holds_alternative<double>(left) && std::holds_alternative<double>(right))
		{
			result = std::get<double>(left) + std::get<double>(right);
		}
		else if(std::holds_alternative<String>(left) && std::holds_alternative<String>(right))
		{
			result = std::get<String>(left) + std::get<String>(right);
		}
		else if(std::holds_alternative<String>(left) && std::holds_alternative<double>(right))
		{
			result = std::get<String>(left) + std::to_string(std::get<double>(right));
		}
		else if(std::holds_alternative<double>(left) && std::holds_alternative<String>(right))
		{
			result = std::to_string(std::get<double>(left)) + std::get<String>(right);
		}
		else
		{
			printError(
				ErrorType::RUNTIME,
				"Operands must be two numbers or two strings.",
				expr.op.line
			);
		}
		break;
	case TokenType::MINUS:
		result = std::get<double>(left) - std::get<double>(right); break;
	case TokenType::STAR:
		result = std::get<double>(left) * std::get<double>(right); break;
	case TokenType::SLASH:
		result = std::get<double>(left) / std::get<double>(right); break;
	case TokenType::GREATER:
		result = std::get<double>(left) > std::get<double>(right); break;
	case TokenType::GREATER_EQUAL:
		result = std::get<double>(left) >= std::get<double>(right); break;
	case TokenType::LESS:
		result = std::get<double>(left) < std::get<double>(right); break;
	case TokenType::LESS_EQUAL:
		result = std::get<double>(left) <= std::get<double>(right); break;
	case TokenType::EQUAL_EQUAL:
		result = (left == right); break;
	case TokenType::NOT_EQUAL:
		result = (left != right); break;
	default:
		printError(
			ErrorType::RUNTIME,
			"Invalid Binary Operator",
			expr.op.line
		);
		break;
	}

}

void Interpreter::visitAND(AND& expr)
{
	LoxObject left = evaluate(expr.left);

	if(!isTruthy(left))
	{
		result = left;
		return;
	}

	result = evaluate(expr.right);
}

void Interpreter::visitOR(OR& expr)
{
	LoxObject left = evaluate(expr.left);

	if(isTruthy(left))
	{
		result = left;
		return;
	}

	result = evaluate(expr.right);
}

void Interpreter::visitAssign(Assign& expr)
{
	LoxObject value = evaluate(expr.right);

	auto it = locals.find(&expr);
	if(it != locals.end())
	{
		environment->assignAt(it->second, expr.name, value);
	}
	else
	{
		environment->assign(expr.name, value);
	}

	result = value;
}

void Interpreter::visitCall(Call& expr)
{
	LoxObject callee = evaluate(expr.callee);

	std::vector<LoxObject> arguments;
	for(int i=0; i < expr.arguments.size(); i++)
	{
		arguments.push_back(evaluate(expr.arguments[i]));
	}

	LoxCallable* function = nullptr;
	if(std::holds_alternative<LoxCallable*>(callee))
	{
		function = std::get<LoxCallable*>(callee);
	}
	else
	{
		printError(
			ErrorType::RUNTIME,
			"Expect a callable.",
			expr.paren.line
		);
	}

	if(function->arity() != arguments.size())
	{
		printError(
			ErrorType::RUNTIME,
			"Argument number is different.",
			expr.paren.line
		);
	}

	result = function->call(*this, arguments);
}

void Interpreter::visitGet(Get &expr)
{
	LoxObject obj = evaluate(expr.object);

	if(std::holds_alternative<LoxInstance*>(obj))
	{
		LoxInstance* ins = std::get<LoxInstance*>(obj);
		result = ins->get(*this, expr.name);
		return;
	}

	printError(
		ErrorType::RUNTIME,
		"Only class instance can get property",
		expr.name.line
	);
}


void Interpreter::visitSet(Set& expr)
{
	LoxObject obj = evaluate(expr.object);

	if(!std::holds_alternative<LoxInstance*>(obj))
	{
		printError(
			ErrorType::RUNTIME,
			"Only instances have fields.",
			expr.name.line
		);
	}

	LoxObject value = evaluate(expr.value);

	std::get<LoxInstance*>(obj)->set(expr.name, value);

}

void Interpreter::visitThis(This& expr)
{
	result = lookUpVariable(expr.keyword, &expr);
}

void Interpreter::visitSuper(Super &expr)
{
	int distance = locals.at(&expr);

	LoxClass* superclass = LoxClass::asLoxClass(
		environment->getAt(distance, expr.keyword)
	);
	LoxInstance* instance = std::get<LoxInstance*>(
		environment->getAt(distance-1, getToken(TokenType::THIS, "this"))
	);

	LoxFunction* method = superclass->findMethod(expr.method.lexeme);

	if(method == nullptr)
	{
		printError(
            ErrorType::RUNTIME,
            "Undefined property '" + expr.method.lexeme + "'.",
            expr.method.line
        );
	}

	result = method->bind(*this, instance);
}

// --------------- statement Evaluation
void Interpreter::interpret(const std::vector<Stmt*>& statements)
{
	for(Stmt* stmt : statements)
	{
		execute(stmt);
	}
}

void Interpreter::execute(Stmt *stmt)
{  
	stmt->accept(*this);
}

void Interpreter::visitVarStmt(VarStmt& stmt)
{
	LoxObject result = Nil{};

	if(stmt.expr != nullptr)
	{
		result = evaluate(stmt.expr);
	}

	environment->define(stmt.name.lexeme, result);
}

void Interpreter::visitExpressionStmt(ExpressionStmt& stmt)
{
	LoxObject result = evaluate(stmt.expr);
}

void Interpreter::visitPrintStmt(PrintStmt& stmt)
{
	LoxObject result = evaluate(stmt.expr);

	std::cout << result << "\n";
}

void Interpreter::visitBlockStmt(BlockStmt& stmt)
{
	Environment* local = createEnvironment(environment);
	executeBlock(stmt.statements, local);
}

void Interpreter::visitIfStmt(IfStmt &stmt)
{
	LoxObject condition = evaluate(stmt.condition);

	if(isTruthy(condition))
	{
		execute(stmt.thenBranch);
	}
	else if(stmt.elseBranch != nullptr)
	{
		execute(stmt.elseBranch);
	}

	return;
}


void Interpreter::visitWhileStmt(WhileStmt &stmt)
{
	LoxObject condition = evaluate(stmt.condition);

	while(isTruthy(condition))
	{
		execute(stmt.body);
		condition = evaluate(stmt.condition);
	}
}


void Interpreter::visitFunctionStmt(FunctionStmt& stmt)
{
	LoxFunction* function = new LoxFunction(&stmt, environment);

	environment->define(stmt.name.lexeme, function);
}


void Interpreter::visitReturnStmt(ReturnStmt& stmt)
{
	LoxObject value = Nil{};

	if(stmt.value != nullptr)
	{
		value = evaluate(stmt.value);
	}

	throw LoxReturn{value};
}


void Interpreter::visitClassStmt(ClassStmt& stmt)
{

	LoxClass* superclass = nullptr;

	if(stmt.superclass != nullptr)
	{
		superclass = LoxClass::asLoxClass(
			evaluate(stmt.superclass)
		);

		if(superclass == nullptr)
		{
			printError(
				ErrorType::RUNTIME,
				"Superclass must be a class.",
				stmt.name.line
			);
		}
	}

	environment->define(stmt.name.lexeme, Nil{});

	Environment* previous = environment;

	if(superclass != nullptr)
	{
		environment = createEnvironment(environment);
		environment->define("super", superclass);
	}


	HashMap<String, LoxFunction*> methods;

	for(FunctionStmt* fs: stmt.methods)
	{
		methods.put(fs->name.lexeme, new LoxFunction(fs, environment));
	}

	LoxClass* klass = new LoxClass(stmt.name.lexeme, superclass, methods);
	
	environment = previous;
	environment->assign(stmt.name, klass);
}










