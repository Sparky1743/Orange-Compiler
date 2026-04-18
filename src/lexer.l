/* ============================================================================
 * lexer.l - Orange Language Lexical Analyzer
 *
 * Assignment  : A2 (Lexical Analyzer)
 * Language    : Orange (.og)
 * Technology  : Flex (generates DFA-based scanner)
 *
 * This scanner transforms a raw stream of ASCII characters into a sequence
 * of tokens for the Orange programming language. It implements:
 *   - Keyword recognition (with rule priority over identifiers)
 *   - Longest match principle (e.g., ** over *, ++ over +, <= over <)
 *   - String literals with escape sequences (\n, \t, \\, \")
 *   - Integer literals with leading-zero detection
 *   - Floating-point literals
 *   - Single-line comments (# ...)
 *   - Lexical error recovery (unknown chars, unterminated strings, malformed nums)
 *   - Line tracking via yylineno
 *
 * Build: flex -o build/lex.yy.c src/lexer.l
 * ============================================================================ */

%{
#include "ast.h"
#include "parser.tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- String literal buffer ---- */
#define MAX_STR_LEN 4096
static char string_buf[MAX_STR_LEN];
static char *string_buf_ptr;

/* External flag from parser.y: 1 = lexer-only mode */
extern int lexer_only_mode;

/* Token counter for summary statistics */
static int token_count = 0;
static int error_count = 0;

/* Helper: print token info when running in lexer-only mode */
static void print_token(const char *type, const char *value) {
    if (lexer_only_mode) {
        printf("  %4d  | %-18s | %s\n", yylineno, type, value);
        token_count++;
    }
}

/* Helper: print token with formatted numeric value */
static void print_token_int(const char *type, int val) {
    if (lexer_only_mode) {
        char buf[64];
        snprintf(buf, sizeof(buf), "%d", val);
        printf("  %4d  | %-18s | %s\n", yylineno, type, buf);
        token_count++;
    }
}

static void print_token_float(const char *type, double val) {
    if (lexer_only_mode) {
        char buf[64];
        snprintf(buf, sizeof(buf), "%g", val);
        printf("  %4d  | %-18s | %s\n", yylineno, type, buf);
        token_count++;
    }
}

/* Helper: print string token with quotes for clarity */
static void print_token_str(const char *type, const char *val) {
    if (lexer_only_mode) {
        printf("  %4d  | %-18s | \"%s\"\n", yylineno, type, val);
        token_count++;
    }
}

%}

 /* ---- Flex Options ---- */
%option noyywrap
%option yylineno

 /* ---- Exclusive Start Condition for String Literals ---- */
%x STRING_STATE

%%

 /* =====================================================================
  * KEYWORDS (Section 3.2)
  *
  * Rule Priority: keyword rules are placed BEFORE the identifier rule
  * so that reserved words like "if" and "while" are never misclassified
  * as user identifiers.
  * ===================================================================== */

"if"            { print_token("KW_IF", yytext);         return KW_IF; }
"else"          { print_token("KW_ELSE", yytext);       return KW_ELSE; }
"while"         { print_token("KW_WHILE", yytext);      return KW_WHILE; }
"for"           { print_token("KW_FOR", yytext);        return KW_FOR; }
"break"         { print_token("KW_BREAK", yytext);      return KW_BREAK; }
"continue"      { print_token("KW_CONTINUE", yytext);   return KW_CONTINUE; }
"fun"           { print_token("KW_FUN", yytext);        return KW_FUN; }
"return"        { print_token("KW_RETURN", yytext);     return KW_RETURN; }
"let"           { print_token("KW_LET", yytext);        return KW_LET; }
"type"          { print_token("KW_TYPE", yytext);       return KW_TYPE; }
"true"          { print_token("KW_TRUE", yytext);       return KW_TRUE; }
"false"         { print_token("KW_FALSE", yytext);      return KW_FALSE; }
"new"           { print_token("KW_NEW", yytext);        return KW_NEW; }
"and"           { print_token("KW_AND", yytext);        return KW_AND; }
"or"            { print_token("KW_OR", yytext);         return KW_OR; }
"try"           { print_token("KW_TRY", yytext);        return KW_TRY; }
"except"        { print_token("KW_EXCEPT", yytext);     return KW_EXCEPT; }

 /* ---- Type Keywords ---- */
"int"           { print_token("KW_INT", yytext);        return KW_INT; }
"float"         { print_token("KW_FLOAT", yytext);      return KW_FLOAT; }
"bool"          { print_token("KW_BOOL", yytext);       return KW_BOOL; }
"string"        { print_token("KW_STRING", yytext);     return KW_STRING; }
"dict"          { print_token("KW_DICT", yytext);       return KW_DICT; }

 /* =====================================================================
  * MULTI-CHARACTER OPERATORS (Section 3.4)
  *
  * Longest Match: these are placed before single-character operators so
  * that e.g. "**" is matched as OP_POW, not two OP_MUL tokens.
  * ===================================================================== */

"**"            { print_token("OP_POW", yytext);        return OP_POW; }
"++"            { print_token("OP_CONCAT", yytext);     return OP_CONCAT; }
"<="            { print_token("OP_LE", yytext);         return OP_LE; }
">="            { print_token("OP_GE", yytext);         return OP_GE; }
"=="            { print_token("OP_EQ", yytext);         return OP_EQ; }
"!="            { print_token("OP_NE", yytext);         return OP_NE; }

 /* =====================================================================
  * SINGLE-CHARACTER OPERATORS (Section 3.4)
  * ===================================================================== */

"+"             { print_token("OP_PLUS", yytext);       return OP_PLUS; }
"-"             { print_token("OP_MINUS", yytext);      return OP_MINUS; }
"*"             { print_token("OP_MUL", yytext);        return OP_MUL; }
"/"             { print_token("OP_DIV", yytext);        return OP_DIV; }
"%"             { print_token("OP_MOD", yytext);        return OP_MOD; }
"<"             { print_token("OP_LT", yytext);         return OP_LT; }
">"             { print_token("OP_GT", yytext);         return OP_GT; }
"="             { print_token("OP_ASSIGN", yytext);     return OP_ASSIGN; }

 /* =====================================================================
  * DELIMITERS (Section 3.4)
  * ===================================================================== */

"("             { print_token("LPAREN", yytext);        return LPAREN; }
")"             { print_token("RPAREN", yytext);        return RPAREN; }
"{"             { print_token("LBRACE", yytext);        return LBRACE; }
"}"             { print_token("RBRACE", yytext);        return RBRACE; }
"["             { print_token("LBRACKET", yytext);      return LBRACKET; }
"]"             { print_token("RBRACKET", yytext);      return RBRACKET; }
";"             { print_token("SEMICOLON", yytext);     return SEMICOLON; }
","             { print_token("COMMA", yytext);         return COMMA; }
":"             { print_token("COLON", yytext);         return COLON; }

 /* =====================================================================
  * NUMERIC LITERALS (Section 3.3.1)
  *
  * Orange integers are base-10 only. Leading zeros are strictly forbidden
  * (except the literal 0). Float literals use standard decimal notation.
  *
  * Rule order matters here:
  *   1. Float pattern [0-9]+\.[0-9]+  (longest match wins over integer)
  *   2. Malformed integer 0[0-9]+     (leading-zero error)
  *   3. Zero literal "0"
  *   4. Normal integer [1-9][0-9]*
  * ===================================================================== */

[0-9]+\.[0-9]+  {
                    /* Float literal (Section 4.1: IEEE 754 double-precision) */
                    yylval.fval = atof(yytext);
                    print_token_float("FLOAT_LITERAL", yylval.fval);
                    return FLOAT_LITERAL;
                }

0[0-9]+         {
                    /* Malformed integer: leading zero (Section 3.6 Error #3) */
                    fprintf(stderr,
                        "[Lexical Error] Line %d: Malformed integer literal "
                        "with leading zero '%s'\n", yylineno, yytext);
                    error_count++;
                    /* Recover by treating it as an integer anyway */
                    yylval.ival = atoi(yytext);
                    return INT_LITERAL;
                }

"0"             {
                    /* The literal zero */
                    yylval.ival = 0;
                    print_token_int("INT_LITERAL", 0);
                    return INT_LITERAL;
                }

[1-9][0-9]*     {
                    /* Valid non-zero integer literal */
                    yylval.ival = atoi(yytext);
                    print_token_int("INT_LITERAL", yylval.ival);
                    return INT_LITERAL;
                }

 /* =====================================================================
  * STRING LITERALS (Section 3.3.2)
  *
  * Strings are enclosed in double quotes. The scanner uses an exclusive
  * start condition (STRING_STATE) to handle escape sequences and detect
  * unterminated string errors across newlines or EOF.
  *
  * Supported escapes: \n (newline), \t (tab), \\ (backslash), \" (quote)
  * ===================================================================== */

\"              {
                    /* Opening quote: enter string scanning state */
                    string_buf_ptr = string_buf;
                    BEGIN(STRING_STATE);
                }

<STRING_STATE>{

    \"          {
                    /* Closing quote: emit the complete string token */
                    *string_buf_ptr = '\0';
                    BEGIN(INITIAL);
                    yylval.sval = strdup(string_buf);
                    print_token_str("STRING_LITERAL", string_buf);
                    return STRING_LITERAL;
                }

    \n          {
                    /* Newline inside string: unterminated (Section 3.6 Error #2) */
                    fprintf(stderr,
                        "[Lexical Error] Line %d: Unterminated string literal\n",
                        yylineno - 1);
                    error_count++;
                    *string_buf_ptr = '\0';
                    BEGIN(INITIAL);
                    /* Do NOT return a token; let scanner continue on next line */
                }

    \\n         { *string_buf_ptr++ = '\n'; }
    \\t         { *string_buf_ptr++ = '\t'; }
    \\\\        { *string_buf_ptr++ = '\\'; }
    \\\"        { *string_buf_ptr++ = '"';  }

    \\[^\n]     {
                    /* Unknown escape sequence */
                    fprintf(stderr,
                        "[Lexical Warning] Line %d: Unknown escape sequence '\\%c'\n",
                        yylineno, yytext[1]);
                    *string_buf_ptr++ = yytext[1];
                }

    <<EOF>>     {
                    /* EOF inside string: unterminated */
                    fprintf(stderr,
                        "[Lexical Error] Line %d: Unterminated string at end of file\n",
                        yylineno);
                    error_count++;
                    BEGIN(INITIAL);
                    return 0;
                }

    [^\\\n\"]+  {
                    /* Bulk copy of non-special characters */
                    char *p = yytext;
                    while (*p) {
                        if (string_buf_ptr - string_buf >= MAX_STR_LEN - 1) {
                            fprintf(stderr,
                                "[Lexical Error] Line %d: String literal exceeds "
                                "maximum length (%d)\n", yylineno, MAX_STR_LEN);
                            error_count++;
                            break;
                        }
                        *string_buf_ptr++ = *p++;
                    }
                }
}

 /* =====================================================================
  * IDENTIFIERS (Section 3.2)
  *
  * Must begin with a letter or underscore, followed by any combination
  * of alphanumeric characters and underscores. Placed AFTER all keyword
  * rules to ensure rule-priority resolution.
  * ===================================================================== */

[a-zA-Z_][a-zA-Z0-9_]*   {
                    yylval.sval = strdup(yytext);
                    print_token("IDENTIFIER", yytext);
                    return IDENTIFIER;
                }

 /* =====================================================================
  * COMMENTS AND WHITESPACE (Section 3.5)
  * ===================================================================== */

"#"[^\n]*       { /* Single-line comment: discard entirely */ }

[ \t\r]+        { /* Whitespace (spaces, tabs, carriage returns): ignore */ }

\n              { /* Newline: yylineno auto-incremented by %option yylineno */ }

 /* =====================================================================
  * LEXICAL ERROR RECOVERY (Section 3.6)
  *
  * Any character not matched by the above rules triggers a warning.
  * The scanner prints the hex value and line number to stderr and
  * continues processing (non-fatal).
  * ===================================================================== */

.               {
                    fprintf(stderr,
                        "[Lexical Error] Line %d: Unknown character '%c' (0x%02x)\n",
                        yylineno, yytext[0], (unsigned char)yytext[0]);
                    error_count++;
                }

%%

/* ---- Accessor functions for statistics ---- */
int get_token_count(void) { return token_count; }
int get_error_count(void) { return error_count; }
void reset_lexer_stats(void) { token_count = 0; error_count = 0; }
