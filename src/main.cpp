#include <iostream>
#include <fstream>
#include <sstream>
#include "scanner.hpp"
#include "parser.hpp"
#include "interpreter.hpp"
#include "ast_printer.hpp"
#include "resolver.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char **argv){
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif

    // std::cout << argv << std::endl;
    std::string filename;
    std::ifstream file;
    bool printAST = false;

    if(argc == 2)
    {
        filename = argv[1];
    }
    else if(argc == 3 && String(argv[1]) == "--ast")
    {
        filename = argv[2];
        printAST = true;
    }
    else
    {
        std::cerr << "Usage: interpreter.exe --ast <filename.lox>" << std::endl;
        return 1;
    }

    file.open(filename);

    if(!file.is_open()){
        std::cerr << "Error: Could not open the file.\n";
        return 1;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();

    file.close();

    // std::cout << "Reading: " << filename << std::endl;

    // std::cout << "-------------------------------" << std::endl;
    // std::cout << content << "\n------------------------------" << std::endl;

    Scanner lox_scanner(content);
    std::vector<Token> tokens = lox_scanner.scanTokens();

    // for(const Token &tk : tokens)
    // {
    //     printToken(tk);
    // }

    // std::cout << "------------------------------" << std::endl;
    

    Parser parser(tokens);
    std::vector<Stmt*> statements = parser.sParse();

    if(printAST)
    {
        ASTPrinter printer;
        printer.print(statements);
    }
    else
    {
        Interpreter interpreter;
        Resolver resolver(interpreter);
        resolver.resolve(statements);
        
        interpreter.interpret(statements);
    }


    return 0;
}