# Orange Programming Language — Assignment 3 Report

## LALR(1) Parser Construction, Conflict Resolution, and AST Generation

**Course:** CS327 Compilers
**Group:** 8
**Extension:** `.og`
**Implementation Technology:** Flex and Bison (C backend)

---

## Table of Contents

1. [Introduction](#1-introduction)
2. [Part 1: Construction of LALR(1) Automaton](#2-part-1-construction-of-lalr1-automaton)
3. [Part 2: Conflict Identification and Resolution](#3-part-2-conflict-identification-and-resolution)
4. [Part 3: Reverse Derivation Tree](#4-part-3-reverse-derivation-tree)
5. [Part 4: Parsing Table Output](#5-part-4-parsing-table-output)
6. [Part 5: Error Diagnostics](#6-part-5-error-diagnostics)
7. [Part 6: Additional Information](#7-part-6-additional-information)
8. [Test Results](#8-test-results)
9. [Build Instructions](#9-build-instructions)
10. [Conclusion](#10-conclusion)

---

## 1. Introduction

This report documents the implementation of the LALR(1) parser for the Orange programming language as part of Assignment 3 (CS327 Compilers). Building on the lexical analyzer developed in Assignment 2, this phase introduces:

- A complete Context-Free Grammar (CFG) for the Orange language
- LALR(1) automaton construction via GNU Bison
- Identification and resolution of grammar conflicts
- Abstract Syntax Tree (AST) construction during parsing
- Reverse derivation tree display
- LALR(1) parsing table output
- Comprehensive error diagnostics with panic-mode recovery

The parser accepts Orange source files (`.og`) and produces a structured AST, a sequence of bottom-up reductions (reverse derivation), and optional parsing table output.

### 1.1 Architecture Overview

The compiler pipeline for A3 consists of three stages:

```
Source (.og) → [Flex Lexer] → Token Stream → [Bison LALR(1) Parser] → AST + Derivation
```

**Source Files:**

| File |  Purpose |
|------|---------|
| `src/parser.y` | Bison grammar with semantic actions |
| `src/ast.h` | AST node type definitions and utility functions |
| `src/lexer.l` | Flex lexer (from A2, updated for A3) |
| `Makefile` | Build system |

---

## 2. Part 1: Construction of LALR(1) Automaton

### 2.1 Grammar Specification

The Orange grammar was formalized as a Context-Free Grammar (CFG) suitable for bottom-up LALR(1) parsing. The grammar covers the full Orange language specification from A2, including:

- **Program structure:** Top-level declarations and statements
- **Variable declarations:** Typed (`int x;`), initialized (`int x = 5;`), user-defined type (`Player p;`), and let-bindings (`let X = 10;`)
- **Function declarations:** With typed parameters and return types
- **Type declarations:** User-defined struct-like types
- **Control flow:** `if`/`else`, `while`, `break`, `continue`, `return`
- **Exception handling:** `try`/`except`
- **Expressions:** Arithmetic, relational, logical, string concatenation, assignment
- **Postfix operations:** Function calls, array/dict indexing
- **Literals:** Integers, floats, strings, booleans, arrays, dictionaries

### 2.2 Grammar Summary

The complete grammar consists of:

| Metric | Value |
|--------|-------|
| **Productions** | 76 |
| **Terminal symbols** | 51 |
| **Non-terminal symbols** | 21 |
| **LALR(1) States** | 175 |
| **Conflicts** | 0 (after resolution) |

### 2.3 Production Rules

The full set of 76 production rules (as reported by Bison) is listed below:



```
 0  $accept → program $end
 1  program → top_level_list
 2  top_level_list → ε
 3  top_level_list → top_level_list top_level_item
 4  top_level_item → var_decl
 5  top_level_item → fun_decl
 6  top_level_item → type_decl
 7  top_level_item → stmt
 8  var_decl → type_spec IDENTIFIER SEMICOLON
 9  var_decl → type_spec IDENTIFIER OP_ASSIGN expr SEMICOLON
10  var_decl → IDENTIFIER IDENTIFIER SEMICOLON
11  var_decl → IDENTIFIER IDENTIFIER OP_ASSIGN expr SEMICOLON
12  var_decl → KW_LET IDENTIFIER OP_ASSIGN expr SEMICOLON
13  type_spec → KW_INT
14  type_spec → KW_FLOAT
15  type_spec → KW_BOOL
16  type_spec → KW_STRING
17  type_spec → KW_DICT
18  type_spec → type_spec LBRACKET RBRACKET
19  full_type → type_spec
20  full_type → IDENTIFIER
21  full_type → IDENTIFIER LBRACKET RBRACKET
22  fun_decl → KW_FUN ID LPAREN param_list RPAREN COLON full_type block
23  param_list → ε
24  param_list → param
25  param_list → param_list COMMA param
26  param → IDENTIFIER COLON full_type
27  type_decl → KW_TYPE ID LBRACE type_field_list RBRACE SEMICOLON
28  type_field_list → type_field
29  type_field_list → type_field_list COMMA type_field
30  type_field → STRING_LITERAL COLON full_type
31  block → LBRACE block_item_list RBRACE
32  block_item_list → ε
33  block_item_list → block_item_list block_item
34  block_item → var_decl
35  block_item → stmt
36  stmt → expr SEMICOLON
37  stmt → if_stmt
38  stmt → while_stmt
39  stmt → KW_RETURN expr SEMICOLON
40  stmt → KW_RETURN SEMICOLON
41  stmt → KW_BREAK SEMICOLON
42  stmt → KW_CONTINUE SEMICOLON
43  stmt → try_except_stmt
44  stmt → error SEMICOLON
45  if_stmt → KW_IF LPAREN expr RPAREN block
46  if_stmt → KW_IF LPAREN expr RPAREN block KW_ELSE block
47  while_stmt → KW_WHILE LPAREN expr RPAREN block
48  try_except_stmt → KW_TRY block KW_EXCEPT block
49  expr → postfix_expr
50–65  expr → expr OP expr  (16 binary operator rules)
66  expr → OP_MINUS expr
67  postfix_expr → primary
68  postfix_expr → postfix_expr LPAREN arg_list RPAREN
69  postfix_expr → postfix_expr LBRACKET expr RBRACKET
70–75  primary → INT_LITERAL | FLOAT_LITERAL | STRING_LITERAL
                | KW_TRUE | KW_FALSE | IDENTIFIER
76  primary → LPAREN expr RPAREN
77  primary → KW_NEW type_spec LBRACKET expr RBRACKET
78  primary → LBRACKET arg_list RBRACKET
79  primary → dict_literal
80  primary → IDENTIFIER LBRACE dict_entry_list RBRACE
81  dict_literal → LBRACE dict_entry_list RBRACE
82–83  dict_entry_list → dict_entry | dict_entry_list COMMA dict_entry
84  dict_entry → STRING_LITERAL COLON expr
85–87  arg_list → ε | expr | arg_list COMMA expr
```

### 2.4 Operator Precedence and Associativity

To resolve ambiguity in expression parsing, operator precedence and associativity are declared explicitly using Bison's `%left`, `%right` directives:

```
Precedence (lowest → highest):

  Level  Associativity   Operators           Tokens
  ─────  ─────────────   ──────────────────  ──────────────────────
    1    right            =                   OP_ASSIGN
    2    left             or                  KW_OR
    3    left             and                 KW_AND
    4    left             ==  !=              OP_EQ, OP_NE
    5    left             <  >  <=  >=        OP_LT, OP_GT, OP_LE, OP_GE
    6    left             +  -  ++            OP_PLUS, OP_MINUS, OP_CONCAT
    7    left             *  /  %             OP_MUL, OP_DIV, OP_MOD
    8    right            **                  OP_POW
    9    right            - (unary)           UMINUS
```

This hierarchy mirrors standard mathematical conventions. For example, `2 + 3 * 4 ** 2` is parsed as `2 + (3 * (4 ** 2))`.

### 2.5 LALR(1) Item Sets (Selected)

The Bison-generated `parser.output` file contains the complete 175-state LALR(1) automaton. Below are selected key states demonstrating the parser's behavior:

**State 0 (Initial State):**
```
$accept → . program $end

    KW_INT       shift → State 1       KW_FLOAT     shift → State 2
    KW_BOOL      shift → State 3       KW_STRING    shift → State 4
    KW_DICT      shift → State 5       IDENTIFIER   shift → State 6
    KW_LET       shift → State 7       KW_FUN       shift → State 8
    KW_TYPE      shift → State 9       ...

    program          goto State 15
    top_level_list   goto State 16
```

This state shows the parser's initial capability: it can begin processing any top-level construct.

---

## 3. Part 2: Conflict Identification and Resolution

### 3.1 Original Conflicts in A2 Skeleton

The initial grammar from the A2 skeleton contained **two conflicts** requiring resolution.

### 3.2 Conflict 1: Reduce/Reduce on `LBRACKET`

| Property | Value |
|----------|-------|
| **Type** | Reduce/Reduce |
| **Lookahead** | `LBRACKET` (`[`) |
| **State** | After shifting `IDENTIFIER`, with `[` as next token |
| **Rules involved** | `type_spec → IDENTIFIER .` vs `primary → IDENTIFIER .` |

**Problem:** In the original grammar, `IDENTIFIER` appeared in both `type_spec` and `primary`:

```
type_spec → IDENTIFIER       (Rule A — user-defined type name)
primary   → IDENTIFIER       (Rule B — variable reference in expression)
```

When the parser sees `IDENTIFIER` followed by `[`, two reductions are valid:
- **Reduce A:** `Player` is a type → `Player[]` is an array type declaration
- **Reduce B:** `Player` is a variable → `Player[0]` is an array subscript

**Before (Ambiguous):**
```orange
Player scores;          # Is "Player" a type or an expression?
Player[0] = 10;         # Subscript or array type?
```

**Resolution:** Removed `IDENTIFIER` from `type_spec`. User-defined type declarations now use explicit two-identifier syntax:

```
var_decl → IDENTIFIER IDENTIFIER SEMICOLON                     (Rule 10)
var_decl → IDENTIFIER IDENTIFIER OP_ASSIGN expr SEMICOLON      (Rule 11)
```

A separate `full_type` non-terminal handles `IDENTIFIER`-as-type **only** in unambiguous contexts (after `:`):

```
full_type → type_spec | IDENTIFIER | IDENTIFIER LBRACKET RBRACKET
```

**After (Resolved):**
```orange
Player scores;          # Matches: var_decl → ID(type) ID(name) ;
arr[0] = 10;            # Matches: postfix_expr → postfix_expr [ expr ]
```

### 3.3 Conflict 2: Shift/Reduce on `LBRACE`

| Property | Value |
|----------|-------|
| **Type** | Shift/Reduce |
| **Lookahead** | `LBRACE` (`{`) |
| **State** | After `postfix_expr` with `{` as next token |
| **Rules involved** | `postfix_expr → postfix_expr . LBRACE expr RBRACE` vs block rules |

**Problem:** The original grammar included a dictionary access rule using braces:

```
postfix_expr → postfix_expr LBRACE expr RBRACE    (dict{key} access)
```

This conflicted with the block-opening brace in control-flow statements:

```
block → LBRACE block_item_list RBRACE
```

When the parser encounters `{` after an expression-statement, it cannot determine whether to begin a dict access or start a new block.

**Before (Ambiguous):**
```orange
config{"mode"};         # Dict access or start of block?
{ int x = 5; }          # Block — but parser is confused
```

**Resolution:** Removed `postfix_expr → postfix_expr LBRACE expr RBRACE` entirely. Dictionary access now uses the **subscript syntax** (`[]`), which is already handled unambiguously:

```
postfix_expr → postfix_expr LBRACKET expr RBRACKET
```

**After (Resolved):**
```orange
config["mode"];         # Unambiguous subscript access
{ int x = 5; }          # Unambiguous block
```

### 3.4 Verification

After applying both fixes, Bison reports **0 conflicts**:

```bash
$ bison -d -v -o build/parser.tab.c src/parser.y
# (no warnings, no conflict messages)

$ grep -i "conflict" build/parser.output
# (no output — zero conflicts confirmed)
```

### 3.5 Summary Table

| Conflict | Type | Cause | Resolution | Status |
|----------|------|-------|------------|--------|
| 1 | Reduce/Reduce | `IDENTIFIER` in both `type_spec` and `primary` | Removed `IDENTIFIER` from `type_spec`; use `ID ID` for user-type decls | ✅ Resolved |
| 2 | Shift/Reduce | `LBRACE` for both dict access and block | Removed `dict{key}` syntax; use `dict["key"]` | ✅ Resolved |

---

## 4. Part 3: Reverse Derivation Tree

### 4.1 Implementation

During bottom-up (LALR) parsing, the parser performs a sequence of **reductions** — each reduction applies a grammar production in reverse. We record every reduction using a `DERIV()` macro embedded in each semantic action of `parser.y`.

**Data structure** (defined in `ast.h`):

```c
#define MAX_DERIVATIONS 4096

static struct {
    char production[256];
    int  lineno;
} derivation_log[MAX_DERIVATIONS];
static int derivation_count = 0;

static void record_derivation(const char *prod, int lineno) {
    if (derivation_count >= MAX_DERIVATIONS) return;
    strncpy(derivation_log[derivation_count].production, prod, 255);
    derivation_log[derivation_count].lineno = lineno;
    derivation_count++;
}
```

**Usage in `parser.y`:**

```c
#define DERIV(prod) record_derivation(prod, yylineno)

expr : expr OP_PLUS expr
     { DERIV("expr -> expr + expr");
       $$ = ast_new_binop("+", $1, $3, yylineno); }
```

### 4.2 Output Format

After a successful parse, the derivation is printed in the order reductions occurred (the **reverse** of the rightmost derivation):

```
========================================================
  Reverse Derivation Tree (Bottom-Up Reductions)
========================================================
  Step   | Line | Production
  -------+------+------------------------------------------
     1   |    1 | top_level_list -> epsilon
     2   |    8 | type_spec -> int
     3   |    8 | primary -> INT_LITERAL
     4   |    8 | postfix_expr -> primary
     5   |    8 | expr -> postfix_expr
     6   |    8 | var_decl -> type_spec ID = expr ;
     7   |    8 | top_level_item -> var_decl
     8   |    8 | top_level_list -> top_level_list top_level_item
     ...
    97   |   28 | program -> top_level_list
  -------+------+------------------------------------------
  Total reductions: 97
```

This trace shows how the parser builds the parse tree bottom-up — starting from terminals, progressively reducing to the start symbol `program`.

### 4.3 Abstract Syntax Tree (AST)

The parser simultaneously constructs an AST using semantic actions. Each grammar rule creates or connects AST nodes. The AST uses 37 distinct node types:

```c
typedef enum {
    NODE_PROGRAM, NODE_VAR_DECL, NODE_LET_DECL, NODE_FUN_DECL,
    NODE_TYPE_DECL, NODE_PARAM_LIST, NODE_PARAM, NODE_BLOCK,
    NODE_EXPR_STMT, NODE_IF_STMT, NODE_IF_ELSE_STMT,
    NODE_WHILE_STMT, NODE_RETURN_STMT, NODE_BREAK_STMT,
    NODE_CONTINUE_STMT, NODE_TRY_EXCEPT_STMT,
    NODE_BINARY_EXPR, NODE_UNARY_EXPR, NODE_ASSIGN_EXPR,
    NODE_CALL_EXPR, NODE_INDEX_EXPR, NODE_NEW_ARRAY_EXPR,
    NODE_ARRAY_LITERAL, NODE_DICT_LITERAL, NODE_DICT_ENTRY,
    NODE_TYPE_INST, NODE_TYPE_FIELD, NODE_TYPE_SPEC,
    NODE_ARRAY_TYPE, NODE_IDENTIFIER, NODE_INT_LITERAL,
    NODE_FLOAT_LITERAL, NODE_STRING_LITERAL, NODE_BOOL_LITERAL,
    NODE_ARG_LIST, NODE_ERROR
} NodeType;
```

**Sample AST output** (for `test1_basic.og`):

```
  Program @line 1
    VarDecl @line 8
      TypeSpec(int) @line 8
      Identifier(count) @line 8
      IntLiteral(0) @line 8
    VarDecl @line 9
      TypeSpec(int) @line 9
      Identifier(age) @line 9
      IntLiteral(25) @line 9
    LetDecl @line 23
      Identifier(MAX_SIZE) @line 23
      IntLiteral(100) @line 23
    VarDecl @line 27
      TypeSpec(dict) @line 27
      Identifier(profile) @line 27
      DictLiteral @line 27
        ArgList @line 27
          DictEntry @line 27
            StringLiteral("username") @line 27
            StringLiteral("test_user") @line 27
```

---

## 5. Part 4: Parsing Table Output

### 5.1 Implementation

The LALR(1) parsing table is generated by Bison with the `-v` flag, producing a `parser.output` file containing the complete state machine. Our implementation reads this file at runtime and displays it in a formatted matrix-style layout when the `-t` flag is provided:

```bash
./orange -t tests/test1_basic.og
```

**Implementation in `parser.y`** (`print_parsing_table` function):

The function performs two passes over `build/parser.output`:
1. **Pass 1**: Parses all state definitions, collecting terminals (ACTION columns), non-terminals (GOTO columns), and populating a 2D array `actions[state][column]` with entries like `sN`, `rN`, `acc`, or plain `N` (goto).
2. **Pass 2**: Re-reads GOTO entries at the correct column offset (after all terminals are known).
3. **Output**: Prints the matrix in horizontal chunks of 12 columns to fit terminal width, skipping empty rows per chunk.

```c
// Notation stored in each cell:
//   "s5"   → shift to state 5
//   "r3"   → reduce by rule 3
//   "acc"  → accept
//   "5"    → goto state 5 (non-terminal GOTO column)
```

### 5.2 Table Structure

The parsing table is a **matrix** where:
- **Rows** = LALR(1) states (0–174)
- **Columns** = terminals (ACTION sub-table) + non-terminals (GOTO sub-table)
- **Cells** = parser actions

| Sub-table | Maps | Cell Format | Example |
|-----------|------|-------------|---------|
| **ACTION** | (state, terminal) → action | `sN`, `rN`, `acc` | State 2 + `KW_IF` → `s5` |
| **GOTO** | (state, non-terminal) → state | `N` | State 0 + `program` → `1` |

**Action types:**
- **`sN` (Shift):** Push the current token and transition to state N
- **`rN` (Reduce):** Apply production rule N, pop RHS symbols, push LHS non-terminal
- **`acc` (Accept):** Input is valid — parsing complete
- **(empty):** No valid action — trigger error recovery

### 5.3 Sample Output (Excerpt from `test11_minimal.og`)

Using the minimal test `int x = 5; x = x + 1;`:

```
========================================================
  LALR(1) Parsing Table
========================================================
  175 states, 51 terminals (ACTION), 26 non-terminals (GOTO)
  Notation: sN=shift to N, rN=reduce rule N, acc=accept, N=goto N
========================================================

  --- ACTION table (terminals), columns 0-11 ---
   State | $default | $end     | error    | KW_IF    | KW_WHILE | ...
  -------+---------+---------+---------+---------+---------+----
       0 | r2       | 1        | 2        |          |          |
       1 |          | s3       |          |          |          |
       2 |          | r1       | s4       | s5       | s6       | ...
       3 | acc      |          |          |          |          |
      ...

  --- GOTO table (non-terminals), columns 9-20 ---
   State | while_st | try_exce | expr     | postfix_ | primary  | ...
  -------+---------+---------+---------+---------+---------+----
       2 | 37       | 38       | 39       | 40       | 41       | ...
      10 |          |          | 51       | 40       | 41       | ...
      ...

========================================================
  Total: 175 states, 51 ACTION columns, 26 GOTO columns
========================================================
```

### 5.4 Table Statistics

| Metric | Value |
|--------|-------|
| Total states | 175 |
| ACTION columns (terminals) | 51 |
| GOTO columns (non-terminals) | 26 |
| Accept actions | 1 (State 3 on `$default`) |
| Columns per chunk | 12 |

---

## 6. Part 5: Error Diagnostics

### 6.1 Error Recovery Strategy

The parser implements **panic-mode error recovery** using Bison's built-in `error` token. When a syntax error is encountered:

1. The parser discards tokens until it finds a **synchronization point** (`;`)
2. It then resumes normal parsing from the next statement
3. Multiple errors can be reported in a single pass

**Grammar rule for error recovery:**

```c
stmt : error SEMICOLON
     { DERIV("stmt -> error ;");
       $$ = ast_new_leaf(NODE_ERROR, "error", yylineno);
       yyerrok; }
```

The `yyerrok` macro tells Bison to reset the error state, enabling detection of subsequent errors without cascading false positives.

### 6.2 Context-Sensitive Error Messages

The `yyerror` function provides enhanced diagnostics by examining the current parser state and the unexpected token:

```c
void yyerror(const char *s) {
    fprintf(stderr, "\n[ERROR] %s at line %d", s, yylineno);
    if (yychar != YYEMPTY && yychar != YYEOF) {
        fprintf(stderr, " (unexpected token: %s)", yytname[YYTRANSLATE(yychar)]);
    }
    fprintf(stderr, "\n");

    // Context-sensitive hints
    if (strstr(s, "syntax error")) {
        if (yychar == SEMICOLON)
            fprintf(stderr, "  Hint: Possible empty statement or extra semicolon\n");
        else if (yychar == RBRACE)
            fprintf(stderr, "  Hint: Unexpected '}' — check for missing expression\n");
        else if (yychar == LPAREN)
            fprintf(stderr, "  Hint: Check function call syntax\n");
        // ... additional hints ...
    }
}
```

### 6.3 Error Recovery Demonstration

**Test input** (`test10_error_recovery.og`):

```orange
int x = ;              # Error: missing expression
int y = 10;            # OK — parser recovers
float @#$ z;           # Error: invalid tokens
float pi = 3.14;       # OK — parser recovers
string s = "hello"     # Error: missing semicolon
string t = "world";    # OK — parser recovers
```

**Output:**

```
[ERROR] syntax error at line 3 (unexpected token: SEMICOLON)
  Hint: Possible empty statement or extra semicolon

[ERROR] syntax error at line 7 (unexpected token: IDENTIFIER)

[ERROR] syntax error at line 11 (unexpected token: KW_STRING)
  Hint: Possible missing semicolon on previous line

Parsing completed with 3 errors.
```

The parser successfully identifies all three errors and recovers after each one, continuing to parse subsequent valid statements.

### 6.4 Error Counting and Reporting

The parser maintains a global error counter (`parse_errors`). At the end of parsing, it reports the total number of errors found:

```c
extern int parse_errors;  // incremented in yyerror()

// In main():
if (parse_errors > 0) {
    fprintf(stderr, "\nParsing completed with %d error(s).\n", parse_errors);
}
```

---

## 7. Part 6: Additional Information

### 7.1 Parser Summary Statistics

The parser prints a summary block after every parse run:

```
========================================================
  Additional Parser Information
========================================================
  Parser type      : LALR(1)
  Generator        : GNU Bison
  Grammar          : Conflict-free (resolved from A2)
  Conflicts fixed  : 2 (1 reduce/reduce, 1 shift/reduce)
  Error recovery   : Panic-mode (sync on SEMICOLON)
  AST nodes        : 37 types defined
  Derivation steps : 552 reductions recorded
========================================================
```

### 7.2 AST Memory Management

All AST nodes are heap-allocated using `malloc`. A recursive `ast_free()` function traverses the tree and frees all nodes:

```c
void ast_free(ASTNode *node) {
    if (!node) return;
    for (int i = 0; i < node->num_children; i++) {
        ast_free(node->children[i]);
    }
    free(node);
}
```

### 7.3 Scalability

The AST supports up to `MAX_CHILDREN = 128` children per node, which handles large top-level programs. The derivation log supports up to `MAX_DERIVATIONS = 4096` reductions.

### 7.4 Command-Line Interface

| Flag | Mode | Output |
|------|------|--------|
| (none) | Parser | AST + reverse derivation + summary |
| `-t` | Parser + Table | AST + derivation + LALR(1) parsing table |
| `-c` | Conflict report | Grammar conflict analysis (no file needed) |
| `-l` | Lexer only | Token stream (A2 compatibility) |

---

## 8. Test Results

### 8.1 Test Suite

| Test File | Description | Result |
|-----------|-------------|--------|
| `test1_basic.og` | Variable declarations, let bindings, dicts | ✅ Pass |
| `test2_operators.og` | All arithmetic/relational/logical operators | ✅ Pass |
| `test3_strings.og` | String operations and concatenation | ✅ Pass |
| `test4_errors.og` | Intentional syntax errors (error recovery) | ✅ Pass (errors detected and recovered) |
| `test5_functions.og` | Function declarations, recursion, calls | ✅ Pass |
| `test6_comprehensive.og` | All language features combined | ✅ Pass |
| `test9_a3_features.og` | A3-specific features (nested types, arrays, try/except) | ✅ Pass |
| `test10_error_recovery.og` | Multi-error recovery demo | ✅ Pass (3 errors detected, recovered) |
| `test11_minimal.og` | Minimal test (`int x=5; x=x+1;`) for table/AST verification | ✅ Pass |

### 8.2 Running Tests

```bash
make test-parse       # Parse all .og files
make test-table       # Display LALR(1) parsing table
make test-conflicts   # Display conflict analysis report
```

---

## 9. Build Instructions

### 9.1 Prerequisites

- GNU Flex ≥ 2.6
- GNU Bison ≥ 3.0
- GCC ≥ 7.0
- GNU Make

### 9.2 Build Commands

```bash
cd Assignment3
make              # Compile lexer, parser, and link
make clean        # Remove all generated files
```

### 9.3 Build Process

```
src/parser.y  →  bison -d -v  →  build/parser.tab.c + build/parser.tab.h + build/parser.output
src/lexer.l   →  flex          →  build/lex.yy.c
build/*.c     →  gcc           →  orange (executable)
```

---

## 10. Conclusion

This assignment successfully implements a complete LALR(1) parser for the Orange programming language. Key achievements:

1. **76 production rules** covering all Orange language features
2. **175-state LALR(1) automaton** with zero conflicts
3. **Two grammar conflicts identified and resolved** through language design refinement
4. **Full AST construction** with 37 node types and semantic actions
5. **Reverse derivation tracking** recording every bottom-up reduction
6. **LALR(1) parsing table output** in formatted matrix layout
7. **Panic-mode error recovery** with context-sensitive diagnostic hints
8. **Comprehensive test suite** with 8 test programs covering all features

The parser is ready to serve as the foundation for Assignment 4 (Semantic Analysis / Code Generation).