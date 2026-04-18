# Orange Programming Language - Assignment 4 Report

## Intermediate Code Generation using Lex and Yacc

Course: CS327 Compilers  
Group: 8  
Language: Orange (.og)  
Implementation Technology: Flex + Bison + C

New keyword addition in A4:

1. `for` (tokenized as `KW_FOR`) for iterative construct support

---

## Table of Contents

1. [Introduction](#1-introduction)
2. [A4 Requirement Coverage](#2-a4-requirement-coverage)
3. [Design of Intermediate Representation](#3-design-of-intermediate-representation)
4. [Part 1: Intermediate Code Generation](#4-part-1-intermediate-code-generation)
5. [Part 2: Extended Intermediate Code Support](#5-part-2-extended-intermediate-code-support)
6. [Part 3: Code Output Format](#6-part-3-code-output-format)
7. [Part 4: Error Handling](#7-part-4-error-handling)
8. [Ten Required Code Generation Examples](#8-ten-required-code-generation-examples)
9. [Implementation Artifacts](#9-implementation-artifacts)
10. [Build, Run, and Reproduce Results](#10-build-run-and-reproduce-results)
11. [Conclusion](#11-conclusion)

---

## 1. Introduction

Assignment 4 extends our A3 syntax analyzer into a syntax-directed intermediate
code generator. The assignment objective is to translate Orange programs into
Three Address Code (3AC) in quadruple form.

Mandatory constraints from the assignment were followed:

1. IR generation is implemented using lex and yacc based pipeline.
2. Quadruple format is used for output.
3. Output is tabular and readable.
4. No optimization is performed.
5. Ten example programs with generated code are provided.

End-to-end pipeline:

```text
Source (.og)
-> Flex lexical analyzer (A2)
-> Bison LALR parser + AST construction (A3)
-> TAC quadruple generator (A4)
-> Tabular IR output + diagnostics
```

---

## 2. A4 Requirement Coverage

| Assignment Part | Requirement | Delivered |
|-----------------|-------------|-----------|
| Part 1 | Generate 3AC quadruples for core constructs | Yes |
| Part 2 | Extend IR for decisions and loops with labels/gotos | Yes |
| Part 3 | Print row-wise tabular quadruple output | Yes |
| Part 4 | Provide meaningful diagnostics; do not crash | Yes |

Explicitly satisfied additional instructions:

1. Input source and generated IR are shown separately.
2. Temporaries use readable names (`t1`, `t2`, ...).
3. Ten small example programs are included and executed.

---

## 3. Design of Intermediate Representation

### 3.1 Quadruple Schema

Each instruction is represented as:

| Field | Description |
|-------|-------------|
| `op` | operation code (`+`, `ifFalse`, `goto`, etc.) |
| `arg1` | first operand |
| `arg2` | second operand |
| `result` | destination variable/temp/label |

Internal structure in implementation:

```c
typedef struct {
	char op[32];
	char arg1[96];
	char arg2[96];
	char result[96];
} IRQuad;
```

### 3.2 Naming Conventions

1. Temporary variables: `t1`, `t2`, ...
2. Labels: `L1`, `L2`, ...
3. Unused fields: `-`

### 3.3 Emitted Operation Families

1. Arithmetic and logic: `+`, `-`, `*`, `/`, `%`, `**`, `minus`, `and`, `or`
2. Relational: `<`, `>`, `<=`, `>=`, `==`, `!=`
3. Assignment and declaration: `decl`, `=`, `let`
4. Control transfer: `ifFalse`, `goto`, `label`
5. Function machinery: `func_begin`, `param_decl`, `param`, `call`, `return`, `func_end`
6. Arrays: `newarr`, `index`, `aset`

---

## 4. Part 1: Intermediate Code Generation

Part 1 requires generation of intermediate code for arithmetic expressions,
assignment statements, and temporary creation.

### 4.1 Syntax-Directed Translation Strategy

The parser builds an AST, then the IR pass recursively lowers expressions:

1. Evaluate child expressions first.
2. Emit operation into a fresh temp.
3. Return temp name to parent expression.

This naturally enforces precedence and parenthesization from the AST structure.

### 4.2 Cross-Check of Provided Output (`a4_test01_arithmetic.txt`)

Input program:

```orange
int a = 5;
int b = 3;
int c = 2;
int d = a + b * c;
int e = (a + b) * (c + 1);
```

Generated rows (summary):

```text
8  | * | b  | c  | t1
9  | + | a  | t1 | t2
10 | = | t2 | -  | d
12 | + | a  | b  | t3
13 | + | c  | 1  | t4
14 | * | t3 | t4 | t5
15 | = | t5 | -  | e
```

Correctness check:

1. `d = a + b * c` is lowered as `t1 = b*c`, `t2 = a+t1`, `d = t2`.
2. `(a+b)*(c+1)` is lowered with explicit subexpressions before multiplication.
3. Declaration + initialization split (`decl` then `=`) is valid quadruple style.
4. Temporaries are generated in strict top-to-bottom order.

Conclusion: the table in `a4_test01_arithmetic.txt` is correct.

### 4.3 Handout-Style Example (`a = b * -c + b * -c`)

Input:

```orange
a = b * -c + b * -c;
```

Output excerpt:

```text
6    | minus | c  | -  | t1
7    | *     | b  | t1 | t2
8    | minus | c  | -  | t3
9    | *     | b  | t3 | t4
10   | +     | t2 | t4 | t5
11   | =     | t5 | -  | a
```

This matches the expected decomposition style shown in lecture discussions.

---

## 5. Part 2: Extended Intermediate Code Support

Part 2 asks for conditional and iterative constructs with labels and gotos.

### 5.1 Conditional Statements

`if-else` emission pattern:

```text
t = cond
ifFalse t goto L_else
... then block ...
goto L_end
label L_else
... else block ...
label L_end
```

Example excerpt (`a4_test04_if_else.og`):

```text
4    | >=      | score | 80 | t1
5    | ifFalse | t1    | -  | L1
6    | =       | "A"   | -  | grade
7    | goto    | -     | -  | L2
8    | label   | -     | -  | L1
9    | =       | "B"   | -  | grade
10   | label   | -     | -  | L2
```

### 5.2 While Loops with Break/Continue

`while` uses a condition label and an end label. `continue` jumps to condition;
`break` jumps to loop end.

Example excerpt (`a4_test05_while_break_continue.og`):

```text
5    | label   | - | - | L1
6    | <       | i | 10 | t1
7    | ifFalse | t1 | - | L2
...
12   | goto    | - | - | L1      (continue)
...
16   | goto    | - | - | L2      (break)
...
23   | label   | - | - | L2
```

### 5.3 For Loops

Added grammar and lexical support for `for`:

1. Lexer token for `for`.
2. Parser rule with optional init/cond/update expression slots.
3. IR emission with `L_cond`, `L_update`, and `L_end` style labels.

Example excerpt (`a4_test06_for_loop.og`):

```text
6    | label   | -     | -  | L1
7    | <       | i     | 5  | t1
8    | ifFalse | t1    | -  | L3
...
11   | label   | -     | -  | L2
...
14   | goto    | -     | -  | L1
15   | label   | -     | -  | L3
```

### 5.4 Additional Extended Support (Beyond Minimum)

1. Function begin/end and parameter declaration
2. Function calls via `param` and `call`
3. Array allocation and indexing operations

---

## 6. Part 3: Code Output Format

Required formatting constraints were implemented as follows:

1. **Tabular format** with headers: `Row | op | arg1 | arg2 | result`
2. **Row-by-row order** from top to bottom
3. **Readable temp names** (`t1`, `t2`, ...)
4. **Clear sectioning**:
   - Input Source Program
   - Generated Intermediate Code (3AC Quadruples)

Sample table header format:

```text
Generated Intermediate Code (3AC Quadruples)
Row  | op | arg1 | arg2 | result
```

---

## 7. Part 4: Error Handling

The implementation provides diagnostics at two layers:

### 7.1 Parser-Level Diagnostics (A3 continuation)

1. Panic-mode error recovery (synchronization on semicolon)
2. Structured parse error messages with line/context hints

### 7.2 Code-Generation Diagnostics (A4)

1. Unsupported constructs are reported without crash.
2. Approximate-lowering constructs are explicitly reported.

Example (`a4_test10_codegen_diagnostics.og`):

```text
Code Generation Diagnostics
Total code generation issues: 2

1. Line 3 : Unsupported construct for current IR phase: DictLiteral
2. Line 8 : try/except semantics are approximated in current IR
```

Compiler behavior remains stable: parse succeeds, IR is produced, diagnostics are
printed, and execution continues.

---

## 8. Ten Required Code Generation Examples

The assignment asks for 10 examples. We provide 10 small programs and saved
outputs under `outputs/`.

| # | Test Program | Focus | IR Rows | Codegen Issues |
|---|--------------|-------|---------|----------------|
| 1 | a4_test01_arithmetic.og | Arithmetic + temporaries | 15 | 0 |
| 2 | a4_test02_pdf_style_expr.og | Unary minus handout pattern | 11 | 0 |
| 3 | a4_test03_if.og | Simple if | 10 | 0 |
| 4 | a4_test04_if_else.og | if-else labels/jumps | 10 | 0 |
| 5 | a4_test05_while_break_continue.og | while + break/continue | 23 | 0 |
| 6 | a4_test06_for_loop.og | for loop lowering | 15 | 0 |
| 7 | a4_test07_nested_control.og | Nested loop/branch flow | 32 | 0 |
| 8 | a4_test08_functions_calls.og | Function call protocol | 20 | 0 |
| 9 | a4_test09_arrays_index.og | new/index/store | 10 | 0 |
| 10 | a4_test10_codegen_diagnostics.og | Non-crashing diagnostics | 10 | 2 |

Saved output files:

1. outputs/a4_test01_arithmetic.txt
2. outputs/a4_test02_pdf_style_expr.txt
3. outputs/a4_test03_if.txt
4. outputs/a4_test04_if_else.txt
5. outputs/a4_test05_while_break_continue.txt
6. outputs/a4_test06_for_loop.txt
7. outputs/a4_test07_nested_control.txt
8. outputs/a4_test08_functions_calls.txt
9. outputs/a4_test09_arrays_index.txt
10. outputs/a4_test10_codegen_diagnostics.txt

---

## 9. Implementation Artifacts

Core source files:

1. `src/lexer.l` - lexical analyzer (A2 + A4 `for` keyword update)
2. `src/parser.y` - grammar, parser driver, A4 integration
3. `src/ast.h` - AST node definitions
4. `src/ir.h` - IR quadruple emitter and diagnostics
5. `Makefile` - build, test-ir, and output generation targets

Documentation artifacts:

1. `README.md` - detailed usage and examples
2. `A4_Group8.md` - full A4 report

---

## 10. Build, Run, and Reproduce Results

Build:

```bash
make
```

Run one program:

```bash
./orange tests/a4_test01_arithmetic.og
```

Run all 10 required examples:

```bash
make test-ir
```

Generate output artifacts:

```bash
make gen-ir-examples
```

---

## 11. Conclusion

This submission completes Assignment 4 by extending the Orange compiler from
syntax analysis to intermediate code generation in quadruple format.

All required parts are addressed:

1. Core TAC generation for expressions and assignment
2. Extended control-flow generation with labels/gotos
3. Structured row-wise tabular output
4. Robust, non-crashing diagnostics during code generation

The solution remains fully within the lex/yacc-based compiler pipeline and
preserves A2/A3 compatibility while adding A4 functionality.
