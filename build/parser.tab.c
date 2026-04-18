/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 21 "src/parser.y"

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

#line 106 "build/parser.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_KW_IF = 3,                      /* KW_IF  */
  YYSYMBOL_KW_ELSE = 4,                    /* KW_ELSE  */
  YYSYMBOL_KW_WHILE = 5,                   /* KW_WHILE  */
  YYSYMBOL_KW_FOR = 6,                     /* KW_FOR  */
  YYSYMBOL_KW_BREAK = 7,                   /* KW_BREAK  */
  YYSYMBOL_KW_CONTINUE = 8,                /* KW_CONTINUE  */
  YYSYMBOL_KW_FUN = 9,                     /* KW_FUN  */
  YYSYMBOL_KW_RETURN = 10,                 /* KW_RETURN  */
  YYSYMBOL_KW_LET = 11,                    /* KW_LET  */
  YYSYMBOL_KW_TYPE = 12,                   /* KW_TYPE  */
  YYSYMBOL_KW_TRUE = 13,                   /* KW_TRUE  */
  YYSYMBOL_KW_FALSE = 14,                  /* KW_FALSE  */
  YYSYMBOL_KW_NEW = 15,                    /* KW_NEW  */
  YYSYMBOL_KW_AND = 16,                    /* KW_AND  */
  YYSYMBOL_KW_OR = 17,                     /* KW_OR  */
  YYSYMBOL_KW_TRY = 18,                    /* KW_TRY  */
  YYSYMBOL_KW_EXCEPT = 19,                 /* KW_EXCEPT  */
  YYSYMBOL_KW_INT = 20,                    /* KW_INT  */
  YYSYMBOL_KW_FLOAT = 21,                  /* KW_FLOAT  */
  YYSYMBOL_KW_BOOL = 22,                   /* KW_BOOL  */
  YYSYMBOL_KW_STRING = 23,                 /* KW_STRING  */
  YYSYMBOL_KW_DICT = 24,                   /* KW_DICT  */
  YYSYMBOL_INT_LITERAL = 25,               /* INT_LITERAL  */
  YYSYMBOL_FLOAT_LITERAL = 26,             /* FLOAT_LITERAL  */
  YYSYMBOL_STRING_LITERAL = 27,            /* STRING_LITERAL  */
  YYSYMBOL_IDENTIFIER = 28,                /* IDENTIFIER  */
  YYSYMBOL_OP_PLUS = 29,                   /* OP_PLUS  */
  YYSYMBOL_OP_MINUS = 30,                  /* OP_MINUS  */
  YYSYMBOL_OP_MUL = 31,                    /* OP_MUL  */
  YYSYMBOL_OP_DIV = 32,                    /* OP_DIV  */
  YYSYMBOL_OP_MOD = 33,                    /* OP_MOD  */
  YYSYMBOL_OP_POW = 34,                    /* OP_POW  */
  YYSYMBOL_OP_LT = 35,                     /* OP_LT  */
  YYSYMBOL_OP_GT = 36,                     /* OP_GT  */
  YYSYMBOL_OP_LE = 37,                     /* OP_LE  */
  YYSYMBOL_OP_GE = 38,                     /* OP_GE  */
  YYSYMBOL_OP_EQ = 39,                     /* OP_EQ  */
  YYSYMBOL_OP_NE = 40,                     /* OP_NE  */
  YYSYMBOL_OP_ASSIGN = 41,                 /* OP_ASSIGN  */
  YYSYMBOL_OP_CONCAT = 42,                 /* OP_CONCAT  */
  YYSYMBOL_LPAREN = 43,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 44,                    /* RPAREN  */
  YYSYMBOL_LBRACE = 45,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 46,                    /* RBRACE  */
  YYSYMBOL_LBRACKET = 47,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 48,                  /* RBRACKET  */
  YYSYMBOL_SEMICOLON = 49,                 /* SEMICOLON  */
  YYSYMBOL_COMMA = 50,                     /* COMMA  */
  YYSYMBOL_COLON = 51,                     /* COLON  */
  YYSYMBOL_UMINUS = 52,                    /* UMINUS  */
  YYSYMBOL_YYACCEPT = 53,                  /* $accept  */
  YYSYMBOL_program = 54,                   /* program  */
  YYSYMBOL_top_level_list = 55,            /* top_level_list  */
  YYSYMBOL_top_level_item = 56,            /* top_level_item  */
  YYSYMBOL_var_decl = 57,                  /* var_decl  */
  YYSYMBOL_type_spec = 58,                 /* type_spec  */
  YYSYMBOL_full_type = 59,                 /* full_type  */
  YYSYMBOL_fun_decl = 60,                  /* fun_decl  */
  YYSYMBOL_param_list = 61,                /* param_list  */
  YYSYMBOL_param = 62,                     /* param  */
  YYSYMBOL_type_decl = 63,                 /* type_decl  */
  YYSYMBOL_type_field_list = 64,           /* type_field_list  */
  YYSYMBOL_type_field = 65,                /* type_field  */
  YYSYMBOL_block = 66,                     /* block  */
  YYSYMBOL_block_item_list = 67,           /* block_item_list  */
  YYSYMBOL_block_item = 68,                /* block_item  */
  YYSYMBOL_stmt = 69,                      /* stmt  */
  YYSYMBOL_if_stmt = 70,                   /* if_stmt  */
  YYSYMBOL_while_stmt = 71,                /* while_stmt  */
  YYSYMBOL_for_stmt = 72,                  /* for_stmt  */
  YYSYMBOL_opt_expr = 73,                  /* opt_expr  */
  YYSYMBOL_try_except_stmt = 74,           /* try_except_stmt  */
  YYSYMBOL_expr = 75,                      /* expr  */
  YYSYMBOL_postfix_expr = 76,              /* postfix_expr  */
  YYSYMBOL_primary = 77,                   /* primary  */
  YYSYMBOL_dict_literal = 78,              /* dict_literal  */
  YYSYMBOL_dict_entry_list = 79,           /* dict_entry_list  */
  YYSYMBOL_dict_entry = 80,                /* dict_entry  */
  YYSYMBOL_arg_list = 81                   /* arg_list  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   562

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  53
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  29
/* YYNRULES -- Number of rules.  */
#define YYNRULES  92
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  186

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   307


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   109,   109,   115,   117,   123,   124,   125,   126,   134,
     139,   145,   150,   156,   167,   169,   171,   173,   175,   177,
     185,   187,   190,   198,   209,   211,   215,   221,   230,   238,
     242,   248,   257,   264,   266,   272,   273,   278,   282,   283,
     284,   285,   289,   292,   295,   298,   300,   308,   313,   323,
     332,   343,   345,   351,   360,   362,   364,   366,   368,   370,
     372,   374,   376,   378,   380,   382,   384,   386,   388,   390,
     392,   398,   404,   406,   411,   422,   424,   426,   428,   430,
     432,   434,   436,   441,   445,   447,   456,   463,   467,   473,
     483,   485,   489
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "KW_IF", "KW_ELSE",
  "KW_WHILE", "KW_FOR", "KW_BREAK", "KW_CONTINUE", "KW_FUN", "KW_RETURN",
  "KW_LET", "KW_TYPE", "KW_TRUE", "KW_FALSE", "KW_NEW", "KW_AND", "KW_OR",
  "KW_TRY", "KW_EXCEPT", "KW_INT", "KW_FLOAT", "KW_BOOL", "KW_STRING",
  "KW_DICT", "INT_LITERAL", "FLOAT_LITERAL", "STRING_LITERAL",
  "IDENTIFIER", "OP_PLUS", "OP_MINUS", "OP_MUL", "OP_DIV", "OP_MOD",
  "OP_POW", "OP_LT", "OP_GT", "OP_LE", "OP_GE", "OP_EQ", "OP_NE",
  "OP_ASSIGN", "OP_CONCAT", "LPAREN", "RPAREN", "LBRACE", "RBRACE",
  "LBRACKET", "RBRACKET", "SEMICOLON", "COMMA", "COLON", "UMINUS",
  "$accept", "program", "top_level_list", "top_level_item", "var_decl",
  "type_spec", "full_type", "fun_decl", "param_list", "param", "type_decl",
  "type_field_list", "type_field", "block", "block_item_list",
  "block_item", "stmt", "if_stmt", "while_stmt", "for_stmt", "opt_expr",
  "try_except_stmt", "expr", "postfix_expr", "primary", "dict_literal",
  "dict_entry_list", "dict_entry", "arg_list", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-161)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-3)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -161,    11,   109,  -161,   -26,     5,     6,    47,    19,    43,
      67,    -9,    77,    78,  -161,  -161,   120,    66,  -161,  -161,
    -161,  -161,  -161,  -161,  -161,  -161,   -21,   199,   199,    86,
     199,  -161,  -161,   -20,  -161,  -161,  -161,  -161,  -161,  -161,
    -161,   218,    46,  -161,  -161,  -161,   199,   199,   199,  -161,
    -161,    82,    81,  -161,   245,    87,    93,   100,  -161,   127,
     -27,    86,  -161,   407,    97,     0,  -161,    25,   -38,    -6,
     102,   199,   199,   199,   199,   199,   199,   199,   199,   199,
     199,   199,   199,   199,   199,   199,   199,  -161,   199,   199,
     436,   465,   112,    25,   123,  -161,   199,   137,   175,   152,
      66,   199,  -161,    54,  -161,   199,  -161,    86,  -161,   199,
     199,  -161,  -161,   506,   492,   153,   153,   134,   134,   134,
     134,   177,   177,   177,   177,   520,   520,    25,   153,     3,
     353,    66,    66,   199,   118,    41,  -161,   272,   130,    99,
    -161,   380,  -161,  -161,  -161,  -161,  -161,   299,  -161,    25,
    -161,    25,   326,  -161,  -161,   167,  -161,   142,     9,   132,
     123,  -161,     9,   143,   137,  -161,  -161,  -161,    66,   199,
     146,   147,  -161,     9,  -161,  -161,  -161,  -161,  -161,   160,
     148,    66,    66,  -161,  -161,  -161
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,     0,     1,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    78,    79,     0,     0,    14,    15,
      16,    17,    18,    75,    76,    77,    80,     0,     0,     0,
      90,     4,     5,     0,     6,     7,     8,    38,    39,    40,
      45,     0,    54,    72,    84,    46,     0,     0,    51,    43,
      44,     0,    80,    42,     0,     0,     0,     0,    33,     0,
       0,     0,    71,     0,     0,     0,    87,    91,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,    90,     0,
       0,     0,     0,    52,    24,    41,     0,     0,     0,     0,
       0,     0,    11,     0,    81,     0,    86,     0,    83,     0,
       0,     9,    19,    68,    69,    55,    56,    57,    58,    59,
      60,    62,    63,    64,    65,    66,    67,    70,    61,     0,
       0,     0,     0,    51,     0,     0,    25,     0,     0,     0,
      29,     0,    32,    35,    34,    36,    53,     0,    85,    89,
      88,    92,     0,    73,    74,    47,    49,     0,     0,     0,
       0,    13,     0,     0,     0,    82,    12,    10,     0,    51,
      21,    20,    27,     0,    26,    31,    28,    30,    48,     0,
       0,     0,     0,    22,    23,    50
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -161,  -161,  -161,  -161,   116,    -1,  -160,  -161,  -161,    56,
    -161,  -161,    53,   -80,  -161,  -161,   122,  -161,  -161,  -161,
    -130,  -161,    -2,  -161,  -161,  -161,   169,   121,   144
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,     2,    31,    32,   171,   172,    34,   135,   136,
      35,   139,   140,    59,    99,   144,    36,    37,    38,    39,
      92,    40,    93,    42,    43,    44,    65,    66,    68
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      41,    33,   175,   157,    14,    15,    16,    60,    69,    54,
     108,     3,   109,   181,   101,    57,    23,    24,    25,    52,
     146,    27,   102,    45,    61,    62,    63,    70,    67,    18,
      19,    20,    21,    22,    28,   110,    29,   170,    30,   179,
      53,    71,    72,   111,    90,    91,   106,   153,    46,    47,
     107,   155,   156,   109,    73,    74,    75,    76,    77,    78,
      79,    80,    81,    82,    83,    84,    85,    86,    49,   113,
     114,   115,   116,   117,   118,   119,   120,   121,   122,   123,
     124,   125,   126,   127,   128,   159,    67,   130,   178,    88,
      48,   160,    50,    89,   137,    51,   141,    41,    33,   147,
     148,   184,   185,   149,   107,    55,    56,   151,   152,    -2,
       4,    58,     5,    64,     6,     7,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    94,    61,    17,    96,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    97,    27,
      18,    19,    20,    21,    22,   163,   100,    98,   105,   164,
     112,   134,    28,     4,    29,     5,    30,     6,     7,     8,
       9,   133,    11,    12,   138,    14,    15,    16,    78,   158,
      17,   168,    18,    19,    20,    21,    22,    23,    24,    25,
      26,   162,    27,   173,    75,    76,    77,    78,    14,    15,
      16,   169,   176,   180,    70,    28,   183,    29,   142,    30,
      23,    24,    25,    52,   182,    27,    73,    74,    75,    76,
      77,    78,    14,    15,    16,   143,   174,   177,    28,    86,
      29,   145,    30,   112,    23,    24,    25,    52,   150,    27,
     103,     0,   129,     0,    71,    72,     0,     0,     0,     0,
       0,     0,    28,     0,    29,     0,    30,    73,    74,    75,
      76,    77,    78,    79,    80,    81,    82,    83,    84,    85,
      86,    71,    72,     0,     0,     0,     0,    87,     0,     0,
       0,     0,     0,     0,    73,    74,    75,    76,    77,    78,
      79,    80,    81,    82,    83,    84,    85,    86,    71,    72,
       0,     0,     0,     0,    95,     0,     0,     0,     0,     0,
       0,    73,    74,    75,    76,    77,    78,    79,    80,    81,
      82,    83,    84,    85,    86,    71,    72,     0,     0,     0,
       0,   161,     0,     0,     0,     0,     0,     0,    73,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    71,    72,     0,     0,     0,     0,   166,     0,
       0,     0,     0,     0,     0,    73,    74,    75,    76,    77,
      78,    79,    80,    81,    82,    83,    84,    85,    86,    71,
      72,     0,     0,     0,     0,   167,     0,     0,     0,     0,
       0,     0,    73,    74,    75,    76,    77,    78,    79,    80,
      81,    82,    83,    84,    85,    86,    71,    72,     0,     0,
       0,   154,     0,     0,     0,     0,     0,     0,     0,    73,
      74,    75,    76,    77,    78,    79,    80,    81,    82,    83,
      84,    85,    86,    71,    72,     0,     0,     0,   165,     0,
       0,     0,     0,     0,     0,     0,    73,    74,    75,    76,
      77,    78,    79,    80,    81,    82,    83,    84,    85,    86,
       0,   104,    71,    72,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    73,    74,    75,    76,    77,
      78,    79,    80,    81,    82,    83,    84,    85,    86,     0,
     131,    71,    72,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    73,    74,    75,    76,    77,    78,
      79,    80,    81,    82,    83,    84,    85,    86,    71,   132,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    73,    74,    75,    76,    77,    78,    79,    80,    81,
      82,    83,    84,     0,    86,    73,    74,    75,    76,    77,
      78,    79,    80,    81,    82,    83,    84,     0,    86,    73,
      74,    75,    76,    77,    78,    79,    80,    81,    82,     0,
       0,     0,    86
};

static const yytype_int16 yycheck[] =
{
       2,     2,   162,   133,    13,    14,    15,    28,    28,    11,
      48,     0,    50,   173,    41,    16,    25,    26,    27,    28,
     100,    30,    49,    49,    45,    27,    28,    47,    30,    20,
      21,    22,    23,    24,    43,    41,    45,    28,    47,   169,
      49,    16,    17,    49,    46,    47,    46,    44,    43,    43,
      50,   131,   132,    50,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    49,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    81,
      82,    83,    84,    85,    86,    44,    88,    89,   168,    43,
      43,    50,    49,    47,    96,    28,    98,    99,    99,   101,
      46,   181,   182,   105,    50,    28,    28,   109,   110,     0,
       1,    45,     3,    27,     5,     6,     7,     8,     9,    10,
      11,    12,    13,    14,    15,    43,    45,    18,    41,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    45,    30,
      20,    21,    22,    23,    24,    46,    19,    47,    51,    50,
      48,    28,    43,     1,    45,     3,    47,     5,     6,     7,
       8,    49,    10,    11,    27,    13,    14,    15,    34,    51,
      18,     4,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    51,    30,    51,    31,    32,    33,    34,    13,    14,
      15,    49,    49,    47,    47,    43,    48,    45,    46,    47,
      25,    26,    27,    28,    44,    30,    29,    30,    31,    32,
      33,    34,    13,    14,    15,    99,   160,   164,    43,    42,
      45,    99,    47,    48,    25,    26,    27,    28,   107,    30,
      61,    -1,    88,    -1,    16,    17,    -1,    -1,    -1,    -1,
      -1,    -1,    43,    -1,    45,    -1,    47,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    16,    17,    -1,    -1,    -1,    -1,    49,    -1,    -1,
      -1,    -1,    -1,    -1,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    16,    17,
      -1,    -1,    -1,    -1,    49,    -1,    -1,    -1,    -1,    -1,
      -1,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    16,    17,    -1,    -1,    -1,
      -1,    49,    -1,    -1,    -1,    -1,    -1,    -1,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    16,    17,    -1,    -1,    -1,    -1,    49,    -1,
      -1,    -1,    -1,    -1,    -1,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    16,
      17,    -1,    -1,    -1,    -1,    49,    -1,    -1,    -1,    -1,
      -1,    -1,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    16,    17,    -1,    -1,
      -1,    48,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    16,    17,    -1,    -1,    -1,    48,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      -1,    44,    16,    17,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    -1,
      44,    16,    17,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    16,    44,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    -1,    42,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    -1,    42,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    -1,
      -1,    -1,    42
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    54,    55,     0,     1,     3,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    14,    15,    18,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    30,    43,    45,
      47,    56,    57,    58,    60,    63,    69,    70,    71,    72,
      74,    75,    76,    77,    78,    49,    43,    43,    43,    49,
      49,    28,    28,    49,    75,    28,    28,    58,    45,    66,
      28,    45,    75,    75,    27,    79,    80,    75,    81,    28,
      47,    16,    17,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    49,    43,    47,
      75,    75,    73,    75,    43,    49,    41,    45,    47,    67,
      19,    41,    49,    79,    44,    51,    46,    50,    48,    50,
      41,    49,    48,    75,    75,    75,    75,    75,    75,    75,
      75,    75,    75,    75,    75,    75,    75,    75,    75,    81,
      75,    44,    44,    49,    28,    61,    62,    75,    27,    64,
      65,    75,    46,    57,    68,    69,    66,    75,    46,    75,
      80,    75,    75,    44,    48,    66,    66,    73,    51,    44,
      50,    49,    51,    46,    50,    48,    49,    49,     4,    49,
      28,    58,    59,    51,    62,    59,    49,    65,    66,    73,
      47,    59,    44,    48,    66,    66
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    53,    54,    55,    55,    56,    56,    56,    56,    57,
      57,    57,    57,    57,    58,    58,    58,    58,    58,    58,
      59,    59,    59,    60,    61,    61,    61,    62,    63,    64,
      64,    65,    66,    67,    67,    68,    68,    69,    69,    69,
      69,    69,    69,    69,    69,    69,    69,    70,    70,    71,
      72,    73,    73,    74,    75,    75,    75,    75,    75,    75,
      75,    75,    75,    75,    75,    75,    75,    75,    75,    75,
      75,    75,    76,    76,    76,    77,    77,    77,    77,    77,
      77,    77,    77,    77,    77,    77,    78,    79,    79,    80,
      81,    81,    81
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     0,     2,     1,     1,     1,     1,     3,
       5,     3,     5,     5,     1,     1,     1,     1,     1,     3,
       1,     1,     3,     8,     0,     1,     3,     3,     6,     1,
       3,     3,     3,     0,     2,     1,     1,     2,     1,     1,
       1,     3,     2,     2,     2,     1,     2,     5,     7,     5,
       9,     0,     1,     4,     1,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     2,     1,     4,     4,     1,     1,     1,     1,     1,
       1,     3,     5,     3,     1,     4,     3,     1,     3,     3,
       0,     1,     3
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
      char const *yyp = yystr;
      for (;;)
        switch (*++yyp)
          {
          case '\'':
          case ',':
            goto do_not_strip_quotes;

          case '\\':
            if (*++yyp != '\\')
              goto do_not_strip_quotes;
            else
              goto append;

          append:
          default:
            if (yyres)
              yyres[yyn] = *yyp;
            yyn++;
            break;

          case '"':
            if (yyres)
              yyres[yyn] = '\0';
            return yyn;
          }
    do_not_strip_quotes: ;
    }

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: top_level_list  */
#line 110 "src/parser.y"
        { DERIV("program -> top_level_list"); ast_root = (yyvsp[0].node); (yyval.node) = (yyvsp[0].node); }
#line 1645 "build/parser.tab.c"
    break;

  case 3: /* top_level_list: %empty  */
#line 115 "src/parser.y"
        { DERIV("top_level_list -> epsilon");
          (yyval.node) = ast_new_node(NODE_PROGRAM, yylineno); }
#line 1652 "build/parser.tab.c"
    break;

  case 4: /* top_level_list: top_level_list top_level_item  */
#line 118 "src/parser.y"
        { DERIV("top_level_list -> top_level_list top_level_item");
          ast_add_child((yyvsp[-1].node), (yyvsp[0].node)); (yyval.node) = (yyvsp[-1].node); }
#line 1659 "build/parser.tab.c"
    break;

  case 5: /* top_level_item: var_decl  */
#line 123 "src/parser.y"
                    { DERIV("top_level_item -> var_decl"); (yyval.node) = (yyvsp[0].node); }
#line 1665 "build/parser.tab.c"
    break;

  case 6: /* top_level_item: fun_decl  */
#line 124 "src/parser.y"
                    { DERIV("top_level_item -> fun_decl"); (yyval.node) = (yyvsp[0].node); }
#line 1671 "build/parser.tab.c"
    break;

  case 7: /* top_level_item: type_decl  */
#line 125 "src/parser.y"
                    { DERIV("top_level_item -> type_decl"); (yyval.node) = (yyvsp[0].node); }
#line 1677 "build/parser.tab.c"
    break;

  case 8: /* top_level_item: stmt  */
#line 126 "src/parser.y"
                    { DERIV("top_level_item -> stmt"); (yyval.node) = (yyvsp[0].node); }
#line 1683 "build/parser.tab.c"
    break;

  case 9: /* var_decl: type_spec IDENTIFIER SEMICOLON  */
#line 135 "src/parser.y"
        { DERIV("var_decl -> type_spec ID ;");
          (yyval.node) = ast_new_node(NODE_VAR_DECL, yylineno);
          ast_add_child((yyval.node), (yyvsp[-2].node));
          ast_add_child((yyval.node), ast_new_str(NODE_IDENTIFIER, (yyvsp[-1].sval), yylineno)); }
#line 1692 "build/parser.tab.c"
    break;

  case 10: /* var_decl: type_spec IDENTIFIER OP_ASSIGN expr SEMICOLON  */
#line 140 "src/parser.y"
        { DERIV("var_decl -> type_spec ID = expr ;");
          (yyval.node) = ast_new_node(NODE_VAR_DECL, yylineno);
          ast_add_child((yyval.node), (yyvsp[-4].node));
          ast_add_child((yyval.node), ast_new_str(NODE_IDENTIFIER, (yyvsp[-3].sval), yylineno));
          ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 1702 "build/parser.tab.c"
    break;

  case 11: /* var_decl: IDENTIFIER IDENTIFIER SEMICOLON  */
#line 146 "src/parser.y"
        { DERIV("var_decl -> ID(type) ID ;");
          (yyval.node) = ast_new_node(NODE_VAR_DECL, yylineno);
          ast_add_child((yyval.node), ast_new_str(NODE_TYPE_SPEC, (yyvsp[-2].sval), yylineno));
          ast_add_child((yyval.node), ast_new_str(NODE_IDENTIFIER, (yyvsp[-1].sval), yylineno)); }
#line 1711 "build/parser.tab.c"
    break;

  case 12: /* var_decl: IDENTIFIER IDENTIFIER OP_ASSIGN expr SEMICOLON  */
#line 151 "src/parser.y"
        { DERIV("var_decl -> ID(type) ID = expr ;");
          (yyval.node) = ast_new_node(NODE_VAR_DECL, yylineno);
          ast_add_child((yyval.node), ast_new_str(NODE_TYPE_SPEC, (yyvsp[-4].sval), yylineno));
          ast_add_child((yyval.node), ast_new_str(NODE_IDENTIFIER, (yyvsp[-3].sval), yylineno));
          ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 1721 "build/parser.tab.c"
    break;

  case 13: /* var_decl: KW_LET IDENTIFIER OP_ASSIGN expr SEMICOLON  */
#line 157 "src/parser.y"
        { DERIV("var_decl -> let ID = expr ;");
          (yyval.node) = ast_new_node(NODE_LET_DECL, yylineno);
          ast_add_child((yyval.node), ast_new_str(NODE_IDENTIFIER, (yyvsp[-3].sval), yylineno));
          ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 1730 "build/parser.tab.c"
    break;

  case 14: /* type_spec: KW_INT  */
#line 168 "src/parser.y"
        { DERIV("type_spec -> int"); (yyval.node) = ast_new_str(NODE_TYPE_SPEC, "int", yylineno); }
#line 1736 "build/parser.tab.c"
    break;

  case 15: /* type_spec: KW_FLOAT  */
#line 170 "src/parser.y"
        { DERIV("type_spec -> float"); (yyval.node) = ast_new_str(NODE_TYPE_SPEC, "float", yylineno); }
#line 1742 "build/parser.tab.c"
    break;

  case 16: /* type_spec: KW_BOOL  */
#line 172 "src/parser.y"
        { DERIV("type_spec -> bool"); (yyval.node) = ast_new_str(NODE_TYPE_SPEC, "bool", yylineno); }
#line 1748 "build/parser.tab.c"
    break;

  case 17: /* type_spec: KW_STRING  */
#line 174 "src/parser.y"
        { DERIV("type_spec -> string"); (yyval.node) = ast_new_str(NODE_TYPE_SPEC, "string", yylineno); }
#line 1754 "build/parser.tab.c"
    break;

  case 18: /* type_spec: KW_DICT  */
#line 176 "src/parser.y"
        { DERIV("type_spec -> dict"); (yyval.node) = ast_new_str(NODE_TYPE_SPEC, "dict", yylineno); }
#line 1760 "build/parser.tab.c"
    break;

  case 19: /* type_spec: type_spec LBRACKET RBRACKET  */
#line 178 "src/parser.y"
        { DERIV("type_spec -> type_spec []");
          (yyval.node) = ast_new_node(NODE_ARRAY_TYPE, yylineno);
          ast_add_child((yyval.node), (yyvsp[-2].node)); }
#line 1768 "build/parser.tab.c"
    break;

  case 20: /* full_type: type_spec  */
#line 186 "src/parser.y"
        { DERIV("full_type -> type_spec"); (yyval.node) = (yyvsp[0].node); }
#line 1774 "build/parser.tab.c"
    break;

  case 21: /* full_type: IDENTIFIER  */
#line 188 "src/parser.y"
        { DERIV("full_type -> IDENTIFIER");
          (yyval.node) = ast_new_str(NODE_TYPE_SPEC, (yyvsp[0].sval), yylineno); }
#line 1781 "build/parser.tab.c"
    break;

  case 22: /* full_type: IDENTIFIER LBRACKET RBRACKET  */
#line 191 "src/parser.y"
        { DERIV("full_type -> IDENTIFIER []");
          (yyval.node) = ast_new_node(NODE_ARRAY_TYPE, yylineno);
          ast_add_child((yyval.node), ast_new_str(NODE_TYPE_SPEC, (yyvsp[-2].sval), yylineno)); }
#line 1789 "build/parser.tab.c"
    break;

  case 23: /* fun_decl: KW_FUN IDENTIFIER LPAREN param_list RPAREN COLON full_type block  */
#line 199 "src/parser.y"
        { DERIV("fun_decl -> fun ID ( params ) : type block");
          (yyval.node) = ast_new_node(NODE_FUN_DECL, yylineno);
          ast_add_child((yyval.node), ast_new_str(NODE_IDENTIFIER, (yyvsp[-6].sval), yylineno));
          ast_add_child((yyval.node), (yyvsp[-4].node));
          ast_add_child((yyval.node), (yyvsp[-1].node));
          ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1800 "build/parser.tab.c"
    break;

  case 24: /* param_list: %empty  */
#line 209 "src/parser.y"
        { DERIV("param_list -> epsilon");
          (yyval.node) = ast_new_node(NODE_PARAM_LIST, yylineno); }
#line 1807 "build/parser.tab.c"
    break;

  case 25: /* param_list: param  */
#line 212 "src/parser.y"
        { DERIV("param_list -> param");
          (yyval.node) = ast_new_node(NODE_PARAM_LIST, yylineno);
          ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1815 "build/parser.tab.c"
    break;

  case 26: /* param_list: param_list COMMA param  */
#line 216 "src/parser.y"
        { DERIV("param_list -> param_list , param");
          ast_add_child((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = (yyvsp[-2].node); }
#line 1822 "build/parser.tab.c"
    break;

  case 27: /* param: IDENTIFIER COLON full_type  */
#line 222 "src/parser.y"
        { DERIV("param -> ID : full_type");
          (yyval.node) = ast_new_node(NODE_PARAM, yylineno);
          ast_add_child((yyval.node), ast_new_str(NODE_IDENTIFIER, (yyvsp[-2].sval), yylineno));
          ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1831 "build/parser.tab.c"
    break;

  case 28: /* type_decl: KW_TYPE IDENTIFIER LBRACE type_field_list RBRACE SEMICOLON  */
#line 231 "src/parser.y"
        { DERIV("type_decl -> type ID { fields } ;");
          (yyval.node) = ast_new_node(NODE_TYPE_DECL, yylineno);
          ast_add_child((yyval.node), ast_new_str(NODE_IDENTIFIER, (yyvsp[-4].sval), yylineno));
          ast_add_child((yyval.node), (yyvsp[-2].node)); }
#line 1840 "build/parser.tab.c"
    break;

  case 29: /* type_field_list: type_field  */
#line 239 "src/parser.y"
        { DERIV("type_field_list -> type_field");
          (yyval.node) = ast_new_node(NODE_ARG_LIST, yylineno);
          ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1848 "build/parser.tab.c"
    break;

  case 30: /* type_field_list: type_field_list COMMA type_field  */
#line 243 "src/parser.y"
        { DERIV("type_field_list -> type_field_list , type_field");
          ast_add_child((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = (yyvsp[-2].node); }
#line 1855 "build/parser.tab.c"
    break;

  case 31: /* type_field: STRING_LITERAL COLON full_type  */
#line 249 "src/parser.y"
        { DERIV("type_field -> STRING : full_type");
          (yyval.node) = ast_new_node(NODE_TYPE_FIELD, yylineno);
          ast_add_child((yyval.node), ast_new_str(NODE_STRING_LITERAL, (yyvsp[-2].sval), yylineno));
          ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1864 "build/parser.tab.c"
    break;

  case 32: /* block: LBRACE block_item_list RBRACE  */
#line 258 "src/parser.y"
        { DERIV("block -> { block_item_list }");
          (yyval.node) = (yyvsp[-1].node); }
#line 1871 "build/parser.tab.c"
    break;

  case 33: /* block_item_list: %empty  */
#line 264 "src/parser.y"
        { DERIV("block_item_list -> epsilon");
          (yyval.node) = ast_new_node(NODE_BLOCK, yylineno); }
#line 1878 "build/parser.tab.c"
    break;

  case 34: /* block_item_list: block_item_list block_item  */
#line 267 "src/parser.y"
        { DERIV("block_item_list -> block_item_list block_item");
          ast_add_child((yyvsp[-1].node), (yyvsp[0].node)); (yyval.node) = (yyvsp[-1].node); }
#line 1885 "build/parser.tab.c"
    break;

  case 35: /* block_item: var_decl  */
#line 272 "src/parser.y"
                    { DERIV("block_item -> var_decl"); (yyval.node) = (yyvsp[0].node); }
#line 1891 "build/parser.tab.c"
    break;

  case 36: /* block_item: stmt  */
#line 273 "src/parser.y"
                    { DERIV("block_item -> stmt"); (yyval.node) = (yyvsp[0].node); }
#line 1897 "build/parser.tab.c"
    break;

  case 37: /* stmt: expr SEMICOLON  */
#line 279 "src/parser.y"
        { DERIV("stmt -> expr ;");
          (yyval.node) = ast_new_node(NODE_EXPR_STMT, yylineno);
          ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 1905 "build/parser.tab.c"
    break;

  case 38: /* stmt: if_stmt  */
#line 282 "src/parser.y"
                    { DERIV("stmt -> if_stmt"); (yyval.node) = (yyvsp[0].node); }
#line 1911 "build/parser.tab.c"
    break;

  case 39: /* stmt: while_stmt  */
#line 283 "src/parser.y"
                    { DERIV("stmt -> while_stmt"); (yyval.node) = (yyvsp[0].node); }
#line 1917 "build/parser.tab.c"
    break;

  case 40: /* stmt: for_stmt  */
#line 284 "src/parser.y"
                    { DERIV("stmt -> for_stmt"); (yyval.node) = (yyvsp[0].node); }
#line 1923 "build/parser.tab.c"
    break;

  case 41: /* stmt: KW_RETURN expr SEMICOLON  */
#line 286 "src/parser.y"
        { DERIV("stmt -> return expr ;");
          (yyval.node) = ast_new_node(NODE_RETURN_STMT, yylineno);
          ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 1931 "build/parser.tab.c"
    break;

  case 42: /* stmt: KW_RETURN SEMICOLON  */
#line 290 "src/parser.y"
        { DERIV("stmt -> return ;");
          (yyval.node) = ast_new_node(NODE_RETURN_STMT, yylineno); }
#line 1938 "build/parser.tab.c"
    break;

  case 43: /* stmt: KW_BREAK SEMICOLON  */
#line 293 "src/parser.y"
        { DERIV("stmt -> break ;");
          (yyval.node) = ast_new_node(NODE_BREAK_STMT, yylineno); }
#line 1945 "build/parser.tab.c"
    break;

  case 44: /* stmt: KW_CONTINUE SEMICOLON  */
#line 296 "src/parser.y"
        { DERIV("stmt -> continue ;");
          (yyval.node) = ast_new_node(NODE_CONTINUE_STMT, yylineno); }
#line 1952 "build/parser.tab.c"
    break;

  case 45: /* stmt: try_except_stmt  */
#line 299 "src/parser.y"
        { DERIV("stmt -> try_except_stmt"); (yyval.node) = (yyvsp[0].node); }
#line 1958 "build/parser.tab.c"
    break;

  case 46: /* stmt: error SEMICOLON  */
#line 301 "src/parser.y"
        { DERIV("stmt -> error ;  [error recovery]");
          (yyval.node) = ast_new_node(NODE_ERROR, yylineno);
          yyerrok; }
#line 1966 "build/parser.tab.c"
    break;

  case 47: /* if_stmt: KW_IF LPAREN expr RPAREN block  */
#line 309 "src/parser.y"
        { DERIV("if_stmt -> if ( expr ) block");
          (yyval.node) = ast_new_node(NODE_IF_STMT, yylineno);
          ast_add_child((yyval.node), (yyvsp[-2].node));
          ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1975 "build/parser.tab.c"
    break;

  case 48: /* if_stmt: KW_IF LPAREN expr RPAREN block KW_ELSE block  */
#line 314 "src/parser.y"
        { DERIV("if_stmt -> if ( expr ) block else block");
          (yyval.node) = ast_new_node(NODE_IF_ELSE_STMT, yylineno);
          ast_add_child((yyval.node), (yyvsp[-4].node));
          ast_add_child((yyval.node), (yyvsp[-2].node));
          ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1985 "build/parser.tab.c"
    break;

  case 49: /* while_stmt: KW_WHILE LPAREN expr RPAREN block  */
#line 324 "src/parser.y"
        { DERIV("while_stmt -> while ( expr ) block");
          (yyval.node) = ast_new_node(NODE_WHILE_STMT, yylineno);
          ast_add_child((yyval.node), (yyvsp[-2].node));
          ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1994 "build/parser.tab.c"
    break;

  case 50: /* for_stmt: KW_FOR LPAREN opt_expr SEMICOLON opt_expr SEMICOLON opt_expr RPAREN block  */
#line 333 "src/parser.y"
        { DERIV("for_stmt -> for ( opt_expr ; opt_expr ; opt_expr ) block");
          (yyval.node) = ast_new_node(NODE_FOR_STMT, yylineno);
          ast_add_child((yyval.node), (yyvsp[-6].node));
          ast_add_child((yyval.node), (yyvsp[-4].node));
          ast_add_child((yyval.node), (yyvsp[-2].node));
          ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 2005 "build/parser.tab.c"
    break;

  case 51: /* opt_expr: %empty  */
#line 343 "src/parser.y"
        { DERIV("opt_expr -> epsilon");
          (yyval.node) = ast_new_node(NODE_EMPTY, yylineno); }
#line 2012 "build/parser.tab.c"
    break;

  case 52: /* opt_expr: expr  */
#line 346 "src/parser.y"
        { DERIV("opt_expr -> expr"); (yyval.node) = (yyvsp[0].node); }
#line 2018 "build/parser.tab.c"
    break;

  case 53: /* try_except_stmt: KW_TRY block KW_EXCEPT block  */
#line 352 "src/parser.y"
        { DERIV("try_except -> try block except block");
          (yyval.node) = ast_new_node(NODE_TRY_EXCEPT_STMT, yylineno);
          ast_add_child((yyval.node), (yyvsp[-2].node));
          ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 2027 "build/parser.tab.c"
    break;

  case 54: /* expr: postfix_expr  */
#line 361 "src/parser.y"
        { DERIV("expr -> postfix_expr"); (yyval.node) = (yyvsp[0].node); }
#line 2033 "build/parser.tab.c"
    break;

  case 55: /* expr: expr OP_PLUS expr  */
#line 363 "src/parser.y"
        { DERIV("expr -> expr + expr"); (yyval.node) = ast_new_binop("+", (yyvsp[-2].node), (yyvsp[0].node), yylineno); }
#line 2039 "build/parser.tab.c"
    break;

  case 56: /* expr: expr OP_MINUS expr  */
#line 365 "src/parser.y"
        { DERIV("expr -> expr - expr"); (yyval.node) = ast_new_binop("-", (yyvsp[-2].node), (yyvsp[0].node), yylineno); }
#line 2045 "build/parser.tab.c"
    break;

  case 57: /* expr: expr OP_MUL expr  */
#line 367 "src/parser.y"
        { DERIV("expr -> expr * expr"); (yyval.node) = ast_new_binop("*", (yyvsp[-2].node), (yyvsp[0].node), yylineno); }
#line 2051 "build/parser.tab.c"
    break;

  case 58: /* expr: expr OP_DIV expr  */
#line 369 "src/parser.y"
        { DERIV("expr -> expr / expr"); (yyval.node) = ast_new_binop("/", (yyvsp[-2].node), (yyvsp[0].node), yylineno); }
#line 2057 "build/parser.tab.c"
    break;

  case 59: /* expr: expr OP_MOD expr  */
#line 371 "src/parser.y"
        { DERIV("expr -> expr % expr"); (yyval.node) = ast_new_binop("%", (yyvsp[-2].node), (yyvsp[0].node), yylineno); }
#line 2063 "build/parser.tab.c"
    break;

  case 60: /* expr: expr OP_POW expr  */
#line 373 "src/parser.y"
        { DERIV("expr -> expr ** expr"); (yyval.node) = ast_new_binop("**", (yyvsp[-2].node), (yyvsp[0].node), yylineno); }
#line 2069 "build/parser.tab.c"
    break;

  case 61: /* expr: expr OP_CONCAT expr  */
#line 375 "src/parser.y"
        { DERIV("expr -> expr ++ expr"); (yyval.node) = ast_new_binop("++", (yyvsp[-2].node), (yyvsp[0].node), yylineno); }
#line 2075 "build/parser.tab.c"
    break;

  case 62: /* expr: expr OP_LT expr  */
#line 377 "src/parser.y"
        { DERIV("expr -> expr < expr"); (yyval.node) = ast_new_binop("<", (yyvsp[-2].node), (yyvsp[0].node), yylineno); }
#line 2081 "build/parser.tab.c"
    break;

  case 63: /* expr: expr OP_GT expr  */
#line 379 "src/parser.y"
        { DERIV("expr -> expr > expr"); (yyval.node) = ast_new_binop(">", (yyvsp[-2].node), (yyvsp[0].node), yylineno); }
#line 2087 "build/parser.tab.c"
    break;

  case 64: /* expr: expr OP_LE expr  */
#line 381 "src/parser.y"
        { DERIV("expr -> expr <= expr"); (yyval.node) = ast_new_binop("<=", (yyvsp[-2].node), (yyvsp[0].node), yylineno); }
#line 2093 "build/parser.tab.c"
    break;

  case 65: /* expr: expr OP_GE expr  */
#line 383 "src/parser.y"
        { DERIV("expr -> expr >= expr"); (yyval.node) = ast_new_binop(">=", (yyvsp[-2].node), (yyvsp[0].node), yylineno); }
#line 2099 "build/parser.tab.c"
    break;

  case 66: /* expr: expr OP_EQ expr  */
#line 385 "src/parser.y"
        { DERIV("expr -> expr == expr"); (yyval.node) = ast_new_binop("==", (yyvsp[-2].node), (yyvsp[0].node), yylineno); }
#line 2105 "build/parser.tab.c"
    break;

  case 67: /* expr: expr OP_NE expr  */
#line 387 "src/parser.y"
        { DERIV("expr -> expr != expr"); (yyval.node) = ast_new_binop("!=", (yyvsp[-2].node), (yyvsp[0].node), yylineno); }
#line 2111 "build/parser.tab.c"
    break;

  case 68: /* expr: expr KW_AND expr  */
#line 389 "src/parser.y"
        { DERIV("expr -> expr and expr"); (yyval.node) = ast_new_binop("and", (yyvsp[-2].node), (yyvsp[0].node), yylineno); }
#line 2117 "build/parser.tab.c"
    break;

  case 69: /* expr: expr KW_OR expr  */
#line 391 "src/parser.y"
        { DERIV("expr -> expr or expr"); (yyval.node) = ast_new_binop("or", (yyvsp[-2].node), (yyvsp[0].node), yylineno); }
#line 2123 "build/parser.tab.c"
    break;

  case 70: /* expr: expr OP_ASSIGN expr  */
#line 393 "src/parser.y"
        { DERIV("expr -> expr = expr");
          (yyval.node) = ast_new_node(NODE_ASSIGN_EXPR, yylineno);
          (yyval.node)->val.sval = strdup("=");
          ast_add_child((yyval.node), (yyvsp[-2].node));
          ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 2133 "build/parser.tab.c"
    break;

  case 71: /* expr: OP_MINUS expr  */
#line 399 "src/parser.y"
        { DERIV("expr -> - expr"); (yyval.node) = ast_new_unop("-", (yyvsp[0].node), yylineno); }
#line 2139 "build/parser.tab.c"
    break;

  case 72: /* postfix_expr: primary  */
#line 405 "src/parser.y"
        { DERIV("postfix_expr -> primary"); (yyval.node) = (yyvsp[0].node); }
#line 2145 "build/parser.tab.c"
    break;

  case 73: /* postfix_expr: postfix_expr LPAREN arg_list RPAREN  */
#line 407 "src/parser.y"
        { DERIV("postfix_expr -> postfix_expr ( arg_list )");
          (yyval.node) = ast_new_node(NODE_CALL_EXPR, yylineno);
          ast_add_child((yyval.node), (yyvsp[-3].node));
          ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 2154 "build/parser.tab.c"
    break;

  case 74: /* postfix_expr: postfix_expr LBRACKET expr RBRACKET  */
#line 412 "src/parser.y"
        { DERIV("postfix_expr -> postfix_expr [ expr ]");
          (yyval.node) = ast_new_node(NODE_INDEX_EXPR, yylineno);
          ast_add_child((yyval.node), (yyvsp[-3].node));
          ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 2163 "build/parser.tab.c"
    break;

  case 75: /* primary: INT_LITERAL  */
#line 423 "src/parser.y"
        { DERIV("primary -> INT_LITERAL"); (yyval.node) = ast_new_int((yyvsp[0].ival), yylineno); }
#line 2169 "build/parser.tab.c"
    break;

  case 76: /* primary: FLOAT_LITERAL  */
#line 425 "src/parser.y"
        { DERIV("primary -> FLOAT_LITERAL"); (yyval.node) = ast_new_float((yyvsp[0].fval), yylineno); }
#line 2175 "build/parser.tab.c"
    break;

  case 77: /* primary: STRING_LITERAL  */
#line 427 "src/parser.y"
        { DERIV("primary -> STRING_LITERAL"); (yyval.node) = ast_new_str(NODE_STRING_LITERAL, (yyvsp[0].sval), yylineno); }
#line 2181 "build/parser.tab.c"
    break;

  case 78: /* primary: KW_TRUE  */
#line 429 "src/parser.y"
        { DERIV("primary -> true"); (yyval.node) = ast_new_bool(1, yylineno); }
#line 2187 "build/parser.tab.c"
    break;

  case 79: /* primary: KW_FALSE  */
#line 431 "src/parser.y"
        { DERIV("primary -> false"); (yyval.node) = ast_new_bool(0, yylineno); }
#line 2193 "build/parser.tab.c"
    break;

  case 80: /* primary: IDENTIFIER  */
#line 433 "src/parser.y"
        { DERIV("primary -> IDENTIFIER"); (yyval.node) = ast_new_str(NODE_IDENTIFIER, (yyvsp[0].sval), yylineno); }
#line 2199 "build/parser.tab.c"
    break;

  case 81: /* primary: LPAREN expr RPAREN  */
#line 435 "src/parser.y"
        { DERIV("primary -> ( expr )"); (yyval.node) = (yyvsp[-1].node); }
#line 2205 "build/parser.tab.c"
    break;

  case 82: /* primary: KW_NEW type_spec LBRACKET expr RBRACKET  */
#line 437 "src/parser.y"
        { DERIV("primary -> new type_spec [ expr ]");
          (yyval.node) = ast_new_node(NODE_NEW_ARRAY_EXPR, yylineno);
          ast_add_child((yyval.node), (yyvsp[-3].node));
          ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 2214 "build/parser.tab.c"
    break;

  case 83: /* primary: LBRACKET arg_list RBRACKET  */
#line 442 "src/parser.y"
        { DERIV("primary -> [ arg_list ]");
          (yyval.node) = ast_new_node(NODE_ARRAY_LITERAL, yylineno);
          ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 2222 "build/parser.tab.c"
    break;

  case 84: /* primary: dict_literal  */
#line 446 "src/parser.y"
        { DERIV("primary -> dict_literal"); (yyval.node) = (yyvsp[0].node); }
#line 2228 "build/parser.tab.c"
    break;

  case 85: /* primary: IDENTIFIER LBRACE dict_entry_list RBRACE  */
#line 448 "src/parser.y"
        { DERIV("primary -> IDENTIFIER { dict_entry_list }  [type instantiation]");
          (yyval.node) = ast_new_node(NODE_TYPE_INST, yylineno);
          ast_add_child((yyval.node), ast_new_str(NODE_IDENTIFIER, (yyvsp[-3].sval), yylineno));
          ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 2237 "build/parser.tab.c"
    break;

  case 86: /* dict_literal: LBRACE dict_entry_list RBRACE  */
#line 457 "src/parser.y"
        { DERIV("dict_literal -> { dict_entry_list }");
          (yyval.node) = ast_new_node(NODE_DICT_LITERAL, yylineno);
          ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 2245 "build/parser.tab.c"
    break;

  case 87: /* dict_entry_list: dict_entry  */
#line 464 "src/parser.y"
        { DERIV("dict_entry_list -> dict_entry");
          (yyval.node) = ast_new_node(NODE_ARG_LIST, yylineno);
          ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 2253 "build/parser.tab.c"
    break;

  case 88: /* dict_entry_list: dict_entry_list COMMA dict_entry  */
#line 468 "src/parser.y"
        { DERIV("dict_entry_list -> dict_entry_list , dict_entry");
          ast_add_child((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = (yyvsp[-2].node); }
#line 2260 "build/parser.tab.c"
    break;

  case 89: /* dict_entry: STRING_LITERAL COLON expr  */
#line 474 "src/parser.y"
        { DERIV("dict_entry -> STRING : expr");
          (yyval.node) = ast_new_node(NODE_DICT_ENTRY, yylineno);
          ast_add_child((yyval.node), ast_new_str(NODE_STRING_LITERAL, (yyvsp[-2].sval), yylineno));
          ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 2269 "build/parser.tab.c"
    break;

  case 90: /* arg_list: %empty  */
#line 483 "src/parser.y"
        { DERIV("arg_list -> epsilon");
          (yyval.node) = ast_new_node(NODE_ARG_LIST, yylineno); }
#line 2276 "build/parser.tab.c"
    break;

  case 91: /* arg_list: expr  */
#line 486 "src/parser.y"
        { DERIV("arg_list -> expr");
          (yyval.node) = ast_new_node(NODE_ARG_LIST, yylineno);
          ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 2284 "build/parser.tab.c"
    break;

  case 92: /* arg_list: arg_list COMMA expr  */
#line 490 "src/parser.y"
        { DERIV("arg_list -> arg_list , expr");
          ast_add_child((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = (yyvsp[-2].node); }
#line 2291 "build/parser.tab.c"
    break;


#line 2295 "build/parser.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 494 "src/parser.y"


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
