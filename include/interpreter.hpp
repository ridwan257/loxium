#pragma once
#include "token.hpp"
#include "environment.hpp"
#include "lox_callable.hpp"
#include "lox_function.hpp"
#include "native_function.hpp"
#include "stmt.hpp"
#include "lox_return.hpp"
#include "lox_class.hpp"

class Interpreter : public ExprVisitor, public StmtVisitor
{
private:
  Environment globals;
  Environment* environment = &globals;
  std::vector<Environment*> environments;
  std::unordered_map<Expr*, int> locals;

public:
  LoxObject result;
  
  Interpreter();
  Interpreter(const Interpreter&) = delete;
  Interpreter& operator=(const Interpreter&) = delete;
  inline int getHeapSize() const { return environments.size(); }
  ~Interpreter();

  // ------- Helper Methods
  void executeBlock(const std::vector<Stmt*>& statements, Environment* env);
  Environment* createEnvironment(Environment* enclosing);
  Environment* getGlobals();
  std::vector<Environment*> getEnvs();

  void resolve(Expr* expr, int i);
  LoxObject lookUpVariable(Token name, Expr* expr);
  

  // ------- Expression Evaluator
  LoxObject evaluate(Expr* expr);
  void visitLiteral(Literal& expr) override;
  void visitVariable(Variable& expr) override;
  void visitGrouping(Grouping& expr) override;
  void visitBinary(Binary& expr) override;
  void visitUnary(Unary& expr) override;
  void visitAssign(Assign& expr) override;
  void visitAND(AND& expr) override;
  void visitOR(OR& expr) override;
  void visitCall(Call& expr) override;
  void visitGet(Get& expr) override;
  void visitSet(Set& expr) override;
  void visitThis(This& expr) override;
  void visitSuper(Super& expr);

  // ------- Statement Evaluator
  void interpret(const std::vector<Stmt*>& statements);
  void execute(Stmt* stmt);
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


// Helper Function
bool isTruthy(const LoxObject& ob);
// bool isEqual(const LoxObject& left, const LoxObject& right);


