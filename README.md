# Lexical Analyzer in C

## Project Overview

This project implements a Lexical Analyzer using the C programming language.

The analyzer reads a C source file, identifies different types of tokens, and generates a detailed analysis report containing line numbers, lexemes, and token classifications.

## Features

- Reserved and non-reserved keyword detection
- Identifier recognition
- Integer and floating-point constant detection
- String and character literal recognition
- Single and compound operator detection
- Symbol and brace recognition
- Single-line and multi-line comment detection
- Preprocessor directive recognition
- Header file and macro name detection
- Lexical error detection
- Line number tracking
- Report generation

## Technologies Used

- C Programming
- GCC Compiler
- File Handling
- Command-Line Arguments

## Compilation

```bash
gcc main.c evaluation.c scan.c scan_functions.c word_scan.c preprocessor_scan.c -o lexical
```

## Execution

```bash
./lexical Test/input.c
```

## Output

The analyzer generates an `Analysis_Report.txt` file containing:

- Line number
- Lexeme
- Token type

## Error Handling

The analyzer detects several lexical errors, including:

- Invalid numeric constants
- Invalid characters
- Unterminated strings
- Unterminated comments
- Invalid character constants
- Unsupported preprocessor directives