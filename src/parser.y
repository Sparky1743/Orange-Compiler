/* ============================================================================
 * parser.y - Orange Language Parser + IR Generator (Assignment 4)
 *
 * CONFLICT RESOLUTION (from A2 skeleton):
 * ----------------------------------------
 * CONFLICT 1 [Reduce/Reduce on LBRACKET]:
 *   State: After IDENTIFIER with LBRACKET lookahead
 *   type_spec -> IDENTIFIER .   vs   primary -> IDENTIFIER .
 *   FIX: Removed IDENTIFIER from type_spec. User-defined type decls
 *   use explicit rules: IDENTIFIER IDENTIFIER [= expr] SEMICOLON.
 *   After COLON (params, returns), full_type allows IDENTIFIER safely.
 *
 * CONFLICT 2 [Shift/Reduce on LBRACE - dict access vs block]:
 *   postfix_expr -> postfix_expr . LBRACE expr RBRACE
 *   vs block/stmt rules expecting LBRACE
 *   FIX: Removed dict LBRACE access. Use subscript: dict["key"].
 *
 * Build: bison -d -v -o build/parser.tab.c src/parser.y
 * ============================================================================ */

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "ir.h"

extern int  yylex(void);
extern int  yylineno;
extern char *yytext;
extern FILE *yyin;
extern int  get_token_count(void);
extern int  get_error_count(void);
extern void reset_lexer_stats(void);

void yyerror(const char *s);

int lexer_only_mode = 0;
ASTNode *ast_root = NULL;
static int parse_error_count = 0;

#define MAX_PARSE_ERRORS 64
static struct { int lineno; char message[256]; char ctx[128]; } parse_errors[MAX_PARSE_ERRORS];

static void record_parse_error(int line, const char *msg, const char *context) {
    if (parse_error_count >= MAX_PARSE_ERRORS) return;
    parse_errors[parse_error_count].lineno = line;
    strncpy(parse_errors[parse_error_count].message, msg, 255);
    strncpy(parse_errors[parse_error_count].ctx, context ? context : "", 127);
    parse_error_count++;
}

#define DERIV(prod) record_derivation(prod, yylineno)
%}

%define parse.error verbose

%union {
    int      ival;
    double   fval;
    char     *sval;
    ASTNode  *node;
}

%token KW_IF KW_ELSE KW_WHILE KW_FOR KW_BREAK KW_CONTINUE
%token KW_FUN KW_RETURN KW_LET KW_TYPE
%token KW_TRUE KW_FALSE KW_NEW
%token KW_AND KW_OR
%token KW_TRY KW_EXCEPT
%token KW_INT KW_FLOAT KW_BOOL KW_STRING KW_DICT
%token <ival> INT_LITERAL
%token <fval> FLOAT_LITERAL
%token <sval> STRING_LITERAL
%token <sval> IDENTIFIER
%token OP_PLUS OP_MINUS OP_MUL OP_DIV OP_MOD OP_POW
%token OP_LT OP_GT OP_LE OP_GE OP_EQ OP_NE
%token OP_ASSIGN OP_CONCAT
%token LPAREN RPAREN LBRACE RBRACE LBRACKET RBRACKET
%token SEMICOLON COMMA COLON

%type <node> program top_level_list top_level_item
%type <node> var_decl fun_decl type_decl
%type <node> type_spec full_type
%type <node> param_list param
%type <node> type_field_list type_field
%type <node> block block_item_list block_item
%type <node> stmt if_stmt while_stmt for_stmt try_except_stmt
%type <node> opt_expr
%type <node> expr postfix_expr primary
%type <node> arg_list dict_literal dict_entry_list dict_entry

%right OP_ASSIGN
%left  KW_OR
%left  KW_AND
%left  OP_EQ OP_NE
%left  OP_LT OP_GT OP_LE OP_GE
%left  OP_PLUS OP_MINUS OP_CONCAT
%left  OP_MUL OP_DIV OP_MOD
%right OP_POW
%right UMINUS

%%

/* ================================================================
 * GRAMMAR RULES WITH AST CONSTRUCTION AND DERIVATION TRACKING
 * ================================================================ */

program
    : top_level_list
        { DERIV("program -> top_level_list"); ast_root = $1; $$ = $1; }
    ;

top_level_list
    : /* empty */
        { DERIV("top_level_list -> epsilon");
          $$ = ast_new_node(NODE_PROGRAM, yylineno); }
    | top_level_list top_level_item
        { DERIV("top_level_list -> top_level_list top_level_item");
          ast_add_child($1, $2); $$ = $1; }
    ;

top_level_item
    : var_decl      { DERIV("top_level_item -> var_decl"); $$ = $1; }
    | fun_decl      { DERIV("top_level_item -> fun_decl"); $$ = $1; }
    | type_decl     { DERIV("top_level_item -> type_decl"); $$ = $1; }
    | stmt          { DERIV("top_level_item -> stmt"); $$ = $1; }
    ;

/* ---- Variable Declarations ----
 * RESOLUTION: IDENTIFIER used-as-type handled via explicit rules
 * (IDENTIFIER IDENTIFIER ...) instead of through type_spec.
 */
var_decl
    : type_spec IDENTIFIER SEMICOLON
        { DERIV("var_decl -> type_spec ID ;");
          $$ = ast_new_node(NODE_VAR_DECL, yylineno);
          ast_add_child($$, $1);
          ast_add_child($$, ast_new_str(NODE_IDENTIFIER, $2, yylineno)); }
    | type_spec IDENTIFIER OP_ASSIGN expr SEMICOLON
        { DERIV("var_decl -> type_spec ID = expr ;");
          $$ = ast_new_node(NODE_VAR_DECL, yylineno);
          ast_add_child($$, $1);
          ast_add_child($$, ast_new_str(NODE_IDENTIFIER, $2, yylineno));
          ast_add_child($$, $4); }
    | IDENTIFIER IDENTIFIER SEMICOLON
        { DERIV("var_decl -> ID(type) ID ;");
          $$ = ast_new_node(NODE_VAR_DECL, yylineno);
          ast_add_child($$, ast_new_str(NODE_TYPE_SPEC, $1, yylineno));
          ast_add_child($$, ast_new_str(NODE_IDENTIFIER, $2, yylineno)); }
    | IDENTIFIER IDENTIFIER OP_ASSIGN expr SEMICOLON
        { DERIV("var_decl -> ID(type) ID = expr ;");
          $$ = ast_new_node(NODE_VAR_DECL, yylineno);
          ast_add_child($$, ast_new_str(NODE_TYPE_SPEC, $1, yylineno));
          ast_add_child($$, ast_new_str(NODE_IDENTIFIER, $2, yylineno));
          ast_add_child($$, $4); }
    | KW_LET IDENTIFIER OP_ASSIGN expr SEMICOLON
        { DERIV("var_decl -> let ID = expr ;");
          $$ = ast_new_node(NODE_LET_DECL, yylineno);
          ast_add_child($$, ast_new_str(NODE_IDENTIFIER, $2, yylineno));
          ast_add_child($$, $4); }
    ;

/* ---- Type Specifiers ----
 * Only keyword-based types. IDENTIFIER removed to fix reduce/reduce.
 */
type_spec
    : KW_INT
        { DERIV("type_spec -> int"); $$ = ast_new_str(NODE_TYPE_SPEC, "int", yylineno); }
    | KW_FLOAT
        { DERIV("type_spec -> float"); $$ = ast_new_str(NODE_TYPE_SPEC, "float", yylineno); }
    | KW_BOOL
        { DERIV("type_spec -> bool"); $$ = ast_new_str(NODE_TYPE_SPEC, "bool", yylineno); }
    | KW_STRING
        { DERIV("type_spec -> string"); $$ = ast_new_str(NODE_TYPE_SPEC, "string", yylineno); }
    | KW_DICT
        { DERIV("type_spec -> dict"); $$ = ast_new_str(NODE_TYPE_SPEC, "dict", yylineno); }
    | type_spec LBRACKET RBRACKET
        { DERIV("type_spec -> type_spec []");
          $$ = ast_new_node(NODE_ARRAY_TYPE, yylineno);
          ast_add_child($$, $1); }
    ;

/* full_type: used after COLON where context is unambiguous */
full_type
    : type_spec
        { DERIV("full_type -> type_spec"); $$ = $1; }
    | IDENTIFIER
        { DERIV("full_type -> IDENTIFIER");
          $$ = ast_new_str(NODE_TYPE_SPEC, $1, yylineno); }
    | IDENTIFIER LBRACKET RBRACKET
        { DERIV("full_type -> IDENTIFIER []");
          $$ = ast_new_node(NODE_ARRAY_TYPE, yylineno);
          ast_add_child($$, ast_new_str(NODE_TYPE_SPEC, $1, yylineno)); }
    ;

/* ---- Function Declarations ---- */
fun_decl
    : KW_FUN IDENTIFIER LPAREN param_list RPAREN COLON full_type block
        { DERIV("fun_decl -> fun ID ( params ) : type block");
          $$ = ast_new_node(NODE_FUN_DECL, yylineno);
          ast_add_child($$, ast_new_str(NODE_IDENTIFIER, $2, yylineno));
          ast_add_child($$, $4);
          ast_add_child($$, $7);
          ast_add_child($$, $8); }
    ;

param_list
    : /* empty */
        { DERIV("param_list -> epsilon");
          $$ = ast_new_node(NODE_PARAM_LIST, yylineno); }
    | param
        { DERIV("param_list -> param");
          $$ = ast_new_node(NODE_PARAM_LIST, yylineno);
          ast_add_child($$, $1); }
    | param_list COMMA param
        { DERIV("param_list -> param_list , param");
          ast_add_child($1, $3); $$ = $1; }
    ;

param
    : IDENTIFIER COLON full_type
        { DERIV("param -> ID : full_type");
          $$ = ast_new_node(NODE_PARAM, yylineno);
          ast_add_child($$, ast_new_str(NODE_IDENTIFIER, $1, yylineno));
          ast_add_child($$, $3); }
    ;

/* ---- User-Defined Type Declarations ---- */
type_decl
    : KW_TYPE IDENTIFIER LBRACE type_field_list RBRACE SEMICOLON
        { DERIV("type_decl -> type ID { fields } ;");
          $$ = ast_new_node(NODE_TYPE_DECL, yylineno);
          ast_add_child($$, ast_new_str(NODE_IDENTIFIER, $2, yylineno));
          ast_add_child($$, $4); }
    ;

type_field_list
    : type_field
        { DERIV("type_field_list -> type_field");
          $$ = ast_new_node(NODE_ARG_LIST, yylineno);
          ast_add_child($$, $1); }
    | type_field_list COMMA type_field
        { DERIV("type_field_list -> type_field_list , type_field");
          ast_add_child($1, $3); $$ = $1; }
    ;

type_field
    : STRING_LITERAL COLON full_type
        { DERIV("type_field -> STRING : full_type");
          $$ = ast_new_node(NODE_TYPE_FIELD, yylineno);
          ast_add_child($$, ast_new_str(NODE_STRING_LITERAL, $1, yylineno));
          ast_add_child($$, $3); }
    ;

/* ---- Blocks ---- */
block
    : LBRACE block_item_list RBRACE
        { DERIV("block -> { block_item_list }");
          $$ = $2; }
    ;

block_item_list
    : /* empty */
        { DERIV("block_item_list -> epsilon");
          $$ = ast_new_node(NODE_BLOCK, yylineno); }
    | block_item_list block_item
        { DERIV("block_item_list -> block_item_list block_item");
          ast_add_child($1, $2); $$ = $1; }
    ;

block_item
    : var_decl      { DERIV("block_item -> var_decl"); $$ = $1; }
    | stmt          { DERIV("block_item -> stmt"); $$ = $1; }
    ;

/* ---- Statements ---- */
stmt
    : expr SEMICOLON
        { DERIV("stmt -> expr ;");
          $$ = ast_new_node(NODE_EXPR_STMT, yylineno);
          ast_add_child($$, $1); }
    | if_stmt       { DERIV("stmt -> if_stmt"); $$ = $1; }
    | while_stmt    { DERIV("stmt -> while_stmt"); $$ = $1; }
    | for_stmt      { DERIV("stmt -> for_stmt"); $$ = $1; }
    | KW_RETURN expr SEMICOLON
        { DERIV("stmt -> return expr ;");
          $$ = ast_new_node(NODE_RETURN_STMT, yylineno);
          ast_add_child($$, $2); }
    | KW_RETURN SEMICOLON
        { DERIV("stmt -> return ;");
          $$ = ast_new_node(NODE_RETURN_STMT, yylineno); }
    | KW_BREAK SEMICOLON
        { DERIV("stmt -> break ;");
          $$ = ast_new_node(NODE_BREAK_STMT, yylineno); }
    | KW_CONTINUE SEMICOLON
        { DERIV("stmt -> continue ;");
          $$ = ast_new_node(NODE_CONTINUE_STMT, yylineno); }
    | try_except_stmt
        { DERIV("stmt -> try_except_stmt"); $$ = $1; }
    | error SEMICOLON
        { DERIV("stmt -> error ;  [error recovery]");
          $$ = ast_new_node(NODE_ERROR, yylineno);
          yyerrok; }
    ;

/* ---- Conditional (if / if-else) ---- */
if_stmt
    : KW_IF LPAREN expr RPAREN block
        { DERIV("if_stmt -> if ( expr ) block");
          $$ = ast_new_node(NODE_IF_STMT, yylineno);
          ast_add_child($$, $3);
          ast_add_child($$, $5); }
    | KW_IF LPAREN expr RPAREN block KW_ELSE block
        { DERIV("if_stmt -> if ( expr ) block else block");
          $$ = ast_new_node(NODE_IF_ELSE_STMT, yylineno);
          ast_add_child($$, $3);
          ast_add_child($$, $5);
          ast_add_child($$, $7); }
    ;

/* ---- Iteration (while) ---- */
while_stmt
    : KW_WHILE LPAREN expr RPAREN block
        { DERIV("while_stmt -> while ( expr ) block");
          $$ = ast_new_node(NODE_WHILE_STMT, yylineno);
          ast_add_child($$, $3);
          ast_add_child($$, $5); }
    ;

/* ---- Iteration (for) ---- */
for_stmt
    : KW_FOR LPAREN opt_expr SEMICOLON opt_expr SEMICOLON opt_expr RPAREN block
        { DERIV("for_stmt -> for ( opt_expr ; opt_expr ; opt_expr ) block");
          $$ = ast_new_node(NODE_FOR_STMT, yylineno);
          ast_add_child($$, $3);
          ast_add_child($$, $5);
          ast_add_child($$, $7);
          ast_add_child($$, $9); }
    ;

opt_expr
    : /* empty */
        { DERIV("opt_expr -> epsilon");
          $$ = ast_new_node(NODE_EMPTY, yylineno); }
    | expr
        { DERIV("opt_expr -> expr"); $$ = $1; }
    ;

/* ---- Exception Handling ---- */
try_except_stmt
    : KW_TRY block KW_EXCEPT block
        { DERIV("try_except -> try block except block");
          $$ = ast_new_node(NODE_TRY_EXCEPT_STMT, yylineno);
          ast_add_child($$, $2);
          ast_add_child($$, $4); }
    ;

/* ---- Expressions ---- */
expr
    : postfix_expr
        { DERIV("expr -> postfix_expr"); $$ = $1; }
    | expr OP_PLUS expr
        { DERIV("expr -> expr + expr"); $$ = ast_new_binop("+", $1, $3, yylineno); }
    | expr OP_MINUS expr
        { DERIV("expr -> expr - expr"); $$ = ast_new_binop("-", $1, $3, yylineno); }
    | expr OP_MUL expr
        { DERIV("expr -> expr * expr"); $$ = ast_new_binop("*", $1, $3, yylineno); }
    | expr OP_DIV expr
        { DERIV("expr -> expr / expr"); $$ = ast_new_binop("/", $1, $3, yylineno); }
    | expr OP_MOD expr
        { DERIV("expr -> expr % expr"); $$ = ast_new_binop("%", $1, $3, yylineno); }
    | expr OP_POW expr
        { DERIV("expr -> expr ** expr"); $$ = ast_new_binop("**", $1, $3, yylineno); }
    | expr OP_CONCAT expr
        { DERIV("expr -> expr ++ expr"); $$ = ast_new_binop("++", $1, $3, yylineno); }
    | expr OP_LT expr
        { DERIV("expr -> expr < expr"); $$ = ast_new_binop("<", $1, $3, yylineno); }
    | expr OP_GT expr
        { DERIV("expr -> expr > expr"); $$ = ast_new_binop(">", $1, $3, yylineno); }
    | expr OP_LE expr
        { DERIV("expr -> expr <= expr"); $$ = ast_new_binop("<=", $1, $3, yylineno); }
    | expr OP_GE expr
        { DERIV("expr -> expr >= expr"); $$ = ast_new_binop(">=", $1, $3, yylineno); }
    | expr OP_EQ expr
        { DERIV("expr -> expr == expr"); $$ = ast_new_binop("==", $1, $3, yylineno); }
    | expr OP_NE expr
        { DERIV("expr -> expr != expr"); $$ = ast_new_binop("!=", $1, $3, yylineno); }
    | expr KW_AND expr
        { DERIV("expr -> expr and expr"); $$ = ast_new_binop("and", $1, $3, yylineno); }
    | expr KW_OR expr
        { DERIV("expr -> expr or expr"); $$ = ast_new_binop("or", $1, $3, yylineno); }
    | expr OP_ASSIGN expr
        { DERIV("expr -> expr = expr");
          $$ = ast_new_node(NODE_ASSIGN_EXPR, yylineno);
          $$->val.sval = strdup("=");
          ast_add_child($$, $1);
          ast_add_child($$, $3); }
    | OP_MINUS expr %prec UMINUS
        { DERIV("expr -> - expr"); $$ = ast_new_unop("-", $2, yylineno); }
    ;

/* ---- Postfix Expressions ---- */
postfix_expr
    : primary
        { DERIV("postfix_expr -> primary"); $$ = $1; }
    | postfix_expr LPAREN arg_list RPAREN
        { DERIV("postfix_expr -> postfix_expr ( arg_list )");
          $$ = ast_new_node(NODE_CALL_EXPR, yylineno);
          ast_add_child($$, $1);
          ast_add_child($$, $3); }
    | postfix_expr LBRACKET expr RBRACKET
        { DERIV("postfix_expr -> postfix_expr [ expr ]");
          $$ = ast_new_node(NODE_INDEX_EXPR, yylineno);
          ast_add_child($$, $1);
          ast_add_child($$, $3); }
    ;
    /* NOTE: Dict access via LBRACE removed (Conflict 2 resolution).
     * Use subscript syntax: dict["key"] instead of dict{"key"} */

/* ---- Primary Expressions ---- */
primary
    : INT_LITERAL
        { DERIV("primary -> INT_LITERAL"); $$ = ast_new_int($1, yylineno); }
    | FLOAT_LITERAL
        { DERIV("primary -> FLOAT_LITERAL"); $$ = ast_new_float($1, yylineno); }
    | STRING_LITERAL
        { DERIV("primary -> STRING_LITERAL"); $$ = ast_new_str(NODE_STRING_LITERAL, $1, yylineno); }
    | KW_TRUE
        { DERIV("primary -> true"); $$ = ast_new_bool(1, yylineno); }
    | KW_FALSE
        { DERIV("primary -> false"); $$ = ast_new_bool(0, yylineno); }
    | IDENTIFIER
        { DERIV("primary -> IDENTIFIER"); $$ = ast_new_str(NODE_IDENTIFIER, $1, yylineno); }
    | LPAREN expr RPAREN
        { DERIV("primary -> ( expr )"); $$ = $2; }
    | KW_NEW type_spec LBRACKET expr RBRACKET
        { DERIV("primary -> new type_spec [ expr ]");
          $$ = ast_new_node(NODE_NEW_ARRAY_EXPR, yylineno);
          ast_add_child($$, $2);
          ast_add_child($$, $4); }
    | LBRACKET arg_list RBRACKET
        { DERIV("primary -> [ arg_list ]");
          $$ = ast_new_node(NODE_ARRAY_LITERAL, yylineno);
          ast_add_child($$, $2); }
    | dict_literal
        { DERIV("primary -> dict_literal"); $$ = $1; }
    | IDENTIFIER LBRACE dict_entry_list RBRACE
        { DERIV("primary -> IDENTIFIER { dict_entry_list }  [type instantiation]");
          $$ = ast_new_node(NODE_TYPE_INST, yylineno);
          ast_add_child($$, ast_new_str(NODE_IDENTIFIER, $1, yylineno));
          ast_add_child($$, $3); }
    ;

/* ---- Dictionary Literal ---- */
dict_literal
    : LBRACE dict_entry_list RBRACE
        { DERIV("dict_literal -> { dict_entry_list }");
          $$ = ast_new_node(NODE_DICT_LITERAL, yylineno);
          ast_add_child($$, $2); }
    ;

dict_entry_list
    : dict_entry
        { DERIV("dict_entry_list -> dict_entry");
          $$ = ast_new_node(NODE_ARG_LIST, yylineno);
          ast_add_child($$, $1); }
    | dict_entry_list COMMA dict_entry
        { DERIV("dict_entry_list -> dict_entry_list , dict_entry");
          ast_add_child($1, $3); $$ = $1; }
    ;

dict_entry
    : STRING_LITERAL COLON expr
        { DERIV("dict_entry -> STRING : expr");
          $$ = ast_new_node(NODE_DICT_ENTRY, yylineno);
          ast_add_child($$, ast_new_str(NODE_STRING_LITERAL, $1, yylineno));
          ast_add_child($$, $3); }
    ;

/* ---- Argument List (function calls and array literals) ---- */
arg_list
    : /* empty */
        { DERIV("arg_list -> epsilon");
          $$ = ast_new_node(NODE_ARG_LIST, yylineno); }
    | expr
        { DERIV("arg_list -> expr");
          $$ = ast_new_node(NODE_ARG_LIST, yylineno);
          ast_add_child($$, $1); }
    | arg_list COMMA expr
        { DERIV("arg_list -> arg_list , expr");
          ast_add_child($1, $3); $$ = $1; }
    ;

%%

/* ==========================================================================
 * C CODE SECTION
 * ========================================================================== */

void yyerror(const char *s) {
    fprintf(stderr, "\n");
    fprintf(stderr, "  ╔══════════════════════════════════════════════════════╗\n");
    fprintf(stderr, "  ║  PARSE ERROR                                        ║\n");
    fprintf(stderr, "  ╠══════════════════════════════════════════════════════╣\n");
    fprintf(stderr, "  ║  Line    : %-40d  ║\n", yylineno);
    fprintf(stderr, "  ║  Near    : %-40s  ║\n", yytext);
    fprintf(stderr, "  ║  Message : %-40.40s  ║\n", s);
    fprintf(stderr, "  ╚══════════════════════════════════════════════════════╝\n");
    fprintf(stderr, "\n");

    /* Provide context-sensitive diagnostic hints */
    if (strstr(s, "expecting")) {
        fprintf(stderr, "  HINT: Check for missing semicolons, brackets, or parentheses\n");
        fprintf(stderr, "        near line %d.\n\n", yylineno);
    }
    if (strcmp(yytext, "{") == 0 || strcmp(yytext, "}") == 0) {
        fprintf(stderr, "  HINT: Mismatched braces detected. Verify that all { } blocks\n");
        fprintf(stderr, "        are properly opened and closed.\n\n");
    }
    if (strcmp(yytext, ";") == 0) {
        fprintf(stderr, "  HINT: Unexpected semicolon. The expression or statement before\n");
        fprintf(stderr, "        this point may be malformed.\n\n");
    }

    record_parse_error(yylineno, s, yytext);
}

/* token_name: human-readable name for a token ID */
const char* token_name(int token) {
    switch (token) {
        case KW_IF: return "if"; case KW_ELSE: return "else";
        case KW_WHILE: return "while"; case KW_FOR: return "for";
        case KW_BREAK: return "break";
        case KW_CONTINUE: return "continue"; case KW_FUN: return "fun";
        case KW_RETURN: return "return"; case KW_LET: return "let";
        case KW_TYPE: return "type"; case KW_TRUE: return "true";
        case KW_FALSE: return "false"; case KW_NEW: return "new";
        case KW_AND: return "and"; case KW_OR: return "or";
        case KW_TRY: return "try"; case KW_EXCEPT: return "except";
        case KW_INT: return "int"; case KW_FLOAT: return "float";
        case KW_BOOL: return "bool"; case KW_STRING: return "string";
        case KW_DICT: return "dict";
        case INT_LITERAL: return "INT_LITERAL";
        case FLOAT_LITERAL: return "FLOAT_LITERAL";
        case STRING_LITERAL: return "STRING_LITERAL";
        case IDENTIFIER: return "IDENTIFIER";
        case OP_PLUS: return "+"; case OP_MINUS: return "-";
        case OP_MUL: return "*"; case OP_DIV: return "/";
        case OP_MOD: return "%"; case OP_POW: return "**";
        case OP_LT: return "<"; case OP_GT: return ">";
        case OP_LE: return "<="; case OP_GE: return ">=";
        case OP_EQ: return "=="; case OP_NE: return "!=";
        case OP_ASSIGN: return "="; case OP_CONCAT: return "++";
        case LPAREN: return "("; case RPAREN: return ")";
        case LBRACE: return "{"; case RBRACE: return "}";
        case LBRACKET: return "["; case RBRACKET: return "]";
        case SEMICOLON: return ";"; case COMMA: return ",";
        case COLON: return ":";
        default: return "UNKNOWN";
    }
}

/* ---- Parsing Table Output (Part 4) ----
 * Reads the bison-generated .output file and builds a proper
 * LALR(1) parsing table in matrix format (like textbook tables).
 *
 * Format:  State | terminal1 | terminal2 | ... | $  | NT1 | NT2 | ...
 *            0   |    s5     |    s7     | ... |    |  1  |  2  | ...
 *
 * Notation:  sN = shift to state N
 *            rN = reduce by rule N
 *            acc = accept
 *            N  = goto state N (for non-terminals)
 */

#define PT_MAX_STATES  256
#define PT_MAX_SYMBOLS 128
#define PT_SYM_LEN     24
#define PT_ACT_LEN     12
#define PT_COLS_PER_CHUNK 12  /* columns per printed chunk */

static void print_parsing_table(const char *output_file) {
    FILE *f = fopen(output_file, "r");
    if (!f) {
        printf("\n  (Parsing table file '%s' not found.\n", output_file);
        printf("   Run: bison -v -o build/parser.tab.c src/parser.y\n");
        printf("   to generate build/parser.output)\n");
        return;
    }

    /* Storage for the table */
    static char terminals[PT_MAX_SYMBOLS][PT_SYM_LEN];
    static char nonterminals[PT_MAX_SYMBOLS][PT_SYM_LEN];
    /* actions[state][col] — col 0..num_term-1 are ACTION, col num_term..num_term+num_nt-1 are GOTO */
    static char actions[PT_MAX_STATES][PT_MAX_SYMBOLS][PT_ACT_LEN];
    int num_term = 0, num_nt = 0, num_states = 0;

    /* Zero out */
    memset(actions, 0, sizeof(actions));

    /* Helper: find or add a terminal, return index; -1 if full */
    #define FIND_OR_ADD_TERM(sym) _find_or_add(terminals, &num_term, PT_MAX_SYMBOLS, sym)
    #define FIND_OR_ADD_NT(sym)   _find_or_add(nonterminals, &num_nt, PT_MAX_SYMBOLS, sym)

    /* Linear search + add */
    auto int _find_or_add(char arr[][PT_SYM_LEN], int *count, int max, const char *sym);
    int _find_or_add(char arr[][PT_SYM_LEN], int *count, int max, const char *sym) {
        for (int i = 0; i < *count; i++) {
            if (strcmp(arr[i], sym) == 0) return i;
        }
        if (*count >= max) return -1;
        strncpy(arr[*count], sym, PT_SYM_LEN - 1);
        arr[*count][PT_SYM_LEN - 1] = '\0';
        return (*count)++;
    }

    /* Pass: parse states from the .output file */
    char line[1024];
    int cur_state = -1;

    while (fgets(line, sizeof(line), f)) {
        /* Detect "State N" header */
        if (strncmp(line, "State ", 6) == 0) {
            cur_state = atoi(line + 6);
            if (cur_state >= PT_MAX_STATES) cur_state = -1;
            if (cur_state >= num_states) num_states = cur_state + 1;
            continue;
        }
        if (cur_state < 0) continue;

        /* Skip blank lines and item lines (contain '•' or rule numbers at start) */
        char *p = line;
        while (*p == ' ') p++;
        if (*p == '\n' || *p == '\0') continue;
        /* Item lines start with a digit (rule number) — skip them */
        if (*p >= '0' && *p <= '9') continue;

        /* Parse action lines:
         *   "    SYMBOL  shift, and go to state N"
         *   "    SYMBOL  reduce using rule N (nonterminal)"
         *   "    $default  reduce using rule N (nonterminal)"
         *   "    $default  accept"
         *   "    NONTERMINAL  go to state N"
         */
        char symbol[PT_SYM_LEN];
        char rest[512];
        /* Read first word and the rest */
        if (sscanf(p, "%23s %[^\n]", symbol, rest) < 2) continue;

        if (strstr(rest, "shift, and go to state")) {
            int target = -1;
            sscanf(strstr(rest, "state") + 6, "%d", &target);
            int col = FIND_OR_ADD_TERM(symbol);
            if (col >= 0 && target >= 0)
                snprintf(actions[cur_state][col], PT_ACT_LEN, "s%d", target);
        }
        else if (strstr(rest, "reduce using rule")) {
            int rule = -1;
            sscanf(strstr(rest, "rule") + 5, "%d", &rule);
            if (strcmp(symbol, "$default") == 0) {
                /* Apply default reduce to all terminal columns that are empty */
                /* We'll mark it specially and expand later */
                /* For now store as "rN" in a special default slot */
                /* Use column index = num_term (temporary) -- we'll expand after parsing */
                /* Actually, let's just store with symbol "$default" as a terminal */
                int col = FIND_OR_ADD_TERM("$default");
                if (col >= 0 && rule >= 0)
                    snprintf(actions[cur_state][col], PT_ACT_LEN, "r%d", rule);
            } else {
                int col = FIND_OR_ADD_TERM(symbol);
                if (col >= 0 && rule >= 0)
                    snprintf(actions[cur_state][col], PT_ACT_LEN, "r%d", rule);
            }
        }
        else if (strstr(rest, "accept")) {
            if (strcmp(symbol, "$default") == 0) {
                int col = FIND_OR_ADD_TERM("$default");
                if (col >= 0) snprintf(actions[cur_state][col], PT_ACT_LEN, "acc");
            } else {
                int col = FIND_OR_ADD_TERM(symbol);
                if (col >= 0) snprintf(actions[cur_state][col], PT_ACT_LEN, "acc");
            }
        }
        else if (strstr(rest, "go to state")) {
            int target = -1;
            sscanf(strstr(rest, "state") + 6, "%d", &target);
            /* This is a GOTO entry (non-terminal) */
            int col = FIND_OR_ADD_NT(symbol);
            if (col >= 0 && target >= 0)
                snprintf(actions[cur_state][num_term + col], PT_ACT_LEN, "%d", target);
            /* Note: num_term may still grow, but GOTO cols are stored at offset num_term
               at time of parsing. We fix this below. */
        }
    }
    fclose(f);

    /* GOTO entries were stored at offset (num_term at time of insertion).
     * Since terminals can be added after non-terminals, we need to fix offsets.
     * Rebuild: move GOTO entries to correct offset = final num_term + nt_index.
     * To handle this, re-parse GOTO entries. Actually, the issue is that
     * num_term may have grown after we stored a GOTO entry. Let's just
     * re-read the file to get GOTOs correctly now that num_term is final. */

    /* Clear GOTO columns and re-parse */
    for (int s = 0; s < num_states; s++)
        for (int c = num_term; c < num_term + num_nt; c++)
            actions[s][c][0] = '\0';

    f = fopen(output_file, "r");
    cur_state = -1;
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "State ", 6) == 0) {
            cur_state = atoi(line + 6);
            if (cur_state >= PT_MAX_STATES) cur_state = -1;
            continue;
        }
        if (cur_state < 0) continue;
        char *p = line;
        while (*p == ' ') p++;
        if (*p == '\n' || *p == '\0' || (*p >= '0' && *p <= '9')) continue;

        char symbol[PT_SYM_LEN];
        char rest[512];
        if (sscanf(p, "%23s %[^\n]", symbol, rest) < 2) continue;

        if (strstr(rest, "go to state") && !strstr(rest, "shift")) {
            int target = -1;
            sscanf(strstr(rest, "state") + 6, "%d", &target);
            /* Find NT index */
            for (int i = 0; i < num_nt; i++) {
                if (strcmp(nonterminals[i], symbol) == 0) {
                    snprintf(actions[cur_state][num_term + i], PT_ACT_LEN, "%d", target);
                    break;
                }
            }
        }
    }
    fclose(f);

    /* ---- Print the table ---- */
    int total_cols = num_term + num_nt;
    /* Column width */
    int cw = 8;  /* cell width */

    printf("\n========================================================\n");
    printf("  LALR(1) Parsing Table\n");
    printf("========================================================\n");
    printf("  %d states, %d terminals (ACTION), %d non-terminals (GOTO)\n",
           num_states, num_term, num_nt);
    printf("  Notation: sN=shift to N, rN=reduce rule N, acc=accept, N=goto N\n");
    printf("========================================================\n");

    /* Print in chunks of PT_COLS_PER_CHUNK columns */
    for (int chunk_start = 0; chunk_start < total_cols; chunk_start += PT_COLS_PER_CHUNK) {
        int chunk_end = chunk_start + PT_COLS_PER_CHUNK;
        if (chunk_end > total_cols) chunk_end = total_cols;

        /* Section header */
        if (chunk_start < num_term && chunk_end <= num_term) {
            printf("\n  --- ACTION table (terminals), columns %d-%d ---\n", chunk_start, chunk_end - 1);
        } else if (chunk_start >= num_term) {
            printf("\n  --- GOTO table (non-terminals), columns %d-%d ---\n",
                   chunk_start - num_term, chunk_end - num_term - 1);
        } else {
            printf("\n  --- ACTION + GOTO table, columns %d-%d ---\n", chunk_start, chunk_end - 1);
        }

        /* Header row */
        printf("  %6s", "State");
        for (int c = chunk_start; c < chunk_end; c++) {
            const char *name;
            if (c < num_term)
                name = terminals[c];
            else
                name = nonterminals[c - num_term];
            /* Abbreviate long names */
            char abbr[9];
            strncpy(abbr, name, 8);
            abbr[8] = '\0';
            printf(" | %-*s", cw, abbr);
        }
        printf("\n");

        /* Separator */
        printf("  ------");
        for (int c = chunk_start; c < chunk_end; c++) {
            printf("-+");
            for (int k = 0; k < cw; k++) printf("-");
        }
        printf("\n");

        /* Data rows — only print states that have at least one non-empty cell in this chunk */
        for (int s = 0; s < num_states; s++) {
            int has_entry = 0;
            for (int c = chunk_start; c < chunk_end; c++) {
                if (actions[s][c][0] != '\0') { has_entry = 1; break; }
            }
            if (!has_entry) continue;

            printf("  %6d", s);
            for (int c = chunk_start; c < chunk_end; c++) {
                if (actions[s][c][0] != '\0')
                    printf(" | %-*s", cw, actions[s][c]);
                else
                    printf(" | %-*s", cw, "");
            }
            printf("\n");
        }
    }

    printf("\n========================================================\n");
    printf("  Total: %d states, %d ACTION columns, %d GOTO columns\n",
           num_states, num_term, num_nt);
    printf("========================================================\n");
}

/* ---- Error Diagnostics Summary (Part 5) ---- */
static void print_error_diagnostics(void) {
    if (parse_error_count == 0) return;

    printf("\n========================================================\n");
    printf("  Error Diagnostics Summary\n");
    printf("========================================================\n");
    printf("  Total parse errors: %d\n\n", parse_error_count);

    for (int i = 0; i < parse_error_count; i++) {
        printf("  Error %d:\n", i + 1);
        printf("    Line    : %d\n", parse_errors[i].lineno);
        printf("    Message : %s\n", parse_errors[i].message);
        printf("    Near    : '%s'\n", parse_errors[i].ctx);

        /* Context-sensitive suggestions */
        if (strstr(parse_errors[i].message, "unexpected SEMICOLON")) {
            printf("    Suggest : Empty expression before ';'. Check for double semicolons.\n");
        } else if (strstr(parse_errors[i].message, "unexpected RBRACE")) {
            printf("    Suggest : Missing statement or expression inside block.\n");
        } else if (strstr(parse_errors[i].message, "unexpected IDENTIFIER")) {
            printf("    Suggest : Missing operator, semicolon, or comma before identifier.\n");
        } else if (strstr(parse_errors[i].message, "unexpected $end")) {
            printf("    Suggest : Unexpected end of file. Check for unclosed blocks or missing '}'\n");
        } else if (strstr(parse_errors[i].message, "unexpected KW_ELSE")) {
            printf("    Suggest : 'else' without matching 'if'. Check block structure.\n");
        } else {
            printf("    Suggest : Review syntax near line %d. Check for missing delimiters.\n",
                   parse_errors[i].lineno);
        }
        printf("\n");
    }
    printf("========================================================\n");
}

/* ---- Conflict Analysis Report (Part 1 & 2) ---- */
static void print_conflict_report(void) {
    printf("\n========================================================\n");
    printf("  LALR(1) Conflict Analysis Report\n");
    printf("========================================================\n\n");

    printf("  CONFLICT 1: Reduce/Reduce on LBRACKET\n");
    printf("  ─────────────────────────────────────────────────────\n");
    printf("  Type     : Reduce/Reduce\n");
    printf("  State    : After IDENTIFIER with LBRACKET lookahead\n");
    printf("  Rules    :\n");
    printf("    (A) type_spec -> IDENTIFIER .    [reduce to type for var decl]\n");
    printf("    (B) primary   -> IDENTIFIER .    [reduce to expr for subscript]\n");
    printf("  Example  :\n");
    printf("    BEFORE: 'Player scores;' — parser cannot tell if Player is\n");
    printf("            a type (Player[] scores;) or expression (Player[0])\n");
    printf("  Fix      : Removed IDENTIFIER from type_spec production.\n");
    printf("             User-defined types use: IDENTIFIER IDENTIFIER SEMICOLON\n");
    printf("    AFTER : 'Player scores;' parsed as var_decl -> ID(type) ID ;\n");
    printf("            'arr[0]' parsed as postfix_expr -> ID [ expr ]\n\n");

    printf("  CONFLICT 2: Shift/Reduce on LBRACE (dict access vs block)\n");
    printf("  ─────────────────────────────────────────────────────\n");
    printf("  Type     : Shift/Reduce\n");
    printf("  State    : After postfix_expr with LBRACE lookahead\n");
    printf("  Rules    :\n");
    printf("    (A) postfix_expr -> postfix_expr . LBRACE expr RBRACE  [shift]\n");
    printf("    (B) stmt/block rules expecting LBRACE to start block   [shift]\n");
    printf("  Example  :\n");
    printf("    BEFORE: 'config{\"mode\"}' conflicts with '{ stmt_list }'\n");
    printf("  Fix      : Removed dict{key} access from postfix_expr.\n");
    printf("             Use subscript syntax: config[\"mode\"]\n");
    printf("    AFTER : config[\"mode\"] — unambiguous array/dict subscript\n");
    printf("            { stmt_list } — unambiguous block\n\n");

    printf("  Result   : 0 conflicts in the resolved grammar.\n");
    printf("========================================================\n");
}

/**
 * main() - Entry point for the Orange compiler (A4).
 *
 * Modes:
 *   ./orange -l file.og         Lexer-only mode (A2)
 *   ./orange    file.og         Parser + IR mode (A4)
 *   ./orange -a file.og         Parser + IR + AST/derivation
 *   ./orange -t file.og         Show LALR(1) parsing table
 *   ./orange -c                 Show conflict analysis report
 */
int main(int argc, char *argv[]) {
    int file_arg = -1;
    int show_table = 0;
    int show_conflicts = 0;
    int show_ast = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-l") == 0 || strcmp(argv[i], "--lex") == 0) {
            lexer_only_mode = 1;
        } else if (strcmp(argv[i], "-t") == 0 || strcmp(argv[i], "--table") == 0) {
            show_table = 1;
        } else if (strcmp(argv[i], "-c") == 0 || strcmp(argv[i], "--conflicts") == 0) {
            show_conflicts = 1;
        } else if (strcmp(argv[i], "-a") == 0 || strcmp(argv[i], "--ast") == 0) {
            show_ast = 1;
        } else if (argv[i][0] != '-') {
            file_arg = i;
        } else {
            fprintf(stderr, "Unknown option: %s\n", argv[i]);
            fprintf(stderr, "Usage: %s [-l|-t|-c|-a] <source.og>\n", argv[0]);
            return 1;
        }
    }

    /* Show conflict report (no file needed) */
    if (show_conflicts) {
        print_conflict_report();
        if (file_arg == -1) return 0;
    }

    if (file_arg == -1) {
        fprintf(stderr, "Orange Language Compiler (A4)\n");
        fprintf(stderr, "Usage: %s [options] <source.og>\n\n", argv[0]);
        fprintf(stderr, "Options:\n");
        fprintf(stderr, "  -l, --lex        Lexer-only mode (tokenize)\n");
        fprintf(stderr, "  -t, --table      Show LALR(1) parsing table\n");
        fprintf(stderr, "  -c, --conflicts  Show conflict analysis report\n");
        fprintf(stderr, "  -a, --ast        Print AST and reverse derivation\n");
        fprintf(stderr, "  (default)        Parser + intermediate code generation\n");
        return 1;
    }

    yyin = fopen(argv[file_arg], "r");
    if (!yyin) {
        fprintf(stderr, "Error: Cannot open file '%s'\n", argv[file_arg]);
        return 1;
    }

    if (lexer_only_mode) {
        /* === LEXER-ONLY MODE (A2 compatibility) === */
        reset_lexer_stats();
        printf("========================================================\n");
        printf("  Orange Lexical Analyzer (A2)\n");
        printf("  File: %s\n", argv[file_arg]);
        printf("========================================================\n\n");
        printf("  %-6s | %-18s | %s\n", "Line", "Token Type", "Lexeme");
        printf("  -------+--------------------+-------------------------\n");

        int token;
        while ((token = yylex()) != 0) { /* printed by lexer.l */ }

        printf("  -------+--------------------+-------------------------\n");
        printf("\n  Tokens: %d  |  Lexical Errors: %d\n",
               get_token_count(), get_error_count());
        printf("  Tokenization complete.\n");
        printf("========================================================\n");
    } else {
        /* === PARSER MODE + IR (A4) === */
        printf("========================================================\n");
        printf("  Orange Syntax + Intermediate Code Generator (A4)\n");
        printf("  File: %s\n", argv[file_arg]);
        printf("========================================================\n\n");

        int result = yyparse();

        if (result == 0 && parse_error_count == 0) {
            printf("  Parse completed successfully (no errors).\n\n");

            /* Part 3: Explicitly show input source */
            ir_print_source(argv[file_arg]);

            /* Part 1 & 2: Generate and print 3AC quadruples */
            ir_generate(ast_root);
            ir_print_quads();

            /* Part 4: Code generation diagnostics for unsupported constructs */
            ir_print_diagnostics();

            if (show_ast) {
                printf("\n========================================================\n");
                printf("  Abstract Syntax Tree (AST)\n");
                printf("========================================================\n");
                ast_print(ast_root, 1);
                printf("========================================================\n");

                print_reverse_derivation();
            }
        } else {
            printf("\n  Parse failed with %d error(s).\n", parse_error_count);

            /* Part 5: Error diagnostics */
            print_error_diagnostics();
        }

        /* Part 4: Parsing table (if requested) */
        if (show_table) {
            print_parsing_table("build/parser.output");
        }

        /* Part 6: Additional info */
        printf("\n========================================================\n");
        printf("  Additional Compiler Information\n");
        printf("========================================================\n");
        printf("  Parser type      : LALR(1)\n");
        printf("  Generator        : GNU Bison\n");
        printf("  Grammar          : Conflict-free (resolved from A2)\n");
        printf("  Conflicts fixed  : 2 (1 reduce/reduce, 1 shift/reduce)\n");
        printf("  Error recovery   : Panic-mode (sync on SEMICOLON)\n");
        printf("  AST nodes        : %d types defined\n", NODE_ERROR + 1);
        printf("  Derivation steps : %d reductions recorded\n", derivation_count);
        printf("  IR format        : 3AC quadruples (op,arg1,arg2,result)\n");
        printf("  IR rows          : %d\n", ir_get_quad_count());
        printf("  Codegen issues   : %d\n", ir_get_error_count());
        printf("========================================================\n");

        /* Cleanup */
        if (ast_root) ast_free(ast_root);
        free_derivations();
    }

    fclose(yyin);
    return 0;
}
