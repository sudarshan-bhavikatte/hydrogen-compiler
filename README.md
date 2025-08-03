# Hydrogen Compiler

A custom compiler for the **Hydrogen** programming language, built from scratch in C++.

## 🚀 Overview

Hydrogen is a minimalist, expressive language designed as a learning tool in compiler design and systems programming. The **Hydrogen Compiler** translates `.hy` source code into x86 assembly, supporting essential language features with clean modular design.

**Implemented Features:**
- Lexer, parser (recursive descent), semantic checking
- Abstract Syntax Tree (AST) generation
- x86 code generation with basic arithmetic and control flow
- Integration with **LLVM** or standalone assembler (NASM/ld)
- Test suite to validate compilation logic and runtime correctness

---

## 📁 Project Structure
/
├── src/ # Compiler source code in C++
├── test/ # Sample .hy programs and test cases
├── build/ # CMake build files
├── docs/ # Language specs and design docs
└── CMakeLists.txt # Build configuration


---

## 🛠️ Getting Started

### Prerequisites

- C++17-compatible compiler (e.g., `g++`)
- **CMake**
- **Ninja** or `make`
- Optional: **NASM**, **LLVM**, or **ld** for code output

### Build Instructions

```bash
git clone https://github.com/sudarshan-bhavikatte/hydrogen-compiler.git
cd hydrogen-compiler
mkdir build && cd build
cmake -G Ninja ..
ninja
