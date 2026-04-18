/* ============================================================================
 * ir.h - Orange Language Intermediate Representation (Assignment 4)
 *
 * Generates Three Address Code (3AC) in quadruple format from the AST.
 * Output columns: op | arg1 | arg2 | result
 * ============================================================================ */

#ifndef IR_H
#define IR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "ast.h"

#define IR_MAX_QUADS       8192
#define IR_MAX_NAME_LEN    96
#define IR_MAX_TEXT_POOL   32768
#define IR_MAX_ERRORS      256
#define IR_MAX_LOOP_DEPTH  128

typedef struct {
    char op[32];
    char arg1[IR_MAX_NAME_LEN];
    char arg2[IR_MAX_NAME_LEN];
    char result[IR_MAX_NAME_LEN];
} IRQuad;

typedef struct {
    int lineno;
    char message[192];
} IRError;

static IRQuad ir_quads[IR_MAX_QUADS];
static int ir_quad_count = 0;

static int ir_temp_counter = 0;
static int ir_label_counter = 0;

static char ir_text_pool[IR_MAX_TEXT_POOL][IR_MAX_NAME_LEN];
static int ir_text_pool_count = 0;

static IRError ir_errors[IR_MAX_ERRORS];
static int ir_error_count = 0;

typedef struct {
    const char *break_label;
    const char *continue_label;
} IRLoopContext;

static IRLoopContext ir_loop_stack[IR_MAX_LOOP_DEPTH];
static int ir_loop_depth = 0;

static const char* ir_gen_expr(ASTNode *node);
static void ir_gen_stmt(ASTNode *node);

static const char* ir_safe(const char *s) {
    return (s && s[0] != '\0') ? s : "-";
}

static const char* ir_intern(const char *s) {
    if (!s) s = "-";
    if (ir_text_pool_count >= IR_MAX_TEXT_POOL) {
        return "<pool-overflow>";
    }
    strncpy(ir_text_pool[ir_text_pool_count], s, IR_MAX_NAME_LEN - 1);
    ir_text_pool[ir_text_pool_count][IR_MAX_NAME_LEN - 1] = '\0';
    return ir_text_pool[ir_text_pool_count++];
}

static const char* ir_internf(const char *fmt, ...) {
    char buf[IR_MAX_NAME_LEN];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    return ir_intern(buf);
}

static const char* ir_new_temp(void) {
    ir_temp_counter++;
    return ir_internf("t%d", ir_temp_counter);
}

static const char* ir_new_label(void) {
    ir_label_counter++;
    return ir_internf("L%d", ir_label_counter);
}

static void ir_add_error(int lineno, const char *fmt, ...) {
    if (ir_error_count >= IR_MAX_ERRORS) return;

    va_list args;
    va_start(args, fmt);
    vsnprintf(ir_errors[ir_error_count].message,
              sizeof(ir_errors[ir_error_count].message),
              fmt,
              args);
    va_end(args);

    ir_errors[ir_error_count].lineno = lineno;
    ir_error_count++;
}

static void ir_emit(const char *op, const char *arg1, const char *arg2, const char *result) {
    if (ir_quad_count >= IR_MAX_QUADS) {
        ir_add_error(0, "IR buffer overflow (%d quadruples max)", IR_MAX_QUADS);
        return;
    }

    strncpy(ir_quads[ir_quad_count].op, ir_safe(op), sizeof(ir_quads[ir_quad_count].op) - 1);
    ir_quads[ir_quad_count].op[sizeof(ir_quads[ir_quad_count].op) - 1] = '\0';

    strncpy(ir_quads[ir_quad_count].arg1, ir_safe(arg1), sizeof(ir_quads[ir_quad_count].arg1) - 1);
    ir_quads[ir_quad_count].arg1[sizeof(ir_quads[ir_quad_count].arg1) - 1] = '\0';

    strncpy(ir_quads[ir_quad_count].arg2, ir_safe(arg2), sizeof(ir_quads[ir_quad_count].arg2) - 1);
    ir_quads[ir_quad_count].arg2[sizeof(ir_quads[ir_quad_count].arg2) - 1] = '\0';

    strncpy(ir_quads[ir_quad_count].result, ir_safe(result), sizeof(ir_quads[ir_quad_count].result) - 1);
    ir_quads[ir_quad_count].result[sizeof(ir_quads[ir_quad_count].result) - 1] = '\0';

    ir_quad_count++;
}

static int ir_is_empty(ASTNode *node) {
    return (!node || node->type == NODE_EMPTY);
}

static const char* ir_type_name(ASTNode *node) {
    if (!node) return "unknown";

    if (node->type == NODE_TYPE_SPEC && node->val.sval) {
        return ir_intern(node->val.sval);
    }

    if (node->type == NODE_ARRAY_TYPE && node->num_children > 0) {
        const char *base = ir_type_name(node->children[0]);
        return ir_internf("%s[]", base);
    }

    return "unknown";
}

static const char* ir_gen_lvalue(ASTNode *node) {
    if (!node) {
        ir_add_error(0, "Missing assignment target");
        return "<?>";
    }

    if (node->type == NODE_IDENTIFIER) {
        return ir_intern(node->val.sval ? node->val.sval : "<?>");
    }

    if (node->type == NODE_INDEX_EXPR && node->num_children >= 2) {
        const char *base = ir_gen_expr(node->children[0]);
        const char *index = ir_gen_expr(node->children[1]);
        return ir_internf("%s[%s]", base, index);
    }

    ir_add_error(node->lineno, "Invalid assignment target node type: %s", ast_node_type_name(node->type));
    return "<?>";
}

static const char* ir_gen_expr(ASTNode *node) {
    if (!node) return "-";

    switch (node->type) {
        case NODE_INT_LITERAL:
            return ir_internf("%d", node->val.ival);

        case NODE_FLOAT_LITERAL:
            return ir_internf("%g", node->val.fval);

        case NODE_STRING_LITERAL:
            return ir_internf("\"%s\"", node->val.sval ? node->val.sval : "");

        case NODE_BOOL_LITERAL:
            return node->val.ival ? "true" : "false";

        case NODE_IDENTIFIER:
            return ir_intern(node->val.sval ? node->val.sval : "<?>");

        case NODE_BINARY_EXPR: {
            if (node->num_children < 2) {
                ir_add_error(node->lineno, "Binary expression missing operand");
                return "<?>";
            }
            const char *lhs = ir_gen_expr(node->children[0]);
            const char *rhs = ir_gen_expr(node->children[1]);
            const char *tmp = ir_new_temp();
            ir_emit(node->val.sval ? node->val.sval : "op", lhs, rhs, tmp);
            return tmp;
        }

        case NODE_UNARY_EXPR: {
            if (node->num_children < 1) {
                ir_add_error(node->lineno, "Unary expression missing operand");
                return "<?>";
            }
            const char *operand = ir_gen_expr(node->children[0]);
            const char *tmp = ir_new_temp();
            if (node->val.sval && strcmp(node->val.sval, "-") == 0) {
                ir_emit("minus", operand, "-", tmp);
            } else {
                ir_emit(node->val.sval ? node->val.sval : "uop", operand, "-", tmp);
            }
            return tmp;
        }

        case NODE_ASSIGN_EXPR: {
            if (node->num_children < 2) {
                ir_add_error(node->lineno, "Assignment expression missing operand");
                return "<?>";
            }
            const char *lhs = ir_gen_lvalue(node->children[0]);
            const char *rhs = ir_gen_expr(node->children[1]);
            ir_emit("=", rhs, "-", lhs);
            return lhs;
        }

        case NODE_CALL_EXPR: {
            if (node->num_children < 2) {
                ir_add_error(node->lineno, "Call expression missing callee or args");
                return "<?>";
            }

            ASTNode *callee = node->children[0];
            ASTNode *args = node->children[1];
            const char *callee_name = NULL;

            if (callee && callee->type == NODE_IDENTIFIER && callee->val.sval) {
                callee_name = ir_intern(callee->val.sval);
            } else {
                callee_name = ir_gen_expr(callee);
            }

            int argc = 0;
            if (args && args->type == NODE_ARG_LIST) {
                for (int i = 0; i < args->num_children; i++) {
                    const char *argv = ir_gen_expr(args->children[i]);
                    ir_emit("param", argv, "-", "-");
                    argc++;
                }
            }

            const char *tmp = ir_new_temp();
            ir_emit("call", callee_name, ir_internf("%d", argc), tmp);
            return tmp;
        }

        case NODE_INDEX_EXPR: {
            if (node->num_children < 2) {
                ir_add_error(node->lineno, "Index expression missing operand");
                return "<?>";
            }
            const char *base = ir_gen_expr(node->children[0]);
            const char *index = ir_gen_expr(node->children[1]);
            const char *tmp = ir_new_temp();
            ir_emit("index", base, index, tmp);
            return tmp;
        }

        case NODE_NEW_ARRAY_EXPR: {
            if (node->num_children < 2) {
                ir_add_error(node->lineno, "new array expression missing type or size");
                return "<?>";
            }
            const char *type_name = ir_type_name(node->children[0]);
            const char *size_expr = ir_gen_expr(node->children[1]);
            const char *tmp = ir_new_temp();
            ir_emit("newarr", type_name, size_expr, tmp);
            return tmp;
        }

        case NODE_ARRAY_LITERAL: {
            ASTNode *items = (node->num_children > 0) ? node->children[0] : NULL;
            const char *arr = ir_new_temp();
            ir_emit("array", "-", "-", arr);
            if (items && items->type == NODE_ARG_LIST) {
                for (int i = 0; i < items->num_children; i++) {
                    const char *item = ir_gen_expr(items->children[i]);
                    ir_emit("aset", arr, ir_internf("%d", i), item);
                }
            }
            return arr;
        }

        case NODE_DICT_LITERAL:
        case NODE_DICT_ENTRY:
        case NODE_TYPE_INST:
            ir_add_error(node->lineno,
                         "Unsupported construct for current IR phase: %s",
                         ast_node_type_name(node->type));
            return "<?>";

        case NODE_EMPTY:
            return "-";

        default:
            ir_add_error(node->lineno,
                         "Unsupported expression node type: %s",
                         ast_node_type_name(node->type));
            return "<?>";
    }
}

static void ir_push_loop(const char *break_label, const char *continue_label) {
    if (ir_loop_depth >= IR_MAX_LOOP_DEPTH) {
        ir_add_error(0, "Loop nesting too deep");
        return;
    }
    ir_loop_stack[ir_loop_depth].break_label = break_label;
    ir_loop_stack[ir_loop_depth].continue_label = continue_label;
    ir_loop_depth++;
}

static void ir_pop_loop(void) {
    if (ir_loop_depth > 0) ir_loop_depth--;
}

static const char* ir_current_break_label(void) {
    if (ir_loop_depth <= 0) return NULL;
    return ir_loop_stack[ir_loop_depth - 1].break_label;
}

static const char* ir_current_continue_label(void) {
    if (ir_loop_depth <= 0) return NULL;
    return ir_loop_stack[ir_loop_depth - 1].continue_label;
}

static void ir_gen_stmt(ASTNode *node) {
    if (!node) return;

    switch (node->type) {
        case NODE_PROGRAM:
        case NODE_BLOCK:
            for (int i = 0; i < node->num_children; i++) {
                ir_gen_stmt(node->children[i]);
            }
            break;

        case NODE_VAR_DECL: {
            if (node->num_children < 2) {
                ir_add_error(node->lineno, "Malformed variable declaration");
                break;
            }

            ASTNode *type_node = node->children[0];
            ASTNode *id_node = node->children[1];
            const char *type_name = ir_type_name(type_node);
            const char *id_name = (id_node && id_node->type == NODE_IDENTIFIER && id_node->val.sval)
                                    ? ir_intern(id_node->val.sval)
                                    : "<?>";

            ir_emit("decl", type_name, "-", id_name);

            if (node->num_children > 2) {
                const char *init_val = ir_gen_expr(node->children[2]);
                ir_emit("=", init_val, "-", id_name);
            }
            break;
        }

        case NODE_LET_DECL: {
            if (node->num_children < 2) {
                ir_add_error(node->lineno, "Malformed let declaration");
                break;
            }
            ASTNode *id_node = node->children[0];
            const char *id_name = (id_node && id_node->type == NODE_IDENTIFIER && id_node->val.sval)
                                    ? ir_intern(id_node->val.sval)
                                    : "<?>";
            const char *rhs = ir_gen_expr(node->children[1]);
            ir_emit("let", rhs, "-", id_name);
            break;
        }

        case NODE_EXPR_STMT:
            if (node->num_children > 0) {
                (void)ir_gen_expr(node->children[0]);
            }
            break;

        case NODE_IF_STMT: {
            if (node->num_children < 2) {
                ir_add_error(node->lineno, "Malformed if statement");
                break;
            }
            const char *cond = ir_gen_expr(node->children[0]);
            const char *lend = ir_new_label();
            ir_emit("ifFalse", cond, "-", lend);
            ir_gen_stmt(node->children[1]);
            ir_emit("label", "-", "-", lend);
            break;
        }

        case NODE_IF_ELSE_STMT: {
            if (node->num_children < 3) {
                ir_add_error(node->lineno, "Malformed if-else statement");
                break;
            }
            const char *cond = ir_gen_expr(node->children[0]);
            const char *lelse = ir_new_label();
            const char *lend = ir_new_label();
            ir_emit("ifFalse", cond, "-", lelse);
            ir_gen_stmt(node->children[1]);
            ir_emit("goto", "-", "-", lend);
            ir_emit("label", "-", "-", lelse);
            ir_gen_stmt(node->children[2]);
            ir_emit("label", "-", "-", lend);
            break;
        }

        case NODE_WHILE_STMT: {
            if (node->num_children < 2) {
                ir_add_error(node->lineno, "Malformed while statement");
                break;
            }
            const char *lcond = ir_new_label();
            const char *lend = ir_new_label();

            ir_emit("label", "-", "-", lcond);
            const char *cond = ir_gen_expr(node->children[0]);
            ir_emit("ifFalse", cond, "-", lend);

            ir_push_loop(lend, lcond);
            ir_gen_stmt(node->children[1]);
            ir_pop_loop();

            ir_emit("goto", "-", "-", lcond);
            ir_emit("label", "-", "-", lend);
            break;
        }

        case NODE_FOR_STMT: {
            if (node->num_children < 4) {
                ir_add_error(node->lineno, "Malformed for statement");
                break;
            }

            ASTNode *init = node->children[0];
            ASTNode *cond = node->children[1];
            ASTNode *update = node->children[2];
            ASTNode *body = node->children[3];

            const char *lcond = ir_new_label();
            const char *lupdate = ir_new_label();
            const char *lend = ir_new_label();

            if (!ir_is_empty(init)) {
                (void)ir_gen_expr(init);
            }

            ir_emit("label", "-", "-", lcond);
            if (!ir_is_empty(cond)) {
                const char *cond_name = ir_gen_expr(cond);
                ir_emit("ifFalse", cond_name, "-", lend);
            }

            ir_push_loop(lend, lupdate);
            ir_gen_stmt(body);
            ir_pop_loop();

            ir_emit("label", "-", "-", lupdate);
            if (!ir_is_empty(update)) {
                (void)ir_gen_expr(update);
            }
            ir_emit("goto", "-", "-", lcond);
            ir_emit("label", "-", "-", lend);
            break;
        }

        case NODE_RETURN_STMT:
            if (node->num_children > 0) {
                ir_emit("return", ir_gen_expr(node->children[0]), "-", "-");
            } else {
                ir_emit("return", "-", "-", "-");
            }
            break;

        case NODE_BREAK_STMT: {
            const char *target = ir_current_break_label();
            if (!target) {
                ir_add_error(node->lineno, "'break' used outside loop");
            } else {
                ir_emit("goto", "-", "-", target);
            }
            break;
        }

        case NODE_CONTINUE_STMT: {
            const char *target = ir_current_continue_label();
            if (!target) {
                ir_add_error(node->lineno, "'continue' used outside loop");
            } else {
                ir_emit("goto", "-", "-", target);
            }
            break;
        }

        case NODE_FUN_DECL: {
            if (node->num_children < 4) {
                ir_add_error(node->lineno, "Malformed function declaration");
                break;
            }

            ASTNode *id_node = node->children[0];
            ASTNode *param_list = node->children[1];
            ASTNode *body = node->children[3];
            const char *fname = (id_node && id_node->type == NODE_IDENTIFIER && id_node->val.sval)
                                ? ir_intern(id_node->val.sval)
                                : "<anonymous>";

            ir_emit("func_begin", fname, "-", "-");

            if (param_list && param_list->type == NODE_PARAM_LIST) {
                for (int i = 0; i < param_list->num_children; i++) {
                    ASTNode *p = param_list->children[i];
                    if (p && p->type == NODE_PARAM && p->num_children > 0) {
                        ASTNode *pid = p->children[0];
                        if (pid && pid->type == NODE_IDENTIFIER && pid->val.sval) {
                            ir_emit("param_decl", pid->val.sval, "-", "-");
                        }
                    }
                }
            }

            ir_gen_stmt(body);
            ir_emit("func_end", fname, "-", "-");
            break;
        }

        case NODE_TRY_EXCEPT_STMT:
            if (node->num_children < 2) {
                ir_add_error(node->lineno, "Malformed try-except statement");
                break;
            }
            ir_add_error(node->lineno, "try/except semantics are approximated in current IR");
            ir_emit("try", "-", "-", "-");
            ir_gen_stmt(node->children[0]);
            ir_emit("except", "-", "-", "-");
            ir_gen_stmt(node->children[1]);
            break;

        case NODE_TYPE_DECL:
            ir_emit("type_decl", "-", "-", "-");
            break;

        case NODE_ERROR:
            ir_add_error(node->lineno, "Skipped malformed statement due to parse recovery");
            break;

        case NODE_EMPTY:
            break;

        default:
            ir_add_error(node->lineno,
                         "Unsupported statement node type: %s",
                         ast_node_type_name(node->type));
            break;
    }
}

static void ir_reset(void) {
    ir_quad_count = 0;
    ir_temp_counter = 0;
    ir_label_counter = 0;
    ir_text_pool_count = 0;
    ir_error_count = 0;
    ir_loop_depth = 0;
}

static void ir_generate(ASTNode *root) {
    ir_reset();
    ir_gen_stmt(root);
}

static int ir_get_quad_count(void) {
    return ir_quad_count;
}

static int ir_get_error_count(void) {
    return ir_error_count;
}

static void ir_print_source(const char *file_path) {
    FILE *fp = fopen(file_path, "r");
    if (!fp) {
        printf("\n========================================================\n");
        printf("  Input Source Program\n");
        printf("========================================================\n");
        printf("  Unable to open source file: %s\n", file_path);
        printf("========================================================\n");
        return;
    }

    printf("\n========================================================\n");
    printf("  Input Source Program\n");
    printf("========================================================\n");

    char line[512];
    int line_no = 1;
    while (fgets(line, sizeof(line), fp)) {
        printf("  %4d | %s", line_no, line);
        if (strchr(line, '\n') == NULL) {
            printf("\n");
        }
        line_no++;
    }

    printf("========================================================\n");
    fclose(fp);
}

static void ir_print_quads(void) {
    printf("\n========================================================\n");
    printf("  Generated Intermediate Code (3AC Quadruples)\n");
    printf("========================================================\n");
    printf("  %-4s | %-20s | %-20s | %-20s | %-20s\n",
           "Row", "op", "arg1", "arg2", "result");
    printf("  ------+----------------------+----------------------+----------------------+----------------------\n");

    for (int i = 0; i < ir_quad_count; i++) {
        printf("  %-4d | %-20s | %-20s | %-20s | %-20s\n",
               i + 1,
               ir_quads[i].op,
               ir_quads[i].arg1,
               ir_quads[i].arg2,
               ir_quads[i].result);
    }

    if (ir_quad_count == 0) {
        printf("  (no quadruples generated)\n");
    }

    printf("========================================================\n");
}

static void ir_print_diagnostics(void) {
    if (ir_error_count == 0) return;

    printf("\n========================================================\n");
    printf("  Code Generation Diagnostics\n");
    printf("========================================================\n");
    printf("  Total code generation issues: %d\n\n", ir_error_count);

    for (int i = 0; i < ir_error_count; i++) {
        printf("  %2d. Line %-4d : %s\n", i + 1, ir_errors[i].lineno, ir_errors[i].message);
    }

    printf("========================================================\n");
}

#endif /* IR_H */
