# Hydrogen Compiler

A custom compiler for the **Hydrogen** programming language, built from scratch in C++.

## 🚀 Overview

Hydrogen is a minimalist, expressive language designed as a learning tool in compiler design and systems programming. The **Hydrogen Compiler** translates `.hy` source code into x86 assembly, supporting essential language features with clean modular design.

**Implemented Features:**
- Lexer and parser (recursive descent)
- Abstract Syntax Tree (AST) generation
- x86-64 assembly code generation
- Basic arithmetic operations (addition)
- Variable declarations and usage
- Exit statements with expression evaluation

---

## 📁 Project Structure
```
/
├── src/                # Compiler source code in C++
│   ├── main.cpp       # Main compiler entry point
│   ├── tokenization.hpp # Lexical analysis
│   ├── parser.hpp     # Syntax analysis and AST generation
│   ├── generation.hpp # x86-64 assembly code generation
│   └── arena.hpp      # Memory management
├── docs/              # Language specs and design docs
│   └── grammer.md     # Language grammar specification
├── file.hy           # Sample Hydrogen program
└── CMakeLists.txt    # Build configuration (optional)
```


---

## 🛠️ Getting Started

### Prerequisites

- C++20-compatible compiler (e.g., `g++`)
- **NASM** (Netwide Assembler)
- **ld** (GNU linker)

### Build Instructions

```bash
git clone https://github.com/sudarshan-bhavikatte/hydrogen-compiler.git
cd hydrogen-compiler
g++ -std=c++20 -o hydro src/main.cpp
```

### Usage

```bash
# Compile a Hydrogen program
./hydro file.hy

# This generates out.asm, assembles it, and creates an executable 'out'
# Run the generated program
./out

# Check the exit code
echo $?

---

## 📝 Language Examples

### Basic Variable Declaration and Arithmetic
```hydrogen
let x = 5 + 8 + 11;
let y = 6;
exit(x);
```

This program:
1. Declares variable `x` with value `24` (5 + 8 + 11)
2. Declares variable `y` with value `6`
3. Exits with the value of `x` (24)

### Current Language Features
- **Variables**: `let identifier = expression;`
- **Arithmetic**: Addition (`+`) with left-associative evaluation
- **Literals**: Integer literals
- **Exit**: `exit(expression);` to terminate with a value

---

## 🔧 How It Works

1. **Tokenization**: Breaks source code into tokens (keywords, identifiers, operators, literals)
2. **Parsing**: Builds an Abstract Syntax Tree (AST) using recursive descent parsing
3. **Code Generation**: Traverses the AST to generate x86-64 assembly code
4. **Assembly**: Uses NASM to assemble the generated code
5. **Linking**: Uses ld to create the final executable

The compiler generates x86-64 assembly that uses the Linux system call convention for program termination.