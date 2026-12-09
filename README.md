# Compiler – Static Semantic Analysis (P4)

## Project Overview

This project implements a static semantic analyzer in C++ for a custom programming language. The analyzer extends previously developed lexical analysis and recursive descent parsing components by traversing the generated parse tree and validating variable declarations and references.

A symbol table is utilized to maintain declared identifiers, enforce global scope rules, and detect semantic violations before program execution.

## Purpose

The purpose of this project is to demonstrate the fundamental principles of static semantic analysis, symbol table management, identifier resolution, and compile-time error detection. The project extends the compiler beyond lexical and syntactic validation by ensuring that syntactically valid programs also satisfy predefined semantic rules.

## Key Features

- Static semantic analysis through parse tree traversal.
- Symbol table construction and management.
- Global variable scope enforcement.
- Variable declaration recognition.
- Identifier lookup and verification.
- Detection of undefined variable references.
- Detection of duplicate variable declarations.
- Declaration-before-use enforcement.
- Compile-time semantic error reporting.
- Symbol table output upon successful validation.
- Integration with existing lexical scanner and recursive descent parser.
- Support for file-based input and standard input (stdin).

## System Architecture

The program operates through five primary stages:

1. **Lexical Analysis:** Processes the input stream and generates tokens using the previously developed lexical scanner.
2. **Syntax Analysis:** Validates token sequences against the language grammar using recursive descent parsing.
3. **Parse Tree Construction:** Generates a hierarchical representation of the syntactically valid input program.
4. **Static Semantic Analysis:** Traverses the parse tree, identifies variable declarations and references, and validates them against the symbol table.
5. **Symbol Table Output:** Displays successfully declared identifiers when no semantic violations are detected.

## Compiler Processing Pipeline

```text
Source Program
      |
      v
Lexical Scanner (P2)
      |
      v
Token Stream
      |
      v
Recursive Descent Parser (P3)
      |
      v
Parse Tree
      |
      v
Static Semantic Analyzer (P4)
      |
      v
Symbol Table / Semantic Error
```

## Symbol Table

The symbol table maintains a collection of declared variable identifiers within the program's global scope. It provides a centralized mechanism for tracking declarations and verifying subsequent variable references.

The symbol table supports two fundamental operations:

| Operation | Description |
|---|---|
| Insert | Registers a variable identifier after verifying that it has not already been declared. |
| Verify | Determines whether a referenced variable exists within the symbol table. |

Variable identifiers are represented by `t1` tokens, and the `$` terminal represents a variable declaration.

## Semantic Rules

The semantic analyzer enforces the following rules:

| Rule | Description |
|---|---|
| Declaration Before Use | A variable must be declared before its first reference. |
| Unique Declaration | A variable may only be declared once. |
| Global Scope | All declared variables exist within a single global scope. |
| Valid Identifier | Variable identifiers must satisfy the lexical and syntactic requirements of the language. |

Violations of these rules result in semantic errors identifying the offending variable and the nature of the violation.

## Technologies and Concepts

- C++
- GNU Make
- Compiler Design
- Static Semantic Analysis
- Symbol Tables
- Identifier Resolution
- Variable Scope Management
- Parse Tree Traversal
- Recursive Descent Parsing
- Lexical Analysis
- Compile-Time Validation
- Error Detection and Reporting
- Modular Software Design

## Compilation

Compile the project using the provided Makefile:

```bash
make
```

## Execution

Execute the program using an input file:

```bash
./P4 input.txt
```

Alternatively, provide input through standard input:

```bash
./P4
```

Press `Ctrl+D` to indicate the end of keyboard input.

Input redirection is also supported:

```bash
./P4 < input.txt
```

## Example Input

The following input demonstrates a valid variable declaration:

```text
$ #53 '
```

## Expected Output

```text
Symbol Table:
#53
```

## Error Handling

The semantic analyzer identifies two primary categories of semantic violations:

### Undefined Variable

Occurs when a variable is referenced before being declared.

### Duplicate Variable Declaration

Occurs when an attempt is made to declare a variable that already exists within the symbol table.

Semantic error reporting identifies both the type of violation and the associated variable identifier, allowing invalid programs to be detected during compilation rather than execution.

## Testing

The project is designed to accommodate the following test scenarios:

- Single variable declarations.
- Multiple variable declarations.
- Valid references to previously declared variables.
- References to undefined variables.
- Duplicate variable declarations.
- References occurring before declarations.
- Variable declarations within nested grammatical structures.
- Global scope enforcement.
- Symbol table accuracy.
- Lexical, syntactic, and semantic error detection.
- File-based and standard input processing.

## Academic Context

This project was developed as part of a university-level Program Translation course and represents the static semantic analysis stage of a multi-stage compiler development project.

It builds upon previously developed lexical analysis and syntax analysis components, extending the compiler's capabilities to validate the semantic correctness of source programs and establishing a foundation for subsequent code generation.
