# C Compiler From Scratch

A mini compiler project developed in C to understand the internal working of a compiler and its different stages.

**Status: Ongoing Development**

## Current Implementation

- **Lexical Analysis:** Identifies keywords, identifiers, constants, operators and delimiters.
- **Syntax Analysis:** Recursive descent parser for validating declarations, assignments and expressions.
- **Control Structures:** Supports `if-else`, `while` and `for` loops, including nested blocks.
- **AST Construction:** Initial implementation of declaration nodes.

## Testing

The `testcases/` directory contains sample C programs used to test the current lexer and parser, including valid and invalid syntax cases.

## Planned Development

- Complete AST construction
- Semantic Analysis
- Intermediate Representation (IR)
- Basic Code Generation

## Objective

The goal is to develop a functional mini compiler while gaining a deeper understanding of compiler design, parsing, data structures and low-level programming.

This project is a work in progress, and its supported language features will expand as development continues.
