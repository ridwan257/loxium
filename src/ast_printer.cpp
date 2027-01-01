#include "ast_printer.hpp"
#include "stmt.hpp"
using std::cout;

// ├──  Branch (T-junction + dash)  \u251C\u2500\u2500
// └──  Corner (Up-right + dash)    \u2514\u2500\u2500
// │    Vertical pipe + spaces      \u2502

const std::string CORNER = "\u2514\u2500\u2500";
const std::string BRANCH = "\u251C\u2500\u2500";
const std::string PIPE   = "\u2502";

const std::string RESET   = "\033[0m";
// const std::string GRAY    = "\033[90m"; // Great for tree lines (├──, │)
// const std::string CYAN    = "\033[36m"; // Great for node types (Binary, Unary)
// const std::string YELLOW  = "\033[33m"; // Great for operators (+, -, *)
// const std::string GREEN   = "\033[32m"; // Great for literals (5, "hello")
// const std::string BRIGHT_PURPLE      = "\033[95m";   // Bright Magenta/Purple
// const std::string BRIGHT_BOLD_PURPLE = "\033[1;95m"; // Bold Bright Purple
const std::string BRIGHT_RED         = "\033[91m";   // Bright Red
// const std::string BRIGHT_BOLD_RED    = "\033[1;91m"; // Bold Bright Red

const std::string TREE       = "\033[90m"; // Dark Gray (├──, │)
const std::string VALUE      = "\033[32m"; // Green (Literal, Variable)
const std::string EXPR       = "\033[36m"; // Cyan (Binary, Unary, Call, Grouping)
const std::string OP         = "\033[33m"; // Yellow (+, -, ==, and, or, =)
const std::string STMT_FLOW  = "\033[95m"; // Bright Magenta (If, While, Function, Var, Return)
const std::string STMT_BASIC = "\033[1;95m"; // Blue (Block, Print, ExpressionStmt)

void ASTPrinter::print(const std::vector<Stmt *> statements)
{
    int i = 0;
    for (Stmt* stmt : statements)
    {
        cout << "\033[1;91mSTATEMENT -> " << ++i << RESET;
        printStatement(stmt, true);
        cout << std::endl;
    }
}

void ASTPrinter::printStatement(Stmt* stmt, bool isLast)
{
    cout << "\n" << prefix;
    cout << (isLast ? CORNER : BRANCH) << " ";

    String previous = prefix;

    prefix += isLast ? "    " : PIPE + "   ";

    if(stmt == nullptr)
    {
        cout << BRIGHT_RED + "NULL" + RESET;
    } else {
        stmt->accept(*this);
    }

    prefix = previous;
}

void ASTPrinter::printExpression(Expr* expr, bool isLast)
{
    cout << "\n" << prefix;

    cout << TREE + (isLast ? CORNER : BRANCH) + RESET << " ";

    String previous = prefix;

    prefix += isLast ? "    " : PIPE + "   ";


    if(expr == nullptr)
    {
        cout << BRIGHT_RED + "NULL" + RESET;
    } else {
        expr->accept(*this);
    }

    prefix = previous;
}

// ================================================
// ----------------- Expressoin 
// ================================================
void ASTPrinter::visitLiteral(Literal &expr)
{
    cout << VALUE + "Literal: " << RESET << expr.value;
}

void ASTPrinter::visitVariable(Variable &expr)
{
    cout << VALUE + "Variable: " + RESET + expr.name.lexeme;
}

void ASTPrinter::visitUnary(Unary &expr)
{
    cout << EXPR + "Unary: " + OP + expr.op.lexeme + RESET;
    printExpression(expr.right, true);
}

void ASTPrinter::visitBinary(Binary &expr)
{
    cout << EXPR + "Binary: " + OP + expr.op.lexeme + RESET;
    printExpression(expr.left, false);
    printExpression(expr.right, true);
}

void ASTPrinter::visitGrouping(Grouping &expr)
{
    cout << EXPR +  "Group" + RESET;
    printExpression(expr.expression, true);
}

void ASTPrinter::visitAssign(Assign &expr)
{
    cout << EXPR + "Assign: " + VALUE + expr.name.lexeme + RESET;
    printExpression(expr.right, true);
}

void ASTPrinter::visitAND(AND &expr)
{
}

void ASTPrinter::visitOR(OR &expr)
{
}

void ASTPrinter::visitCall(Call &expr)
{
    cout << EXPR << "Call" << RESET;

    printExpression(expr.callee, expr.arguments.empty());

    for (std::size_t i = 0; i < expr.arguments.size(); i++)
    {
        bool isLast = (i == expr.arguments.size() - 1);

        printExpression(expr.arguments[i], isLast);
    }
}

void ASTPrinter::visitGet(Get &expr)
{
    cout << EXPR << "Get: " << VALUE << "." << expr.name.lexeme <<  RESET;
    printExpression(expr.object, true);
}

void ASTPrinter::visitSet(Set &expr)
{
    cout << EXPR << "Set: " << VALUE << "." << expr.name.lexeme << RESET;
    printExpression(expr.object, false);
    printExpression(expr.value, true);
}

void ASTPrinter::visitThis(This &expr)
{
    cout << EXPR << "This" << RESET;
}

void ASTPrinter::visitSuper(Super &expr)
{
    cout << EXPR << "Super: " << VALUE
        << expr.method.lexeme << RESET;
}

// ================================================
// ----------------- Expressoin 
// ================================================
void ASTPrinter::visitExpressionStmt(ExpressionStmt &stmt)
{
    cout << STMT_BASIC + "ExpressionStmt" + RESET;
    printExpression(stmt.expr, true);
}

void ASTPrinter::visitPrintStmt(PrintStmt &stmt)
{
    cout << STMT_BASIC + "PrintStmt" + RESET;
    printExpression(stmt.expr, true);
}

void ASTPrinter::visitVarStmt(VarStmt &stmt)
{
    cout << STMT_BASIC + "VarStmt: " + VALUE + stmt.name.lexeme + RESET;
    printExpression(stmt.expr, true);
}

void ASTPrinter::visitBlockStmt(BlockStmt& stmt)
{
    cout << STMT_BASIC + "BlockStmt" + RESET;

    for (std::size_t i = 0; i < stmt.statements.size(); i++)
    {
        bool isLast = (i == stmt.statements.size() - 1);

        printStatement(stmt.statements[i], isLast);
    }
}

void ASTPrinter::visitIfStmt(IfStmt &stmt)
{
    cout << STMT_FLOW << "IfStmt" << RESET;

    String previous = prefix;
    prefix += BRANCH + " ";
    cout << "\n" << prefix << "Condition";
    prefix = previous + PIPE + "   ";
    printExpression(stmt.condition, true);
    prefix = previous;

    prefix += BRANCH + " ";
    cout << "\n" << prefix << "Then";
    prefix = previous + PIPE + "   ";
    printStatement(stmt.thenBranch, true);
    prefix = previous;

    prefix += CORNER + " ";
    cout << "\n" << prefix << "Else";
    prefix = previous + "    ";
    printStatement(stmt.elseBranch, true);
    prefix = previous;
}

void ASTPrinter::visitWhileStmt(WhileStmt &stmt)
{
    cout << STMT_FLOW << "WhileStmt" << RESET;

    String previous = prefix;
    prefix += BRANCH + " ";
    cout << "\n" << prefix << "Condition";
    prefix = previous + PIPE + "   ";
    printExpression(stmt.condition, true);
    prefix = previous;

    prefix += CORNER + " ";
    cout << "\n" << prefix << "Body";
    prefix = previous + "    ";
    printStatement(stmt.body, true);
    prefix = previous;

}

void ASTPrinter::visitFunctionStmt(FunctionStmt &stmt)
{
    cout << STMT_FLOW << "FunctionStmt: " << VALUE << stmt.name.lexeme << RESET;


    String previous = prefix;
    prefix += BRANCH + " ";
    cout << "\n" << prefix << "Parameters: ";

    if(stmt.parameters.empty())
    {
        cout << BRIGHT_RED + "NULL" + RESET;
    }
    else
    {
        for(std::size_t i = 0; i < stmt.parameters.size(); i++)
        {
            cout << stmt.parameters[i].lexeme << ((i == stmt.parameters.size() - 1) ? "" : ", ");
        }
    }
    
    prefix = previous;


    prefix += CORNER + " ";
    cout << "\n" << prefix << "Body";
    prefix = previous + "    ";
    for (std::size_t i = 0; i < stmt.body.size(); i++)
    {
        bool isLast = (i == stmt.body.size() - 1);

        printStatement(stmt.body[i], isLast);
    }

    prefix = previous;

}

void ASTPrinter::visitReturnStmt(ReturnStmt &stmt)
{
    cout << STMT_FLOW << "ReturnStmt" << RESET;

    printExpression(stmt.value, true);
}


void ASTPrinter::visitClassStmt(ClassStmt& stmt)
{
    cout << STMT_FLOW << "ClassStmt: " 
        << VALUE << stmt.name.lexeme;
    
    if(stmt.superclass != nullptr)
    {
        cout << " < " << stmt.superclass->name.lexeme;
    }

    cout << RESET;

    for(int i = 0; i < stmt.methods.size(); i++)
    {
        bool isLast = (i == stmt.methods.size()-1);
        printStatement(stmt.methods[i], isLast);
    }
}