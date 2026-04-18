# Orange Language Compiler - Assignment 4

## Quick Guide

Course: CS327 Compilers  
Group: 8  
Language: Orange (.og)  
Implementation: Flex + Bison + C

For full technical details, part-wise explanation, and extended output examples,
see [A4_Group8.md](A4_Group8.md).

---

## Scope of This Assignment

This A4 implementation extends A3 by adding intermediate code generation in
Three Address Code (3AC) quadruple format:

| op | arg1 | arg2 | result |
|----|------|------|--------|

Implemented assignment parts:

1. Intermediate code generation for expressions and assignments
2. Extended IR support for control flow (`if`, `if-else`, `while`, `for`)
3. Structured row-wise tabular quadruple output
4. Code-generation diagnostics with non-crashing behavior

---

## Build and Run

Build:

```bash
cd Assignment4
make
```

Clean:

```bash
make clean
```

Run modes:

```bash
./orange <file.og>      # Parse + source print + IR table
./orange -a <file.og>   # Parse + IR + AST + derivation
./orange -l <file.og>   # Lexer-only mode
./orange -t <file.og>   # Parse + IR + parsing table
./orange -c             # Conflict report
```

---

## A4 Test and Output Artifacts

Run the 10 required A4 examples:

```bash
make test-ir
```

Generate saved outputs:

```bash
make gen-ir-examples
```

Example files:

1. tests/a4_test01_arithmetic.og
2. tests/a4_test02_pdf_style_expr.og
3. tests/a4_test03_if.og
4. tests/a4_test04_if_else.og
5. tests/a4_test05_while_break_continue.og
6. tests/a4_test06_for_loop.og
7. tests/a4_test07_nested_control.og
8. tests/a4_test08_functions_calls.og
9. tests/a4_test09_arrays_index.og
10. tests/a4_test10_codegen_diagnostics.og

Saved outputs are generated in `outputs/`.

---

## Project Structure

```text
Assignment4/
├── src/
│   ├── lexer.l
│   ├── parser.y
│   ├── ast.h
│   └── ir.h
├── tests/
├── outputs/
├── Makefile
├── README.md
└── A4_Group8.md
```

