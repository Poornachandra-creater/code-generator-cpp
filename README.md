# Code Generator — Compiler Design Project in C++

A beginner-friendly C++ project that simulates the **Code Generation stage** 
of a compiler. It takes a simple arithmetic expression and converts it into 
assembly-like instructions.

---

## 🔧 How It Works

The program has 3 stages — just like a real compiler:

### Stage 1: Lexer (Tokenizer)
Breaks the input string into tokens (smallest meaningful units).
```
"a = 5 + 3 * 2"  →  [a] [=] [5] [+] [3] [*] [2]
```

### Stage 2: Parser (AST Builder)
Converts tokens into an Abstract Syntax Tree (AST).
Handles operator precedence (* before +) automatically.
```
      +
     / \
    5   *
       / \
      3   2
```

### Stage 3: Code Generator
Walks the AST and emits assembly-like instructions.
```
MOV R1, 3
MOV R2, 2
MUL R1, R2
MOV R3, 5
ADD R3, R1
STORE a, R3
```

---

## ▶️ How to Run

### Compile
```bash
g++ -o codegen codegen.cpp
```

### Run
```bash
./codegen
```

### Example Input & Output
```
Enter expression: a = 5 + 3 * 2

Generated Assembly Code:
1. MOV R1, 5
2. MOV R2, 3
3. MOV R3, 2
4. MUL R2, R3
5. ADD R1, R2
6. STORE a, R1
```

---

## 💡 Concepts Covered

| Concept | Description |
|---|---|
| Lexical Analysis | Tokenizing input string |
| Recursive Descent Parsing | Building AST from tokens |
| Abstract Syntax Tree (AST) | Tree structure of expressions |
| Code Generation | Emitting assembly instructions |
| Operator Precedence | * and / before + and - |
| Temporary Registers | R1, R2, R3... for intermediate results |

---

## 🛠️ Tech Stack
- Language: C++
- Compiler: g++ (GCC)
- IDE: VS Code / IntelliJ

---

## 📚 What I Learned
- How a real compiler works internally
- How to build a Lexer, Parser, and Code Generator from scratch
- Recursive tree traversal for code generation
- Operator precedence handling using grammar rules
