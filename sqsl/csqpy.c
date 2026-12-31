/* A Bison parser, made by GNU Bison 3.0.4.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015 Free Software Foundation, Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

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

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "3.0.4"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1


/* Substitute the variable and function names.  */
#define yyparse         csqpyparse
#define yylex           csqpylex
#define yyerror         csqpyerror
#define yydebug         csqpydebug
#define yynerrs         csqpynerrs

#define yylval          csqpylval
#define yychar          csqpychar

/* Copy the first part of user declarations.  */
#line 1 "csqpy.y" /* yacc.c:339  */

/*
	CSQPY.y  -  SQSL interpreter parser and scanner

	The 4glWorks application framework
	The Structured Query Scripting Language
	Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)

	Initial release: Mar 00
	Current release: Dec 26

	This library is free software; you can redistribute it and/or
	modify it under the terms of the GNU Lesser General Public
	License as published by the Free Software Foundation; either
	version 2.1 of the License, or (at your option) any later version.

	This library is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
	Lesser General Public License for more details.

	You should have received a copy of the GNU Lesser General Public
	License along with this library; if not, write to the Free Software
	Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
*/

#include "coslc.h"
#include <errno.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include "ccmnc.h"
#include "cfioc.h"
#include "cfnmc.h"
#include "chstc.h"
#include "cexpc.h"
#include "cldpc.h"
#include "crqfc.h"
#include "csqpc.h"
#include "csqec.h"
#include "csqrc.h"
#include "crqxp.h"
#include "crsxc.h"
#include "crxuc.h"
#include "crxcc.h"
#include "crxxp.h"
#include "crxfc.h"
#include "crxoc.h"
#include "crxvc.h"

#ifndef YYBISON
#define yyparse yyparse_sqp     /* just in case we decide to have */
#define yylex yylex_sqp         /* multiple parsers */
#define yyerror yyerror_sqp
#define yyval yyval_sqp
#define yylval yylval_sqp
#define yyvs yyvs_sqp
#define yycheck yycheck_sqp
#define yychar yychar_sqp
#define yylhs yylhs_sqp
#define yylen yylen_sqp
#define yydefred yydefred_sqp
#define yydgoto yydgoto_sqp
#define yysindex yysindex_sqp
#define yyrindex yyrindex_sqp
#define yygindex yygindex_sqp
#define yytable yytable_sqp
#endif

/* bison tends to complain about missing ';' for macros
   at the end of a rule - don't be surprised if you see
   random ';', they are there for a reason!
*/
#define FAIL(e)		{ \
			    status=e; \
			    yyerror(""); \
			    YYERROR; \
			}

#define FAILSYN		{ \
			    yyerror(""); \
			    YYERROR; \
			}

#define FAILCHECK	if (status) \
			{ \
			    yyerror(""); \
			    YYERROR; \
			}

#define FAILTEST(a)	if (status==a) \
			{ \
			    yyerror(""); \
			    YYERROR; \
			}

#define NUMTOKENS (sizeof(tokenlist)/sizeof(tokenlist_t))

/*
** function & reserved words descriptor list
*/
typedef struct tokenlist
{
    char *tl_name;
    int (*tl_func)();
    int tl_type;
    int tl_alttype;
    int tl_parmcount;
    struct tokenlist *tl_next;
} tokenlist_t;

/*
** parser kludges
*/
#define NOOPTION	0x0000
#define STMTHACK	0x0001
#define EXPRHACK	0x0002
#define LASTHACK	0x0004

#define PREPAREHACK	0x0008
#define DMLHACK		0x0010
#define SELECTHACK	0x0020
#define SQLHACK		0x0040
#define FOREACHHACK	0x0080

#define DTHACK		0x0200
#define FUNCHACK	0x0400

#define RESVARHACK	0x0800
#define SAFECOPYHACK	0x1000

#define AGGREGATEHACK	0x2000
#define VALUESHACK	0x4000
#define REJECTHACK	0x8000
#define MULTIASSNHACK	0x10000

/*
** parser and scanner state
*/
TGLOB parserstate_t *pstate;
static int delimident=-1;

static TGLOB int (*thischar)();

#ifdef PUREPARSER
#define BUFSIZE 32768
#define NEXT_STMT	{ \
			    draintokens_sql(); \
			    YYACCEPT; \
			}
#define MARK_STMT	{ \
			    draintokens_sql(); \
			    markend_sql(pstate->ibufp-1); \
			}
#define DRAIN_STMT	{ \
			    draintokens_sql(); \
			}
#else
#define	NEXT_STMT	YYACCEPT;
#define MARK_STMT
#define DRAIN_STMT
#endif

#define STMTPTR(s) (TOKPTR((s)->sqlstart))

/*
** forward declarations
**
** others
*/
static void markend_sql(int c);
static void endstmt_sql();

/*
** parser
*/
#ifdef PUREPARSER
static void draintokens_sql();
static void draintokens_ctrl(int stop_tok);
static int fillbuffer_sql();
static int expthischar_sql();
#endif
static int thischar_sql();
static char *getstring_sql(fgw_tsstype **h);
static char *getvar_sql(fgw_tsstype **hd);
static int getdigits_sql(int base);
static int getfloat_sql(int i, double *f);
static int scanner_sql();
static void yyerror(char *s);
static int yylex();


#line 269 "csqpy.c" /* yacc.c:339  */

# ifndef YY_NULLPTR
#  if defined __cplusplus && 201103L <= __cplusplus
#   define YY_NULLPTR nullptr
#  else
#   define YY_NULLPTR 0
#  endif
# endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif


/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int csqpydebug;
#endif

/* Token type.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    KW_END = 258,
    KW_INSERT = 259,
    KW_SELECT = 260,
    KW_EXECUTE = 261,
    KW_CALL = 262,
    KW_INTO = 263,
    KW_USING = 264,
    KW_FORMAT = 265,
    KW_CNST = 266,
    KW_VAR = 267,
    KW_FNCT = 268,
    KW_FNCS = 269,
    KW_FNCL = 270,
    KW_FNCV = 271,
    KW_FNDP = 272,
    KW_FNDN = 273,
    KW_PFIXFNCT = 274,
    TOK_ERROR = 275,
    KW_XPRTOK = 276,
    KW_LSTTOK = 277,
    KW_VARTOK = 278,
    KW_VASTOK = 279,
    KW_LASTOK = 280,
    KW_BEGIN = 281,
    KW_IMMEDIATE = 282,
    KW_COMPOUND = 283,
    KW_S_END = 284,
    KW_QUIT = 285,
    KW_FOR = 286,
    KW_FOREACH = 287,
    KW_WHILE = 288,
    KW_CLONE = 289,
    KW_PARENT = 290,
    KW_WAIT = 291,
    KW_IF = 292,
    KW_ELIF = 293,
    KW_ELSE = 294,
    KW_FI = 295,
    KW_THEN = 296,
    KW_DO = 297,
    KW_DONE = 298,
    KW_C_END = 299,
    KW_CONTINUE = 300,
    KW_BREAK = 301,
    KW_EXIT = 302,
    KW_DISPLAY = 303,
    KW_LET = 304,
    KW_DISPOSE = 305,
    KW_INVOKE = 306,
    KW_STORE = 307,
    KW_LOAD = 308,
    KW_UNLOAD = 309,
    KW_WHENEVER = 310,
    KW_PIPE = 311,
    KW_APPEND = 312,
    KW_OUTPUT = 313,
    KW_WRITE = 314,
    KW_INPUT = 315,
    KW_READ = 316,
    KW_WIDTH = 317,
    KW_REJECT = 318,
    KW_BLOCKSIZE = 319,
    KW_DELETE = 320,
    KW_UPDATE = 321,
    KW_CREATE = 322,
    KW_PREPARE = 323,
    KW_FREE = 324,
    KW_CONNECT = 325,
    KW_DISCONNECT = 326,
    KW_S_SET = 327,
    KW_CONNECTION = 328,
    KW_AS = 329,
    KW_USER = 330,
    KW_SOURCE = 331,
    KW_CURSOR = 332,
    KW_WITH = 333,
    KW_HOLD = 334,
    KW_SQLTOK = 335,
    KW_PROCEDURE = 336,
    KW_FUNCTION = 337,
    KW_ERROR = 338,
    KW_LOG = 339,
    KW_STOP = 340,
    KW_DEFAULT = 341,
    KW_PLAIN = 342,
    KW_HTML = 343,
    KW_RETURNING = 344,
    KW_IN = 345,
    KW_AGGREGATE = 346,
    KW_AUTOCOMMIT = 347,
    KW_PATTERN = 348,
    KW_EXTRACTOR = 349,
    KW_FROM = 350,
    KW_TO = 351,
    KW_BY = 352,
    KW_DELIMITER = 353,
    KW_BRIEF = 354,
    KW_VERTICAL = 355,
    KW_FULL = 356,
    KW_DELIMITED = 357,
    KW_REGEXP = 358,
    KW_HEADERS = 359,
    KW_REPEAT = 360,
    KW_TEMP = 361,
    KW_SCRATCH = 362,
    KW_EXTERNAL = 363,
    KW_SPLIT = 364,
    KW_COUNT = 365,
    KW_COLUMN = 366,
    KW_PICTURE = 367,
    KW_CASE = 368,
    KW_WHEN = 369,
    KW_IS = 370,
    KW_NULLVALUE = 371,
    KW_BETWEEN = 372,
    KW_MATCHES = 373,
    KW_LIKE = 374,
    KW_ESCAPE = 375,
    KW_KWCAST = 376,
    KW_TYPEINT = 377,
    KW_TYPEFLOAT = 378,
    KW_TYPEDEC = 379,
    KW_TYPEMONEY = 380,
    KW_TYPEDTIME = 381,
    KW_TYPEINTVL = 382,
    KW_TYPEDATE = 383,
    KW_TYPESTRING = 384,
    KW_TYPEBYTE = 385,
    KW_YEAR = 386,
    KW_MONTH = 387,
    KW_DAY = 388,
    KW_HOUR = 389,
    KW_MINUTE = 390,
    KW_SECOND = 391,
    KW_FRACTION = 392,
    KW_ASSIGN = 393,
    KW_OR = 394,
    KW_AND = 395,
    KW_EQ = 396,
    KW_NEQ = 397,
    KW_LEQ = 398,
    KW_GEQ = 399,
    KW_NOT = 400,
    KW_DPIPE = 401,
    KW_OPCAST = 402,
    KW_NEG = 403,
    KW_PLUS = 404,
    KW_UNITS = 405
  };
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED

union YYSTYPE
{
#line 196 "csqpy.y" /* yacc.c:355  */

char		*var;		/* variable names */
tokenlist_t	*fntok;		/* function descriptors */
int 		(*func)();	/* function pointers */
pcode_t		pcode;		/* executable expression code */
instruction_t	instr;		/* intermediate instructions */
instruction_t	*insptr;	/* intermediate instruction pointers */
exprstack_t	stack;		/* expression result */
int 		tstart;		/* token start in source - for sql hacks */
fgw_fdesc	*fd;		/* output statements */

#line 469 "csqpy.c" /* yacc.c:355  */
};

typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE csqpylval;

int csqpyparse (void);



/* Copy the second part of user declarations.  */

#line 486 "csqpy.c" /* yacc.c:358  */

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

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

#ifndef YY_ATTRIBUTE
# if (defined __GNUC__                                               \
      && (2 < __GNUC__ || (__GNUC__ == 2 && 96 <= __GNUC_MINOR__)))  \
     || defined __SUNPRO_C && 0x5110 <= __SUNPRO_C
#  define YY_ATTRIBUTE(Spec) __attribute__(Spec)
# else
#  define YY_ATTRIBUTE(Spec) /* empty */
# endif
#endif

#ifndef YY_ATTRIBUTE_PURE
# define YY_ATTRIBUTE_PURE   YY_ATTRIBUTE ((__pure__))
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# define YY_ATTRIBUTE_UNUSED YY_ATTRIBUTE ((__unused__))
#endif

#if !defined _Noreturn \
     && (!defined __STDC_VERSION__ || __STDC_VERSION__ < 201112)
# if defined _MSC_VER && 1200 <= _MSC_VER
#  define _Noreturn __declspec (noreturn)
# else
#  define _Noreturn YY_ATTRIBUTE ((__noreturn__))
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(E) ((void) (E))
#else
# define YYUSE(E) /* empty */
#endif

#if defined __GNUC__ && 407 <= __GNUC__ * 100 + __GNUC_MINOR__
/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN \
    _Pragma ("GCC diagnostic push") \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")\
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# define YY_IGNORE_MAYBE_UNINITIALIZED_END \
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


#if ! defined yyoverflow || YYERROR_VERBOSE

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
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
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
        YYSIZE_T yynewbytes;                                            \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / sizeof (*yyptr);                          \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, (Count) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYSIZE_T yyi;                         \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  49
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   1581

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  166
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  195
/* YYNRULES -- Number of rules.  */
#define YYNRULES  426
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  815

/* YYTRANSLATE[YYX] -- Symbol number corresponding to YYX as returned
   by yylex, with out-of-bounds checking.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   405

#define YYTRANSLATE(YYX)                                                \
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, without out-of-bounds checking.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,   158,     2,     2,     2,
     160,   161,   152,   151,   159,   150,   162,   153,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,   163,     2,
     144,   141,   146,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,   164,     2,   165,     2,     2,     2,     2,     2,     2,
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
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,   118,   119,   120,   121,   122,   123,   124,
     125,   126,   127,   128,   129,   130,   131,   132,   133,   134,
     135,   136,   137,   138,   139,   140,   142,   143,   145,   147,
     148,   149,   154,   155,   156,   157
};

#if YYDEBUG
  /* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   294,   294,   294,   306,   318,   330,   342,   342,   351,
     351,   376,   390,   390,   416,   416,   442,   443,   443,   479,
     485,   485,   503,   527,   527,   540,   541,   546,   546,   593,
     626,   634,   626,   638,   638,   648,   658,   658,   675,   675,
     685,   686,   687,   688,   689,   690,   692,   693,   695,   696,
     701,   709,   701,   714,   714,   730,   730,   734,   743,   754,
     734,   764,   766,   774,   764,   782,   782,   787,   788,   790,
     791,   798,   801,   803,   807,   808,   812,   816,   827,   831,
     833,   836,   838,   839,   845,   849,   853,   862,   862,   868,
     869,   870,   874,   875,   879,   880,   881,   882,   897,   912,
     916,   920,   922,   923,   927,   931,   935,   939,   944,   946,
     953,   960,   968,   973,   975,   976,   978,   979,   981,   982,
     984,  1009,  1026,  1044,  1045,  1047,  1048,  1050,  1051,  1053,
    1054,  1056,  1057,  1059,  1063,  1071,  1072,  1080,  1080,  1087,
    1093,  1094,  1095,  1096,  1099,  1101,  1102,  1109,  1110,  1111,
    1113,  1115,  1116,  1116,  1127,  1128,  1130,  1131,  1133,  1133,
    1150,  1152,  1153,  1155,  1156,  1158,  1159,  1161,  1161,  1179,
    1180,  1182,  1183,  1185,  1194,  1204,  1205,  1211,  1212,  1219,
    1219,  1235,  1243,  1243,  1251,  1258,  1258,  1273,  1290,  1290,
    1306,  1314,  1322,  1314,  1337,  1339,  1342,  1345,  1348,  1351,
    1355,  1356,  1366,  1374,  1384,  1384,  1391,  1395,  1400,  1403,
    1403,  1414,  1424,  1424,  1440,  1452,  1462,  1467,  1467,  1485,
    1485,  1495,  1507,  1508,  1509,  1511,  1512,  1521,  1522,  1523,
    1525,  1526,  1527,  1529,  1535,  1536,  1536,  1553,  1560,  1579,
    1579,  1581,  1581,  1584,  1585,  1585,  1600,  1603,  1609,  1613,
    1613,  1620,  1620,  1629,  1630,  1632,  1640,  1642,  1649,  1650,
    1656,  1678,  1681,  1701,  1704,  1707,  1711,  1713,  1714,  1716,
    1729,  1740,  1742,  1753,  1755,  1757,  1758,  1767,  1768,  1780,
    1781,  1786,  1787,  1799,  1810,  1820,  1834,  1843,  1843,  1863,
    1870,  1877,  1884,  1891,  1898,  1905,  1905,  1916,  1916,  1927,
    1927,  1938,  1944,  1950,  1963,  1964,  1981,  1992,  1993,  1998,
    1998,  2026,  2034,  2042,  2050,  2062,  2069,  2076,  2083,  2092,
    2099,  2106,  2113,  2120,  2127,  2134,  2136,  2140,  2144,  2149,
    2154,  2158,  2164,  2170,  2174,  2179,  2187,  2228,  2234,  2278,
    2315,  2320,  2330,  2343,  2356,  2365,  2374,  2382,  2395,  2406,
    2406,  2431,  2431,  2455,  2456,  2458,  2466,  2467,  2469,  2474,
    2479,  2483,  2486,  2490,  2495,  2504,  2508,  2516,  2519,  2523,
    2526,  2530,  2533,  2558,  2561,  2564,  2567,  2570,  2573,  2577,
    2578,  2580,  2581,  2583,  2584,  2586,  2586,  2611,  2611,  2619,
    2619,  2644,  2645,  2654,  2657,  2661,  2662,  2664,  2672,  2676,
    2681,  2684,  2693,  2704,  2704,  2720,  2753,  2762,  2769,  2778,
    2781,  2785,  2788,  2792,  2802,  2813,  2816,  2820,  2823,  2827,
    2830,  2834,  2837,  2841,  2842,  2859,  2866
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || 0
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "KW_END", "KW_INSERT", "KW_SELECT",
  "KW_EXECUTE", "KW_CALL", "KW_INTO", "KW_USING", "KW_FORMAT", "KW_CNST",
  "KW_VAR", "KW_FNCT", "KW_FNCS", "KW_FNCL", "KW_FNCV", "KW_FNDP",
  "KW_FNDN", "KW_PFIXFNCT", "TOK_ERROR", "KW_XPRTOK", "KW_LSTTOK",
  "KW_VARTOK", "KW_VASTOK", "KW_LASTOK", "KW_BEGIN", "KW_IMMEDIATE",
  "KW_COMPOUND", "KW_S_END", "KW_QUIT", "KW_FOR", "KW_FOREACH", "KW_WHILE",
  "KW_CLONE", "KW_PARENT", "KW_WAIT", "KW_IF", "KW_ELIF", "KW_ELSE",
  "KW_FI", "KW_THEN", "KW_DO", "KW_DONE", "KW_C_END", "KW_CONTINUE",
  "KW_BREAK", "KW_EXIT", "KW_DISPLAY", "KW_LET", "KW_DISPOSE", "KW_INVOKE",
  "KW_STORE", "KW_LOAD", "KW_UNLOAD", "KW_WHENEVER", "KW_PIPE",
  "KW_APPEND", "KW_OUTPUT", "KW_WRITE", "KW_INPUT", "KW_READ", "KW_WIDTH",
  "KW_REJECT", "KW_BLOCKSIZE", "KW_DELETE", "KW_UPDATE", "KW_CREATE",
  "KW_PREPARE", "KW_FREE", "KW_CONNECT", "KW_DISCONNECT", "KW_S_SET",
  "KW_CONNECTION", "KW_AS", "KW_USER", "KW_SOURCE", "KW_CURSOR", "KW_WITH",
  "KW_HOLD", "KW_SQLTOK", "KW_PROCEDURE", "KW_FUNCTION", "KW_ERROR",
  "KW_LOG", "KW_STOP", "KW_DEFAULT", "KW_PLAIN", "KW_HTML", "KW_RETURNING",
  "KW_IN", "KW_AGGREGATE", "KW_AUTOCOMMIT", "KW_PATTERN", "KW_EXTRACTOR",
  "KW_FROM", "KW_TO", "KW_BY", "KW_DELIMITER", "KW_BRIEF", "KW_VERTICAL",
  "KW_FULL", "KW_DELIMITED", "KW_REGEXP", "KW_HEADERS", "KW_REPEAT",
  "KW_TEMP", "KW_SCRATCH", "KW_EXTERNAL", "KW_SPLIT", "KW_COUNT",
  "KW_COLUMN", "KW_PICTURE", "KW_CASE", "KW_WHEN", "KW_IS", "KW_NULLVALUE",
  "KW_BETWEEN", "KW_MATCHES", "KW_LIKE", "KW_ESCAPE", "KW_KWCAST",
  "KW_TYPEINT", "KW_TYPEFLOAT", "KW_TYPEDEC", "KW_TYPEMONEY",
  "KW_TYPEDTIME", "KW_TYPEINTVL", "KW_TYPEDATE", "KW_TYPESTRING",
  "KW_TYPEBYTE", "KW_YEAR", "KW_MONTH", "KW_DAY", "KW_HOUR", "KW_MINUTE",
  "KW_SECOND", "KW_FRACTION", "KW_ASSIGN", "KW_OR", "KW_AND", "'='",
  "KW_EQ", "KW_NEQ", "'<'", "KW_LEQ", "'>'", "KW_GEQ", "KW_NOT",
  "KW_DPIPE", "'-'", "'+'", "'*'", "'/'", "KW_OPCAST", "KW_NEG", "KW_PLUS",
  "KW_UNITS", "'$'", "','", "'('", "')'", "'.'", "':'", "'['", "']'",
  "$accept", "target", "$@1", "$@2", "stmt", "$@3", "$@4", "$@5", "$@6",
  "stmt1", "$@7", "$@8", "fnproc", "stmt2", "$@9", "$@10", "$@11", "$@12",
  "$@13", "$@14", "done", "elif", "endif", "ctrl", "$@15", "$@16", "$@17",
  "$@18", "$@19", "$@20", "$@21", "$@22", "$@23", "$@24", "$@25", "do",
  "then", "lastok", "lastok1", "fselect", "fsel1", "cursor", "whold",
  "plain", "$@26", "output", "append", "input", "input1", "outfmt",
  "errcl", "del", "exitcl", "connect", "as", "user", "conopt", "con",
  "con1", "src", "sql", "$@27", "psql", "sql1", "select", "destcl",
  "aggcl", "$@28", "agglst", "aglst1", "agasn1", "$@29", "aggas1",
  "aglst2", "agasn2", "aggas2", "$@30", "aggas3", "aggas4", "aggas5",
  "aggas6", "plainsub", "$@31", "assign", "$@32", "assign2", "$@33",
  "$@34", "$@35", "$@36", "assign3", "assign4", "funcl", "retcl",
  "retlist", "$@37", "retl1", "retl2", "$@38", "$@39", "alist", "intocl",
  "dstcl", "$@40", "dstcl1", "$@41", "dstcl2", "dstcl3", "sql2", "dml",
  "newstcl", "into", "$@42", "tmpcon", "usingres", "$@43", "usingagg",
  "$@44", "using", "$@45", "format", "ftype", "@46", "@47", "ftype1",
  "fspec", "headers", "pattern", "patcl", "pat1", "pdel", "pdel1", "pdel2",
  "delesc", "rdel", "reject", "reject1", "reject2", "t_aexp", "t_exp",
  "$@48", "$@49", "$@50", "$@51", "t_exp1", "t_exp2", "t_bexp", "$@52",
  "typecl", "ovarcl", "ovarcl1", "ivarcl", "dvarcl", "ivarcl1", "funcl1",
  "$@53", "$@54", "fncl1", "countcl", "optempty", "flist", "rangecl",
  "qualcl", "castql", "unitcls", "unitcle", "fractcl", "unitcl", "casecl",
  "olcase", "obcase", "lcase", "$@55", "lelse", "$@56", "bcase", "$@57",
  "elsecl", "nullcl", "eqcl", "t_elstc", "t_elist", "t_elst1", "$@58",
  "t_elst2", "t_elst3", "incl", "inlist", "betweencl", "mrexcl", "lrexcl",
  "rrexcl", "escape", "_empty_", "draincl", YY_NULLPTR
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[NUM] -- (External) token number corresponding to the
   (internal) symbol number NUM (which must be that of a token).  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   299,   300,   301,   302,   303,   304,
     305,   306,   307,   308,   309,   310,   311,   312,   313,   314,
     315,   316,   317,   318,   319,   320,   321,   322,   323,   324,
     325,   326,   327,   328,   329,   330,   331,   332,   333,   334,
     335,   336,   337,   338,   339,   340,   341,   342,   343,   344,
     345,   346,   347,   348,   349,   350,   351,   352,   353,   354,
     355,   356,   357,   358,   359,   360,   361,   362,   363,   364,
     365,   366,   367,   368,   369,   370,   371,   372,   373,   374,
     375,   376,   377,   378,   379,   380,   381,   382,   383,   384,
     385,   386,   387,   388,   389,   390,   391,   392,   393,   394,
     395,    61,   396,   397,    60,   398,    62,   399,   400,   401,
      45,    43,    42,    47,   402,   403,   404,   405,    36,    44,
      40,    41,    46,    58,    91,    93
};
# endif

#define YYPACT_NINF -623

#define yypact_value_is_default(Yystate) \
  (!!((Yystate) == (-623)))

#define YYTABLE_NINF -426

#define yytable_value_is_error(Yytable_value) \
  (!!((Yytable_value) == (-426)))

  /* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
     STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     355,  -623,   811,    27,    27,    63,   188,   917,  -623,    60,
    -623,  -623,   -87,   -69,   -65,  -623,   -60,   -60,   917,  -623,
     -45,  -623,  -623,   -21,   917,  1283,  1283,    19,   917,   111,
    1308,  -623,  -623,  -623,   -85,   -58,  -623,   -87,   -14,  -623,
       2,  -623,     4,    16,  -623,  -623,  -623,  -623,  -623,  -623,
    -623,    57,   234,  -623,   126,    60,   -69,   129,   811,   157,
      37,  -623,   794,  -623,  -623,  1283,   811,   584,    45,  -623,
    -623,  -623,   150,  1283,  1023,  1283,  -623,  1283,    35,    35,
      16,  -623,  -623,   129,  1219,    49,   917,   917,   917,  -623,
    -623,    68,  1283,   -81,  -623,  -623,  -623,  -623,  -623,  1283,
    1283,  1283,  1283,  1283,   208,  1283,  1283,  1283,  1283,  1283,
    -623,  -623,  1283,  -623,  1283,  1283,  1283,  1283,  1283,  -623,
     -83,  -623,    25,   811,    56,  -623,  -623,  -623,   359,   204,
     204,   215,   222,   197,   238,   197,  -623,  1537,  -623,   -48,
     -87,  -623,    98,   315,   -36,  -623,  -623,  -623,  -623,  -623,
    -623,  -623,  -623,   170,  -623,  -623,  -623,   900,   269,  -623,
     436,   917,   685,   281,    12,  -623,   344,   625,  -623,  -623,
     129,   146,  -623,  -623,   738,  -623,   178,  -623,  1355,  1355,
    1355,  1355,  1355,  -623,   180,  -623,  -623,  -623,   231,    84,
      84,    91,    91,   408,   596,  1355,   137,   706,   507,   507,
    1355,   287,  -623,  -623,    16,   140,   153,   171,  -623,   811,
     917,  -623,  -623,  -623,  -623,  -623,  -623,  -623,  -623,   442,
     195,   205,  -623,  -623,  -623,  -623,  -623,  -623,  -623,  -623,
    -623,  -623,  -623,   204,  -623,    31,  -623,  -623,   426,  -623,
     710,  1484,   323,  -623,   325,  -623,  -623,  -623,  -623,  -623,
     596,   267,   263,  -623,  1355,   209,  -623,   129,  1283,   253,
    -623,  -623,  1283,  -623,  -623,  -623,  -623,  -623,  -623,  -623,
    -623,  -623,  -623,   584,   584,  -623,  -623,  -623,  -623,   213,
    -623,  -623,   917,  1283,  1283,  -623,  -623,  -623,  1283,  -623,
     811,  -623,  -623,  -623,  -623,   225,     2,   129,  -623,    30,
     408,  -623,  -623,   917,  -623,  -623,  -623,  -623,  -623,  -623,
    -623,  -623,  -623,  -623,  -623,  -623,  -623,  -623,    27,   285,
     917,  1283,   343,   917,  -623,  -623,   307,   310,  -623,   811,
     366,   369,   917,  -623,    27,   392,   295,   811,   316,   314,
     329,   226,   320,    52,   324,   327,   328,  -623,  -623,    27,
    1283,   332,  1079,   351,  -623,   341,  -623,  -623,   339,  -623,
    -623,  -623,  -623,   339,   406,   360,  -623,  -623,  -623,   917,
    -623,   584,  -623,  1283,  -623,   312,  -623,  -623,   345,   431,
     404,  1355,  -623,  -623,   409,  1355,   408,  -623,   353,  -623,
    -623,   439,  -623,  -623,   129,    -8,  1355,  1355,   123,   286,
    -623,   313,    16,   292,  -623,  -623,   319,   317,  -623,   333,
    1283,   129,  -623,  -623,  -623,   360,   360,  -623,  -623,  -623,
     395,  -623,   339,   259,    41,    21,  -623,    20,  -623,   468,
    -623,  1283,   468,  -623,  -623,  -623,   453,   129,  -623,  -623,
    -623,   455,   318,   -87,   396,  -623,   479,  1283,  1283,     9,
    1283,  1283,  1105,   216,  1283,  1283,  1283,  1283,  1283,   393,
     531,  1192,   413,   465,  1355,  1079,   468,   403,  -623,  -623,
      78,  -623,   235,  -623,  -623,  1192,   466,  -623,   468,    20,
    -623,  1355,  1283,  -623,  -623,  1283,  -623,  -623,  -623,  1283,
     451,  -623,   358,   596,   364,   917,  -623,  -623,  -623,  -623,
      37,    30,  -623,   -78,   917,  1355,  -623,   481,  -623,  -623,
     414,  -623,  1283,   468,   506,   444,   421,   467,  -623,   539,
    -623,   235,  -623,  -623,   204,  -623,  -623,   811,  -623,   204,
    -623,   468,  -623,   360,  -623,   468,  1355,   360,   396,  -623,
     811,  -623,  -623,  -623,  -623,  -623,  -623,  -623,   721,   721,
    -623,  -623,   520,  1355,   931,  -623,   522,  1355,  -623,  -623,
     526,   951,  1320,  1330,  1355,  1355,  -623,  -623,  -623,   413,
    1355,   541,  -623,  -623,  -623,   529,  -623,  1283,    38,  -623,
    -623,   221,   545,  -623,   494,  -623,  -623,  -623,  -623,   204,
    1355,  1355,  1355,  1283,  -623,  -623,  -623,   129,   811,  -623,
     408,  -623,  -623,   129,  -623,   811,   468,    51,   360,   545,
     484,  -623,   468,   494,  -623,    27,  -623,  -623,  -623,   811,
    -623,   360,   468,  -623,  -623,   545,  -623,  -623,  1283,  -623,
    -623,  -623,  -623,  -623,  -623,  -623,  -623,  -623,  -623,   102,
     500,  -623,  -623,  1364,   917,   917,  -623,   417,  -623,    50,
    -623,  -623,  -623,  -623,  -623,  1271,  -623,  -623,  -623,   301,
     552,  -623,   482,  -623,   517,  -623,  -623,  1355,  -623,  -623,
     811,   540,   360,  -623,  -623,   540,   560,   360,  -623,  -623,
     433,   586,  -623,  -623,  -623,   339,   570,  1355,  -623,   516,
    -623,  -623,  -623,  -623,  1283,   527,  -623,  -623,   562,   448,
      26,  -623,  -623,  -623,  1355,   513,   468,   360,  -623,  -623,
    -623,  -623,  -623,  -623,  -623,  1283,  1283,  -623,  -623,  -623,
     450,   204,  -623,   204,  -623,  -623,  -623,  -623,    27,  -623,
    -623,  -623,  -623,   360,   468,  1355,  1283,   589,  -623,  -623,
    -623,  -623,  1283,   590,  -623,  -623,  -623,  1283,  1283,  1355,
    1355,  -623,  -623,  -623,  -623,    27,   458,   339,  -623,   103,
    -623,  -623,  -623,   583,    29,    33,  1355,  -623,   267,  1355,
    -623,   240,  -623,  -623,   204,    27,   506,  1283,    29,  -623,
    -623,   483,  -623,  -623,   293,  -623,  -623,  -623,  -623,  -623,
    -623,   811,   542,  -623,  -623,  -623,  -623,  -623,   204,   545,
    1355,  -623,  -623,  -623,  -623,  -623,   811,  -623,  -623,   599,
    -623,  -623,  -623,  -623,  -623
};

  /* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
     Performed when YYTABLE does not specify something else to do.  Zero
     means the default is an error.  */
static const yytype_uint16 yydefact[] =
{
       7,     2,     0,     0,     0,     0,    17,     0,   305,   425,
     354,   353,   425,   408,     0,   349,   425,   425,     0,   355,
       0,   287,   282,     0,     0,     0,     0,     0,     0,   400,
     280,   281,   303,   279,   306,     0,   284,   425,     0,     4,
     397,   399,   425,   425,   337,     5,   335,     6,   182,     1,
      16,     0,     0,     8,    23,   425,     0,     3,     0,     0,
     338,   340,     0,   407,   358,     0,     0,   425,     0,   343,
     356,   342,     0,     0,     0,     0,   317,     0,   301,   302,
     425,   307,   306,     0,   280,   279,     0,     0,     0,   286,
     411,     0,     0,     0,   415,   417,   419,   395,   396,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     297,   295,     0,   309,     0,     0,     0,     0,     0,   283,
       0,   348,     0,     0,     0,   401,   409,   336,     0,   425,
     425,     0,     0,     0,     0,     0,    18,    38,   338,     0,
     425,   359,     0,     0,     0,   373,   374,   375,   376,   377,
     378,   368,   350,     0,   367,   363,   357,     0,     0,   405,
       0,     0,     0,     0,   425,   384,     0,     0,   304,   325,
     406,   315,   316,   421,   290,   393,     0,   318,   320,   322,
     321,   324,   323,   412,     0,   416,   418,   420,   289,   292,
     291,   293,   294,     0,     0,   319,     0,     0,   425,   425,
     314,     0,   402,   403,   425,     0,     0,     0,   398,     0,
       0,   199,   196,   195,   197,   198,   194,   204,   183,     0,
       0,     0,    72,    12,    71,    14,    11,     9,    26,    25,
      20,    19,   426,   425,    46,   425,    48,    40,     0,    24,
       0,   425,     0,    30,     0,   341,   347,   360,   285,   351,
       0,   425,     0,   261,   263,     0,   308,   389,     0,   387,
     382,   288,     0,   383,   380,   392,   299,   394,   422,   326,
     327,   328,   329,   425,   425,   330,   333,   334,   298,   425,
     296,   369,     0,     0,     0,   312,   424,   313,     0,   361,
       0,   339,   346,   344,   345,     0,   214,   184,   191,     0,
       0,   185,   188,     0,   425,   425,   233,   233,    22,    36,
      47,    33,    41,    42,    43,    44,    45,    49,     0,   233,
       0,     0,     0,     0,    28,   230,   233,   233,   233,     0,
       0,     0,   425,   233,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   232,   231,     0,
       0,     0,     0,     0,   233,     0,    39,    89,   425,   233,
      94,    95,   135,   425,     0,   425,   233,   101,    29,     0,
      35,   425,   364,     0,   264,   425,   267,   269,   425,     0,
       0,   385,   381,   379,   425,   391,     0,   331,     0,   365,
     332,     0,   370,   371,   414,     0,   311,   423,     0,     0,
     410,     0,   425,   205,   207,   208,   335,     0,   187,     0,
       0,   190,    13,    73,    15,   425,   425,   425,   425,    50,
     233,   233,   425,   425,   425,     0,    61,   425,   233,   425,
     233,     0,   425,   179,    85,    84,     0,   119,   118,    87,
     177,     0,     0,   425,   425,   200,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   425,     0,   132,     0,   425,     0,   152,    92,
     217,   151,     0,   145,   100,     0,     0,   237,   425,   425,
     352,   268,     0,   266,   270,     0,   265,   272,   262,     0,
       0,   388,     0,     0,     0,     0,   310,   362,   404,   192,
     336,     0,   209,     0,     0,   189,    10,     0,    37,    34,
       0,   233,     0,   425,   425,     0,     0,     0,    74,     0,
      81,     0,    83,    68,   425,    67,    57,     0,    70,   425,
      69,   425,   244,   425,   243,   425,   137,   425,   425,    99,
       0,    86,   201,   204,   178,   202,   204,   181,   425,   425,
     114,   115,     0,   110,     0,   106,     0,   107,   112,   113,
       0,     0,     0,     0,   109,   111,   233,   139,   129,   425,
     130,     0,   131,   133,   122,     0,   229,     0,     0,   235,
     150,     0,   425,   234,   425,   260,   238,   146,   227,   425,
     271,   273,   390,     0,   300,   366,   372,   413,     0,   206,
       0,   211,   212,   186,    21,     0,   425,   425,   425,   425,
     425,    82,   425,   425,    55,     0,    62,    65,   228,     0,
     147,   425,   425,   149,   180,   425,   203,   215,     0,    97,
     117,    98,    96,   104,   102,    90,    91,   103,   105,     0,
     425,   134,   121,     0,     0,     0,   153,   154,   157,   155,
     164,   166,   160,   204,   222,     0,   224,   241,   219,     0,
       0,   246,     0,   108,   425,   275,    31,   386,   193,   210,
       0,   425,   425,    77,    76,   425,     0,   425,    79,   425,
       0,     0,   425,   245,   148,   425,     0,   116,   140,     0,
     142,   144,   239,   143,     0,   425,   123,    93,   279,   279,
       0,   163,   236,   223,   221,   425,   425,   425,   248,   254,
     253,   251,   247,   249,   216,     0,     0,   274,   277,   425,
       0,   425,    75,   425,    80,    78,    56,    58,     0,    66,
     138,    88,   141,   425,   425,   124,     0,   426,   125,   167,
     158,   156,     0,     0,   225,   242,   220,   425,   425,   276,
     278,    32,   213,    51,    53,     0,     0,   425,   240,     0,
     127,   120,   128,   425,   425,   425,   226,   218,   425,   256,
     255,   425,   425,   425,   425,     0,   425,     0,   425,   165,
     169,     0,   168,   172,     0,   171,   175,   159,   162,   161,
     252,     0,     0,   250,   257,    52,    54,    59,   425,   425,
     126,   170,   176,   174,   173,   258,     0,   425,    63,     0,
     259,    60,   425,   136,    64
};

  /* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -623,  -623,  -623,  -623,  -623,  -623,  -623,  -623,  -623,  -623,
    -623,  -623,   495,  -623,  -623,  -623,  -623,  -623,  -623,  -623,
    -623,  -623,  -623,  -623,  -623,  -623,  -623,  -623,  -623,  -623,
    -623,  -623,  -623,  -623,  -623,  -622,   158,  -103,  -290,  -623,
    -623,  -623,    42,  -623,  -623,  -623,  -623,  -623,   230,  -623,
    -623,   105,  -623,  -623,  -623,  -623,  -623,   190,   202,   100,
    -623,  -623,  -623,  -623,  -623,  -343,  -399,  -623,  -623,  -623,
     -28,  -623,  -623,  -623,    28,  -623,  -623,  -623,  -104,   -90,
    -623,  -237,  -623,     7,  -623,  -623,  -623,  -623,  -623,  -623,
    -623,  -623,  -623,   141,  -499,  -623,  -623,   177,  -623,  -623,
    -272,  -623,  -623,  -623,  -623,  -623,  -623,  -623,  -623,    55,
    -209,  -493,  -623,  -390,  -623,  -623,  -623,  -623,  -373,  -623,
    -577,  -623,  -623,  -623,  -623,   -61,  -623,   168,   619,  -623,
     -71,  -623,  -196,  -623,  -623,    87,  -623,  -623,    48,   533,
    -623,  -623,  -623,  -623,   672,     6,   -16,  -623,  -203,    -2,
       1,   675,  -105,    -7,   367,  -623,  -623,  -623,  -623,   688,
     -24,   579,   337,   435,    86,  -226,  -623,  -175,  -623,  -623,
    -623,   452,  -623,  -623,  -623,   549,  -623,   338,  -623,  -623,
     -56,   -44,   600,  -623,  -623,  -623,  -623,  -623,  -623,  -623,
    -623,  -623,   537,    -9,     8
};

  /* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     5,     7,     6,    53,   306,   304,   305,    54,   136,
     307,   137,   230,   239,   240,   369,   719,   418,   417,   241,
     242,   243,   244,   324,   510,   772,   773,   679,   615,   755,
     807,   527,   681,   812,   682,   524,   529,   223,   412,   422,
     518,   519,   520,   356,   540,   357,   556,   358,   359,   560,
     552,   629,   436,   360,   695,   737,   761,   569,   463,   572,
     361,   622,   692,   362,   363,   469,   470,   578,   646,   647,
     648,   765,   787,   649,   650,   763,   764,   779,   782,   783,
     784,   651,   538,   652,   128,   218,   409,   410,   401,   598,
     219,   220,   444,   544,   298,   299,   403,   404,   600,   670,
     295,   547,   580,   581,   657,   707,   658,   743,   365,   366,
     415,   582,   653,   476,   733,   734,   705,   706,   533,   619,
     660,   712,   748,   747,   713,   768,   793,   584,   585,   253,
     374,   375,   376,   483,   486,   663,   664,   717,    29,    30,
      74,   194,   193,   386,    31,    32,    33,   196,   278,   405,
      46,    34,    35,   138,    36,    67,   371,    37,    38,    69,
      63,   119,   152,   387,   153,   280,   392,   154,   163,   259,
     164,   260,   490,   383,   384,   165,   380,   264,   177,   112,
      39,    40,    41,   290,    42,   125,   113,   395,   114,   115,
     116,   117,   285,   534,   308
};

  /* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
     positive, shift that token.  If negative, reduce the rule whose
     number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      61,    45,    60,    64,   364,    48,   142,    70,    70,    44,
      44,    47,    85,   121,   139,   414,   301,   207,   399,   281,
     473,   609,   144,   514,   372,   506,   507,   225,    64,   526,
       8,    80,   675,   126,    61,   175,   127,   204,    43,    43,
      89,   205,   402,   329,   626,    43,    61,   627,   686,   721,
      43,   262,   329,   723,   550,    57,   222,   433,   155,   537,
     532,   528,   453,    49,   329,   446,    72,   176,   310,   202,
      89,    61,    76,    62,   601,   281,    83,   203,   334,   118,
     336,   337,   602,   523,   129,   130,   579,   334,  -425,   336,
     337,    65,   781,   576,   551,    66,   781,   408,   416,   334,
      68,   336,   337,  -425,   120,   588,   325,   688,   689,   690,
     423,   123,   777,   245,   454,    73,   246,   429,   431,   432,
     224,   224,    89,   123,   439,   249,   161,   508,   509,   133,
     309,    64,   311,    92,   170,   171,   172,    20,    20,    75,
     608,    20,    89,   620,    20,   466,   122,   623,   455,    20,
     472,   495,   644,   496,   702,   265,   134,   478,   618,    87,
      88,   123,   621,    92,   644,   296,   124,   347,   348,   140,
     105,   106,   107,   108,   109,   110,    58,   206,   111,    77,
      87,    88,   691,   492,    27,    27,   645,   173,    27,   286,
     286,    27,   111,   135,   407,    61,    27,   291,   645,  -339,
     105,   106,   107,   108,   109,   110,   156,    86,   111,   257,
     169,   512,   513,    50,    51,    92,   209,    52,   674,   531,
      58,   535,   809,    59,   224,   654,   224,   655,   656,   222,
     441,   684,   367,   672,   673,    92,   108,   109,   110,   677,
     226,   111,   377,   157,   158,   110,   296,   227,   111,   685,
      87,    88,   105,   106,   107,   108,   109,   110,   297,   247,
     111,   131,   132,   231,   389,   389,   250,   595,    87,    88,
     393,   515,   105,   106,   107,   108,   109,   110,   228,   229,
     111,   255,   722,   799,   261,   296,    88,   725,   497,    87,
      88,   420,   421,   296,   267,   413,   413,   282,   183,   268,
     406,   292,   606,   558,   559,    44,    89,   442,    10,    11,
     443,   184,    14,    15,   293,   516,   419,   746,   281,   345,
     346,   450,   451,   438,    44,   185,   186,   187,   157,   158,
     394,    16,   294,   745,    89,    48,   302,   517,   803,   804,
      44,   440,   730,   757,   791,   792,   303,   459,   368,   471,
     370,   411,   630,   630,   471,    44,   477,   639,   776,   388,
     388,   758,   155,    89,   373,   378,   484,   258,   424,   487,
      17,   427,   379,   391,   426,   265,     1,     2,     3,     4,
     437,   106,   107,   108,   109,   110,   400,   428,   111,   726,
     430,   434,   729,    61,   435,   500,   407,   669,   720,    92,
     708,   709,   710,   711,   204,    19,   477,   477,   413,   413,
     448,   447,   449,   471,   522,   525,   452,   479,   530,   542,
     456,   614,   457,   458,   465,   467,   617,    92,   461,   751,
     468,   474,   482,   475,    64,   545,   105,   106,   107,   108,
     109,   110,   485,   488,   111,   489,   288,   498,   262,   493,
     494,   501,   289,   573,   499,    89,    92,   312,   313,   314,
     315,   583,   316,   317,   105,   106,   107,   108,   109,   110,
     530,   616,   111,   502,   504,   511,   248,   532,   539,   503,
     541,    59,   795,   796,   625,   543,   666,   546,   566,   571,
     574,   587,   593,   105,   106,   107,   108,   109,   110,   577,
     210,   111,   406,   266,   605,   583,   604,    44,   211,   212,
     213,   214,   215,   216,   579,   224,   450,   811,   217,   594,
     224,   610,   814,   118,   477,   596,    89,   785,   477,   545,
     269,   270,   271,   272,   273,   274,   275,   276,   277,   377,
     377,   785,   668,   597,   612,   632,   611,   634,    92,   671,
      89,   635,   603,   641,   642,   659,   567,   662,    78,    79,
     573,    84,   517,   683,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   661,   694,   665,   700,   714,   715,    48,
     224,   716,   523,   300,    44,   105,   106,   107,   108,   109,
     110,   724,   727,   111,   728,   731,   732,   256,   143,   477,
     661,   522,   736,   739,   665,   742,   160,   162,   166,   740,
     167,   752,   477,   680,   760,   767,   661,   775,   753,    92,
     754,    44,   778,   802,   813,   174,   296,   284,   698,   699,
     232,   696,   178,   179,   180,   181,   182,   589,   188,   189,
     190,   191,   192,    92,    89,   195,   806,   197,   198,   199,
     200,   201,   676,   521,   631,   718,   105,   106,   107,   108,
     109,   110,   525,   477,   111,   586,   525,   575,   477,   640,
     413,   797,   741,   413,   801,   788,   471,   701,   599,   624,
     105,   106,   107,   108,   109,   110,   738,   771,   111,   613,
     254,   159,    83,    83,   693,   808,   744,   790,   477,    81,
     678,    48,    82,   445,    89,    71,    44,   221,   480,   390,
     413,   382,   224,   263,   224,   145,   146,   147,   148,   149,
     150,   151,   491,   208,   477,    89,   756,   145,   146,   147,
     148,   149,   150,   279,    44,   805,   287,    92,   770,   770,
      89,   318,   319,   320,   321,   762,   322,   323,   471,     0,
     810,     0,     0,   774,   780,   786,   786,    89,     0,   377,
       0,    44,   794,   413,   413,   224,    48,   583,     0,   786,
       0,    44,   789,   798,   105,   106,   107,   108,   109,   110,
       0,    44,   111,     0,     0,     0,   168,     0,     0,   224,
     661,   381,     0,     0,     0,   385,     0,    92,   413,   258,
       0,     0,     0,   413,     0,     8,     9,    10,    11,    12,
      13,    14,    15,     0,     0,     0,   396,   397,    92,   628,
       0,   398,     8,     9,    10,    11,    12,    13,    14,    15,
      16,     0,     0,    92,   105,   106,   107,   108,   109,   110,
       0,     0,   111,     0,     0,     0,   283,    16,     0,     0,
    -426,     0,     0,     0,   425,   105,   106,   107,   108,   109,
     110,     0,     0,   111,     0,     0,     0,     0,     0,    17,
     105,   106,   107,   108,   109,   110,     0,     0,   111,     0,
       0,     0,     0,   460,     0,   464,    17,   105,   106,   107,
     108,   109,   110,     0,     0,   111,     0,     0,     0,     0,
       0,     0,     0,    18,    19,    20,   481,    21,     0,     0,
      22,     8,    55,    10,    11,    23,    56,    14,    15,     0,
      18,    19,    20,     0,    21,     0,     0,    22,     8,    55,
      10,    11,    23,    56,    14,    15,    16,     0,     0,     0,
       0,     0,    24,   505,    25,    26,     0,     0,     0,     0,
      89,     0,    27,    16,    28,   141,   633,     0,     0,    24,
       0,    25,    26,     0,   536,     0,     0,     0,     0,    27,
      89,    28,     0,     0,     0,    17,   636,     0,     0,     0,
     548,   549,     0,   553,   554,   557,     0,   561,   562,   563,
     564,   565,    17,     0,   570,     0,     0,     0,   464,     0,
       0,     0,   251,   252,     0,     0,     0,     0,   570,     0,
      19,    20,     0,    21,     0,   590,    22,     0,   591,     0,
       0,    23,   592,     0,     0,     0,     0,    19,    20,     0,
      21,     0,     0,    22,     8,    55,    10,    11,    23,    56,
      14,    15,     0,    92,     0,   607,     0,     0,     0,     0,
      25,    26,     0,     0,     0,     0,     0,     0,    27,    16,
      77,     0,     0,    92,     0,    24,     0,    25,    26,     0,
       0,     0,     0,     0,     0,    27,     0,    28,     0,     0,
     105,   106,   107,   108,   109,   110,     0,     0,   111,     0,
       8,    55,    10,    11,     0,    56,    14,    15,    17,     0,
     105,   106,   107,   108,   109,   110,     0,     0,   111,     0,
     643,     0,     0,     0,     0,    16,     8,    55,    10,    11,
       0,    56,    14,    15,     0,     0,   667,     0,     0,     0,
       0,     0,     0,    19,    20,     0,    21,   161,     0,    22,
       0,    16,     0,     0,    23,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    17,     0,     0,     0,     0,     0,
       0,   687,     0,     0,     0,   462,     0,     0,     0,     0,
       0,     0,     0,    25,    26,     0,     0,     0,     0,     0,
      17,    27,     0,    77,     0,     0,     0,     0,   704,    19,
      20,   555,    21,     0,     0,    22,     0,     0,     0,     0,
      23,     0,     0,     8,    55,    10,    11,     0,    56,    14,
      15,     0,     0,     0,     0,    19,    20,     0,    21,     0,
       0,    22,     0,     0,     0,     0,    23,   735,    16,    25,
      26,     0,     0,     0,     0,     0,     0,    27,    89,    77,
       0,     0,     0,     0,     0,     0,     0,     0,   749,   750,
       0,     0,     0,     0,     0,    25,    26,     0,     0,     0,
       0,     0,     0,    27,     0,    77,     0,    17,     0,   759,
       0,     0,     0,     0,     0,   766,     0,     0,   568,     0,
     769,   769,     8,    55,    10,    11,     0,    56,    14,    15,
       0,     0,     0,     0,     8,    55,    10,    11,     0,    56,
      14,    15,    19,    20,     0,    21,     0,    16,    22,    90,
     800,     0,     0,    23,     0,     0,     0,     0,     0,    16,
       0,     0,    91,     0,     0,     0,     0,    89,     0,     0,
       0,    92,     0,     0,    93,     0,    94,    95,    96,    89,
       0,     0,    25,    26,     0,   637,    17,     0,     0,    89,
      27,   703,    77,     0,     0,   638,     0,     0,    17,     0,
      97,    98,    99,   100,   101,   102,   103,   104,   105,   106,
     107,   108,   109,   110,    89,     0,   111,     0,     0,     0,
     168,    19,    20,    89,    21,     0,     0,    22,     0,   697,
       0,     0,    23,    19,    20,     0,    21,     0,    90,    22,
       0,     0,     0,     0,    23,     0,     0,     0,     0,     0,
       0,    91,     0,     0,     0,     0,     0,     0,     0,     0,
      92,    25,    26,    93,     0,    94,    95,    96,     0,    27,
       0,    77,    92,    25,    26,     0,     0,     0,     0,     0,
       0,    27,    92,    77,     0,     0,     0,     0,     0,    97,
      98,    99,   100,   101,   102,   103,   104,   105,   106,   107,
     108,   109,   110,     0,     0,   111,     0,    92,     0,   105,
     106,   107,   108,   109,   110,     0,    92,   111,     0,   105,
     106,   107,   108,   109,   110,     0,     0,   111,   325,   326,
     327,   328,     0,     0,     0,     0,     0,     0,   329,     0,
       0,     0,     0,     0,   105,   106,   107,   108,   109,   110,
       0,     0,   111,   105,   106,   107,   108,   109,   110,     0,
       0,   111,     0,     0,     0,     0,     0,     0,     0,   330,
     331,   332,   333,   334,   335,   336,   337,   338,   339,   340,
     341,   342,   343,   344,   345,   346,     0,     0,     0,   347,
     348,     0,   349,   350,   351,   352,   353,     0,     0,     0,
       0,     0,     0,     0,   354,     0,     0,   355,   -27,   -27,
     -27,   -27,   233,   -27,   -27,   234,   235,   236,     0,     0,
     237,   238
};

static const yytype_int16 yycheck[] =
{
       9,     3,     9,    12,   241,     4,    62,    16,    17,     3,
       4,     4,    28,    37,    58,   305,   219,   122,   290,   194,
     363,   514,    66,   422,   250,   415,   416,   130,    37,     8,
      11,    12,   609,    42,    43,   116,    43,    12,    12,    12,
      19,    16,    12,    14,   543,    12,    55,   546,   625,   671,
      12,    39,    14,   675,    45,     7,    25,   329,    67,   432,
       9,    41,    10,     0,    14,   337,    18,   148,    37,   152,
      19,    80,    24,   160,   152,   250,    28,   160,    49,   164,
      51,    52,   160,    42,    27,    28,     8,    49,    10,    51,
      52,   160,    63,   466,    85,   160,    63,   300,   307,    49,
     160,    51,    52,    25,   162,   478,     4,     5,     6,     7,
     319,   159,     9,   161,    62,   160,   140,   326,   327,   328,
     129,   130,    19,   159,   333,   161,   114,   417,   418,     3,
     233,   140,   235,   112,    86,    87,    88,   111,   111,   160,
     513,   111,    19,   533,   111,   354,   160,   537,    96,   111,
     359,   159,   114,   161,   653,   164,    30,   366,   531,   139,
     140,   159,   535,   112,   114,   209,   162,    65,    66,    12,
     149,   150,   151,   152,   153,   154,   160,   152,   157,   160,
     139,   140,    80,   386,   158,   158,   160,   119,   158,   198,
     199,   158,   157,    67,   299,   204,   158,   204,   160,   162,
     149,   150,   151,   152,   153,   154,   161,    96,   157,   161,
     161,   420,   421,    25,    26,   112,   160,    29,   608,   428,
     160,   430,   799,   163,   233,     4,   235,     6,     7,    25,
     335,   621,   241,   606,   607,   112,   152,   153,   154,   612,
      25,   157,   251,    93,    94,   154,   290,    25,   157,   622,
     139,   140,   149,   150,   151,   152,   153,   154,   210,   161,
     157,    27,    28,    25,   273,   274,    96,   493,   139,   140,
     279,    12,   149,   150,   151,   152,   153,   154,    81,    82,
     157,    12,   672,   776,     3,   329,   140,   677,   165,   139,
     140,     6,     7,   337,   116,   304,   305,   160,    90,   119,
     299,   161,   511,    87,    88,   299,    19,    12,    13,    14,
      15,   103,    17,    18,   161,    56,   318,   707,   493,    60,
      61,    95,    96,   332,   318,   117,   118,   119,    93,    94,
     282,    36,   161,   706,    19,   334,   141,    78,    45,    46,
     334,   334,   685,   733,   104,   105,   141,   349,    25,   358,
      25,   303,   548,   549,   363,   349,   365,   566,   757,   273,
     274,   734,   371,    19,    97,   102,   375,   114,   320,   378,
      75,   323,   163,   160,    31,   384,    21,    22,    23,    24,
     332,   150,   151,   152,   153,   154,   161,    80,   157,   679,
      80,    25,   682,   402,    25,   402,   501,   600,   670,   112,
      99,   100,   101,   102,    12,   110,   415,   416,   417,   418,
      96,    95,    83,   422,   423,   424,    96,   369,   427,   443,
      96,   524,    95,    95,    73,    84,   529,   112,    96,   719,
      91,    25,   120,    73,   443,   444,   149,   150,   151,   152,
     153,   154,    97,    12,   157,    41,   159,   161,    39,    96,
      11,   159,   165,   462,   141,    19,   112,    31,    32,    33,
      34,   470,    36,    37,   149,   150,   151,   152,   153,   154,
     479,   527,   157,   154,   141,    80,   161,     9,    25,   162,
      25,   163,   772,   773,   540,    89,   589,     8,    95,    76,
      25,    25,    41,   149,   150,   151,   152,   153,   154,    96,
     141,   157,   501,   159,    90,   514,    25,   501,   149,   150,
     151,   152,   153,   154,     8,   524,    95,   807,   159,   161,
     529,    77,   812,   164,   533,   161,    19,   764,   537,   538,
     122,   123,   124,   125,   126,   127,   128,   129,   130,   548,
     549,   778,   598,   495,     5,    25,    79,    25,   112,   605,
      19,    25,   504,    12,    25,    10,    25,    63,    25,    26,
     569,    28,    78,   619,   122,   123,   124,   125,   126,   127,
     128,   129,   130,   582,    74,   584,   159,    25,    96,   578,
     589,    64,    42,   141,   578,   149,   150,   151,   152,   153,
     154,    31,   159,   157,     8,    25,    80,   161,    65,   608,
     609,   610,    75,    41,   613,    92,    73,    74,    75,   161,
      77,   161,   621,   615,    25,    25,   625,   159,   721,   112,
     723,   615,    39,   140,    25,    92,   670,   120,   644,   645,
     135,   640,    99,   100,   101,   102,   103,   479,   105,   106,
     107,   108,   109,   112,    19,   112,   104,   114,   115,   116,
     117,   118,   610,   423,   549,   664,   149,   150,   151,   152,
     153,   154,   671,   672,   157,   475,   675,   465,   677,   569,
     679,   774,   700,   682,   778,   765,   685,   649,   501,   538,
     149,   150,   151,   152,   153,   154,   695,   748,   157,   521,
     157,    72,   644,   645,   639,   798,   705,   768,   707,    27,
     613,   700,    27,   336,    19,    17,   700,   128,   371,   274,
     719,   259,   721,   164,   723,   131,   132,   133,   134,   135,
     136,   137,   384,   123,   733,    19,   728,   131,   132,   133,
     134,   135,   136,   137,   728,   791,   199,   112,   747,   748,
      19,    31,    32,    33,    34,   737,    36,    37,   757,    -1,
     806,    -1,    -1,   755,   763,   764,   765,    19,    -1,   768,
      -1,   755,   771,   772,   773,   774,   765,   776,    -1,   778,
      -1,   765,   765,   775,   149,   150,   151,   152,   153,   154,
      -1,   775,   157,    -1,    -1,    -1,   161,    -1,    -1,   798,
     799,   258,    -1,    -1,    -1,   262,    -1,   112,   807,   114,
      -1,    -1,    -1,   812,    -1,    11,    12,    13,    14,    15,
      16,    17,    18,    -1,    -1,    -1,   283,   284,   112,    98,
      -1,   288,    11,    12,    13,    14,    15,    16,    17,    18,
      36,    -1,    -1,   112,   149,   150,   151,   152,   153,   154,
      -1,    -1,   157,    -1,    -1,    -1,   140,    36,    -1,    -1,
     112,    -1,    -1,    -1,   321,   149,   150,   151,   152,   153,
     154,    -1,    -1,   157,    -1,    -1,    -1,    -1,    -1,    75,
     149,   150,   151,   152,   153,   154,    -1,    -1,   157,    -1,
      -1,    -1,    -1,   350,    -1,   352,    75,   149,   150,   151,
     152,   153,   154,    -1,    -1,   157,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   109,   110,   111,   373,   113,    -1,    -1,
     116,    11,    12,    13,    14,   121,    16,    17,    18,    -1,
     109,   110,   111,    -1,   113,    -1,    -1,   116,    11,    12,
      13,    14,   121,    16,    17,    18,    36,    -1,    -1,    -1,
      -1,    -1,   148,   410,   150,   151,    -1,    -1,    -1,    -1,
      19,    -1,   158,    36,   160,   161,    25,    -1,    -1,   148,
      -1,   150,   151,    -1,   431,    -1,    -1,    -1,    -1,   158,
      19,   160,    -1,    -1,    -1,    75,    25,    -1,    -1,    -1,
     447,   448,    -1,   450,   451,   452,    -1,   454,   455,   456,
     457,   458,    75,    -1,   461,    -1,    -1,    -1,   465,    -1,
      -1,    -1,   102,   103,    -1,    -1,    -1,    -1,   475,    -1,
     110,   111,    -1,   113,    -1,   482,   116,    -1,   485,    -1,
      -1,   121,   489,    -1,    -1,    -1,    -1,   110,   111,    -1,
     113,    -1,    -1,   116,    11,    12,    13,    14,   121,    16,
      17,    18,    -1,   112,    -1,   512,    -1,    -1,    -1,    -1,
     150,   151,    -1,    -1,    -1,    -1,    -1,    -1,   158,    36,
     160,    -1,    -1,   112,    -1,   148,    -1,   150,   151,    -1,
      -1,    -1,    -1,    -1,    -1,   158,    -1,   160,    -1,    -1,
     149,   150,   151,   152,   153,   154,    -1,    -1,   157,    -1,
      11,    12,    13,    14,    -1,    16,    17,    18,    75,    -1,
     149,   150,   151,   152,   153,   154,    -1,    -1,   157,    -1,
     577,    -1,    -1,    -1,    -1,    36,    11,    12,    13,    14,
      -1,    16,    17,    18,    -1,    -1,   593,    -1,    -1,    -1,
      -1,    -1,    -1,   110,   111,    -1,   113,   114,    -1,   116,
      -1,    36,    -1,    -1,   121,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    75,    -1,    -1,    -1,    -1,    -1,
      -1,   628,    -1,    -1,    -1,    86,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   150,   151,    -1,    -1,    -1,    -1,    -1,
      75,   158,    -1,   160,    -1,    -1,    -1,    -1,   655,   110,
     111,    86,   113,    -1,    -1,   116,    -1,    -1,    -1,    -1,
     121,    -1,    -1,    11,    12,    13,    14,    -1,    16,    17,
      18,    -1,    -1,    -1,    -1,   110,   111,    -1,   113,    -1,
      -1,   116,    -1,    -1,    -1,    -1,   121,   694,    36,   150,
     151,    -1,    -1,    -1,    -1,    -1,    -1,   158,    19,   160,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   715,   716,
      -1,    -1,    -1,    -1,    -1,   150,   151,    -1,    -1,    -1,
      -1,    -1,    -1,   158,    -1,   160,    -1,    75,    -1,   736,
      -1,    -1,    -1,    -1,    -1,   742,    -1,    -1,    86,    -1,
     747,   748,    11,    12,    13,    14,    -1,    16,    17,    18,
      -1,    -1,    -1,    -1,    11,    12,    13,    14,    -1,    16,
      17,    18,   110,   111,    -1,   113,    -1,    36,   116,    90,
     777,    -1,    -1,   121,    -1,    -1,    -1,    -1,    -1,    36,
      -1,    -1,   103,    -1,    -1,    -1,    -1,    19,    -1,    -1,
      -1,   112,    -1,    -1,   115,    -1,   117,   118,   119,    19,
      -1,    -1,   150,   151,    -1,    25,    75,    -1,    -1,    19,
     158,    80,   160,    -1,    -1,    25,    -1,    -1,    75,    -1,
     141,   142,   143,   144,   145,   146,   147,   148,   149,   150,
     151,   152,   153,   154,    19,    -1,   157,    -1,    -1,    -1,
     161,   110,   111,    19,   113,    -1,    -1,   116,    -1,    25,
      -1,    -1,   121,   110,   111,    -1,   113,    -1,    90,   116,
      -1,    -1,    -1,    -1,   121,    -1,    -1,    -1,    -1,    -1,
      -1,   103,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     112,   150,   151,   115,    -1,   117,   118,   119,    -1,   158,
      -1,   160,   112,   150,   151,    -1,    -1,    -1,    -1,    -1,
      -1,   158,   112,   160,    -1,    -1,    -1,    -1,    -1,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,    -1,    -1,   157,    -1,   112,    -1,   149,
     150,   151,   152,   153,   154,    -1,   112,   157,    -1,   149,
     150,   151,   152,   153,   154,    -1,    -1,   157,     4,     5,
       6,     7,    -1,    -1,    -1,    -1,    -1,    -1,    14,    -1,
      -1,    -1,    -1,    -1,   149,   150,   151,   152,   153,   154,
      -1,    -1,   157,   149,   150,   151,   152,   153,   154,    -1,
      -1,   157,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    45,
      46,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    -1,    -1,    -1,    65,
      66,    -1,    68,    69,    70,    71,    72,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    80,    -1,    -1,    83,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    -1,    -1,
      43,    44
};

  /* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
     symbol of state STATE-NUM.  */
static const yytype_uint16 yystos[] =
{
       0,    21,    22,    23,    24,   167,   169,   168,    11,    12,
      13,    14,    15,    16,    17,    18,    36,    75,   109,   110,
     111,   113,   116,   121,   148,   150,   151,   158,   160,   304,
     305,   310,   311,   312,   317,   318,   320,   323,   324,   346,
     347,   348,   350,    12,   311,   315,   316,   249,   316,     0,
      25,    26,    29,   170,   174,    12,    16,   304,   160,   163,
     319,   359,   160,   326,   359,   160,   160,   321,   160,   325,
     359,   325,   304,   160,   306,   160,   304,   160,   305,   305,
      12,   310,   317,   304,   305,   312,    96,   139,   140,    19,
      90,   103,   112,   115,   117,   118,   119,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   157,   345,   352,   354,   355,   356,   357,   164,   327,
     162,   326,   160,   159,   162,   351,   359,   319,   250,    27,
      28,    27,    28,     3,    30,    67,   175,   177,   319,   347,
      12,   161,   346,   305,   347,   131,   132,   133,   134,   135,
     136,   137,   328,   330,   333,   359,   161,    93,    94,   294,
     305,   114,   305,   334,   336,   341,   305,   305,   161,   161,
     304,   304,   304,   119,   305,   116,   148,   344,   305,   305,
     305,   305,   305,    90,   103,   117,   118,   119,   305,   305,
     305,   305,   305,   308,   307,   305,   313,   305,   305,   305,
     305,   305,   152,   160,    12,    16,   152,   318,   348,   160,
     141,   149,   150,   151,   152,   153,   154,   159,   251,   256,
     257,   327,    25,   203,   359,   203,    25,    25,    81,    82,
     178,    25,   178,    35,    38,    39,    40,    43,    44,   179,
     180,   185,   186,   187,   188,   161,   326,   161,   161,   161,
      96,   102,   103,   295,   305,    12,   161,   304,   114,   335,
     337,     3,    39,   341,   343,   359,   159,   116,   119,   122,
     123,   124,   125,   126,   127,   128,   129,   130,   314,   137,
     331,   333,   160,   140,   120,   358,   359,   358,   159,   165,
     349,   319,   161,   161,   161,   266,   347,   304,   260,   261,
     141,   314,   141,   141,   172,   173,   171,   176,   360,   203,
      37,   203,    31,    32,    33,    34,    36,    37,    31,    32,
      33,    34,    36,    37,   189,     4,     5,     6,     7,    14,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    65,    66,    68,
      69,    70,    71,    72,    80,    83,   209,   211,   213,   214,
     219,   226,   229,   230,   247,   274,   275,   359,    25,   181,
      25,   322,   331,    97,   296,   297,   298,   359,   102,   163,
     342,   305,   337,   339,   340,   305,   309,   329,   330,   359,
     329,   160,   332,   359,   304,   353,   305,   305,   305,   266,
     161,   254,    12,   262,   263,   315,   316,   318,   314,   252,
     253,   304,   204,   359,   204,   276,   276,   184,   183,   315,
       6,     7,   205,   276,   304,   305,    31,   304,    80,   276,
      80,   276,   276,   266,    25,    25,   218,   304,   359,   276,
     249,   318,    12,    15,   258,   320,   266,    95,    96,    83,
      95,    96,    96,    10,    62,    96,    96,    95,    95,   315,
     305,    96,    86,   224,   305,    73,   276,    84,    91,   231,
     232,   359,   276,   231,    25,    73,   279,   359,   276,   304,
     328,   305,   120,   299,   359,    97,   300,   359,    12,    41,
     338,   343,   314,    96,    11,   159,   161,   165,   161,   141,
     319,   159,   154,   162,   141,   305,   279,   279,   204,   204,
     190,    80,   276,   276,   232,    12,    56,    78,   206,   207,
     208,   214,   359,    42,   201,   359,     8,   197,    41,   202,
     359,   276,     9,   284,   359,   276,   305,   284,   248,    25,
     210,    25,   326,    89,   259,   359,     8,   267,   305,   305,
      45,    85,   216,   305,   305,    86,   212,   305,    87,    88,
     215,   305,   305,   305,   305,   305,    95,    25,    86,   223,
     305,    76,   225,   359,    25,   224,   284,    96,   233,     8,
     268,   269,   277,   359,   293,   294,   223,    25,   284,   202,
     305,   305,   305,    41,   161,   331,   161,   304,   255,   263,
     264,   152,   160,   304,    25,    90,   276,   305,   284,   277,
      77,    79,     5,   293,   203,   194,   346,   203,   284,   285,
     279,   284,   227,   279,   259,   346,   260,   260,    98,   217,
     298,   217,    25,    25,    25,    25,    25,    25,    25,   276,
     225,    12,    25,   305,   114,   160,   234,   235,   236,   239,
     240,   247,   249,   278,     4,     6,     7,   270,   272,    10,
     286,   359,    63,   301,   302,   359,   203,   305,   346,   314,
     265,   346,   284,   284,   279,   286,   208,   284,   301,   193,
     315,   198,   200,   346,   279,   284,   286,   305,     5,     6,
       7,    80,   228,   275,    74,   220,   359,    25,   312,   312,
     159,   240,   260,    80,   305,   282,   283,   271,    99,   100,
     101,   102,   287,   290,    25,    96,    64,   303,   359,   182,
     266,   201,   279,   201,    31,   279,   204,   159,     8,   204,
     231,    25,    80,   280,   281,   305,    75,   221,   359,    41,
     161,   236,    92,   273,   359,   284,   279,   289,   288,   305,
     305,   204,   161,   203,   203,   195,   315,   279,   284,   305,
      25,   222,   360,   241,   242,   237,   305,    25,   291,   305,
     359,   291,   191,   192,   315,   159,   232,     9,    39,   243,
     359,    63,   244,   245,   246,   247,   359,   238,   245,   249,
     296,   104,   105,   292,   359,   204,   204,   203,   315,   277,
     305,   244,   140,    45,    46,   346,   104,   196,   203,   286,
     346,   204,   199,    25,   204
};

  /* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint16 yyr1[] =
{
       0,   166,   168,   167,   167,   167,   167,   169,   167,   171,
     170,   170,   172,   170,   173,   170,   170,   174,   170,   175,
     176,   175,   175,   177,   175,   178,   178,   180,   179,   179,
     181,   182,   179,   183,   179,   179,   184,   179,   185,   179,
     186,   186,   186,   186,   186,   186,   187,   187,   188,   188,
     190,   191,   189,   192,   189,   193,   189,   194,   195,   196,
     189,   197,   198,   199,   189,   200,   189,   201,   201,   202,
     202,   203,   203,   204,   205,   205,   205,   205,   206,   206,
     207,   207,   208,   208,   209,   209,   209,   210,   209,   209,
     209,   209,   209,   209,   209,   209,   209,   209,   209,   209,
     209,   209,   211,   211,   211,   211,   212,   212,   213,   214,
     214,   214,   215,   215,   216,   216,   217,   217,   218,   218,
     219,   219,   219,   220,   220,   221,   221,   222,   222,   223,
     223,   224,   224,   225,   225,   226,   226,   227,   226,   226,
     228,   228,   228,   228,   228,   229,   229,   230,   230,   230,
     231,   232,   233,   232,   234,   234,   235,   235,   237,   236,
     236,   238,   238,   239,   239,   240,   240,   242,   241,   243,
     243,   244,   244,   245,   245,   246,   246,   247,   247,   248,
     247,   247,   250,   249,   251,   252,   251,   251,   253,   251,
     251,   254,   255,   251,   256,   257,   257,   257,   257,   257,
     258,   258,   259,   259,   261,   260,   262,   262,   263,   264,
     263,   263,   265,   263,   266,   267,   268,   269,   268,   271,
     270,   270,   272,   272,   272,   273,   273,   274,   274,   274,
     275,   275,   275,   276,   277,   278,   277,   279,   279,   281,
     280,   283,   282,   284,   285,   284,   286,   286,   287,   288,
     287,   289,   287,   290,   290,   291,   291,   292,   292,   292,
     293,   294,   294,   295,   295,   295,   296,   297,   297,   298,
     299,   299,   300,   300,   301,   302,   302,   303,   303,   304,
     304,   305,   305,   305,   305,   305,   305,   306,   305,   305,
     305,   305,   305,   305,   305,   307,   305,   308,   305,   309,
     305,   305,   305,   305,   310,   310,   310,   311,   311,   313,
     312,   312,   312,   312,   312,   312,   312,   312,   312,   312,
     312,   312,   312,   312,   312,   312,   314,   314,   314,   314,
     314,   314,   314,   314,   314,   315,   316,   316,   317,   318,
     319,   319,   320,   320,   320,   320,   320,   320,   320,   321,
     320,   322,   320,   323,   323,   324,   325,   325,   326,   326,
     326,   327,   327,   328,   328,   329,   329,   330,   330,   331,
     331,   332,   332,   333,   333,   333,   333,   333,   333,   334,
     334,   335,   335,   336,   336,   338,   337,   340,   339,   342,
     341,   343,   343,   344,   344,   345,   345,   346,   347,   347,
     348,   348,   348,   349,   348,   348,   348,   350,   350,   351,
     351,   352,   352,   353,   353,   354,   354,   355,   355,   356,
     356,   357,   357,   358,   358,   359,   360
};

  /* YYR2[YYN] -- Number of symbols on the right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     0,     3,     2,     2,     2,     0,     2,     0,
       6,     3,     0,     5,     0,     5,     1,     0,     2,     2,
       0,     6,     3,     0,     2,     1,     1,     0,     2,     2,
       0,     0,     7,     0,     4,     2,     0,     4,     0,     2,
       1,     2,     2,     2,     2,     2,     1,     2,     1,     2,
       0,     0,     9,     0,     9,     0,     6,     0,     0,     0,
      11,     0,     0,     0,    12,     0,     6,     1,     1,     1,
       1,     1,     1,     1,     2,     5,     4,     4,     4,     3,
       4,     1,     2,     1,     2,     2,     3,     0,     6,     1,
       4,     4,     2,     5,     1,     1,     4,     4,     4,     3,
       2,     1,     4,     4,     4,     4,     1,     1,     4,     3,
       3,     3,     1,     1,     1,     1,     2,     1,     1,     1,
       7,     4,     3,     1,     2,     1,     4,     1,     1,     1,
       1,     2,     1,     1,     2,     1,    11,     0,     6,     3,
       1,     2,     1,     1,     1,     2,     3,     4,     5,     4,
       2,     1,     0,     3,     1,     1,     3,     1,     0,     5,
       1,     1,     1,     2,     1,     5,     1,     0,     2,     1,
       2,     1,     1,     2,     2,     1,     2,     2,     3,     0,
       4,     3,     0,     3,     2,     0,     5,     3,     0,     4,
       3,     0,     0,     6,     1,     1,     1,     1,     1,     1,
       1,     2,     1,     2,     0,     2,     3,     1,     1,     0,
       4,     3,     0,     6,     1,     2,     3,     0,     5,     0,
       3,     2,     1,     2,     1,     1,     2,     3,     4,     3,
       1,     1,     1,     0,     1,     0,     3,     1,     2,     0,
       2,     0,     2,     1,     0,     3,     1,     2,     1,     0,
       4,     0,     4,     1,     1,     1,     1,     1,     2,     3,
       1,     2,     4,     1,     2,     3,     2,     1,     2,     1,
       1,     2,     1,     2,     2,     1,     3,     1,     2,     1,
       1,     1,     1,     2,     1,     4,     2,     0,     4,     3,
       3,     3,     3,     3,     3,     0,     4,     0,     4,     0,
       7,     2,     2,     1,     3,     1,     1,     2,     4,     0,
       6,     5,     4,     4,     3,     3,     3,     2,     3,     3,
       3,     3,     3,     3,     3,     3,     1,     1,     1,     1,
       1,     2,     2,     1,     1,     1,     2,     1,     2,     2,
       1,     3,     2,     2,     4,     4,     4,     4,     2,     0,
       3,     0,     6,     1,     1,     1,     1,     2,     1,     2,
       3,     3,     5,     1,     3,     1,     3,     1,     1,     1,
       2,     1,     3,     1,     1,     1,     1,     1,     1,     3,
       2,     2,     1,     2,     1,     0,     5,     0,     2,     0,
       5,     2,     1,     1,     2,     1,     1,     1,     3,     1,
       1,     2,     3,     0,     6,     3,     3,     2,     1,     1,
       4,     1,     2,     3,     1,     1,     2,     1,     2,     1,
       2,     2,     3,     2,     1,     0,     0
};


#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)
#define YYEMPTY         (-2)
#define YYEOF           0

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                  \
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

/* Error token number */
#define YYTERROR        1
#define YYERRCODE       256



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

/* This macro is provided for backward compatibility. */
#ifndef YY_LOCATION_PRINT
# define YY_LOCATION_PRINT(File, Loc) ((void) 0)
#endif


# define YY_SYMBOL_PRINT(Title, Type, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Type, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*----------------------------------------.
| Print this symbol's value on YYOUTPUT.  |
`----------------------------------------*/

static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
{
  FILE *yyo = yyoutput;
  YYUSE (yyo);
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# endif
  YYUSE (yytype);
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyoutput, "%s %s (",
             yytype < YYNTOKENS ? "token" : "nterm", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yytype_int16 *yybottom, yytype_int16 *yytop)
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
yy_reduce_print (yytype_int16 *yyssp, YYSTYPE *yyvsp, int yyrule)
{
  unsigned long int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       yystos[yyssp[yyi + 1 - yynrhs]],
                       &(yyvsp[(yyi + 1) - (yynrhs)])
                                              );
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
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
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


#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
static YYSIZE_T
yystrlen (const char *yystr)
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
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
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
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
            /* Fall through.  */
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

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return 1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return 2 if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYSIZE_T *yymsg_alloc, char **yymsg,
                yytype_int16 *yyssp, int yytoken)
{
  YYSIZE_T yysize0 = yytnamerr (YY_NULLPTR, yytname[yytoken]);
  YYSIZE_T yysize = yysize0;
  enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat. */
  char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
  /* Number of reported tokens (one for the "unexpected", one per
     "expected"). */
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
  if (yytoken != YYEMPTY)
    {
      int yyn = yypact[*yyssp];
      yyarg[yycount++] = yytname[yytoken];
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
            if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR
                && !yytable_value_is_error (yytable[yyx + yyn]))
              {
                if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
                  {
                    yycount = 1;
                    yysize = yysize0;
                    break;
                  }
                yyarg[yycount++] = yytname[yyx];
                {
                  YYSIZE_T yysize1 = yysize + yytnamerr (YY_NULLPTR, yytname[yyx]);
                  if (! (yysize <= yysize1
                         && yysize1 <= YYSTACK_ALLOC_MAXIMUM))
                    return 2;
                  yysize = yysize1;
                }
              }
        }
    }

  switch (yycount)
    {
# define YYCASE_(N, S)                      \
      case N:                               \
        yyformat = S;                       \
      break
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
# undef YYCASE_
    }

  {
    YYSIZE_T yysize1 = yysize + yystrlen (yyformat);
    if (! (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM))
      return 2;
    yysize = yysize1;
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return 1;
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
          yyp += yytnamerr (yyp, yyarg[yyi++]);
          yyformat += 2;
        }
      else
        {
          yyp++;
          yyformat++;
        }
  }
  return 0;
}
#endif /* YYERROR_VERBOSE */

/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
{
  YYUSE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YYUSE (yytype);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}




/* The lookahead symbol.  */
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
    int yystate;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus;

    /* The stacks and their tools:
       'yyss': related to states.
       'yyvs': related to semantic values.

       Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* The state stack.  */
    yytype_int16 yyssa[YYINITDEPTH];
    yytype_int16 *yyss;
    yytype_int16 *yyssp;

    /* The semantic value stack.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs;
    YYSTYPE *yyvsp;

    YYSIZE_T yystacksize;

  int yyn;
  int yyresult;
  /* Lookahead token as an internal (translated) token number.  */
  int yytoken = 0;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  yyssp = yyss = yyssa;
  yyvsp = yyvs = yyvsa;
  yystacksize = YYINITDEPTH;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY; /* Cause a token to be read.  */
  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        YYSTYPE *yyvs1 = yyvs;
        yytype_int16 *yyss1 = yyss;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * sizeof (*yyssp),
                    &yyvs1, yysize * sizeof (*yyvsp),
                    &yystacksize);

        yyss = yyss1;
        yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yytype_int16 *yyss1 = yyss;
        union yyalloc *yyptr =
          (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
        if (! yyptr)
          goto yyexhaustedlab;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
                  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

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

  /* YYCHAR is either YYEMPTY or YYEOF or a valid lookahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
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

  /* Discard the shifted token.  */
  yychar = YYEMPTY;

  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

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
| yyreduce -- Do a reduction.  |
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
        case 2:
#line 294 "csqpy.y" /* yacc.c:1646  */
    { pstate->runneroptions|=RT_CANRUNSLEEP; }
#line 2358 "csqpy.c" /* yacc.c:1646  */
    break;

  case 3:
#line 294 "csqpy.y" /* yacc.c:1646  */
    {
/*
** reposition lex pointer to first unparsed char
*/
			    if (yychar==0)
				pstate->ibufp--;
			    else if (yychar>0)
				pstate->ibufp=pstate->tokstart;
			    status=rxx_execute(NULL, NULL);
			    FAILCHECK
			    YYACCEPT;
			}
#line 2375 "csqpy.c" /* yacc.c:1646  */
    break;

  case 4:
#line 306 "csqpy.y" /* yacc.c:1646  */
    {
/*
** reposition lex pointer to first unparsed char
*/
			    if (yychar==0)
				pstate->ibufp--;
			    else if (yychar>0)
				pstate->ibufp=pstate->tokstart;
			    status=rxx_execute(NULL, NULL);
			    FAILCHECK
			    YYACCEPT;
			}
#line 2392 "csqpy.c" /* yacc.c:1646  */
    break;

  case 5:
#line 318 "csqpy.y" /* yacc.c:1646  */
    {
/*
** reposition lex pointer to first unparsed char
*/
			    if (yychar==0)
				pstate->ibufp--;
			    else if (yychar>0)
				pstate->ibufp=pstate->tokstart;
			    status=rxx_execute(NULL, NULL);
			    FAILCHECK
			    YYACCEPT;
			}
#line 2409 "csqpy.c" /* yacc.c:1646  */
    break;

  case 6:
#line 330 "csqpy.y" /* yacc.c:1646  */
    {
/*
** reposition lex pointer to first unparsed char
*/
			    if (yychar==0)
				pstate->ibufp--;
			    else if (yychar>0)
				pstate->ibufp=pstate->tokstart;
			    status=rxx_execute(NULL, NULL);
			    FAILCHECK
			    YYACCEPT;
			}
#line 2426 "csqpy.c" /* yacc.c:1646  */
    break;

  case 7:
#line 342 "csqpy.y" /* yacc.c:1646  */
    {
		pstate->runneroptions|=(RT_CANRUNSLEEP|RT_CANSYSTEM);
	  }
#line 2434 "csqpy.c" /* yacc.c:1646  */
    break;

  case 9:
#line 351 "csqpy.y" /* yacc.c:1646  */
    {
			    if (!pstate->control.count)
				FAILSYN;
			    switch (((controlstack_t *)
					fgw_stackpeek(&pstate->control))->state)
			    {
			      case S_COMPOUND:
			      case S_DISCOMP:
				break;
			      default:
				FAILSYN;
			    }
			}
#line 2452 "csqpy.c" /* yacc.c:1646  */
    break;

  case 10:
#line 363 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if ((c=((controlstack_t *)
				fgw_stackpeek(&pstate->control)))->state)
			    {
				pstate->ssp->sqlend=c->text_end;
				endstmt_sql();
				if (rsx_sqlrun(TOKPTR(c->text_start)))
				    FAILCHECK
			    }
			    rsx_endctrl();
			}
#line 2470 "csqpy.c" /* yacc.c:1646  */
    break;

  case 11:
#line 376 "csqpy.y" /* yacc.c:1646  */
    {
			    if (!pstate->control.count)
				FAILSYN;
			    switch (((controlstack_t *)
					fgw_stackpeek(&pstate->control))->state)
			    {
			      case S_DISIMM:
			      case S_IMMEDIATE:
				break;
			      default:
				FAILSYN;
			    }
			    rsx_endctrl();
			}
#line 2489 "csqpy.c" /* yacc.c:1646  */
    break;

  case 12:
#line 390 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t c;

			    memset(&c, 0, sizeof(c));
			    if (pstate->control.count)
				switch (((controlstack_t *)
				    fgw_stackpeek(&pstate->control))->state)
				{
				  case S_ACTIVE:
				    c.state=S_IMMEDIATE;
				    break;
				  case S_IMMEDIATE:
				  case S_DISIMM:
				  case S_COMPOUND:
				  case S_DISCOMP:
				  case S_INPROC:
				  case S_DISPROC:
				    FAILSYN;
				    break;
				  default:
				    c.state=S_DISIMM;
				}
			    else
				c.state=S_IMMEDIATE;
			    fgw_stackpush(&pstate->control, (char *) &c);
			}
#line 2520 "csqpy.c" /* yacc.c:1646  */
    break;

  case 14:
#line 416 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t c;

			    memset(&c, 0, sizeof(c));
			    if (pstate->control.count)
				switch (((controlstack_t *)
				    fgw_stackpeek(&pstate->control))->state)
				{
				  case S_ACTIVE:
				    c.state=S_COMPOUND;
				    break;
				  case S_IMMEDIATE:
				  case S_DISIMM:
				  case S_COMPOUND:
				  case S_DISCOMP:
				  case S_INPROC:
				  case S_DISPROC:
				    FAILSYN;
				    break;
				  default:
				    c.state=S_DISCOMP;
				}
			    else
				c.state=S_COMPOUND;
			    fgw_stackpush(&pstate->control, (char *) &c);
			}
#line 2551 "csqpy.c" /* yacc.c:1646  */
    break;

  case 17:
#line 443 "csqpy.y" /* yacc.c:1646  */
    {
	    int s;
	    instruction_t *i;
	    controlstack_t *c;

	    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
	    s=pstate->control.count? c->state: S_ACTIVE;
	    switch (s)
	    {
	      case S_IMMEDIATE:
		MARK_STMT
		endstmt_sql();
		if (rqx_registerstatement(pstate, rqx_newstatement(pstate)))
		    FAIL(RC_NOMEM)
		i=rxx_newinstr(pstate);
		FAILCHECK
		i->func=rsx_curcon;
		if (rsx_sqlrun(STMTPTR(pstate->ssp)))
		    FAILCHECK
		YYACCEPT;
	      case S_COMPOUND:
		MARK_STMT

		/* accrue beginning and end as we go along, and leave the statement unmarked */
		if (!c->text_start)
		    c->text_start=pstate->ssp->sqlstart;
		c->text_end=pstate->ssp->sqlend;
		pstate->ssp->sqlend=0;
		YYACCEPT;
	      case S_DISIMM:
	      case S_DISCOMP:
		NEXT_STMT
		break;
	    }
	  }
#line 2591 "csqpy.c" /* yacc.c:1646  */
    break;

  case 19:
#line 479 "csqpy.y" /* yacc.c:1646  */
    {
			    if (pstate->flags & PF_QUIT)
				rsx_quit();
			    else
				FAILSYN;
			}
#line 2602 "csqpy.c" /* yacc.c:1646  */
    break;

  case 20:
#line 485 "csqpy.y" /* yacc.c:1646  */
    {
			    if (!pstate->control.count)
				FAILSYN;
			    if (((controlstack_t *)
				fgw_stackpeek(&pstate->control))->stmt_type!=
				(yyvsp[0].stack).type)
				FAILSYN;
			}
#line 2615 "csqpy.c" /* yacc.c:1646  */
    break;

  case 21:
#line 492 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if ((c=((controlstack_t *)
				fgw_stackpeek(&pstate->control)))->state)
			    {
				if (rsx_sqlrun(TOKPTR(c->text_start)))
				    FAILCHECK
			    }
			    rsx_endctrl();
			}
#line 2631 "csqpy.c" /* yacc.c:1646  */
    break;

  case 22:
#line 503 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t c;

			    memset(&c, 0, sizeof(c));
			    c.stmt_type=(yyvsp[-1].stack).type;
			    if (pstate->control.count)
				switch (((controlstack_t *)
				    fgw_stackpeek(&pstate->control))->state)
				{
				  case S_ACTIVE:
				    c.state=S_INPROC;
				    break;
				  case S_INPROC:
				  case S_DISPROC:
				    FAILSYN;
				    break;
				  default:
				    c.state=S_DISPROC;
				}
			    else
				c.state=S_INPROC;
			    c.text_start=(yyvsp[-2].tstart);
			    fgw_stackpush(&pstate->control, (char *) &c);
			}
#line 2660 "csqpy.c" /* yacc.c:1646  */
    break;

  case 23:
#line 527 "csqpy.y" /* yacc.c:1646  */
    {
	    int s;

	    s=pstate->control.count? ((controlstack_t *)
		fgw_stackpeek(&pstate->control))->state: S_ACTIVE;
	    switch (s)
	    {
	      case S_INPROC:
	      case S_DISPROC:
		NEXT_STMT
	    }
	  }
#line 2677 "csqpy.c" /* yacc.c:1646  */
    break;

  case 25:
#line 540 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_FUNCTION; }
#line 2683 "csqpy.c" /* yacc.c:1646  */
    break;

  case 26:
#line 541 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_PROCEDURE; }
#line 2689 "csqpy.c" /* yacc.c:1646  */
    break;

  case 27:
#line 546 "csqpy.y" /* yacc.c:1646  */
    {
/*
** if we don't have to do anything, we don't parse, just accept
*/
	    if (pstate->control.count &&
		((controlstack_t *) fgw_stackpeek(&pstate->control))->state<
							S_ACTIVE)
	    {
		controlstack_t c;
		int stop_tok=0;

		memset(&c, 0, sizeof(c));
		switch (yychar)
		{
		  case KW_IF:
		    c.stmt_type=T_IF;
		    stop_tok=KW_THEN;
		    break;
		  case KW_WHILE:
		    c.stmt_type=T_WHILE;
		    stop_tok=KW_DO;
		    break;
		  case KW_FOR:
		    c.stmt_type=T_FOR;
		    stop_tok=KW_DO;
		    break;
		  case KW_FOREACH:
		    c.stmt_type=T_FOREACH;
		    stop_tok=KW_DO;
		    break;
		  case KW_CLONE:
		    c.stmt_type=T_CLONE;
		    break;
		  case KW_WAIT:
		    c.stmt_type=T_WAIT;
		    break;
		}
		c.state=S_DISABLED;
		fgw_stackpush(&pstate->control, (char *) &c);
#ifdef PUREPARSER
		draintokens_ctrl(stop_tok);
		YYACCEPT;
#else
		NEXT_STMT
#endif
	    }
	  }
#line 2741 "csqpy.c" /* yacc.c:1646  */
    break;

  case 29:
#line 593 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if ((yyvsp[-1].stack).type!=KW_DONE && (yyvsp[-1].stack).type!=c->stmt_type)
				FAILSYN
			    switch(c->stmt_type)
			    {
			      case T_FOR:
				rsx_endfor(c);
				FAILCHECK
				break;
			      case T_FOREACH:
				rsx_endforeach(c);
				FAILCHECK
				break;
			      case T_WHILE:
				rsx_endwhile(c);
				break;
			      case T_CLONE:
				if (rsx_endclone(c))
				    FAILCHECK
				break;
			      case T_WAIT:
				rsx_endwait(c);
				FAILCHECK
				break;
			      default:
				FAILSYN;
			    }
			}
#line 2779 "csqpy.c" /* yacc.c:1646  */
    break;

  case 30:
#line 626 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_IF)
				FAILSYN;
			}
#line 2793 "csqpy.c" /* yacc.c:1646  */
    break;

  case 31:
#line 634 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_elif();
                            FAILCHECK;
			}
#line 2802 "csqpy.c" /* yacc.c:1646  */
    break;

  case 33:
#line 638 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_IF)
				FAILSYN;
			    rsx_else(c);
			}
#line 2817 "csqpy.c" /* yacc.c:1646  */
    break;

  case 35:
#line 648 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_IF)
				FAILSYN;
			    rsx_endctrl();
			}
#line 2832 "csqpy.c" /* yacc.c:1646  */
    break;

  case 36:
#line 658 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_CLONE)
				FAILSYN
			    else if (c->flags & CS_ISCHILD)
			    {
				if (c->state==S_DISCLD)
				    FAILSYN
			    }
			    else if (c->state==S_ACTIVE)
				FAILSYN;
			    rsx_parent(c);
			}
#line 2854 "csqpy.c" /* yacc.c:1646  */
    break;

  case 38:
#line 675 "csqpy.y" /* yacc.c:1646  */
    { 
	    if (pstate->control.count &&
		((controlstack_t *) fgw_stackpeek(&pstate->control))->state!=
		  S_ACTIVE)
		{
		    NEXT_STMT
		}
	  }
#line 2867 "csqpy.c" /* yacc.c:1646  */
    break;

  case 40:
#line 685 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_DONE; }
#line 2873 "csqpy.c" /* yacc.c:1646  */
    break;

  case 41:
#line 686 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_FOR; }
#line 2879 "csqpy.c" /* yacc.c:1646  */
    break;

  case 42:
#line 687 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_FOREACH; }
#line 2885 "csqpy.c" /* yacc.c:1646  */
    break;

  case 43:
#line 688 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_WHILE; }
#line 2891 "csqpy.c" /* yacc.c:1646  */
    break;

  case 44:
#line 689 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_CLONE; }
#line 2897 "csqpy.c" /* yacc.c:1646  */
    break;

  case 45:
#line 690 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_WAIT; }
#line 2903 "csqpy.c" /* yacc.c:1646  */
    break;

  case 50:
#line 701 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t c;

			    memset(&c, 0, sizeof(c));
			    rxx_swappcode(&pstate->pcode, &c.destvar);
			    c.stmt_type=T_FOR;
			    fgw_stackpush(&pstate->control, (char *) &c);
			    pstate->parseroptions|=SAFECOPYHACK;
			}
#line 2917 "csqpy.c" /* yacc.c:1646  */
    break;

  case 51:
#line 709 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions&=~SAFECOPYHACK;
			    rsx_for();
			    FAILCHECK;
			}
#line 2927 "csqpy.c" /* yacc.c:1646  */
    break;

  case 53:
#line 714 "csqpy.y" /* yacc.c:1646  */
    {
			    endstmt_sql();
			    if ((yyvsp[-5].var))
			    {
				instruction_t *i;

				i=rxx_newinstr(pstate);
				FAILCHECK
				i->func=rsx_setcursor;
				i->constant.type=CSTRINGTYPE;
				i->constant.val.string= (yyvsp[-5].var);
			        i->constant.flags|=EF_NOTONTSS;
			    }
			    if (rsx_foreach(&(yyvsp[-2].pcode)))
				FAILCHECK;
			}
#line 2948 "csqpy.c" /* yacc.c:1646  */
    break;

  case 55:
#line 730 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_while();
			    FAILCHECK;
			}
#line 2957 "csqpy.c" /* yacc.c:1646  */
    break;

  case 57:
#line 734 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t c;

			    memset(&c, 0, sizeof(c));

			    /* count is in destvar */
			    rxx_swappcode(&pstate->pcode, &c.destvar);
			    c.stmt_type=T_CLONE;
			    fgw_stackpush(&pstate->control, (char *) &c);
			}
#line 2972 "csqpy.c" /* yacc.c:1646  */
    break;

  case 58:
#line 743 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);

			    /* destvar is in destvar, count in pcode */
			    rxx_swappcode(&pstate->pcode, &c->destvar);

			    /* count is in clone */
			    rxx_swappcode(&pstate->pcode, &c->clone);

			}
#line 2989 "csqpy.c" /* yacc.c:1646  */
    break;

  case 59:
#line 754 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);

			    /* pid is in clone, count in pcode */
			    rxx_swappcode(&pstate->pcode, &c->clone);
			    rsx_clone(c);
			    FAILCHECK;
			}
#line 3004 "csqpy.c" /* yacc.c:1646  */
    break;

  case 61:
#line 764 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions|=SAFECOPYHACK;
			}
#line 3012 "csqpy.c" /* yacc.c:1646  */
    break;

  case 62:
#line 766 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t c;

			    memset(&c, 0, sizeof(c));
			    rxx_swappcode(&pstate->pcode, &c.destvar);
			    c.stmt_type=T_WAIT;
			    fgw_stackpush(&pstate->control, (char *) &c);
			    pstate->parseroptions&=~SAFECOPYHACK;
			}
#line 3026 "csqpy.c" /* yacc.c:1646  */
    break;

  case 63:
#line 774 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    rxx_swappcode(&pstate->pcode, &c->destvar);
			    rsx_wait(c);
			    FAILCHECK;
			}
#line 3039 "csqpy.c" /* yacc.c:1646  */
    break;

  case 65:
#line 782 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_if();
                            FAILCHECK;
			}
#line 3048 "csqpy.c" /* yacc.c:1646  */
    break;

  case 71:
#line 798 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->phase1.next_stmt_start=pstate->tokstart;
			}
#line 3056 "csqpy.c" /* yacc.c:1646  */
    break;

  case 73:
#line 803 "csqpy.y" /* yacc.c:1646  */
    {
			    YYACCEPT;
			}
#line 3064 "csqpy.c" /* yacc.c:1646  */
    break;

  case 74:
#line 807 "csqpy.y" /* yacc.c:1646  */
    { (yyval.var)=(yyvsp[0].var); }
#line 3070 "csqpy.c" /* yacc.c:1646  */
    break;

  case 75:
#line 808 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->ssp->sqlstart=(yyvsp[-4].tstart);
			    (yyval.var)=NULL;
			}
#line 3079 "csqpy.c" /* yacc.c:1646  */
    break;

  case 76:
#line 812 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->ssp->sqlstart=(yyvsp[-3].tstart);
			    (yyval.var)=NULL;
			}
#line 3088 "csqpy.c" /* yacc.c:1646  */
    break;

  case 77:
#line 816 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_executeout;
			    markend_sql((yyvsp[-3].tstart));
			    endstmt_sql();
			    (yyval.var)=NULL;
			}
#line 3103 "csqpy.c" /* yacc.c:1646  */
    break;

  case 78:
#line 827 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->ssp->sqlstart=(yyvsp[-2].tstart);
			    (yyval.var)=(yyvsp[-3].var);
			}
#line 3112 "csqpy.c" /* yacc.c:1646  */
    break;

  case 79:
#line 831 "csqpy.y" /* yacc.c:1646  */
    { (yyval.var)=NULL; }
#line 3118 "csqpy.c" /* yacc.c:1646  */
    break;

  case 80:
#line 833 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.var)=(yyvsp[-3].var);
				}
#line 3126 "csqpy.c" /* yacc.c:1646  */
    break;

  case 81:
#line 836 "csqpy.y" /* yacc.c:1646  */
    { (yyval.var)=NULL; }
#line 3132 "csqpy.c" /* yacc.c:1646  */
    break;

  case 82:
#line 838 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->stmt->options|=SO_WITHHOLD; }
#line 3138 "csqpy.c" /* yacc.c:1646  */
    break;

  case 84:
#line 845 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_breaks(S_DISABLED);
			    FAILCHECK;
			}
#line 3147 "csqpy.c" /* yacc.c:1646  */
    break;

  case 85:
#line 849 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_breaks(S_CONTINUE);
			    FAILCHECK;
			}
#line 3156 "csqpy.c" /* yacc.c:1646  */
    break;

  case 86:
#line 853 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[-1].instr), sizeof(instruction_t));
			    rsx_dispose();
			    FAILCHECK;
			}
#line 3170 "csqpy.c" /* yacc.c:1646  */
    break;

  case 87:
#line 862 "csqpy.y" /* yacc.c:1646  */
    {
			    rqf_setwidth(pstate->ssp->stmt, pstate->width);
	  		}
#line 3178 "csqpy.c" /* yacc.c:1646  */
    break;

  case 88:
#line 864 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_display(&(yyvsp[-1].pcode));
			    FAILCHECK;
			}
#line 3187 "csqpy.c" /* yacc.c:1646  */
    break;

  case 91:
#line 870 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_width();
			    FAILCHECK;
			}
#line 3196 "csqpy.c" /* yacc.c:1646  */
    break;

  case 93:
#line 875 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_errorlog();
			    FAILCHECK;
			}
#line 3205 "csqpy.c" /* yacc.c:1646  */
    break;

  case 97:
#line 883 "csqpy.y" /* yacc.c:1646  */
    {
/* FIXME: implemented only if using 4gl - DEPRECATE */
#if defined(I4GLVER)
			    char *s=TOKPTR(pstate->tokstart);

			    MARK_STMT
			    endstmt_sql();
			    if (rsx_load(s))
				FAILCHECK
			    YYACCEPT;
#else
			    FAIL(RC_NLNKD);
#endif
			}
#line 3224 "csqpy.c" /* yacc.c:1646  */
    break;

  case 98:
#line 898 "csqpy.y" /* yacc.c:1646  */
    {
/* FIXME: implemented only if using 4gl - DEPRECATE */
#if defined(I4GLVER)
			    char *s=TOKPTR(pstate->tokstart);

			    MARK_STMT
			    endstmt_sql();
			    if (rsx_unload(s))
				FAILCHECK
			    YYACCEPT;
#else
			    FAIL(RC_NLNKD)
#endif
			}
#line 3243 "csqpy.c" /* yacc.c:1646  */
    break;

  case 99:
#line 912 "csqpy.y" /* yacc.c:1646  */
    {
			    if (rsx_exit())
				FAILCHECK;
			}
#line 3252 "csqpy.c" /* yacc.c:1646  */
    break;

  case 100:
#line 916 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_evalexpr();
			    FAILCHECK;
			}
#line 3261 "csqpy.c" /* yacc.c:1646  */
    break;

  case 103:
#line 923 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_outputto("w");
			    FAILCHECK;
			}
#line 3270 "csqpy.c" /* yacc.c:1646  */
    break;

  case 104:
#line 927 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_pipeto();
			    FAILCHECK;
			}
#line 3279 "csqpy.c" /* yacc.c:1646  */
    break;

  case 105:
#line 931 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_writeto();
			    FAILCHECK;
			}
#line 3288 "csqpy.c" /* yacc.c:1646  */
    break;

  case 106:
#line 935 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_appenddefault();
			    FAILCHECK;
			}
#line 3297 "csqpy.c" /* yacc.c:1646  */
    break;

  case 107:
#line 939 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_outputto("a");
			    FAILCHECK;
			}
#line 3306 "csqpy.c" /* yacc.c:1646  */
    break;

  case 109:
#line 946 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_inputfrom;
			}
#line 3318 "csqpy.c" /* yacc.c:1646  */
    break;

  case 110:
#line 953 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_pipefrom;
			}
#line 3330 "csqpy.c" /* yacc.c:1646  */
    break;

  case 111:
#line 960 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_readfrom;
			}
#line 3342 "csqpy.c" /* yacc.c:1646  */
    break;

  case 112:
#line 968 "csqpy.y" /* yacc.c:1646  */
    {
			    if (pstate->style!=F_NONE)
				FAIL(RC_NOFMT)
			    rsx_flagreset(PF_ISHTML);
			}
#line 3352 "csqpy.c" /* yacc.c:1646  */
    break;

  case 113:
#line 973 "csqpy.y" /* yacc.c:1646  */
    { rsx_flagset(PF_ISHTML); }
#line 3358 "csqpy.c" /* yacc.c:1646  */
    break;

  case 114:
#line 975 "csqpy.y" /* yacc.c:1646  */
    { rsx_flagset(PF_ERRORCONT); }
#line 3364 "csqpy.c" /* yacc.c:1646  */
    break;

  case 115:
#line 976 "csqpy.y" /* yacc.c:1646  */
    { rsx_flagreset(PF_ERRORCONT); }
#line 3370 "csqpy.c" /* yacc.c:1646  */
    break;

  case 120:
#line 984 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;
			    int r;

                            i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_constant;
			    i->constant.type=CSTRINGTYPE;
			    i->constant.val.string=(yyvsp[-3].stack).val.string;
			    i->constant.flags|=EF_NOTONTSS;
			    if ((yyvsp[-2].stack).type)
				i->constant.count++;
			    if ((yyvsp[-1].stack).type)
				i->constant.count+=2;
			    switch ((yyvsp[-4].stack).type)
			    {
			      case KW_DEFAULT:
				r=rsx_defconnect(((yyvsp[0].tstart)<0)? NULL: TOKPTR((yyvsp[0].tstart)));
				break;
			      default:
				r=rsx_connect(((yyvsp[0].tstart)<0)? NULL: TOKPTR((yyvsp[0].tstart)));
			    }
			    if (r)
				FAILCHECK;
			}
#line 3400 "csqpy.c" /* yacc.c:1646  */
    break;

  case 121:
#line 1009 "csqpy.y" /* yacc.c:1646  */
    {
			    int r;

			    switch ((yyvsp[-1].stack).type)
			    {
			      case KW_CONNECTION:
				r=rsx_setconnection();
				break;
			      case KW_SOURCE:
				r=rsx_setsource((yyvsp[-1].stack).val.string);
				break;
			      default:
				r=rsx_setdefault();
			    }
			    if (r)
				FAILCHECK;
			}
#line 3422 "csqpy.c" /* yacc.c:1646  */
    break;

  case 122:
#line 1026 "csqpy.y" /* yacc.c:1646  */
    {
			    int r;

			    switch ((yyvsp[-1].stack).type)
			    {
			      case KW_CONNECTION:
				r=rsx_disconnect();
				break;
			      case KW_SOURCE:
				r=rsx_srcdisconnect((yyvsp[-1].stack).val.string);
				break;
			      default:
				r=rsx_defdisconnect();
			    }
			    if (r)
				FAILCHECK;
			}
#line 3444 "csqpy.c" /* yacc.c:1646  */
    break;

  case 123:
#line 1044 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=0; }
#line 3450 "csqpy.c" /* yacc.c:1646  */
    break;

  case 124:
#line 1045 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_AS; }
#line 3456 "csqpy.c" /* yacc.c:1646  */
    break;

  case 125:
#line 1047 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=0; }
#line 3462 "csqpy.c" /* yacc.c:1646  */
    break;

  case 126:
#line 1048 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_USER; }
#line 3468 "csqpy.c" /* yacc.c:1646  */
    break;

  case 127:
#line 1050 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=-1; }
#line 3474 "csqpy.c" /* yacc.c:1646  */
    break;

  case 128:
#line 1051 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=(yyvsp[0].tstart); }
#line 3480 "csqpy.c" /* yacc.c:1646  */
    break;

  case 129:
#line 1053 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_DEFAULT; }
#line 3486 "csqpy.c" /* yacc.c:1646  */
    break;

  case 130:
#line 1054 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_CONNECTION; }
#line 3492 "csqpy.c" /* yacc.c:1646  */
    break;

  case 131:
#line 1056 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack)=(yyvsp[0].stack); }
#line 3498 "csqpy.c" /* yacc.c:1646  */
    break;

  case 132:
#line 1057 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_CONNECTION; }
#line 3504 "csqpy.c" /* yacc.c:1646  */
    break;

  case 133:
#line 1059 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).val.string=NULL;
			    (yyval.stack).type=KW_DEFAULT;
			}
#line 3513 "csqpy.c" /* yacc.c:1646  */
    break;

  case 134:
#line 1063 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).val.string=(yyvsp[0].var);
			    (yyval.stack).type=KW_SOURCE;
			}
#line 3522 "csqpy.c" /* yacc.c:1646  */
    break;

  case 136:
#line 1073 "csqpy.y" /* yacc.c:1646  */
    {
			    endstmt_sql();
			    if (rsx_prepare(&(yyvsp[-1].pcode)))
				FAILCHECK;
			}
#line 3532 "csqpy.c" /* yacc.c:1646  */
    break;

  case 137:
#line 1080 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

                            i=rxx_newinstr(pstate);
                            FAILCHECK
                            i->func=rsx_executeout;
			}
#line 3544 "csqpy.c" /* yacc.c:1646  */
    break;

  case 139:
#line 1087 "csqpy.y" /* yacc.c:1646  */
    {
			    if (rsx_free())
				FAILCHECK;
			}
#line 3553 "csqpy.c" /* yacc.c:1646  */
    break;

  case 140:
#line 1093 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 3559 "csqpy.c" /* yacc.c:1646  */
    break;

  case 141:
#line 1094 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[-1].tstart); }
#line 3565 "csqpy.c" /* yacc.c:1646  */
    break;

  case 142:
#line 1095 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 3571 "csqpy.c" /* yacc.c:1646  */
    break;

  case 144:
#line 1099 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=pstate->tokstart; }
#line 3577 "csqpy.c" /* yacc.c:1646  */
    break;

  case 146:
#line 1102 "csqpy.y" /* yacc.c:1646  */
    {
			    endstmt_sql();
			    if (rsx_sqlrun(STMTPTR(pstate->ssp)))
		    		FAILCHECK;
			}
#line 3587 "csqpy.c" /* yacc.c:1646  */
    break;

  case 152:
#line 1116 "csqpy.y" /* yacc.c:1646  */
    {
			    rxx_swappcode(&pstate->pcode,
					  &pstate->ssp->stmt->aggregates);
			    pstate->parseroptions|=AGGREGATEHACK;
	  }
#line 3597 "csqpy.c" /* yacc.c:1646  */
    break;

  case 153:
#line 1120 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions&=~AGGREGATEHACK;
			    rxx_swappcode(&pstate->pcode,
					  &pstate->ssp->stmt->aggregates);
			    markend_sql((yyvsp[-2].tstart));
			}
#line 3608 "csqpy.c" /* yacc.c:1646  */
    break;

  case 158:
#line 1133 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;
		   	    parsestack_t p;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_whenbool;
			    p.type=KW_AGGREGATE;
			    p.instr=i;
			    fgw_stackpush(&pstate->parsestack, (char *) &p);
			}
#line 3624 "csqpy.c" /* yacc.c:1646  */
    break;

  case 159:
#line 1143 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *e;
			    parsestack_t *p;

			    p=(parsestack_t *) fgw_stackpop(&pstate->parsestack);
			    p->instr->skip_to=rxx_setjump(pstate);
			}
#line 3636 "csqpy.c" /* yacc.c:1646  */
    break;

  case 167:
#line 1161 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;
		   	    parsestack_t p;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_whenbool;
			    p.type=KW_AGGREGATE;
			    p.instr=i;
			    fgw_stackpush(&pstate->parsestack, (char *) &p);
			}
#line 3652 "csqpy.c" /* yacc.c:1646  */
    break;

  case 168:
#line 1171 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *e;
			    parsestack_t *p;

			    p=(parsestack_t *) fgw_stackpop(&pstate->parsestack);
			    p->instr->skip_to=rxx_setjump(pstate);
			}
#line 3664 "csqpy.c" /* yacc.c:1646  */
    break;

  case 173:
#line 1185 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_aggrbreak;
			    if ((yyvsp[-1].stack).type==KW_REJECT)
				i->flags|=RT_HASREJECT;
			}
#line 3678 "csqpy.c" /* yacc.c:1646  */
    break;

  case 174:
#line 1194 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_aggrcont;
			    if ((yyvsp[-1].stack).type==KW_REJECT)
				i->flags|=RT_HASREJECT;
			}
#line 3692 "csqpy.c" /* yacc.c:1646  */
    break;

  case 175:
#line 1204 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=0; }
#line 3698 "csqpy.c" /* yacc.c:1646  */
    break;

  case 176:
#line 1205 "csqpy.y" /* yacc.c:1646  */
    {
			    if (!(pstate->parseroptions & REJECTHACK))
				FAIL(RC_NRJCT)
			    (yyval.stack).type=KW_REJECT;
			}
#line 3708 "csqpy.c" /* yacc.c:1646  */
    break;

  case 178:
#line 1212 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign2;
			}
#line 3720 "csqpy.c" /* yacc.c:1646  */
    break;

  case 179:
#line 1219 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    if ((yyvsp[0].stack).count!=(yyvsp[-1].fntok)->tl_parmcount && (yyvsp[-1].fntok)->tl_parmcount>=0)
				FAIL(RC_WACNT)
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=(yyvsp[-1].fntok)->tl_func;
			}
#line 3734 "csqpy.c" /* yacc.c:1646  */
    break;

  case 180:
#line 1227 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign2;
			    i->flags|=RT_DITCHRES;
			}
#line 3747 "csqpy.c" /* yacc.c:1646  */
    break;

  case 181:
#line 1235 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign2;
			}
#line 3759 "csqpy.c" /* yacc.c:1646  */
    break;

  case 182:
#line 1243 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[0].instr), sizeof(instruction_t));
			}
#line 3771 "csqpy.c" /* yacc.c:1646  */
    break;

  case 184:
#line 1251 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign;
			}
#line 3783 "csqpy.c" /* yacc.c:1646  */
    break;

  case 185:
#line 1258 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions&=~FUNCHACK;
			}
#line 3791 "csqpy.c" /* yacc.c:1646  */
    break;

  case 186:
#line 1260 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=(yyvsp[-3].instr).func;
			    i->constant.type=(yyvsp[-3].instr).constant.type;
			    i->constant.val.intvalue=
			        (yyvsp[-3].instr).constant.val.intvalue;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign;
			}
#line 3809 "csqpy.c" /* yacc.c:1646  */
    break;

  case 187:
#line 1273 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    pstate->parseroptions&=~FUNCHACK;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_variable2;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=(yyvsp[0].instr).func;
			    i->constant.type=(yyvsp[0].instr).constant.type;
			    i->constant.val.intvalue=
			        (yyvsp[0].instr).constant.val.intvalue;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign;
		   }
#line 3831 "csqpy.c" /* yacc.c:1646  */
    break;

  case 188:
#line 1290 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_variable2;
			}
#line 3843 "csqpy.c" /* yacc.c:1646  */
    break;

  case 189:
#line 1296 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=(yyvsp[-3].instr).func;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign;
			}
#line 3858 "csqpy.c" /* yacc.c:1646  */
    break;

  case 190:
#line 1306 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign;
			    i->flags=(yyvsp[-2].instr).flags;
			}
#line 3871 "csqpy.c" /* yacc.c:1646  */
    break;

  case 191:
#line 1314 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_listcount;
			    i->constant.count=(yyvsp[0].stack).count+1;
			    i->constant.flags|=(yyvsp[0].stack).flags;
			}
#line 3885 "csqpy.c" /* yacc.c:1646  */
    break;

  case 192:
#line 1322 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions|=MULTIASSNHACK;
			}
#line 3893 "csqpy.c" /* yacc.c:1646  */
    break;

  case 193:
#line 1324 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    pstate->parseroptions&=~MULTIASSNHACK;
			    (yyvsp[0].insptr)->constant.flags|=EF_VARIABLELIST;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign3;
			}
#line 3907 "csqpy.c" /* yacc.c:1646  */
    break;

  case 194:
#line 1337 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 3913 "csqpy.c" /* yacc.c:1646  */
    break;

  case 195:
#line 1339 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_add;
			}
#line 3921 "csqpy.c" /* yacc.c:1646  */
    break;

  case 196:
#line 1342 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_sub;
			}
#line 3929 "csqpy.c" /* yacc.c:1646  */
    break;

  case 197:
#line 1345 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_mul;
			}
#line 3937 "csqpy.c" /* yacc.c:1646  */
    break;

  case 198:
#line 1348 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_div;
			}
#line 3945 "csqpy.c" /* yacc.c:1646  */
    break;

  case 199:
#line 1351 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_dpipe;
			}
#line 3953 "csqpy.c" /* yacc.c:1646  */
    break;

  case 201:
#line 1356 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    if ((yyvsp[-1].fntok)->tl_parmcount>=0)
				(yyvsp[0].insptr)->constant.val.intvalue=(yyvsp[-1].fntok)->tl_parmcount;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=(yyvsp[-1].fntok)->tl_func;
			}
#line 3967 "csqpy.c" /* yacc.c:1646  */
    break;

  case 202:
#line 1366 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_emptylist;
			    i->constant.count=0;
			}
#line 3980 "csqpy.c" /* yacc.c:1646  */
    break;

  case 203:
#line 1374 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_listcount;
			    i->constant.count=(yyvsp[0].stack).count;
			    i->constant.flags|=(yyvsp[0].stack).flags;
			}
#line 3994 "csqpy.c" /* yacc.c:1646  */
    break;

  case 204:
#line 1384 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions|=RESVARHACK;
			}
#line 4002 "csqpy.c" /* yacc.c:1646  */
    break;

  case 205:
#line 1386 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions&=~RESVARHACK;
			    (yyval.stack)=(yyvsp[0].stack);
			}
#line 4011 "csqpy.c" /* yacc.c:1646  */
    break;

  case 206:
#line 1391 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).count=(yyvsp[-2].stack).count+1;
			    (yyval.stack).flags=(yyvsp[-2].stack).flags|(yyvsp[0].stack).flags;
			}
#line 4020 "csqpy.c" /* yacc.c:1646  */
    break;

  case 207:
#line 1395 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).count=1;
			    (yyval.stack).flags=(yyvsp[0].stack).flags;
			}
#line 4029 "csqpy.c" /* yacc.c:1646  */
    break;

  case 208:
#line 1400 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).flags=0;
			}
#line 4037 "csqpy.c" /* yacc.c:1646  */
    break;

  case 209:
#line 1403 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 4043 "csqpy.c" /* yacc.c:1646  */
    break;

  case 210:
#line 1403 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    pstate->parseroptions&=~FUNCHACK;
			    (yyval.stack).flags=0;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[-3].instr), sizeof(instruction_t));
			    i->constant.totype=(yyvsp[0].instr).constant.totype;
			    i->constant.qual=(yyvsp[0].instr).constant.val.intvalue;
			}
#line 4059 "csqpy.c" /* yacc.c:1646  */
    break;

  case 211:
#line 1414 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    (yyval.stack).flags=EF_VARIABLEDEST;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[-2].instr), sizeof(instruction_t));
			    i->flags|=RT_RESVAR;
			    i->constant.flags|=EF_EXPANDHASH;
			}
#line 4074 "csqpy.c" /* yacc.c:1646  */
    break;

  case 212:
#line 1424 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[-2].instr), sizeof(instruction_t));
			    i->flags|=RT_RESVAR;
			}
#line 4087 "csqpy.c" /* yacc.c:1646  */
    break;

  case 213:
#line 1431 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_identlist;
			    (yyval.stack).flags=EF_VARIABLELIST;
			}
#line 4100 "csqpy.c" /* yacc.c:1646  */
    break;

  case 214:
#line 1440 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_listcount;
			    i->constant.count=(yyvsp[0].stack).count;
			    i->constant.flags=(yyvsp[0].stack).flags;
			    (yyval.stack).count=(yyvsp[0].stack).count;
			    (yyval.stack).flags=(yyvsp[0].stack).flags;
			}
#line 4116 "csqpy.c" /* yacc.c:1646  */
    break;

  case 215:
#line 1452 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_listcount;
			    i->constant.count=(yyvsp[0].stack).count;
			    i->constant.flags|=(yyvsp[0].stack).flags;
			}
#line 4130 "csqpy.c" /* yacc.c:1646  */
    break;

  case 216:
#line 1462 "csqpy.y" /* yacc.c:1646  */
    {
			    endstmt_sql();
			    if (rsx_nonredirected(&(yyvsp[-1].pcode)))
				FAILCHECK;
			}
#line 4140 "csqpy.c" /* yacc.c:1646  */
    break;

  case 217:
#line 1467 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

                            i=rxx_newinstr(pstate);
                            FAILCHECK
			    i->func=rsx_redirect;
			}
#line 4152 "csqpy.c" /* yacc.c:1646  */
    break;

  case 218:
#line 1473 "csqpy.y" /* yacc.c:1646  */
    {
			    endstmt_sql();
/*
** only an insert with values clause or execute procedure, both with
** placeholders will do!
*/
			    if ((pstate->parseroptions & VALUESHACK))
				FAIL(RC_NOSTR);
			    if (rsx_redirected())
				FAILCHECK;
			}
#line 4168 "csqpy.c" /* yacc.c:1646  */
    break;

  case 219:
#line 1485 "csqpy.y" /* yacc.c:1646  */
    {
			    markend_sql((yyvsp[0].tstart)-1);
			    endstmt_sql();
			    if (rqx_registerstatement(pstate, rqx_newstatement(pstate)))
				FAIL(RC_NOMEM)
			    pstate->ssp->sqlstart=(yyvsp[0].tstart);
			    pstate->ssp->stmt->options|=SO_INSCURS;
			    if (pstate->errorinfo)
				pstate->ssp->line_count=pstate->errorinfo->line_count;
			}
#line 4183 "csqpy.c" /* yacc.c:1646  */
    break;

  case 221:
#line 1495 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

                            i=rxx_newinstr(pstate);
                            FAILCHECK
                            i->func=rsx_executein;
			    markend_sql((yyvsp[-1].tstart));
			    endstmt_sql();
			    if (rqx_registerstatement(pstate, rqx_newstatement(pstate)))
				FAIL(RC_NOMEM);
			}
#line 4199 "csqpy.c" /* yacc.c:1646  */
    break;

  case 222:
#line 1507 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=(yyvsp[0].tstart); }
#line 4205 "csqpy.c" /* yacc.c:1646  */
    break;

  case 223:
#line 1508 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=(yyvsp[-1].tstart); }
#line 4211 "csqpy.c" /* yacc.c:1646  */
    break;

  case 224:
#line 1509 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=(yyvsp[0].tstart); }
#line 4217 "csqpy.c" /* yacc.c:1646  */
    break;

  case 226:
#line 1512 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

			    markend_sql((yyvsp[-1].tstart));
                            i=rxx_newinstr(pstate);
                            FAILCHECK
                            i->func=rsx_autocommit;
			}
#line 4230 "csqpy.c" /* yacc.c:1646  */
    break;

  case 227:
#line 1521 "csqpy.y" /* yacc.c:1646  */
    {}
#line 4236 "csqpy.c" /* yacc.c:1646  */
    break;

  case 228:
#line 1522 "csqpy.y" /* yacc.c:1646  */
    {}
#line 4242 "csqpy.c" /* yacc.c:1646  */
    break;

  case 229:
#line 1523 "csqpy.y" /* yacc.c:1646  */
    {}
#line 4248 "csqpy.c" /* yacc.c:1646  */
    break;

  case 230:
#line 1525 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 4254 "csqpy.c" /* yacc.c:1646  */
    break;

  case 231:
#line 1526 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 4260 "csqpy.c" /* yacc.c:1646  */
    break;

  case 232:
#line 1527 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 4266 "csqpy.c" /* yacc.c:1646  */
    break;

  case 233:
#line 1529 "csqpy.y" /* yacc.c:1646  */
    {
			    if (rqx_registerstatement(pstate, rqx_newstatement(pstate)))
				FAIL(RC_NOMEM);
			    pstate->parseroptions&=~REJECTHACK;
			}
#line 4276 "csqpy.c" /* yacc.c:1646  */
    break;

  case 235:
#line 1536 "csqpy.y" /* yacc.c:1646  */
    {
			    rxx_swappcode(&pstate->pcode, &pstate->ssp->stmt->intovars);
	  }
#line 4284 "csqpy.c" /* yacc.c:1646  */
    break;

  case 236:
#line 1538 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

                            i=rxx_newinstr(pstate);
                            FAILCHECK
                            i->func=rxo_listcount;
                            i->constant.count=(yyvsp[0].stack).count;
			    i->constant.flags|=(yyvsp[0].stack).flags;
                            i=rxx_newinstr(pstate);
                            FAILCHECK
                            i->func=rxo_into;
			    rxx_swappcode(&pstate->pcode, &pstate->ssp->stmt->intovars);
			    markend_sql((yyvsp[-2].tstart));
			}
#line 4303 "csqpy.c" /* yacc.c:1646  */
    break;

  case 237:
#line 1553 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

                            i=rxx_newinstr(pstate);
                            FAILCHECK
                            i->func=rsx_curcon;
			}
#line 4315 "csqpy.c" /* yacc.c:1646  */
    break;

  case 238:
#line 1560 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

			    markend_sql((yyvsp[-1].tstart));
                            i=rxx_newinstr(pstate);
                            FAILCHECK
			    if ((yyvsp[0].stack).type==KW_SOURCE)
			    {
				i->func=rsx_srcdefault;
				i->constant.type=CSTRINGTYPE;
				i->constant.val.string=(yyvsp[0].stack).val.string;
				i->constant.flags|=EF_NOTONTSS;
			    }
			    else if ((yyvsp[0].stack).type==KW_CONNECTION)
				i->func=rsx_tmpcon;
			    else
				i->func=rsx_curdefault;
			}
#line 4338 "csqpy.c" /* yacc.c:1646  */
    break;

  case 239:
#line 1579 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=RESVARHACK; }
#line 4344 "csqpy.c" /* yacc.c:1646  */
    break;

  case 240:
#line 1580 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions&=~RESVARHACK; }
#line 4350 "csqpy.c" /* yacc.c:1646  */
    break;

  case 241:
#line 1581 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=AGGREGATEHACK; }
#line 4356 "csqpy.c" /* yacc.c:1646  */
    break;

  case 242:
#line 1582 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions&=~AGGREGATEHACK; }
#line 4362 "csqpy.c" /* yacc.c:1646  */
    break;

  case 244:
#line 1585 "csqpy.y" /* yacc.c:1646  */
    {
			    rxx_swappcode(&pstate->pcode,
					  &pstate->ssp->stmt->usingvars);
	  }
#line 4371 "csqpy.c" /* yacc.c:1646  */
    break;

  case 245:
#line 1588 "csqpy.y" /* yacc.c:1646  */
    {
			    markend_sql((yyvsp[-2].tstart));
			    rxx_swappcode(&pstate->pcode,
					  &pstate->ssp->stmt->usingvars);
			}
#line 4381 "csqpy.c" /* yacc.c:1646  */
    break;

  case 246:
#line 1600 "csqpy.y" /* yacc.c:1646  */
    {
			    memset(&(yyval.pcode), 0, sizeof(pcode_t));
			}
#line 4389 "csqpy.c" /* yacc.c:1646  */
    break;

  case 247:
#line 1603 "csqpy.y" /* yacc.c:1646  */
    {
			    markend_sql((yyvsp[-1].tstart));
			    pstate->ssp->stmt->width=pstate->width;
			    memcpy(&(yyval.pcode), &(yyvsp[0].pcode), sizeof(pcode_t));
			}
#line 4399 "csqpy.c" /* yacc.c:1646  */
    break;

  case 248:
#line 1609 "csqpy.y" /* yacc.c:1646  */
    {
			    memset(&(yyval.pcode), 0, sizeof(pcode_t));
			    pstate->ssp->stmt->fmt_type=FMT_BRIEF;
			}
#line 4408 "csqpy.c" /* yacc.c:1646  */
    break;

  case 249:
#line 1613 "csqpy.y" /* yacc.c:1646  */
    {
			    memset(&(yyval.pcode), 0, sizeof(pcode_t));
			    rxx_swappcode(&pstate->pcode, &(yyval.pcode));
			}
#line 4417 "csqpy.c" /* yacc.c:1646  */
    break;

  case 250:
#line 1616 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.pcode)=(yyvsp[-2].pcode);
			    rxx_swappcode(&pstate->pcode, &(yyval.pcode));
			}
#line 4426 "csqpy.c" /* yacc.c:1646  */
    break;

  case 251:
#line 1620 "csqpy.y" /* yacc.c:1646  */
    {
			    memset(&(yyval.pcode), 0, sizeof(pcode_t));
			    rxx_swappcode(&pstate->pcode, &(yyval.pcode));
			}
#line 4435 "csqpy.c" /* yacc.c:1646  */
    break;

  case 252:
#line 1623 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.pcode)=(yyvsp[-2].pcode);
			    rxx_swappcode(&pstate->pcode, &(yyval.pcode));
			    pstate->ssp->stmt->fmt_type=FMT_DELIMITED;
			}
#line 4445 "csqpy.c" /* yacc.c:1646  */
    break;

  case 253:
#line 1629 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->stmt->fmt_type=FMT_FULL; }
#line 4451 "csqpy.c" /* yacc.c:1646  */
    break;

  case 254:
#line 1630 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->stmt->fmt_type=FMT_VERTICAL; }
#line 4457 "csqpy.c" /* yacc.c:1646  */
    break;

  case 255:
#line 1632 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_constant;
			    rxu_setnull(&i->constant, CINTTYPE);
		        }
#line 4470 "csqpy.c" /* yacc.c:1646  */
    break;

  case 257:
#line 1642 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_emptylist;
			}
#line 4482 "csqpy.c" /* yacc.c:1646  */
    break;

  case 259:
#line 1650 "csqpy.y" /* yacc.c:1646  */
    {
			    if (pstate->ssp->stmt->fmt_type!=FMT_FULL)
				FAIL(RC_NOFMT)
			    pstate->ssp->stmt->options|=SO_REPEATHEADERS;
			}
#line 4492 "csqpy.c" /* yacc.c:1646  */
    break;

  case 260:
#line 1656 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;
	
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    switch ((yyvsp[0].stack).type)
			    {
			      case KW_DELIMITED:
				i->func=rsx_delimited;
				break;
			      case ~KW_DELIMITED:
				i->func=rsx_regex;
				break;
			      case KW_EXTRACTOR:
				i->func=rsx_extractor;
				break;
			      case KW_PATTERN:
				i->func=rsx_pattern;
				break;
			    }
			}
#line 4518 "csqpy.c" /* yacc.c:1646  */
    break;

  case 261:
#line 1678 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).type=(yyvsp[0].stack).type;
			}
#line 4526 "csqpy.c" /* yacc.c:1646  */
    break;

  case 262:
#line 1681 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;
	
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_constant;
			    memset(&(i->constant), 0, sizeof(exprstack_t));
			    i->constant.type=CSTRINGTYPE;
			    i->constant.val.string=(yyvsp[-2].var);
			    i->constant.flags|=EF_NOTONTSS;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_constant;
			    memset(&(i->constant), 0, sizeof(exprstack_t));
			    i->constant.type=CSTRINGTYPE;
			    i->constant.val.string=(yyvsp[0].var);
			    i->constant.flags|=EF_NOTONTSS;
			    (yyval.stack).type=KW_EXTRACTOR;
			}
#line 4550 "csqpy.c" /* yacc.c:1646  */
    break;

  case 263:
#line 1701 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).type=KW_PATTERN;
			}
#line 4558 "csqpy.c" /* yacc.c:1646  */
    break;

  case 264:
#line 1704 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).type=KW_DELIMITED;
			}
#line 4566 "csqpy.c" /* yacc.c:1646  */
    break;

  case 265:
#line 1707 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).type=~KW_DELIMITED;
			}
#line 4574 "csqpy.c" /* yacc.c:1646  */
    break;

  case 269:
#line 1716 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_constant;
			    memset(&(i->constant), 0, sizeof(exprstack_t));
			    i->constant.type=CSTRINGTYPE;
			    i->constant.flags|=EF_NOTONTSS;
			    if (!(i->constant.val.string=getenv("DBDELIMITER")))
				i->constant.val.string="|";
			}
#line 4591 "csqpy.c" /* yacc.c:1646  */
    break;

  case 270:
#line 1729 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_constant;
			    memset(&(i->constant), 0, sizeof(exprstack_t));
			    i->constant.type=CSTRINGTYPE;
			    i->constant.flags|=EF_NOTONTSS;
			    i->constant.val.string="\\";
			}
#line 4607 "csqpy.c" /* yacc.c:1646  */
    break;

  case 272:
#line 1742 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_constant;
			    memset(&(i->constant), 0, sizeof(exprstack_t));
			    i->constant.type=CSTRINGTYPE;
			    i->constant.flags|=EF_NOTONTSS;
			    i->constant.val.string="[ \t]+";
			}
#line 4623 "csqpy.c" /* yacc.c:1646  */
    break;

  case 276:
#line 1758 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_rejectfile;
			    pstate->parseroptions|=REJECTHACK;
			}
#line 4636 "csqpy.c" /* yacc.c:1646  */
    break;

  case 278:
#line 1768 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_rejectsize;
			}
#line 4648 "csqpy.c" /* yacc.c:1646  */
    break;

  case 282:
#line 1787 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_constant;
				    rxu_setnull(&i->constant, CINTTYPE);
				}
#line 4661 "csqpy.c" /* yacc.c:1646  */
    break;

  case 283:
#line 1799 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    (yyvsp[-1].instr).func=rxo_variable;
				    (yyvsp[-1].instr).flags=(yyvsp[0].instr).flags;
				    if (pstate->parseroptions & SAFECOPYHACK)
					(yyvsp[-1].instr).flags|=RT_SAFECOPY;
				    fgw_move(i, &(yyvsp[-1].instr), sizeof(instruction_t));
				}
#line 4677 "csqpy.c" /* yacc.c:1646  */
    break;

  case 284:
#line 1810 "csqpy.y" /* yacc.c:1646  */
    {
				    if (!(pstate->parseroptions & MULTIASSNHACK))
				    {
					instruction_t *i;

					i=rxx_newinstr(pstate);
					FAILCHECK
					i->func=rxo_checkfunc;
				    }
				}
#line 4692 "csqpy.c" /* yacc.c:1646  */
    break;

  case 285:
#line 1820 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=(yyvsp[-3].fntok)->tl_func;
				    i->constant.flags=EF_FUNCHASH;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_checkfunc;
				}
#line 4711 "csqpy.c" /* yacc.c:1646  */
    break;

  case 286:
#line 1834 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    i->func=rxo_listcount;
				    i->constant.count=1;
				    i=rxx_newinstr(pstate);
				    i->func=(yyvsp[0].fntok)->tl_func;
				}
#line 4725 "csqpy.c" /* yacc.c:1646  */
    break;

  case 287:
#line 1843 "csqpy.y" /* yacc.c:1646  */
    {
		   parsestack_t p;

		   p.type=KW_CASE;
		   fgw_stackpush(&pstate->parsestack, (char *) &p);
	       }
#line 4736 "csqpy.c" /* yacc.c:1646  */
    break;

  case 288:
#line 1848 "csqpy.y" /* yacc.c:1646  */
    {
				    parsestack_t *p;
				    instruction_t *e;

				    e=rxx_setjump(pstate);
				    for (;;)
				    {
					p=(parsestack_t *) fgw_stackpop(
							&pstate->parsestack);
					if (p->type==KW_CASE)
					    break;
				        else if (p->type==KW_THEN)
					    p->instr->skip_to=e;
				    }
				}
#line 4756 "csqpy.c" /* yacc.c:1646  */
    break;

  case 289:
#line 1863 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_dpipe;
				}
#line 4768 "csqpy.c" /* yacc.c:1646  */
    break;

  case 290:
#line 1870 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_picture;
				}
#line 4780 "csqpy.c" /* yacc.c:1646  */
    break;

  case 291:
#line 1877 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_add;
				}
#line 4792 "csqpy.c" /* yacc.c:1646  */
    break;

  case 292:
#line 1884 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_sub;
				}
#line 4804 "csqpy.c" /* yacc.c:1646  */
    break;

  case 293:
#line 1891 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_mul;
				}
#line 4816 "csqpy.c" /* yacc.c:1646  */
    break;

  case 294:
#line 1898 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_div;
				}
#line 4828 "csqpy.c" /* yacc.c:1646  */
    break;

  case 295:
#line 1905 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 4834 "csqpy.c" /* yacc.c:1646  */
    break;

  case 296:
#line 1905 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    pstate->parseroptions&=~FUNCHACK;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_units;
				    i->constant.type=CINTTYPE;
				    i->constant.val.intvalue=TU_IENCODE(5,
						(yyvsp[0].stack).type, (yyvsp[0].stack).type);
				}
#line 4850 "csqpy.c" /* yacc.c:1646  */
    break;

  case 297:
#line 1916 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 4856 "csqpy.c" /* yacc.c:1646  */
    break;

  case 298:
#line 1916 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    pstate->parseroptions&=~FUNCHACK;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=(yyvsp[0].instr).func;
				    i->constant.type=(yyvsp[0].instr).constant.type;
				    i->constant.val.intvalue=
					(yyvsp[0].instr).constant.val.intvalue;
			}
#line 4872 "csqpy.c" /* yacc.c:1646  */
    break;

  case 299:
#line 1927 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 4878 "csqpy.c" /* yacc.c:1646  */
    break;

  case 300:
#line 1927 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    pstate->parseroptions&=~FUNCHACK;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=(yyvsp[-1].instr).func;
				    i->constant.type=(yyvsp[-1].instr).constant.type;
				    i->constant.val.intvalue=
					(yyvsp[-1].instr).constant.val.intvalue;
				}
#line 4894 "csqpy.c" /* yacc.c:1646  */
    break;

  case 301:
#line 1938 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    i->func=rxo_minus;
				}
#line 4905 "csqpy.c" /* yacc.c:1646  */
    break;

  case 302:
#line 1944 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    i->func=rxo_plus;
				}
#line 4916 "csqpy.c" /* yacc.c:1646  */
    break;

  case 303:
#line 1950 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    if (!(pstate->parseroptions & AGGREGATEHACK))
					FAILSYN
				    i=rxx_newinstr(pstate);
				    i->func=rxo_colvalue;
				}
#line 4929 "csqpy.c" /* yacc.c:1646  */
    break;

  case 305:
#line 1964 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_constant;
				    fgw_move(&i->constant, &(yyvsp[0].stack),
						sizeof(exprstack_t));
				    i->constant.flags|=EF_CONSTANT;
				    if ((yyvsp[0].stack).type==CSTRINGTYPE)
				    {
					fgw_tssdetach(&pstate->lexhead,
						      (yyvsp[0].stack).val.string);
					fgw_tssattach(&pstate->pcode.parsehead,
						      (yyvsp[0].stack).val.string);
				    }
				}
#line 4951 "csqpy.c" /* yacc.c:1646  */
    break;

  case 306:
#line 1981 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    (yyvsp[0].instr).func=rxo_variable;
				    if (pstate->parseroptions & SAFECOPYHACK)
					(yyvsp[0].instr).flags|=RT_SAFECOPY;
				    fgw_move(i, &(yyvsp[0].instr), sizeof(instruction_t));
				}
#line 4966 "csqpy.c" /* yacc.c:1646  */
    break;

  case 309:
#line 1998 "csqpy.y" /* yacc.c:1646  */
    {
			    parsestack_t p;

			    p.type=KW_IN;
			    fgw_stackpush(&pstate->parsestack, (char *) &p);
			}
#line 4977 "csqpy.c" /* yacc.c:1646  */
    break;

  case 310:
#line 2003 "csqpy.y" /* yacc.c:1646  */
    {
				    parsestack_t *p;
				    instruction_t *e;

				    e=rxx_setjump(pstate);
				    p=(parsestack_t *)
					fgw_stackpop(&pstate->parsestack);
				    p->instr->func=((yyvsp[-4].stack).type==KW_IN)?
							rxo_inend: rxo_niend;
				    for (;;)
				    {
					p=(parsestack_t *)
					    fgw_stackpop(&pstate->parsestack);
					if (p->type==KW_IN)
					    break;
				        else if (p->type==~KW_IN)
					{
					    p->instr->func=((yyvsp[-4].stack).type==KW_IN)?
							   rxo_in: rxo_ni;
					    p->instr->skip_to=e;
					}
				    }
				}
#line 5005 "csqpy.c" /* yacc.c:1646  */
    break;

  case 311:
#line 2026 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_between;
				    i->constant.type=((yyvsp[-3].stack).type==KW_BETWEEN);
				}
#line 5018 "csqpy.c" /* yacc.c:1646  */
    break;

  case 312:
#line 2034 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_matches;
				    i->constant.type=((yyvsp[-2].stack).type==KW_MATCHES);
				}
#line 5031 "csqpy.c" /* yacc.c:1646  */
    break;

  case 313:
#line 2042 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_like;
				    i->constant.type=((yyvsp[-2].stack).type==KW_LIKE);
				}
#line 5044 "csqpy.c" /* yacc.c:1646  */
    break;

  case 314:
#line 2050 "csqpy.y" /* yacc.c:1646  */
    {
#ifdef HAVE_REGEX
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_regexp;
				    i->constant.type=((yyvsp[-1].stack).type==KW_REGEXP);
#else
				    FAIL(RC_NLNKD)
#endif
				}
#line 5061 "csqpy.c" /* yacc.c:1646  */
    break;

  case 315:
#line 2062 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_or;
				}
#line 5073 "csqpy.c" /* yacc.c:1646  */
    break;

  case 316:
#line 2069 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_and;
				}
#line 5085 "csqpy.c" /* yacc.c:1646  */
    break;

  case 317:
#line 2076 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_not;
				}
#line 5097 "csqpy.c" /* yacc.c:1646  */
    break;

  case 318:
#line 2083 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_isnull;
				    i->constant.type=CINTTYPE;
				    i->constant.val.intvalue=((yyvsp[0].stack).type==KW_NULLVALUE);
				}
#line 5111 "csqpy.c" /* yacc.c:1646  */
    break;

  case 319:
#line 2092 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_eq;
				}
#line 5123 "csqpy.c" /* yacc.c:1646  */
    break;

  case 320:
#line 2099 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_ne;
				}
#line 5135 "csqpy.c" /* yacc.c:1646  */
    break;

  case 321:
#line 2106 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_le;
				}
#line 5147 "csqpy.c" /* yacc.c:1646  */
    break;

  case 322:
#line 2113 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_lt;
				}
#line 5159 "csqpy.c" /* yacc.c:1646  */
    break;

  case 323:
#line 2120 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_ge;
				}
#line 5171 "csqpy.c" /* yacc.c:1646  */
    break;

  case 324:
#line 2127 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_gt;
				}
#line 5183 "csqpy.c" /* yacc.c:1646  */
    break;

  case 326:
#line 2136 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_tointeger;
				    (yyval.instr).constant.totype=CINTTYPE;
				}
#line 5192 "csqpy.c" /* yacc.c:1646  */
    break;

  case 327:
#line 2140 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todouble;
				    (yyval.instr).constant.totype=CFLOATTYPE;
				}
#line 5201 "csqpy.c" /* yacc.c:1646  */
    break;

  case 328:
#line 2144 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todecimal;
				    (yyval.instr).constant.type=CDECIMALTYPE;
				    (yyval.instr).constant.totype=CDECIMALTYPE;
				}
#line 5211 "csqpy.c" /* yacc.c:1646  */
    break;

  case 329:
#line 2149 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todecimal;
				    (yyval.instr).constant.type=CMONEYTYPE;
				    (yyval.instr).constant.totype=CMONEYTYPE;
				}
#line 5221 "csqpy.c" /* yacc.c:1646  */
    break;

  case 330:
#line 2154 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todate;
				    (yyval.instr).constant.totype=CDATETYPE;
				}
#line 5230 "csqpy.c" /* yacc.c:1646  */
    break;

  case 331:
#line 2158 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todatetime;
				    (yyval.instr).constant.type=CINTTYPE;
				    (yyval.instr).constant.totype=CDTIMETYPE;
				    (yyval.instr).constant.val.intvalue=(yyvsp[0].stack).val.intvalue;
				}
#line 5241 "csqpy.c" /* yacc.c:1646  */
    break;

  case 332:
#line 2164 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_tointerval;
				    (yyval.instr).constant.type=CINTTYPE;
				    (yyval.instr).constant.totype=CINVTYPE;
				    (yyval.instr).constant.val.intvalue=(yyvsp[0].stack).val.intvalue;
				}
#line 5252 "csqpy.c" /* yacc.c:1646  */
    break;

  case 333:
#line 2170 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_tostring;
				    (yyval.instr).constant.totype=CSTRINGTYPE;
				}
#line 5261 "csqpy.c" /* yacc.c:1646  */
    break;

  case 334:
#line 2174 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_tobyte;
				    (yyval.instr).constant.totype=FGWBYTETYPE;
				}
#line 5270 "csqpy.c" /* yacc.c:1646  */
    break;

  case 335:
#line 2179 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    fgw_move(i, &(yyvsp[0].instr), sizeof(instruction_t));
				}
#line 5282 "csqpy.c" /* yacc.c:1646  */
    break;

  case 336:
#line 2187 "csqpy.y" /* yacc.c:1646  */
    {
				    fgw_hstentry *e;
				    int d;

				    memset(&(yyval.instr), 0, sizeof(instruction_t));
				    (yyval.instr).func=rxo_identifier;
				    (yyval.instr).flags|=(yyvsp[0].stack).type;
				    (yyval.instr).constant.type=FGWIDTYPE;
				    (yyval.instr).constant.count=(yyvsp[0].stack).count;
				    (yyval.instr).constant.flags=(yyvsp[0].stack).flags;
				    if ((yyvsp[0].stack).count)
				    {
					if (e=fgw_hstget(pstate->vars, 0,
							 (yyvsp[-1].var), &d))
					{
					    if (e->type!=T_HASH) 
						FAIL(RC_INSCL)
					    (yyval.instr).constant.val.identifier=e->magic;
				    	}
					else if (status)
					    FAIL(status)
					else
					{
					    (yyval.instr).constant.val.identifier=
						fgw_hstaddnode(pstate->vars, 0,
							       (yyvsp[-1].var), 8);
					    FAILCHECK
					}
				    }
				    else if (e=fgw_hstreserve(pstate->vars, 0,
							      (yyvsp[-1].var), 32))
				    {
					if (e->type==T_HASH)
					     FAIL(RC_INHST)
					(yyval.instr).constant.val.identifier=e->magic;
				    }
				    else
					FAILCHECK
				    fgw_tssfree(&pstate->lexhead, (yyvsp[-1].var));
				    (yyval.instr).flags=RT_RESVAR;
				}
#line 5328 "csqpy.c" /* yacc.c:1646  */
    break;

  case 337:
#line 2228 "csqpy.y" /* yacc.c:1646  */
    {
				    if (!(pstate->parseroptions & AGGREGATEHACK))
					FAILSYN
				    (yyval.instr).func=rxo_column;
				}
#line 5338 "csqpy.c" /* yacc.c:1646  */
    break;

  case 338:
#line 2234 "csqpy.y" /* yacc.c:1646  */
    {
				    fgw_hstentry *e;
				    int d;

				    memset(&(yyval.instr), 0, sizeof(instruction_t));
				    (yyval.instr).func=rxo_identifier;
				    (yyval.instr).flags|=(yyvsp[0].stack).type;
				    (yyval.instr).constant.type=FGWIDTYPE;
				    (yyval.instr).constant.count=(yyvsp[0].stack).count;
				    (yyval.instr).constant.flags=(yyvsp[0].stack).flags;
				    if ((yyvsp[0].stack).count)
				    {
					if (e=fgw_hstget(pstate->vars, 0,
							 (yyvsp[-1].var), &d))
					{
					    if (e->type!=T_HASH) 
						FAIL(RC_INSCL)
					    (yyval.instr).constant.val.identifier=e->magic;
				    	}
					else if (status)
					    FAIL(status)
					else
					{
					    (yyval.instr).constant.val.identifier=
						fgw_hstaddnode(pstate->vars, 0,
							   (yyvsp[-1].var), 8);
					    FAILCHECK
					}
				    }
				    else if (e=fgw_hstreserve(pstate->vars, 0,
					     (yyvsp[-1].var), (pstate->parseroptions &
						  RESVARHACK)?  32: 0))
				    {
					if (e->type==T_HASH)
					     FAIL(RC_INHST)
					(yyval.instr).constant.val.identifier=e->magic;
				    }
				    else  if (pstate->parseroptions & RESVARHACK)
					FAIL(status)
				    else
					(yyval.instr).constant.val.identifier=0;
				    fgw_tssfree(&pstate->lexhead, (yyvsp[-1].var));
				}
#line 5386 "csqpy.c" /* yacc.c:1646  */
    break;

  case 339:
#line 2278 "csqpy.y" /* yacc.c:1646  */
    {
				    fgw_hstentry *e;
				    int d;

				    memset(&(yyval.instr), 0, sizeof(instruction_t));
				    (yyval.instr).func=rxo_identifier;
				    (yyval.instr).flags|=((yyvsp[0].stack).type|RT_HASHVAR);
				    (yyval.instr).constant.type=FGWIDTYPE;
				    (yyval.instr).constant.count=(yyvsp[0].stack).count;
				    (yyval.instr).constant.flags=(yyvsp[0].stack).flags;
				    if ((yyvsp[0].stack).count || (pstate->parseroptions & RESVARHACK))
				    {
					if (e=fgw_hstget(pstate->vars, 0,
							 (yyvsp[-1].var), &d))
					{
					    if (e->type!=T_HASH) 
						FAIL(RC_INSCL)
					    (yyval.instr).constant.val.identifier=e->magic;
				    	}
					else if (status)
					    FAIL(status)
					else
					{
					    (yyval.instr).constant.val.identifier=
						fgw_hstaddnode(pstate->vars, 0,
							   (yyvsp[-1].var), 8);
					    FAILCHECK
					}
				    }
				    else if (e=fgw_hstreserve(pstate->vars, 0,
					     (yyvsp[-1].var), 0))
					(yyval.instr).constant.val.identifier=e->magic;
				    else
					(yyval.instr).constant.val.identifier=0;
				    fgw_tssfree(&pstate->lexhead, (yyvsp[-1].var));
				}
#line 5427 "csqpy.c" /* yacc.c:1646  */
    break;

  case 340:
#line 2315 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=0;
				    (yyval.stack).count=0;
				    (yyval.stack).flags=0;
				}
#line 5437 "csqpy.c" /* yacc.c:1646  */
    break;

  case 341:
#line 2320 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=RT_HASHASH;
				    (yyval.stack).count=(yyvsp[-1].stack).count;
				    (yyval.stack).flags=(yyvsp[-1].stack).flags;
				}
#line 5447 "csqpy.c" /* yacc.c:1646  */
    break;

  case 342:
#line 2330 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxf_user;
				}
#line 5462 "csqpy.c" /* yacc.c:1646  */
    break;

  case 343:
#line 2343 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxf_wait;
				}
#line 5477 "csqpy.c" /* yacc.c:1646  */
    break;

  case 344:
#line 2356 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    if (!(pstate->parseroptions & AGGREGATEHACK))
					FAILSYN
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_countstar;
				}
#line 5491 "csqpy.c" /* yacc.c:1646  */
    break;

  case 345:
#line 2365 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    fgw_move(i, &(yyvsp[-1].instr), sizeof(instruction_t));
				    i->func=rxo_counthash;
				    i->flags|=RT_RESVAR;
				}
#line 5505 "csqpy.c" /* yacc.c:1646  */
    break;

  case 346:
#line 2374 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=(yyvsp[-1].fntok)->tl_func;
				    i->constant.flags=EF_FUNCCOUNT;
				}
#line 5518 "csqpy.c" /* yacc.c:1646  */
    break;

  case 347:
#line 2382 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;
				    fgw_objtype *obj;

				    if (!(obj=rqx_getobject(pstate, (yyvsp[-3].var), (yyvsp[-1].var))))
					 FAIL(pstate->ca.sqlcode)
				    fgw_tssfree(&pstate->lexhead, (yyvsp[-3].var));
				    fgw_tssfree(&pstate->lexhead, (yyvsp[-1].var));
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=obj->obj;
				    i->src_id=obj->src_id;
				}
#line 5536 "csqpy.c" /* yacc.c:1646  */
    break;

  case 348:
#line 2395 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    if ((yyvsp[0].insptr)->constant.count>0 && (yyvsp[-1].fntok)->tl_parmcount==0)
					FAIL(RC_WACNT)
				    if ((yyvsp[-1].fntok)->tl_parmcount>0)
					(yyvsp[0].insptr)->constant.val.intvalue=(yyvsp[-1].fntok)->tl_parmcount;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=(yyvsp[-1].fntok)->tl_func;
				}
#line 5552 "csqpy.c" /* yacc.c:1646  */
    break;

  case 349:
#line 2406 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 5558 "csqpy.c" /* yacc.c:1646  */
    break;

  case 350:
#line 2406 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    pstate->parseroptions&=~FUNCHACK;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=(yyvsp[0].instr).func;
				    i->constant.type=(yyvsp[0].instr).constant.type;
				    i->constant.val=(yyvsp[0].instr).constant.val;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_listcount;
				    i->constant.count=1;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=(yyvsp[-2].fntok)->tl_func;
				}
#line 5580 "csqpy.c" /* yacc.c:1646  */
    break;

  case 351:
#line 2431 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 5586 "csqpy.c" /* yacc.c:1646  */
    break;

  case 352:
#line 2431 "csqpy.y" /* yacc.c:1646  */
    {
				    exprstack_t *s;
				    instruction_t *i;

				    pstate->parseroptions&=~FUNCHACK;
				    if ((yyvsp[-3].stack).count>0 && (yyvsp[-5].fntok)->tl_parmcount==0)
					FAIL(RC_WACNT)
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=(yyvsp[0].instr).func;
				    i->constant.type=(yyvsp[0].instr).constant.type;
				    i->constant.val=(yyvsp[0].instr).constant.val;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_listcount;
				    i->constant.count=(yyvsp[-3].stack).count+1;
				    i->constant.flags|=(yyvsp[-3].stack).flags;
				    if ((yyvsp[-5].fntok)->tl_parmcount>0)
					i->constant.val.intvalue=(yyvsp[-5].fntok)->tl_parmcount+1;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=(yyvsp[-5].fntok)->tl_func;
				}
#line 5614 "csqpy.c" /* yacc.c:1646  */
    break;

  case 353:
#line 2455 "csqpy.y" /* yacc.c:1646  */
    { (yyval.fntok)=(yyvsp[0].fntok); }
#line 5620 "csqpy.c" /* yacc.c:1646  */
    break;

  case 354:
#line 2456 "csqpy.y" /* yacc.c:1646  */
    { (yyval.fntok)=(yyvsp[0].fntok); }
#line 5626 "csqpy.c" /* yacc.c:1646  */
    break;

  case 355:
#line 2458 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				}
#line 5638 "csqpy.c" /* yacc.c:1646  */
    break;

  case 358:
#line 2469 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.insptr)=rxx_newinstr(pstate);
				    FAILCHECK
				    (yyval.insptr)->func=rxo_emptylist;
				}
#line 5648 "csqpy.c" /* yacc.c:1646  */
    break;

  case 359:
#line 2474 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.insptr)=rxx_newinstr(pstate);
				    FAILCHECK
				    (yyval.insptr)->func=rxo_emptylist;
				}
#line 5658 "csqpy.c" /* yacc.c:1646  */
    break;

  case 360:
#line 2479 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.insptr)=(yyvsp[-1].insptr);
				}
#line 5666 "csqpy.c" /* yacc.c:1646  */
    break;

  case 361:
#line 2483 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).flags=RT_HASSUB1;
				}
#line 5674 "csqpy.c" /* yacc.c:1646  */
    break;

  case 362:
#line 2486 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).flags=RT_HASSUB2;
				}
#line 5682 "csqpy.c" /* yacc.c:1646  */
    break;

  case 363:
#line 2490 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_constant;
				    (yyval.instr).constant.type=CINTTYPE;
				    (yyval.instr).constant.val.intvalue=-1;
				}
#line 5692 "csqpy.c" /* yacc.c:1646  */
    break;

  case 364:
#line 2495 "csqpy.y" /* yacc.c:1646  */
    {
				    if ((yyvsp[-2].stack).type>(yyvsp[0].stack).type)
					FAIL(RC_IQUAL)
				    (yyval.instr).func=rxo_constant;
				    (yyval.instr).constant.type=CINTTYPE;
				    (yyval.instr).constant.val.intvalue=TU_DTENCODE((yyvsp[-2].stack).type,
								     (yyvsp[0].stack).type);
				}
#line 5705 "csqpy.c" /* yacc.c:1646  */
    break;

  case 365:
#line 2504 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=CINTTYPE;
				    (yyval.stack).val.intvalue=-1;
				}
#line 5714 "csqpy.c" /* yacc.c:1646  */
    break;

  case 366:
#line 2508 "csqpy.y" /* yacc.c:1646  */
    {
				    if ((yyvsp[-2].stack).type>(yyvsp[0].stack).type)
					FAIL(RC_IQUAL)
				    (yyval.stack).type=CINTTYPE;
				    (yyval.stack).val.intvalue=TU_DTENCODE((yyvsp[-2].stack).type,
								(yyvsp[0].stack).type);
				}
#line 5726 "csqpy.c" /* yacc.c:1646  */
    break;

  case 367:
#line 2516 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack)=(yyvsp[0].stack);
				}
#line 5734 "csqpy.c" /* yacc.c:1646  */
    break;

  case 368:
#line 2519 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_F1;
				}
#line 5742 "csqpy.c" /* yacc.c:1646  */
    break;

  case 369:
#line 2523 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack)=(yyvsp[0].stack);
				}
#line 5750 "csqpy.c" /* yacc.c:1646  */
    break;

  case 370:
#line 2526 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack)=(yyvsp[0].stack);
				}
#line 5758 "csqpy.c" /* yacc.c:1646  */
    break;

  case 371:
#line 2530 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_F5;
				}
#line 5766 "csqpy.c" /* yacc.c:1646  */
    break;

  case 372:
#line 2533 "csqpy.y" /* yacc.c:1646  */
    {
				    if ((yyvsp[-1].stack).type!=CINTTYPE)
					FAILSYN;
				    switch((yyvsp[-1].stack).val.intvalue)
				    {
				      case 1:
					(yyval.stack).type=TU_F1;
					break;
				      case 2:
					(yyval.stack).type=TU_F2;
					break;
				      case 3:
					(yyval.stack).type=TU_F3;
					break;
				      case 4:
					(yyval.stack).type=TU_F4;
					break;
				      case 5:
					(yyval.stack).type=TU_F5;
					break;
				      default:
					FAILSYN;
				    }
				}
#line 5795 "csqpy.c" /* yacc.c:1646  */
    break;

  case 373:
#line 2558 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_YEAR;
				}
#line 5803 "csqpy.c" /* yacc.c:1646  */
    break;

  case 374:
#line 2561 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_MONTH;
				}
#line 5811 "csqpy.c" /* yacc.c:1646  */
    break;

  case 375:
#line 2564 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_DAY;
				}
#line 5819 "csqpy.c" /* yacc.c:1646  */
    break;

  case 376:
#line 2567 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_HOUR;
				}
#line 5827 "csqpy.c" /* yacc.c:1646  */
    break;

  case 377:
#line 2570 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_MINUTE;
				}
#line 5835 "csqpy.c" /* yacc.c:1646  */
    break;

  case 378:
#line 2573 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_SECOND;
				}
#line 5843 "csqpy.c" /* yacc.c:1646  */
    break;

  case 385:
#line 2586 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;
			    parsestack_t p;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_whenexpr;
			    p.type=KW_WHEN;
			    p.instr=i;
			    fgw_stackpush(&pstate->parsestack, (char *) &p);
			}
#line 5859 "csqpy.c" /* yacc.c:1646  */
    break;

  case 386:
#line 2596 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;
				    parsestack_t p, *pp;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_jump;
				    pp=(parsestack_t *)
					   fgw_stackpop(&pstate->parsestack);
				    pp->instr->skip_to=rxx_setjump(pstate);
				    p.type=KW_THEN;
				    p.instr=i;
				    fgw_stackpush(&pstate->parsestack, (char *) &p);
				}
#line 5878 "csqpy.c" /* yacc.c:1646  */
    break;

  case 387:
#line 2611 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_elseexpr;
				}
#line 5890 "csqpy.c" /* yacc.c:1646  */
    break;

  case 389:
#line 2619 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;
			    parsestack_t p;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_whenbool;
			    p.type=KW_WHEN;
			    p.instr=i;
			    fgw_stackpush(&pstate->parsestack, (char *) &p);
			}
#line 5906 "csqpy.c" /* yacc.c:1646  */
    break;

  case 390:
#line 2629 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;
				    parsestack_t p, *pp;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_jump;
				    pp=(parsestack_t *)
					    fgw_stackpop(&pstate->parsestack);
				    pp->instr->skip_to=rxx_setjump(pstate);
				    p.type=KW_THEN;
				    p.instr=i;
				    fgw_stackpush(&pstate->parsestack, (char *) &p);
				}
#line 5925 "csqpy.c" /* yacc.c:1646  */
    break;

  case 392:
#line 2645 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_constant;
				    rxu_setnull(&i->constant, CINTTYPE);
				}
#line 5938 "csqpy.c" /* yacc.c:1646  */
    break;

  case 393:
#line 2654 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_NULLVALUE;
				}
#line 5946 "csqpy.c" /* yacc.c:1646  */
    break;

  case 394:
#line 2657 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_NULLVALUE;
				}
#line 5954 "csqpy.c" /* yacc.c:1646  */
    break;

  case 397:
#line 2664 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.insptr)=rxx_newinstr(pstate);
			    FAILCHECK
			    (yyval.insptr)->func=rxo_listcount;
			    (yyval.insptr)->constant.count=(yyvsp[0].stack).count;
			    (yyval.insptr)->constant.flags=(yyvsp[0].stack).flags;
			}
#line 5966 "csqpy.c" /* yacc.c:1646  */
    break;

  case 398:
#line 2672 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).count=(yyvsp[-2].stack).count+1;
				    (yyval.stack).flags=(yyvsp[-2].stack).flags|(yyvsp[0].stack).flags;
				}
#line 5975 "csqpy.c" /* yacc.c:1646  */
    break;

  case 399:
#line 2676 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).count=1;
				    (yyval.stack).flags|=(yyvsp[0].stack).flags;
				}
#line 5984 "csqpy.c" /* yacc.c:1646  */
    break;

  case 400:
#line 2681 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).flags=0;
				}
#line 5992 "csqpy.c" /* yacc.c:1646  */
    break;

  case 401:
#line 2684 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=(yyvsp[-1].fntok)->tl_func;
				    i->constant.flags|=(yyvsp[0].stack).flags;
				    (yyval.stack).flags=EF_VARIABLELIST;
				}
#line 6006 "csqpy.c" /* yacc.c:1646  */
    break;

  case 402:
#line 2693 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    fgw_move(i, &(yyvsp[-2].instr), sizeof(instruction_t));
				    i->func=rxo_dohashstar;
				    if (pstate->parseroptions & SAFECOPYHACK)
					 i->flags|=RT_SAFECOPY;
				    (yyval.stack).flags=EF_VARIABLELIST;
				}
#line 6022 "csqpy.c" /* yacc.c:1646  */
    break;

  case 403:
#line 2704 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;
	
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    fgw_move(i, &(yyvsp[-2].instr), sizeof(instruction_t));
				}
#line 6034 "csqpy.c" /* yacc.c:1646  */
    break;

  case 404:
#line 2710 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;
	
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_varlist;
				    if (pstate->parseroptions & SAFECOPYHACK)
					 i->flags|=RT_SAFECOPY;
				    (yyval.stack).flags=EF_VARIABLELIST;
				}
#line 6049 "csqpy.c" /* yacc.c:1646  */
    break;

  case 405:
#line 2720 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *ic, *i;

				    ic=rxx_newinstr(pstate);
				    FAILCHECK
				    ic->func=rxo_listcount;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    switch ((yyvsp[0].stack).type)
				    {
				      case KW_DELIMITED:
					i->func=rxo_delsplit;
					ic->constant.count=3;
					break;
				      case KW_PATTERN:
					i->func=rxo_patsplit;
					ic->constant.count=2;
					break;
				      case ~KW_DELIMITED:
#ifdef HAVE_REGEX
					i->func=rxo_regdelsplit;
					ic->constant.count=2;
#else
					FAIL(RC_NLNKD)
#endif
					break;
				      case KW_EXTRACTOR:
					i->func=rxo_extsplit;
					ic->constant.count=3;
					break;
				    }
				    (yyval.stack).flags=EF_VARIABLELIST;
				}
#line 6087 "csqpy.c" /* yacc.c:1646  */
    break;

  case 406:
#line 2753 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_to;
				    (yyval.stack).flags=EF_VARIABLELIST;
				}
#line 6100 "csqpy.c" /* yacc.c:1646  */
    break;

  case 407:
#line 2762 "csqpy.y" /* yacc.c:1646  */
    {
				    if ((yyvsp[0].insptr)->constant.count && (yyvsp[-1].fntok)->tl_parmcount==0)
					FAIL(RC_WACNT)
				    if ((yyvsp[-1].fntok)->tl_parmcount>0)
					(yyvsp[0].insptr)->constant.val.intvalue=(yyvsp[-1].fntok)->tl_parmcount;
				    (yyval.fntok)=(yyvsp[-1].fntok);
				}
#line 6112 "csqpy.c" /* yacc.c:1646  */
    break;

  case 408:
#line 2769 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				    (yyval.fntok)=(yyvsp[0].fntok);
				}
#line 6125 "csqpy.c" /* yacc.c:1646  */
    break;

  case 409:
#line 2778 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).flags=0;
				}
#line 6133 "csqpy.c" /* yacc.c:1646  */
    break;

  case 410:
#line 2781 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).flags=EF_FUNCHASH;
				}
#line 6141 "csqpy.c" /* yacc.c:1646  */
    break;

  case 411:
#line 2785 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_IN;
				}
#line 6149 "csqpy.c" /* yacc.c:1646  */
    break;

  case 412:
#line 2788 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_IN;
				}
#line 6157 "csqpy.c" /* yacc.c:1646  */
    break;

  case 413:
#line 2792 "csqpy.y" /* yacc.c:1646  */
    {
				    parsestack_t p;
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    p.type=~KW_IN;
				    p.instr=i;
				    fgw_stackpush(&pstate->parsestack, (char *) &p);
				}
#line 6172 "csqpy.c" /* yacc.c:1646  */
    break;

  case 414:
#line 2802 "csqpy.y" /* yacc.c:1646  */
    {
				    parsestack_t p;
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    p.type=~KW_IN;
				    p.instr=i;
				    fgw_stackpush(&pstate->parsestack, (char *) &p);
				}
#line 6187 "csqpy.c" /* yacc.c:1646  */
    break;

  case 415:
#line 2813 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_BETWEEN;
				}
#line 6195 "csqpy.c" /* yacc.c:1646  */
    break;

  case 416:
#line 2816 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_BETWEEN;
				}
#line 6203 "csqpy.c" /* yacc.c:1646  */
    break;

  case 417:
#line 2820 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_MATCHES;
				}
#line 6211 "csqpy.c" /* yacc.c:1646  */
    break;

  case 418:
#line 2823 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_MATCHES;
				}
#line 6219 "csqpy.c" /* yacc.c:1646  */
    break;

  case 419:
#line 2827 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_LIKE;
				}
#line 6227 "csqpy.c" /* yacc.c:1646  */
    break;

  case 420:
#line 2830 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_LIKE;
				}
#line 6235 "csqpy.c" /* yacc.c:1646  */
    break;

  case 421:
#line 2834 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_REGEXP;
				}
#line 6243 "csqpy.c" /* yacc.c:1646  */
    break;

  case 422:
#line 2837 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_REGEXP;
				}
#line 6251 "csqpy.c" /* yacc.c:1646  */
    break;

  case 424:
#line 2842 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_constant;
				    i->constant.type=CSTRINGTYPE;
				    i->constant.flags|=EF_NOTONTSS;
				    i->constant.val.string="\\";
				}
#line 6266 "csqpy.c" /* yacc.c:1646  */
    break;

  case 425:
#line 2859 "csqpy.y" /* yacc.c:1646  */
    {
				    if (yychar==TOK_ERROR)
					YYERROR;
				}
#line 6275 "csqpy.c" /* yacc.c:1646  */
    break;

  case 426:
#line 2866 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.tstart)=pstate->tokstart;

/* hack alert - we want the parsing to terminate, but we don't want to accept yet
   hence we fool the parser into thinking that the input has ended */
				    yychar=0;
				    DRAIN_STMT;
				}
#line 6288 "csqpy.c" /* yacc.c:1646  */
    break;


#line 6292 "csqpy.c" /* yacc.c:1646  */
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
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYEMPTY : YYTRANSLATE (yychar);

  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
# define YYSYNTAX_ERROR yysyntax_error (&yymsg_alloc, &yymsg, \
                                        yyssp, yytoken)
      {
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = YYSYNTAX_ERROR;
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == 1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = (char *) YYSTACK_ALLOC (yymsg_alloc);
            if (!yymsg)
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = 2;
              }
            else
              {
                yysyntax_error_status = YYSYNTAX_ERROR;
                yymsgp = yymsg;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == 2)
          goto yyexhaustedlab;
      }
# undef YYSYNTAX_ERROR
#endif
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

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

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

  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYTERROR;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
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
                  yystos[yystate], yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#if !defined yyoverflow || YYERROR_VERBOSE
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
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
                  yystos[*yyssp], yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  return yyresult;
}
#line 2874 "csqpy.y" /* yacc.c:1906  */


/*
** csqpc interface
*/
static void init_sqp();

/*
** the parser
*/
int sql_parser(parserstate_t *state)
{
    int r;
    parserstate_t *save_pstate;
    int (*save_thischar)();

    save_pstate=pstate;
    save_thischar=thischar;
    pstate=state;
#ifdef PUREPARSER
    if (!pstate->parseroptions)
	thischar=expthischar_sql;
    else
#endif
	thischar=thischar_sql;
    if (pstate->parseroptions)
	pstate->parseroptions|=EXPRHACK;
    else
  	pstate->parseroptions=STMTHACK|LASTHACK;
    if (pstate->errorinfo)
    {
	pstate->errorinfo->line_count=0;
	pstate->errorinfo->near[0]='\0';
	pstate->errorinfo->extra[0]='\0';
    }
    pstate->prevtokstart=-1;
    pstate->ibufp=pstate->phase1.stmt_start;
    pstate->prevtoken=-1;
    pstate->prevlval=malloc(sizeof(YYSTYPE));
    pstate->svyylval=malloc(sizeof(YYSTYPE));
 
    pstate->stmtcnt=0;
    memset(&pstate->stmtstack, 0, sizeof(pstate->stmtstack));
    pstate->stmtstack[0].sqlstart=pstate->ibufp;
    pstate->ssp=(stmtstack_t *) &pstate->stmtstack;
    pstate->curstmt=NULL;

    pstate->instrp=NULL;
    pstate->runneroptions=0;
    init_sqp();
    status=0;
    rxx_emptypcode(pstate);
    yyparse();

/*
** clear error if WHENEVER ERROR CONTINUE,
** unless it's a syntax error
*/
    if ((pstate->flags & PF_ERRORCONT) && RC_ERRSKIP(status))
	status=0;
/*
** stored procedures and outer layers require buffer untouched
** restore whatever damage we have done
*/
    if (pstate->stmtstack[0].sqlsv)
	*TOKPTR(pstate->stmtstack[0].sqlend)=pstate->stmtstack[0].sqlsv;
    if (pstate->stmtstack[1].sqlsv)
	*TOKPTR(pstate->stmtstack[1].sqlend)=pstate->stmtstack[1].sqlsv;
    free(pstate->prevlval);
    free(pstate->svyylval);

bad:
/*
** free string resources
*/
    fgw_tssdrop(&(pstate->lexhead));
    pstate=save_pstate;
    thischar=save_thischar;
/*
** status cleared defensively not to affect 4gl code
*/
    r=status;
    status=0;
    return r;
}

/*
** instantiates internal parser resources
*/
void sql_parserinit(parserstate_t *state)
{
    fgw_stackinit(&state->parsestack, sizeof(parsestack_t));
}

/*
** frees internal parser resources
*/
void sql_parserfree(parserstate_t *state)
{
    fgw_tssdrop(&state->lexhead);
    fgw_stackfree(&state->parsestack, NULL);
    rxx_droppcode(&state->pcode);
}

/*
** saves parser state for recursive call
*/

void sql_parsersave(parserstate_t *state)
{
    state->svyychar=yychar;
    *((YYSTYPE *) state->svyylval)=yylval;
}

/*
** restores parser state after recursive call
*/
void sql_parserrestore(parserstate_t *state)
{
    yychar=state->svyychar;
    yylval=*((YYSTYPE *) state->svyylval);
}

/*
** returns delimident flag
*/
int fgw_delimident()
{
    return delimident;
}

/*
** statement related ops
**
** mark the end of an sql segment
*/
static void markend_sql(int c)
{
    if (!pstate->ssp->sqlend || c<pstate->ssp->sqlend)
	pstate->ssp->sqlend=c;
}

/*
** temporarily end sql segment for execution
*/
static void endstmt_sql()
{
    if (pstate->ssp->sqlend)
    {
	pstate->ssp->sqlsv=*TOKPTR(pstate->ssp->sqlend);
	*TOKPTR(pstate->ssp->sqlend)='\0';
    }
}

/*
** scanner & parser hacks
**
** reserved words list
*/
static tokenlist_t tokenlist[]=
{
    "quit", NULL, KW_QUIT, 0, 0, NULL,

    "for", NULL, KW_FOR, 0, 0, NULL,
    "foreach", NULL, KW_FOREACH, 0, 0, NULL,
    "while", NULL, KW_WHILE, 0, 0, NULL,
    "clone", NULL, KW_CLONE, 0, 0, NULL,
    "parent", NULL, KW_PARENT, 0, 0, NULL,
    "if", NULL, KW_IF, 0, 0, NULL,
    "elif", NULL, KW_ELIF, 0, 0, NULL,
    "else", NULL, KW_ELSE, 0, 0, NULL,
    "then", NULL, KW_THEN, 0, 0, NULL,
    "fi", NULL, KW_FI, 0, 0, NULL,
    "done", NULL, KW_DONE, 0, 0, NULL,
    "do", NULL, KW_DO, 0, 0, NULL,
    "continue", NULL, KW_CONTINUE, 0, 0, NULL,
    "break", NULL, KW_BREAK, 0, 0, NULL,
    "exit", NULL, KW_EXIT, 0, 0, NULL,

    "display", NULL, KW_DISPLAY, 0, 0, NULL,
    "let", NULL, KW_LET, 0, 0, NULL,
    "dispose", NULL, KW_DISPOSE, 0, 0, NULL,
    "invoke", NULL, KW_INVOKE, 0, 0, NULL,
    "store", NULL, KW_STORE, 0, 0, NULL,

    "pipe", NULL, KW_PIPE, 0, 0, NULL,
    "append", NULL, KW_APPEND, 0, 0, NULL,
    "output", NULL, KW_OUTPUT, 0, 0, NULL,
    "write", NULL, KW_WRITE, 0, 0, NULL,
    "read", NULL, KW_READ, 0, 0, NULL,
    "input", NULL, KW_INPUT, 0, 0, NULL,
    "reject", NULL, KW_REJECT, 0, 0, NULL,
    "blocksize", NULL, KW_BLOCKSIZE, 0, 0, NULL,

    "whenever", NULL, KW_WHENEVER, 0, 0, NULL,
    "load", NULL, KW_LOAD, 0, 0, NULL,
    "unload", NULL, KW_UNLOAD, 0, 0, NULL,
    "select", NULL, KW_SELECT, 0, 0, NULL,

    /* this is a bit naughty - but we can use upserts
       where inserts are used, and the grammar doesn't
       even need to know about it...
     */
    "upsert", NULL, KW_INSERT, 0, 0, NULL,
    "insert", NULL, KW_INSERT, 0, 0, NULL,
    "delete", NULL, KW_DELETE, 0, 0, NULL,
    "update", NULL, KW_UPDATE, 0, 0, NULL,
    "execute", NULL, KW_EXECUTE, 0, 0, NULL,
    "call", NULL, KW_CALL, 0, 0, NULL,
    "create", NULL, KW_CREATE, 0, 0, NULL,
    "end", NULL, KW_END, 0, 0, NULL,
    "prepare", NULL, KW_PREPARE, 0, 0, NULL,
    "free", NULL, KW_FREE, 0, 0, NULL,

    "connect", NULL, KW_CONNECT, 0, 0, NULL,
    "disconnect", NULL, KW_DISCONNECT, 0, 0, NULL,
    "set", NULL, KW_S_SET, 0, 0, NULL,
    "connection", NULL, KW_CONNECTION, 0, 0, NULL,

    "begin", NULL, KW_BEGIN, 0, 0, NULL,
    "immediate", NULL, KW_IMMEDIATE, 0, 0, NULL,
    "compound", NULL, KW_COMPOUND, 0, 0, NULL,

    "error", NULL, KW_ERROR, 0, 0, NULL,
    "log", NULL, KW_LOG, 0, 0, NULL,
    "stop", NULL, KW_STOP, 0, 0, NULL,
    "procedure", NULL, KW_PROCEDURE, 0, 0, NULL,
    "function", NULL, KW_FUNCTION, 0, 0, NULL,
    "cursor", NULL, KW_CURSOR, 0, 0, NULL,
    "with", NULL, KW_WITH, 0, 0, NULL,
    "hold", NULL, KW_HOLD, 0, 0, NULL,
    "as", NULL, KW_AS, 0, 0, NULL,
    "source", NULL, KW_SOURCE, 0, 0, NULL,
    "default", NULL, KW_DEFAULT, 0, 0, NULL,

    "plain", NULL, KW_PLAIN, 0, 0, NULL,
    "html", NULL, KW_HTML, 0, 0, NULL,
    "width", NULL, KW_WIDTH, 0, 0, NULL,

    "returning", NULL, KW_RETURNING, 0, 0, NULL,

    "in", NULL, KW_IN, 0, 0, NULL,
    "aggregate", NULL, KW_AGGREGATE, 0, 0, NULL,
    "autocommit", NULL, KW_AUTOCOMMIT, 0, 0, NULL,
    "into", NULL, KW_INTO, 0, 0, NULL,
    "using", NULL, KW_USING, 0, 0, NULL,
    "format", NULL, KW_FORMAT, 0, 0, NULL,
    "brief", NULL, KW_BRIEF, 0, 0, NULL,
    "vertical", NULL, KW_VERTICAL, 0, 0, NULL,
    "full", NULL, KW_FULL, 0, 0, NULL,
    "delimited", NULL, KW_DELIMITED, 0, 0, NULL,
    "regexp", NULL, KW_REGEXP, 0, 0, NULL,
    "headers", NULL, KW_HEADERS, 0, 0, NULL,
    "repeat", NULL, KW_REPEAT, 0, 0, NULL,
    "pattern", NULL, KW_PATTERN, 0, 0, NULL,
    "extractor", NULL, KW_EXTRACTOR, 0, 0, NULL,
    "from", NULL, KW_FROM, 0, 0, NULL,
    "to", NULL, KW_TO, 0, 0, NULL,
    "by", NULL, KW_BY, 0, 0, NULL,
    "delimiter", NULL, KW_DELIMITER, 0, 0, NULL,

    "temp", NULL, KW_TEMP, 0, 0, NULL,
    "scratch", NULL, KW_SCRATCH, 0, 0, NULL,
    "external", NULL, KW_EXTERNAL, 0, 0, NULL,

    "cast", NULL, KW_KWCAST, 0, 0, NULL,
    "integer", NULL, KW_TYPEINT, 0, 0, NULL,
    "int", NULL, KW_TYPEINT, 0, 0, NULL,
    "float", NULL, KW_TYPEFLOAT, 0, 0, NULL,
    "decimal", NULL, KW_TYPEDEC, 0, 0, NULL,
    "dec", NULL, KW_TYPEDEC, 0, 0, NULL,
    "money", NULL, KW_TYPEMONEY, 0, 0, NULL,
    "string", NULL, KW_TYPESTRING, 0, 0, NULL,
    "byte", NULL, KW_TYPEBYTE, 0, 0, NULL,

    "split", NULL, KW_SPLIT, 0, 0, NULL,

    "and", NULL, KW_AND, 0, 0, NULL,
    "or", NULL, KW_OR, 0, 0, NULL,
    "not", NULL, KW_NOT, 0, 0, NULL,
    "is", NULL, KW_IS, 0, 0, NULL,
    "case", NULL, KW_CASE, 0, 0, NULL,
    "when", NULL, KW_WHEN, 0, 0, NULL,
    "then", NULL, KW_THEN, 0, 0, NULL,
    "null", NULL, KW_NULLVALUE, 0, 0, NULL,
    "between", NULL, KW_BETWEEN, 0, 0, NULL,
    "matches", NULL, KW_MATCHES, 0, 0, NULL,
    "like", NULL, KW_LIKE, 0, 0, NULL,
    "escape", NULL, KW_ESCAPE, 0, 0, NULL,
    "units", NULL, KW_UNITS, 0, 0, NULL,
    "hour", NULL, KW_HOUR, 0, 0, NULL,
    "minute", NULL, KW_MINUTE, 0, 0, NULL,
    "second", NULL, KW_SECOND, 0, 0, NULL,
    "fraction", NULL, KW_FRACTION, 0, 0, NULL,

    "column", NULL, KW_COLUMN, 0, 0, NULL,
    "columns", rxf_columns, KW_FNCV, 0, 0, NULL,
    "count", NULL, KW_COUNT, 0, 0, NULL,

    "displaylabels", rxf_displaylabels, KW_FNCV, 0, 0, NULL,
    "displayformat", rxf_displayformat, KW_FNCT, 0, -1, NULL,

    "filetotext", rxf_filetotext, KW_FNCT, 0, 1, NULL,
    "filetoblob", rxf_filetoblob, KW_FNCT, 0, 1, NULL,

    "ascii", rxf_ascii, KW_FNCT, 0, 1, NULL,
    "clipped", rxf_clipped, KW_PFIXFNCT, 0, 1, NULL,
    "spaces", rxf_spaces, KW_PFIXFNCT, 0, 1, NULL,
    "picture", NULL, KW_PICTURE, 0, 0, NULL,

    "sleep", rxf_sleep, KW_FNCS, 0, 1, NULL,
    "system", rxf_run, KW_FNCS, 0, 1, NULL,
    "run", rxf_run, KW_FNCS, 0, 1, NULL,
    "spawn", rxf_spawn, KW_FNCS, 0, 1, NULL,
    "exec", rxf_exec, KW_FNCS, 0, 1, NULL,
    "waitpid", rxf_waitpid, KW_FNCS, 0, 1, NULL,
/*    "wait", rxf_wait, FNCS, 0, 0, NULL, */
    "wait", NULL, KW_WAIT, 0, 0, NULL,
    "fork", rxf_fork, KW_FNCT, 0, 0, NULL,
    "getpid", rxf_getpid, KW_FNCT, 0, 0, NULL,
    "fopen", rxf_fopen, KW_FNCT, 0, 2, NULL,
    "popen", rxf_popen, KW_FNCT, 0, 2, NULL,
    "sclose", rxf_sclose, KW_FNCT, 0, 1, NULL,
    "getenv", rxf_getenv, KW_FNCT, 0, 1, NULL,
    "eval", rxf_eval, KW_FNCT, 0, 1, NULL,

    "index", rxf_index, KW_FNCT, 0, 2, NULL,
    "match", rxf_match, KW_FNCT, 0, 2, NULL,
    "pad", rxf_pad, KW_FNCT, 0, 2, NULL,
    "random", rxf_random, KW_FNCT, 0, -1, NULL,

    "current", rxf_current, KW_FNDN, 0, 0, NULL,
    "today", rxf_today, KW_FNCT, 0, 0, NULL,
    "user", NULL, KW_USER, 0, 0, NULL,		/* damn connect statement */
/*    "user", rxf_user, FCNT, 0, 0, NULL, */

/* dbservername */
/* sitename */

    "decode", rxf_decode, KW_FNCT, 0, -1, NULL,
    "nvl", rxf_nvl, KW_FNCT, 0, 2, NULL,

    "abs", rxf_abs, KW_FNCT, 0, 1, NULL,
    "mod", rxf_mod, KW_FNCT, 0, 2, NULL,
    "pow", rxf_pow, KW_FNCT, 0, 2, NULL,
    "root", rxf_root, KW_FNCT, 0, 2, NULL,
    "round", rxf_round, KW_FNCT, 0, -1, NULL,
    "sqrt", rxf_sqrt, KW_FNCT, 0, 1, NULL,
    "trunc", rxf_trunc, KW_FNCT, 0, -1, NULL,

    "dbinfo", rxf_dbinfo, KW_FNCT, 0, 1, NULL,
    "sqlcode", rxf_sqlcode, KW_FNCT, 0, 0, NULL,
    "sqlerrd1", rxf_sqlerrd1, KW_FNCT, 0, 0, NULL,
    "sqlerrd2", rxf_sqlerrd2, KW_FNCT, 0, 0, NULL,
    "errno", rxf_errno, KW_FNCT, 0, 0, NULL,

    "exp", rxf_exp, KW_FNCT, 0, 1, NULL,
    "log10", rxf_log10, KW_FNCT, 0, 1, NULL,
    "logn", rxf_logn, KW_FNCT, 0, 1, NULL,
    "hex", rxf_hex, KW_FNCT, 0, 1, NULL,

    "char_length", rxf_charlength, KW_FNCT, 0, 1, NULL,
    "character_length", rxf_charlength, KW_FNCT, 0, 1, NULL,
    "length", rxf_length, KW_FNCT, 0, 1, NULL,
/* octet_length e */

#if defined(HAS_DTFMT) || !defined(USE_INFORMIX)
    "timestamp", rxf_datetime, KW_FNDP, KW_TYPEDTIME, -1, NULL,
    "datetime", rxf_datetime, KW_FNDP, KW_TYPEDTIME, -1, NULL,
    "duration", rxf_interval, KW_FNDP, KW_TYPEINTVL, -1, NULL,
    "interval", rxf_interval, KW_FNDP, KW_TYPEINTVL, -1, NULL,
#else
    "timestamp", rxf_datetime, KW_FNDP, KW_TYPEDTIME, 1, NULL,
    "datetime", rxf_datetime, KW_FNDP, KW_TYPEDTIME, 1, NULL,
    "duration", rxf_interval, KW_FNDP, KW_TYPEINTVL, 1, NULL,
    "interval", rxf_interval, KW_FNDP, KW_TYPEINTVL, 1, NULL,
#endif
    "date", rxf_date, KW_FNCT, KW_TYPEDATE, -1, NULL,
    "day", rxf_day, KW_FNCT, KW_DAY, 1, NULL,
    "month", rxf_month, KW_FNCT, KW_MONTH, 1, NULL,
    "year", rxf_year, KW_FNCT, KW_YEAR, 1, NULL,
    "weekday", rxf_weekday, KW_FNCT, 0, 1, NULL,
    "mdy", rxf_mdy, KW_FNCT, 0, 3, NULL,
/* extend e / f to l */
/* to_char e /fmt */
/* to_date e /fmt */

    "cos", rxf_cos, KW_FNCT, 0, 1, NULL,
    "sin", rxf_sin, KW_FNCT, 0, 1, NULL,
    "tan", rxf_tan, KW_FNCT, 0, 1, NULL,
    "acos", rxf_acos, KW_FNCT, 0, 1, NULL,
    "asin", rxf_asin, KW_FNCT, 0, 1, NULL,
    "atan", rxf_atan, KW_FNCT, 0, 1, NULL,
    "atan2", rxf_atan2, KW_FNCT, 0, 2, NULL,

/* trim leading/trailing/both e from e */
/* substring e from start for length */
    "substr", rxf_substr, KW_FNCT, 0, 3, NULL,
    "replace", rxf_replace, KW_FNCT, 0, -1, NULL,
    "lpad", rxf_lpad, KW_FNCT, 0, -1, NULL,
    "rpad", rxf_rpad, KW_FNCT, 0, -1, NULL,

    "lower", rxf_lower, KW_FNCT, 0, 1, NULL,
    "upper", rxf_upper, KW_FNCT, 0, 1, NULL,
    "initcap", rxf_initcap, KW_FNCT, 0, 1, NULL
};

#define ERRCONTEXTLEN	10
/*
** error handler
*/
static void yyerror(char *s)
{
    int i, eoi=(!pstate->tokstart) || *TOKPTR(pstate->tokstart)==';';
    char *n;

/*
** set error if not alread set
*/
    if (!status)
	status=RC_PSNTX;
/*
** copy error context
*/
    if (pstate->errorinfo && SQ_ISSYNTAX(SQ_TOSRC(status)))
    {
/*
** first copy portions of token prior to the error
*/
	if (pstate->prevtokstart>=0)
	{
	    if (pstate->prevtoklen<=ERRCONTEXTLEN)
		strncat((char *) &pstate->errorinfo->near,
			 TOKPTR(pstate->prevtokstart),
			 pstate->prevtoklen);
	    else
	    {
		char *s=TOKPTR(pstate->prevtokstart)+
			pstate->prevtoklen-ERRCONTEXTLEN;

		strcat((char *) &pstate->errorinfo->near, "...");
		strncat((char *) &pstate->errorinfo->near, s, ERRCONTEXTLEN);
	    }
	}
/*
** then portions of token resulting in the error
*/
	strcat((char *) &pstate->errorinfo->near, " >>");
	if (!eoi)
	{
	    if (pstate->toklen<=ERRCONTEXTLEN)
		strncat((char *) &pstate->errorinfo->near,
			TOKPTR(pstate->tokstart), pstate->toklen);
	    else
	    {
	        strncat((char *) &pstate->errorinfo->near,
			TOKPTR(pstate->tokstart), ERRCONTEXTLEN);
	         strcat((char *) &pstate->errorinfo->near, "...");
	    }
	}
	strcat((char *) &pstate->errorinfo->near, "<< ");
	if (*TOKPTR(pstate->tokstart) && eoi)
	    strncat((char *) &pstate->errorinfo->near,
			TOKPTR(pstate->tokstart), pstate->toklen);
/*
** clear newlines and tabs from 'near' text
*/
	for (n=(char *) &pstate->errorinfo->near; *n; n++)
	    if (*n=='\n' || *n=='\t')
		*n=' ';
    }
/*
** free resources
*/
    for (i=0; i<=pstate->stmtcnt-1; i++)
	if (pstate->stmtstack[i].stmt)
	{
	    if (pstate->stmtstack[i].stmt->st_entry.signature & SS_INTERNAL)
		rqx_closestatement(pstate->stmtstack[i].stmt);
	    else
		rqx_freestatement(pstate->stmtstack[i].stmt);
	    pstate->stmtstack[i].stmt=NULL;
	}
#ifdef PUREPARSER
    draintokens_sql();
#endif
}

#define PD_ESCAPE	1
#define PD_IDENT	2

typedef struct
{
    char *dirname;
    int dirvalue;
} dirlist_t;

dirlist_t dirlist[] =
{
    "escape", PD_ESCAPE,
    "esc", PD_ESCAPE,
    "ignore", PD_ESCAPE,
    "ign", PD_ESCAPE,
    "ident", PD_IDENT,
    NULL, 0
};

/*
** parser directives
*/
static int getdir_sql(char *s, char *e)
{
    dirlist_t *d;
    char *c;
    int l;

/*
** scan directives
*/
    for (d=dirlist; d->dirname; d++)
    {
	c=s;
/*
** skip initial spaces
*/
	while (*c==' ' || *c=='\n' || *c=='\t')
	  c++;
/*
** compare directive name
*/
	l=strlen(d->dirname);
	if (e-c+1<l)
	   continue;
	if (strncmp(c, d->dirname, l))
	    continue;
	c+=l;
/*
** skip final spaces and make sure there isn't anything else
*/
	for (;;)
	    if (c>e)
		return d-> dirvalue;
	    else if (*c==' ' || *c=='\n' || *c=='\t')
		c++;
	    else
		break;
    }
    return 0;
}

#ifdef PUREPARSER
/*
** early YYACCEPT: purge remaining statement tokens
*/
static void draintokens_ctrl(int stop_tok)
{
    int c, tok, case_depth=0;
    int old_status=status;

    status=0;
    if ((c=*TOKPTR(pstate->tokstart))==';' || c=='\0')
	goto end;
    for (;;)
    {
	tok=scanner_sql();
	switch (tok)
	{
	  case KW_VAR:
	    fgw_tssfree(&pstate->lexhead, yylval.var);
	    break;
	  case KW_CNST:
	    if (yylval.stack.type==CSTRINGTYPE)
		fgw_tssfree(&pstate->lexhead, yylval.stack.val.string);
	    break;
	  case KW_CASE:
	    case_depth++;
	    break;
	  case KW_END:
	    if (case_depth>0)
		case_depth--;
	    break;
	  case TOK_ERROR:
	  case ';':
	  case 0:
	    pstate->phase1.next_stmt_start=pstate->ibufp;
	    goto end;
	  default:
	    if (stop_tok && tok==stop_tok && case_depth==0)
	    {
		pstate->phase1.next_stmt_start=pstate->ibufp;
		goto end;
	    }
	    break;
	}
    }
end:
    status=old_status;
}

static void draintokens_sql()
{
    int c;
    int old_status=status;

    status=0;
    if ((c=*TOKPTR(pstate->tokstart))==';' || c=='\0')
	goto end;
    for (;;)
	switch (scanner_sql())
	{
	  case KW_VAR:
	    fgw_tssfree(&pstate->lexhead, yylval.var);
	    break;
	  case KW_CNST:
	    if (yylval.stack.type==CSTRINGTYPE)
		fgw_tssfree(&pstate->lexhead, yylval.stack.val.string);
	    break;
	  case TOK_ERROR:
	  case ';':
	  case 0:
	    pstate->phase1.next_stmt_start=pstate->ibufp;
	    goto end;
	}
end:
    status=old_status;
}

/*
** pure parser: fill buffers and fire expansions
*/
static int fillbuffer_sql()
{
    int r, ip, s, e, l, nlc;
    char *txt, *tp;
    controlstack_t *c;

/*
** in case of consecutive comments, no character could make it to
** the buffer, so have to try repeatedly
*/
   for (;;)
   {
/*
** still characters to go in the expansion buffer
*/
	if (pstate->phase1.output_buffer_len>pstate->ibufp)
	    return 0;

/*
** reached the end of the script
*/
	if (pstate->o_size && pstate->phase1.input_char==pstate->i_size)
	    return 0;
	txt=NULL;
/*
** fire expansion
*/
	pstate->svyychar=yychar;
	*((YYSTYPE *) pstate->svyylval)=yylval;
	pstate->phase1.expstart=-1;
	r=fgw_sqlexplode(pstate->i_query,
			 pstate->i_size, pstate->vars,
			 (pstate->flags & PF_VERBOSE),
			 ((!pstate->control.count ||
			   (c=(controlstack_t *)
				fgw_stackpeek(&pstate->control),
				 c->state>S_DISABLED))?
			  (pstate->expstate): ES_DISABLED),
			 pstate->phase1.input_char+1, &ip, &txt,
			 &s, &e, &nlc, pstate->execinfo);
	yychar=pstate->svyychar;
	yylval=*((YYSTYPE *) pstate->svyylval);
/*
** error in expansion? abort
*/
	if (r!=0)
	{
	    if (pstate->errorinfo)
		pstate->errorinfo->line_count=pstate->phase1.line_count+nlc+1;
/* FIXME - handle non expansion facility errors better */
	    if (txt)
		free(txt);
	    return r;
	}
/*
** resize output buffer
*/
	if (pstate->o_size<
	    (s<0? 0: e-s)+
	    (txt? strlen(txt): 0)+2+nlc)
	{
	    char *newbuf;

	    newbuf=realloc(pstate->o_query, pstate->o_size+BUFSIZE);
	    if (!newbuf)
	    {
		if (txt)
		    free(txt);
		return RC_NOMEM;
	    }
	    pstate->o_query=newbuf;
	    pstate->o_size+=BUFSIZE;
	}
/*
** finally, copy strings
*/
	if (s>=0 && (l=e-s+1))
	{
	    fgw_move(pstate->o_query+pstate->phase1.output_buffer_len,
		    pstate->i_query+s-1, l);
	    pstate->phase1.output_buffer_len+=l;
	    *(pstate->o_query+pstate->phase1.output_buffer_len)='\0';
	}
	if (txt)
	{
	    pstate->phase1.expstart=pstate->phase1.output_buffer_len;
	    if (pstate->expcount==pstate->phase1.expcount)
		pstate->phase1.prev_input_char=pstate->phase1.input_char;
	    l=strlen(txt);
	    strcpy(pstate->o_query+pstate->phase1.output_buffer_len, txt);
	    pstate->phase1.output_buffer_len+=l;
	    pstate->phase1.expcount++;
	    free(txt);
	}
/*
** add new lines to the end of the expansion to keep track
** of newlines in expansion text
*/
	if (nlc)
	{
	     tp=pstate->o_query+pstate->phase1.output_buffer_len;
	     pstate->phase1.output_buffer_len+=nlc;
	     while (nlc--)
		*tp++='\n';
	     *tp='\0';
	}
/*
** set next expansion search start
*/
	if (ip<0)
	    pstate->phase1.input_char=pstate->i_size;
	else
	    pstate->phase1.input_char=ip-1;
    }
    return 0;
}

/*
** advance scanner current char - expansion handling version
*/
static int expthischar_sql()
{
    int r;

    if (r=fillbuffer_sql())
    {
	status=r;
	return -1;
    }
    return *TOKPTR(pstate->ibufp);
}
#endif 

/*
** advance scanner current char - non reentrant parser version
*/
static int thischar_sql()
{
    return *TOKPTR(pstate->ibufp);
}

/*
** scanner
*/
static int scanner_sql()
{
    int c, c1;
    int r;
    tokenlist_t *t;
    int newdir=0, dir;

    memset(&yylval.stack, 0, sizeof(yylval.stack));

/* if we ever want to revert to true datetime/interval constant syntax,
   here's the place to

    if (pstate->parseroptions & DTHACK)
    {
	pstate->parseroptions&=~DTHACK;
	while (c=*TOKPTR(pstate->ibufp)!=')')
...etc
    }
    else
*/
    while ((c=(thischar)())>0)
    {
	pstate->ibufp++;
/*
** skip spaces, tabs & newlines
*/
	if (c==' ' || c=='\t')
	    continue;
	if (c=='\n')
	{
	    pstate->phase1.line_count++;
	    continue;
	}
	if (pstate->errorinfo && !pstate->errorinfo->line_count)
	    pstate->errorinfo->line_count=pstate->phase1.line_count+1;
	pstate->prevtokstart=pstate->tokstart;
	pstate->prevtoklen=pstate->toklen;
	pstate->tokstart=pstate->ibufp-1;
	pstate->toklen=0;
	dir=newdir;
	newdir=0;
/*
** looks like an hex or number
*/
	if (c=='0')
	{
/*
** we return TOK_ERROR to trigger a YYERROR if there's an expansion error
*/
	    if ((c1=(thischar)())<0)
		return TOK_ERROR;
	    if (c1=='x' || c1=='X')
	    {
		pstate->ibufp++;
		yylval.stack.type=CINTTYPE;
		if ((yylval.stack.val.intvalue=getdigits_sql(16))<0)
		    return 0;
		return KW_CNST;
	    }
	    else if (c1>'0' && c1<'8')
	    {
		yylval.stack.type=CINTTYPE;
		if ((yylval.stack.val.intvalue=getdigits_sql(8))<0)
		    return 0;
		return KW_CNST;
	    }
	}
/*
** integer or float
*/
	if (c>='0' && c<='9')
	{
	    int tmp;

	    pstate->ibufp--;
	    if ((tmp=getdigits_sql(10))<0)
		return TOK_ERROR;

	    /* FIXME: GLS */
	    if ((c=(thischar)())<0)
		return TOK_ERROR;
	    if (c=='.')
	    {
		pstate->ibufp++;
		yylval.stack.type=CDOUBLETYPE;
		if (getfloat_sql(tmp, &yylval.stack.val.real))
		    return TOK_ERROR;
	    }
	    else
	    {
		yylval.stack.type=CINTTYPE;
		yylval.stack.val.intvalue=tmp;
	    }
	    return KW_CNST;
	}
/*
** variable, function or keyword
*/
	else if ((c>='A' && c<='Z') || (c>='a' &&c<='z'))
	{
	    if (!(yylval.var=getvar_sql(&(pstate->lexhead))))
		return 0;
	    pstate->toklen=pstate->ibufp-pstate->tokstart;
	    t=&tokenlist[fgw_hash(yylval.var, NUMTOKENS)];
	    while (t)
	    {
		if (strcmp(t->tl_name, yylval.var))
		    t=t->tl_next;
		else
		{
		    /* escaped identifier */
		    if (dir==PD_ESCAPE)
			break;
		    fgw_tssfree(&pstate->lexhead, yylval.var);
		    if (t->tl_alttype && (pstate->parseroptions & FUNCHACK))
		    {
			yylval.tstart=pstate->tokstart;
			return t->tl_alttype;
		    }
		    else if (t->tl_func)
		    {
			yylval.fntok=t;
			return t->tl_type;
		    }
		    else
		    {
			yylval.tstart=pstate->tokstart;
			return t->tl_type;
		    }
		}
	    }
	    return KW_VAR;
	}
/*
** delimited identifiers
*/
	else if (c=='`' || (c=='\"' && (delimident || (dir==PD_IDENT))))
	{
	    yylval.var=getstring_sql(&(pstate->lexhead));
	    pstate->toklen=pstate->ibufp-pstate->tokstart;
	    if (yylval.var)
		return KW_VAR;
	    else
		return TOK_ERROR;
	}
/*
** strings
*/
	else if (c=='\'' || c=='\"')
	{
	    yylval.stack.type=CSTRINGTYPE;
	    yylval.stack.val.string=getstring_sql(&(pstate->lexhead));
	    pstate->toklen=pstate->ibufp-pstate->tokstart;
	    if (yylval.stack.val.string)
		return KW_CNST;
	    else
		return TOK_ERROR;
	}
/*
** operators
*/
	if ((c1=(thischar)())<0)
	    return TOK_ERROR;
	if (c=='<' && c1=='>')
	{
	    pstate->ibufp++;
	    pstate->toklen=2;
	    return KW_NEQ;
	}
	else if ((r=KW_GEQ, c=='>') || (r=KW_LEQ, c=='<') ||
		 (r=KW_EQ, c=='=') || (r=KW_NEQ, c=='!'))
	{
	    if (c1=='=')
	    {
		pstate->ibufp++;
		pstate->toklen=2;
	    	return r;
	    }
	}
	else if (c=='|' && c1=='|')
	{
	    pstate->ibufp++;
	    pstate->toklen=2;
	    return KW_DPIPE;
	}
	else if (c==':' && c1==':')
	{
	    pstate->ibufp++;
	    pstate->toklen=2;
	    return KW_OPCAST;
	}
/*
** comments
*/
	else if (c=='{')
	{
	    char *cs=TOKPTR(pstate->ibufp);

	    c=(thischar)();
	    while (c && c!='}')
	    {
		if (c<0)
		    return TOK_ERROR;
		if (c=='\n')
		    pstate->phase1.line_count++;
	 	pstate->ibufp++;
		c=(thischar)();
	    }
	    newdir=getdir_sql(cs, TOKPTR(pstate->ibufp-1));
	    pstate->toklen=pstate->ibufp-pstate->tokstart;
	    if (!c)
	    {
		status=RC_BADCMT;
		return 0;
	    }
	    pstate->ibufp++;
	    continue;
	}
	else if (c=='-')
	{
	    if ((c1=(thischar)())<0)
		return TOK_ERROR;
	    if (c1=='-')
	    {
		char *cs=TOKPTR(++pstate->ibufp); 

		c=(thischar)();
		while (c && c!='\n')
		{
		    if (c<0)
			return TOK_ERROR;
		    pstate->ibufp++;
		    c=(thischar)();
		}

		newdir=getdir_sql(cs, TOKPTR(pstate->ibufp-1));
		pstate->toklen=pstate->ibufp-pstate->tokstart;

		/* last line, was a comment bail out */
		if (!c)
		    break;
		pstate->ibufp++;
		pstate->phase1.line_count++;
		continue;
	    }
	}
/*
** everything else
*/
	pstate->toklen=1;
/*
** in order to avoid sql injection from the expansion facility,
** we can disallow statement terminators coming from the expansion
*/
	if (c==';' && (pstate->flags & PF_INJECTION) &&
	    pstate->phase1.expstart>=0 &&
	    pstate->ibufp>pstate->phase1.expstart)
	{
	    status=RC_EXPINJ;
	    return TOK_ERROR;
	}
	return c;
    }
    pstate->prevtokstart=pstate->tokstart;
    pstate->prevtoklen=pstate->toklen;
    pstate->tokstart=pstate->ibufp;
    pstate->toklen=0;
    pstate->ibufp++;
    return (status? TOK_ERROR: 0);
}

/*
** parser hacks
*/
static int yylex()
{
    YYSTYPE swlval;
    int t;

    if (pstate->prevtoken>=0)
    {
	t=pstate->prevtoken;
	pstate->prevtoken=-1;
	yylval=*((YYSTYPE *) pstate->prevlval);
	return t;
    }
    else if (pstate->parseroptions & EXPRHACK)
    {
	pstate->parseroptions&=~EXPRHACK;
	if (pstate->parseroptions & EXPRONLY)
	    return KW_XPRTOK;
	if (pstate->parseroptions & EXPRLIST)
	    return KW_LSTTOK;
	else if (pstate->parseroptions & VARONLY)
	    return KW_VARTOK;
	else
	    return KW_VASTOK;
    }
    else if (pstate->parseroptions & (DMLHACK | SELECTHACK | SQLHACK))
    {
	for(;;)
	{
	    t=scanner_sql();
	    switch (t)
	    {
/*
** we could actually postpone cleaning up those to when lexhead is dropped
** we do it here to avoid allocating needlessly memory
** FIXME: we could get scanner_sql to avoid allocating memory in the first place
*/
	      case KW_VAR:
/*
** we try to capture the VALUES clause of an INSERT statement for the benefit
** of the redirection clause
*/
		if ((pstate->parseroptions & VALUESHACK) &&
		    !strcmp(yylval.var, "values"))
		    pstate->parseroptions&=~VALUESHACK;
		fgw_tssfree(&pstate->lexhead, yylval.var);
		break;
	      case KW_CNST:
		if (yylval.stack.type==CSTRINGTYPE)
		    fgw_tssfree(&pstate->lexhead, yylval.stack.val.string);
		break;
	      case '$':
	      case '%':
	      case '?':
		if (pstate->ssp && pstate->ssp->stmt)
		    pstate->ssp->stmt->phcount++;
		break;
	      case KW_INTO:
		if (!(pstate->parseroptions & SELECTHACK))
		    break;
		swlval=yylval;
		t=scanner_sql();
		if (t==KW_VAR)
		{
		    pstate->parseroptions&=~(DMLHACK | SELECTHACK);
		    pstate->prevtoken=t;
		    *((YYSTYPE *) pstate->prevlval)=yylval;
		    yylval=swlval;
		    return KW_INTO;
		}
		if (t==KW_CNST && yylval.stack.type==CSTRINGTYPE)
		    fgw_tssfree(&pstate->lexhead, yylval.stack.val.string);
		break;
	      case KW_INSERT:
	      case KW_EXECUTE:
	      case KW_CALL:
		if (!(pstate->parseroptions & SELECTHACK))
		    break;
		pstate->parseroptions=(pstate->parseroptions | STMTHACK) &
			~SELECTHACK;
		goto redirhack;
	      case KW_DO:
		if (!(pstate->parseroptions & FOREACHHACK))
		    break;
	      case KW_AGGREGATE:
	      case KW_FORMAT:
		if (!(pstate->parseroptions & SELECTHACK))
		    break;

		/* if not using the using clause in dml, remove SQLHACK for USING */
	      case KW_USING:
	      case KW_CONNECTION:
	      case KW_AUTOCOMMIT:
		pstate->parseroptions&=~(DMLHACK | SELECTHACK | SQLHACK);
		return t;
	      case ';':
		markend_sql(pstate->ibufp-1);
		t=0;
	      case 0:
		if (pstate->parseroptions & LASTHACK)
		{
		    pstate->prevtoken=t;
		    t=KW_LASTOK;
		}
#ifdef PUREPARSER
		pstate->phase1.next_stmt_start=pstate->ibufp;
#endif
	      case TOK_ERROR:
/*
** syntax error
*/
		return t;
	    }
	}
    }
    t=scanner_sql();
redirhack:
    if (pstate->parseroptions & (STMTHACK | FOREACHHACK))
    {
	swlval=yylval;
	switch (t)
	{
/*
** differentiate between EXECUTE FUNCTION/PROCEDURE & EXECUTE
*/
	  case KW_EXECUTE:
	    pstate->prevtoken=scanner_sql();
	    if (pstate->prevtoken==KW_FUNCTION || pstate->prevtoken==KW_PROCEDURE)
	    {
		pstate->prevtoken=KW_SQLTOK;
		pstate->parseroptions|=SELECTHACK;
	    }
	    else
		*((YYSTYPE *) pstate->prevlval)=yylval;
	    pstate->parseroptions&=~(STMTHACK|FOREACHHACK);
	    break;
	}
	yylval=swlval;
    }
    if (pstate->parseroptions & STMTHACK)
    {
	swlval=yylval;
	switch (t)
	{
	  case KW_VAR:
	    t=KW_SQLTOK;
	    break;
/*
** avoid one R/R conflict between create proc and create something else
** VAR or CNST removed from tss at stmt end
*/
	  case KW_CREATE:
	    pstate->prevtoken=scanner_sql();
	    if (pstate->prevtoken!=KW_FUNCTION && pstate->prevtoken!=KW_PROCEDURE)
	    {
		t=KW_SQLTOK;
		pstate->prevtoken=-1;
	    }
	    break;
/*
** same for set connection & set something else
*/
	  case KW_S_SET:
	    pstate->prevtoken=scanner_sql();
	    if (pstate->prevtoken!=KW_CONNECTION)
	    {
		t=KW_SQLTOK;
		pstate->prevtoken=-1;
	    }
	    break;
/*
** same for begin immediate/compound & begin work
*/
	  case KW_BEGIN:
	    pstate->prevtoken=scanner_sql();
	    if (pstate->prevtoken!=KW_IMMEDIATE && pstate->prevtoken!=KW_COMPOUND)
	    {
		t=KW_SQLTOK;
		if (pstate->prevtoken==';' || pstate->prevtoken==0)
		{
		    pstate->ibufp=pstate->tokstart;
		    pstate->tokstart=pstate->prevtokstart;
		}
		pstate->prevtoken=-1;
	    }
	    break;
/*
** avoid shift reduce conflicts for END IMMEDIATE & COMPOUND vs
** END PROCEDURE & FUNCTION vs END IF & FOR & FOREACH & WHILE (keeps grammar
** simpler)
*/
	  case KW_END:
	    switch (pstate->prevtoken=scanner_sql())
	    {
	      case KW_IMMEDIATE:
	      case KW_COMPOUND:
		t=KW_S_END;
		break;
	      case KW_IF:
	      case KW_FOR:
	      case KW_FOREACH:
	      case KW_WHILE:
	      case KW_CLONE:
	      case KW_WAIT:
		t=KW_C_END;
		break;
	    }
	    break;
	}
	yylval=swlval;
	pstate->parseroptions&=~STMTHACK;
    }
    switch (t)
    {
      case KW_INSERT:
	pstate->parseroptions|=VALUESHACK;
      case KW_DELETE:
      case KW_UPDATE:
	pstate->parseroptions|=DMLHACK;
	break;
      case KW_SELECT:
      case KW_CALL:
	pstate->parseroptions|=SELECTHACK;
	break;
      case KW_SQLTOK:
	pstate->parseroptions|=SQLHACK;
	break;
      case KW_FOREACH:
	pstate->parseroptions|=FOREACHHACK;
	break;
      case KW_PREPARE:
	pstate->parseroptions|=PREPAREHACK;
	break;
      case KW_FROM:
	if (pstate->parseroptions & PREPAREHACK)
	    pstate->parseroptions|=STMTHACK;
	pstate->parseroptions&=~PREPAREHACK;
	break;
      case ';':
	if (pstate->parseroptions & (EXPRONLY|EXPRLIST|VARONLY))
	    break;
      case 0:
	if (pstate->parseroptions & LASTHACK)
	{
	    pstate->prevtoken=0;
	    t=KW_LASTOK;
	}
#ifdef PUREPARSER
	pstate->phase1.next_stmt_start=pstate->ibufp;
#endif
    }
    return t;
}

/*
** initiliazes module
*/
static void init_sqp()
{
    tokenlist_t src[NUMTOKENS], temp[NUMTOKENS], *t;
    int i, b, f;
    char *c;
    long h;

    if (delimident>=0)
	return;
    delimident=(getenv("DELIMIDENT")!=NULL);
    fgw_srand(time(NULL));
/*
** initialize token lists
*/
    for (i=0; i<NUMTOKENS; i++)
	src[i]=tokenlist[i];
    memset(&tokenlist, 0, sizeof(tokenlist));
    memset(&temp, 0, sizeof(temp));
    b=0;
    for (i=0; i<NUMTOKENS; i++)
    {
/*
** hash name, determine bucket
*/
	h=fgw_hash(src[i].tl_name, NUMTOKENS);
/*
** oops, bucket already in use
*/
	if (tokenlist[h].tl_name)
	{
	    temp[b]=src[i];
	    temp[b++].tl_next=&tokenlist[h];
	}
	else
	    tokenlist[h]=src[i];
    }
/*
** insert remaining tokens
*/
   f=0;
   for (i=0; i<b; i++)
   {
/*
** scan bucket chain
*/
	t=temp[i].tl_next;
	while (t->tl_next)
	    t=t->tl_next;
/*
** find next free entry
*/
	while (tokenlist[f].tl_name)
	    f++;
	tokenlist[f]=temp[i];
	tokenlist[f].tl_next=NULL;
	t->tl_next=&tokenlist[f];
    }
}

/*
** scans input buffer for variable name
*/
static char *getvar_sql(fgw_tsstype **hd)
{
    char *v, *s, *d;
/*
** this takes into account the fact that we have already scanned
** the first character of the name in scanner_sql()
*/
    int n, l=1;

    if ((n=(thischar)())<0)
	return NULL;
    while ((n>='a' && n<='z') || (n>='A' && n<='Z') ||
	   (n>='0' && n<='9') || (n=='_'))
    {
	pstate->ibufp++;
	if ((n=(thischar)())<0)
	    return NULL;
	l++;
    }
    if (v=(char *) fgw_tssmalloc(hd, l))
    {
	d=v;
	s=TOKPTR(pstate->ibufp-l);
	while (l--)
	{
	   *d=fgw_tolower(*s);
	   fgw_chrnext(s);
	   fgw_chrnext(d);
	}
	*d='\0';
    }
    else
	status=RC_NOMEM;
    return v;
}

/*
** scans input buffer for integer
*/
static int getdigits_sql(int base)
{
    int n, max='0'+base, hexmax=0;
    int r=0;

    if (max>'9')
    {
	max='9';
	hexmax='a'+base-11;
    }
    if ((n=(thischar)())<0)
	return -1;
    while (n)
    {
	if (n>='0' && n<=max)
	    r=r*base+n-'0';
	else if (hexmax && (n=tolower(n))>='a' && n<=hexmax)
	    r=r*base+n-'a'+10;
	else
	    break;
	pstate->ibufp++;
	if ((n=(thischar)())<0)
	    return -1;
    }
    return r;
}

/*
** scans input buffer for double decimal places and exponent
*/
static int getfloat_sql(int i, double *f)
{
    int n;
    double d=10.0;

    *f=i;
    if ((n=(thischar)())<0)
	return -1;
    while (n>='0' && n<='9')
    {
	*f+=((n-'0')/d);
	d*=10.0;
	pstate->ibufp++;
	if ((n=(thischar)())<0)
	    return -1;
    }
    if (n=='e' || n=='E')
    {
	int mult=1, exp=0;

	pstate->ibufp++;
	if ((n=(thischar)())<0)
	    return -1;
	if (n=='-')
	{
	    mult=-1;
	    pstate->ibufp++;
	    if ((n=(thischar)())<0)
		return -1;
	}
	else if ((n=='+'))
	{
	    pstate->ibufp++;
	    if ((n=(thischar)())<0)
		return -1;
	}
	if ((exp=getdigits_sql(10))<0)
	    return -1;
	else
	    *f*=pow(10, mult*exp);
    }
    return 0;
}

/*
** scans input buffer for string
*/
static char *getstring_sql(fgw_tsstype **h)
{
    char *sbuf=NULL;
    int n, d;
    int s, sz=0, newsz=0;

    /* we should normally use (thischar)() but here it's fine */
    d=*TOKPTR(pstate->ibufp-1);
    s=pstate->ibufp;
    for(;;)
    {
	if ((n=(thischar)())<0)
	    goto bad_exit;
/*
** scan till end of quote
*/
	while ((n) && (n!=d))
	{
	    if (n=='\n')
		pstate->phase1.line_count++;
	    pstate->ibufp++;
	    if ((n=(thischar)())<0)
		goto bad_exit;
	    newsz++;
	}
/*
** none found, bail out
*/
	if (!n)
	{
	    status=RC_BADQT;
	    goto bad_exit;
	}
/*
** allocate new memory
*/
	if (!(sbuf=(char *) fgw_tssrealloc(h, sbuf, sz+newsz)))
	{
	    status=RC_NOMEM;
	    goto bad_exit;
	}
/*
** copy string & adjust sizes
*/
	if (newsz)
	    fgw_move(sbuf+sz, TOKPTR(s), newsz);
	sz+=newsz;
	*(sbuf+sz)='\0';
/*
** single quote: we're thru
*/
	pstate->ibufp++;
	if ((n=(thischar)())<0)
	    goto bad_exit;
	if (n!=d)
	    return sbuf;
/*
** if it was two quotes instead, will have to start again
*/
	else
	{
	    newsz=1;
	    s=pstate->ibufp++;
	}
    }

bad_exit:
    if (sbuf)
	fgw_tssfree(h, sbuf);
    return NULL;
}
