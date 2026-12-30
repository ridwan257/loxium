# Loxium

Loxium is a C++20 implementation of the Lox programming language, developed while following [Crafting Interpreters](https://craftinginterpreters.com/) by Robert Nystrom.

The project currently implements an AST-based tree-walk interpreter. A bytecode compiler and stack-based virtual machine are planned as a second execution engine.

## Project Information

- **Project name:** Loxium
- **Executable:** `loxium` (`loxium.exe` on Windows)
- **File extension:** `.lox`

## Current Features

- Lexical analysis and tokenization
- Recursive-descent parsing and abstract syntax trees (ASTs)
- Arithmetic, comparison, and logical expressions
- Variables, lexical scoping, and control flow
- First-class functions, closures, and native functions
- Static variable resolution using lexical distances
- Classes, instances, dynamic fields, and methods
- Function-valued instance fields and method shadowing
- Categorized scanner, syntax, resolver, and runtime diagnostics

## Architecture

```text
Source code (.lox)
       |
     Scanner
       |
     Parser
       |
      AST
       |
     Resolver
       |
    Interpreter
       |
     Output
```

The resolver analyzes lexical bindings before execution, while the interpreter evaluates the AST using runtime environments.

## Build and Run

### Requirements

- A C++20-compatible compiler (GCC, Clang, or MSVC)
- CMake 3.16 or later

The CMake project is named `Loxium` and its executable target is `loxium`. Any compatible CMake generator and toolchain may be used.

### Windows (PowerShell)

Install a C++20-capable compiler (such as the MSYS2 UCRT64 GCC toolchain) and CMake. Make sure they are available on your PATH.

From the repository root:

```powershell
cmake -S . -B build
cmake --build build
```

Run the interpreter with a Lox source file:

```powershell
.\build\loxium.exe .\examples\hello.lox
```

For multi-configuration generators, the executable is typically placed in a configuration subdirectory:

```powershell
.\build\Release\loxium.exe .\examples\hello.lox
```

### macOS (Terminal)

Configure and compile from the repository root:

```bash
cmake -S . -B build
cmake --build build
```

Execute a Lox source file:

```bash
./build/loxium ./examples/hello.lox
```

### Example

```lox
class Calculator {
    add(a, b) {
        return a + b;
    }
}

var calc = Calculator();
print calc.add(10, 20);
```

Output:

```text
30
```

## Roadmap

### Tree-walk interpreter

- [x] Implementing

### Bytecode virtual machine

- [ ] Planned for the future

## Acknowledgments

This project is a personal learning project based on *Crafting Interpreters* by Robert Nystrom, exploring programming language design, implementation, and runtime systems in C++.
