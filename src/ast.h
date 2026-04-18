/* ============================================================================
 * ast.h - Orange Language Abstract Syntax Tree Definitions
 *
 * Assignment  : A3 (Syntax Analyzer)
 * Language    : Orange (.og)
 *
 * Defines AST node types and structures for the Orange parser.
 * The AST is built during parsing via semantic actions in parser.y.
 * ============================================================================ */

#ifndef AST_H
#define AST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Maximum children per AST node */
#define MAX_CHILDREN 128

/* ---- AST Node Types ---- */
typedef enum {
    /* Program structure */
    NODE_PROGRAM,
    NODE_BLOCK,

    /* Declarations */
    NODE_VAR_DECL,
    NODE_FUN_DECL,
    NODE_TYPE_DECL,
    NODE_PARAM,
    NODE_PARAM_LIST,
    NODE_TYPE_FIELD,

    /* Type specifiers */
    NODE_TYPE_SPEC,
    NODE_ARRAY_TYPE,

    /* Statements */
    NODE_EXPR_STMT,
    NODE_IF_STMT,
    NODE_IF_ELSE_STMT,
    NODE_WHILE_STMT,
    NODE_FOR_STMT,
    NODE_RETURN_STMT,
    NODE_BREAK_STMT,
    NODE_CONTINUE_STMT,
    NODE_TRY_EXCEPT_STMT,

    /* Expressions */
    NODE_ASSIGN_EXPR,
    NODE_BINARY_EXPR,
    NODE_UNARY_EXPR,
    NODE_CALL_EXPR,
    NODE_INDEX_EXPR,
    NODE_DICT_ACCESS_EXPR,
    NODE_NEW_ARRAY_EXPR,
    NODE_ARRAY_LITERAL,
    NODE_DICT_LITERAL,
    NODE_DICT_ENTRY,

    /* Literals and identifiers */
    NODE_INT_LITERAL,
    NODE_FLOAT_LITERAL,
    NODE_STRING_LITERAL,
    NODE_BOOL_LITERAL,
    NODE_IDENTIFIER,

    /* Misc */
    NODE_ARG_LIST,
    NODE_LET_DECL,
    NODE_TYPE_INST,
    NODE_EMPTY,
    NODE_ERROR
} NodeType;

/* ---- AST Node Structure ---- */
typedef struct ASTNode {
    NodeType type;
    int      lineno;              /* Source line number              */

    /* Value storage (tagged by type) */
    union {
        int    ival;              /* For INT_LITERAL, BOOL_LITERAL  */
        double fval;              /* For FLOAT_LITERAL              */
        char   *sval;            /* For STRING_LITERAL, IDENTIFIER, TYPE_SPEC, operator name */
    } val;

    /* Child nodes */
    int            num_children;
    struct ASTNode *children[MAX_CHILDREN];
} ASTNode;

/* ---- Constructor Functions ---- */

static ASTNode* ast_new_node(NodeType type, int lineno) {
    ASTNode *node = (ASTNode*)calloc(1, sizeof(ASTNode));
    if (!node) { fprintf(stderr, "Out of memory\n"); exit(1); }
    node->type = type;
    node->lineno = lineno;
    node->num_children = 0;
    return node;
}

static void ast_add_child(ASTNode *parent, ASTNode *child) {
    if (!parent || !child) return;
    if (parent->num_children >= MAX_CHILDREN) {
        fprintf(stderr, "Warning: AST node at line %d exceeded max children\n", parent->lineno);
        return;
    }
    parent->children[parent->num_children++] = child;
}

static ASTNode* ast_new_int(int val, int lineno) {
    ASTNode *n = ast_new_node(NODE_INT_LITERAL, lineno);
    n->val.ival = val;
    return n;
}

static ASTNode* ast_new_float(double val, int lineno) {
    ASTNode *n = ast_new_node(NODE_FLOAT_LITERAL, lineno);
    n->val.fval = val;
    return n;
}

static ASTNode* ast_new_str(NodeType type, const char *val, int lineno) {
    ASTNode *n = ast_new_node(type, lineno);
    n->val.sval = val ? strdup(val) : NULL;
    return n;
}

static ASTNode* ast_new_bool(int val, int lineno) {
    ASTNode *n = ast_new_node(NODE_BOOL_LITERAL, lineno);
    n->val.ival = val;
    return n;
}

static ASTNode* ast_new_binop(const char *op, ASTNode *left, ASTNode *right, int lineno) {
    ASTNode *n = ast_new_node(NODE_BINARY_EXPR, lineno);
    n->val.sval = strdup(op);
    ast_add_child(n, left);
    ast_add_child(n, right);
    return n;
}

static ASTNode* ast_new_unop(const char *op, ASTNode *operand, int lineno) {
    ASTNode *n = ast_new_node(NODE_UNARY_EXPR, lineno);
    n->val.sval = strdup(op);
    ast_add_child(n, operand);
    return n;
}

/* ---- Node type name for printing ---- */
static const char* ast_node_type_name(NodeType type) {
    switch (type) {
        case NODE_PROGRAM:          return "Program";
        case NODE_BLOCK:            return "Block";
        case NODE_VAR_DECL:         return "VarDecl";
        case NODE_FUN_DECL:         return "FunDecl";
        case NODE_TYPE_DECL:        return "TypeDecl";
        case NODE_PARAM:            return "Param";
        case NODE_PARAM_LIST:       return "ParamList";
        case NODE_TYPE_FIELD:       return "TypeField";
        case NODE_TYPE_SPEC:        return "TypeSpec";
        case NODE_ARRAY_TYPE:       return "ArrayType";
        case NODE_EXPR_STMT:        return "ExprStmt";
        case NODE_IF_STMT:          return "IfStmt";
        case NODE_IF_ELSE_STMT:     return "IfElseStmt";
        case NODE_WHILE_STMT:       return "WhileStmt";
        case NODE_FOR_STMT:         return "ForStmt";
        case NODE_RETURN_STMT:      return "ReturnStmt";
        case NODE_BREAK_STMT:       return "BreakStmt";
        case NODE_CONTINUE_STMT:    return "ContinueStmt";
        case NODE_TRY_EXCEPT_STMT:  return "TryExceptStmt";
        case NODE_ASSIGN_EXPR:      return "AssignExpr";
        case NODE_BINARY_EXPR:      return "BinaryExpr";
        case NODE_UNARY_EXPR:       return "UnaryExpr";
        case NODE_CALL_EXPR:        return "CallExpr";
        case NODE_INDEX_EXPR:       return "IndexExpr";
        case NODE_DICT_ACCESS_EXPR: return "DictAccessExpr";
        case NODE_NEW_ARRAY_EXPR:   return "NewArrayExpr";
        case NODE_ARRAY_LITERAL:    return "ArrayLiteral";
        case NODE_DICT_LITERAL:     return "DictLiteral";
        case NODE_DICT_ENTRY:       return "DictEntry";
        case NODE_INT_LITERAL:      return "IntLiteral";
        case NODE_FLOAT_LITERAL:    return "FloatLiteral";
        case NODE_STRING_LITERAL:   return "StringLiteral";
        case NODE_BOOL_LITERAL:     return "BoolLiteral";
        case NODE_IDENTIFIER:       return "Identifier";
        case NODE_ARG_LIST:         return "ArgList";
        case NODE_LET_DECL:         return "LetDecl";
        case NODE_TYPE_INST:        return "TypeInst";
        case NODE_EMPTY:            return "Empty";
        case NODE_ERROR:            return "Error";
        default:                    return "Unknown";
    }
}

/* ---- Print AST tree ---- */
static void ast_print(ASTNode *node, int depth) {
    if (!node) return;

    /* Indentation */
    for (int i = 0; i < depth; i++) printf("  ");

    /* Node type and value */
    printf("%s", ast_node_type_name(node->type));

    switch (node->type) {
        case NODE_INT_LITERAL:
            printf("(%d)", node->val.ival);
            break;
        case NODE_FLOAT_LITERAL:
            printf("(%g)", node->val.fval);
            break;
        case NODE_STRING_LITERAL:
            printf("(\"%s\")", node->val.sval ? node->val.sval : "");
            break;
        case NODE_BOOL_LITERAL:
            printf("(%s)", node->val.ival ? "true" : "false");
            break;
        case NODE_IDENTIFIER:
        case NODE_TYPE_SPEC:
            printf("(%s)", node->val.sval ? node->val.sval : "");
            break;
        case NODE_BINARY_EXPR:
        case NODE_UNARY_EXPR:
        case NODE_ASSIGN_EXPR:
            printf("[%s]", node->val.sval ? node->val.sval : "");
            break;
        default:
            break;
    }

    printf(" @line %d\n", node->lineno);

    /* Print children */
    for (int i = 0; i < node->num_children; i++) {
        ast_print(node->children[i], depth + 1);
    }
}

/* ---- Free AST tree ---- */
static void ast_free(ASTNode *node) {
    if (!node) return;
    for (int i = 0; i < node->num_children; i++) {
        ast_free(node->children[i]);
    }
    /* Free string values */
    if (node->type == NODE_STRING_LITERAL || node->type == NODE_IDENTIFIER ||
        node->type == NODE_TYPE_SPEC || node->type == NODE_BINARY_EXPR ||
        node->type == NODE_UNARY_EXPR || node->type == NODE_ASSIGN_EXPR) {
        free(node->val.sval);
    }
    free(node);
}

/* ============================================================================
 * DERIVATION TRACKING
 *
 * Stores each grammar reduction for reverse derivation tree display (Part 3).
 * ============================================================================ */

#define MAX_DERIVATIONS 4096

typedef struct {
    char *production;    /* String representation of the production */
    int   lineno;        /* Line number where reduction occurred    */
} Derivation;

static Derivation derivations[MAX_DERIVATIONS];
static int derivation_count = 0;

static void record_derivation(const char *prod, int lineno) {
    if (derivation_count >= MAX_DERIVATIONS) return;
    derivations[derivation_count].production = strdup(prod);
    derivations[derivation_count].lineno = lineno;
    derivation_count++;
}

static void print_reverse_derivation(void) {
    printf("\n========================================================\n");
    printf("  Reverse Derivation Tree (Bottom-Up Reductions)\n");
    printf("========================================================\n");
    printf("  %-6s | %-4s | %s\n", "Step", "Line", "Production");
    printf("  -------+------+------------------------------------------\n");
    for (int i = 0; i < derivation_count; i++) {
        printf("  %4d   | %4d | %s\n", i + 1,
               derivations[i].lineno,
               derivations[i].production);
    }
    printf("  -------+------+------------------------------------------\n");
    printf("  Total reductions: %d\n", derivation_count);
    printf("========================================================\n");
}

static void free_derivations(void) {
    for (int i = 0; i < derivation_count; i++) {
        free(derivations[i].production);
    }
    derivation_count = 0;
}

#endif /* AST_H */
