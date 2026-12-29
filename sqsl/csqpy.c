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


#line 266 "csqpy.c" /* yacc.c:339  */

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
#line 193 "csqpy.y" /* yacc.c:355  */

char		*var;		/* variable names */
tokenlist_t	*fntok;		/* function descriptors */
int 		(*func)();	/* function pointers */
pcode_t		pcode;		/* executable expression code */
instruction_t	instr;		/* intermediate instructions */
instruction_t	*insptr;	/* intermediate instruction pointers */
exprstack_t	stack;		/* expression result */
int 		tstart;		/* token start in source - for sql hacks */
fgw_fdesc	*fd;		/* output statements */

#line 466 "csqpy.c" /* yacc.c:355  */
};

typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE csqpylval;

int csqpyparse (void);



/* Copy the second part of user declarations.  */

#line 483 "csqpy.c" /* yacc.c:358  */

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
#define YYLAST   1552

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  166
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  192
/* YYNRULES -- Number of rules.  */
#define YYNRULES  420
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  803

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
       0,   291,   291,   291,   303,   315,   327,   339,   339,   348,
     348,   373,   387,   387,   413,   413,   439,   440,   440,   476,
     482,   482,   500,   524,   524,   537,   538,   543,   543,   580,
     613,   621,   613,   625,   625,   635,   645,   645,   662,   662,
     672,   673,   674,   675,   676,   677,   679,   680,   682,   683,
     688,   696,   688,   701,   701,   717,   717,   721,   730,   741,
     721,   751,   753,   761,   751,   769,   769,   774,   775,   777,
     778,   785,   788,   790,   794,   795,   799,   803,   814,   818,
     820,   823,   825,   826,   832,   836,   840,   849,   849,   855,
     856,   857,   861,   862,   866,   867,   868,   869,   884,   899,
     903,   907,   909,   910,   914,   918,   922,   926,   931,   933,
     940,   947,   955,   960,   962,   963,   965,   966,   968,   969,
     971,   996,  1013,  1031,  1032,  1034,  1035,  1037,  1038,  1040,
    1041,  1043,  1044,  1046,  1050,  1058,  1059,  1067,  1067,  1074,
    1080,  1081,  1082,  1083,  1086,  1088,  1089,  1096,  1097,  1098,
    1100,  1102,  1103,  1103,  1114,  1115,  1117,  1118,  1120,  1120,
    1137,  1139,  1140,  1142,  1143,  1145,  1146,  1148,  1148,  1166,
    1167,  1169,  1170,  1172,  1181,  1191,  1192,  1198,  1199,  1206,
    1206,  1222,  1230,  1230,  1238,  1245,  1245,  1260,  1277,  1277,
    1293,  1305,  1307,  1310,  1313,  1316,  1319,  1323,  1324,  1334,
    1342,  1352,  1352,  1359,  1363,  1368,  1371,  1371,  1382,  1392,
    1392,  1408,  1420,  1430,  1435,  1435,  1453,  1453,  1463,  1475,
    1476,  1477,  1479,  1480,  1489,  1490,  1491,  1493,  1494,  1495,
    1497,  1503,  1504,  1504,  1521,  1528,  1547,  1547,  1549,  1549,
    1552,  1553,  1553,  1568,  1571,  1577,  1581,  1581,  1588,  1588,
    1597,  1598,  1600,  1608,  1610,  1617,  1618,  1624,  1646,  1649,
    1669,  1672,  1675,  1679,  1681,  1682,  1684,  1697,  1708,  1710,
    1721,  1723,  1725,  1726,  1735,  1736,  1748,  1749,  1754,  1755,
    1767,  1778,  1785,  1799,  1808,  1808,  1828,  1835,  1842,  1849,
    1856,  1863,  1870,  1870,  1881,  1881,  1892,  1892,  1903,  1909,
    1915,  1928,  1929,  1946,  1957,  1958,  1963,  1963,  1991,  1999,
    2007,  2015,  2027,  2034,  2041,  2048,  2057,  2064,  2071,  2078,
    2085,  2092,  2099,  2101,  2105,  2109,  2114,  2119,  2123,  2129,
    2135,  2139,  2144,  2152,  2193,  2199,  2243,  2280,  2285,  2295,
    2308,  2321,  2330,  2339,  2347,  2360,  2371,  2371,  2396,  2396,
    2420,  2421,  2423,  2431,  2436,  2440,  2443,  2447,  2452,  2461,
    2465,  2473,  2476,  2480,  2483,  2487,  2490,  2515,  2518,  2521,
    2524,  2527,  2530,  2534,  2535,  2537,  2538,  2540,  2541,  2543,
    2543,  2568,  2568,  2576,  2576,  2601,  2602,  2611,  2614,  2618,
    2619,  2621,  2629,  2633,  2638,  2641,  2650,  2661,  2661,  2677,
    2710,  2719,  2726,  2735,  2738,  2742,  2745,  2749,  2759,  2770,
    2773,  2777,  2780,  2784,  2787,  2791,  2794,  2798,  2799,  2816,
    2823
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
  "$@34", "assign3", "assign4", "funcl", "retcl", "retlist", "$@35",
  "retl1", "retl2", "$@36", "$@37", "alist", "intocl", "dstcl", "$@38",
  "dstcl1", "$@39", "dstcl2", "dstcl3", "sql2", "dml", "newstcl", "into",
  "$@40", "tmpcon", "usingres", "$@41", "usingagg", "$@42", "using",
  "$@43", "format", "ftype", "@44", "@45", "ftype1", "fspec", "headers",
  "pattern", "patcl", "pat1", "pdel", "pdel1", "pdel2", "delesc", "rdel",
  "reject", "reject1", "reject2", "t_aexp", "t_exp", "$@46", "$@47",
  "$@48", "$@49", "t_exp1", "t_exp2", "t_bexp", "$@50", "typecl", "ovarcl",
  "ovarcl1", "ivarcl", "dvarcl", "ivarcl1", "funcl1", "$@51", "$@52",
  "fncl1", "countcl", "flist", "rangecl", "qualcl", "castql", "unitcls",
  "unitcle", "fractcl", "unitcl", "casecl", "olcase", "obcase", "lcase",
  "$@53", "lelse", "$@54", "bcase", "$@55", "elsecl", "nullcl", "eqcl",
  "t_elstc", "t_elist", "t_elst1", "$@56", "t_elst2", "t_elst3", "incl",
  "inlist", "betweencl", "mrexcl", "lrexcl", "rrexcl", "escape", "_empty_",
  "draincl", YY_NULLPTR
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

#define YYPACT_NINF -558

#define yypact_value_is_default(Yystate) \
  (!!((Yystate) == (-558)))

#define YYTABLE_NINF -420

#define yytable_value_is_error(Yytable_value) \
  (!!((Yytable_value) == (-420)))

  /* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
     STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     219,  -558,   806,    27,    27,    38,   121,    88,  -558,   -35,
    -558,  -558,  -117,  -101,   -91,  -558,  -558,  -558,    88,  -558,
     -84,  -558,  -558,   -74,    88,  1044,  1044,    20,    88,   -55,
    1143,  -558,  -558,  -558,   -73,   -59,  -558,  -117,    -1,  -558,
       7,  -558,    -6,    60,  -558,  -558,  -558,  -558,  -558,  -558,
    -558,    25,    69,  -558,    42,   -35,  -101,    91,   806,   150,
       8,  -558,   806,  -558,  -558,  1044,   806,   448,    71,  1044,
     820,  1044,  -558,  1044,    80,    80,    60,  -558,  -558,    91,
    1068,    67,    88,    88,    88,  -558,  -558,   128,  1044,   -98,
    -558,  -558,  -558,  -558,  -558,  1044,  1044,  1044,  1044,  1044,
     206,  1044,  1044,  1044,  1044,  1044,  -558,  -558,  1044,  -558,
    1044,  1044,  1044,  1044,  1044,  -558,   -90,  -558,    48,   806,
      89,  -558,  -558,  -558,   289,   229,   229,   231,   239,   152,
     243,   152,  -558,   826,  -558,   -27,  -117,   130,   298,    10,
    -558,  -558,  -558,  -558,  -558,  -558,  -558,  -558,   199,  -558,
    -558,   262,   285,  -558,   723,    88,  1114,   297,    -4,  -558,
    1086,   939,  -558,  -558,    91,   162,  -558,  -558,  1238,  -558,
     189,  -558,  1315,  1315,  1315,  1315,  1315,  -558,   212,  -558,
    -558,  -558,   391,    61,    61,    -3,    -3,   499,   478,  1315,
     158,  1162,  1186,  1186,  1315,   504,  -558,  -558,    60,   159,
     175,   178,  -558,   806,    88,  -558,  -558,  -558,  -558,  -558,
    -558,  -558,   352,   205,   211,  -558,  -558,  -558,  -558,  -558,
    -558,  -558,  -558,  -558,  -558,  -558,   229,  -558,    52,  -558,
    -558,   464,  -558,   649,  1469,   323,  -558,   325,  -558,  -558,
    -558,  -558,  -558,   478,   254,   252,  -558,  1315,   192,  -558,
      91,  1044,   242,  -558,  -558,  1044,  -558,  -558,  -558,  -558,
    -558,  -558,  -558,  -558,  -558,  -558,   448,   448,  -558,  -558,
    -558,  -558,   203,  -558,  -558,    88,  1044,  1044,  -558,  -558,
    -558,  1044,  -558,   806,  -558,  -558,  -558,  -558,   213,     7,
      91,   499,  -558,  -558,    88,  -558,  -558,  -558,  -558,  -558,
    -558,  -558,  -558,  -558,  -558,  -558,  -558,  -558,  -558,    27,
     265,    88,  1044,   331,    88,  -558,  -558,   287,   288,  -558,
     806,   346,   351,    88,  -558,    27,   365,   209,   806,   286,
     290,   299,   187,   291,    45,   293,   300,   305,  -558,  -558,
      27,  1044,   308,   832,   307,  -558,   310,  -558,  -558,   314,
    -558,  -558,  -558,  -558,   314,   359,   333,  -558,  -558,  -558,
      88,  -558,   448,  -558,  1044,  -558,   294,  -558,  -558,   311,
     397,   370,  1315,  -558,  -558,   376,  1315,   499,  -558,   320,
    -558,  -558,   406,  -558,  -558,    91,    35,  1315,  1315,  1025,
     260,  -558,  -558,   282,  1044,    91,  -558,  -558,  -558,   333,
     333,  -558,  -558,  -558,   347,  -558,   314,   232,     5,   313,
    -558,     3,  -558,   417,  -558,  1044,   417,  -558,  -558,  -558,
     403,    91,  -558,  -558,  -558,   404,   269,  -117,   344,  -558,
     427,  1044,  1044,    29,  1044,  1044,   875,   202,  1044,  1044,
    1044,  1044,  1044,   341,  1205,   887,   368,   421,  1315,   832,
     417,   361,  -558,  -558,    58,  -558,   210,  -558,  -558,   887,
     431,  -558,   417,     3,  -558,  1315,  1044,  -558,  -558,  1044,
    -558,  -558,  -558,  1044,   419,  -558,   322,   478,   324,    88,
    -558,  -558,  -558,    88,  1315,  -558,   433,  -558,  -558,   378,
    -558,  1044,   417,   461,   394,   393,   413,  -558,   497,  -558,
     210,  -558,  -558,   229,  -558,  -558,   806,  -558,   229,  -558,
     417,  -558,   333,  -558,   417,  1315,   333,   344,  -558,   806,
    -558,  -558,  -558,  -558,  -558,  -558,  -558,  1229,  1229,  -558,
    -558,   479,  1315,  1251,  -558,   480,  1315,  -558,  -558,   481,
    1285,  1299,  1328,  1315,  1315,  -558,  -558,  -558,   368,  1315,
     503,  -558,  -558,  -558,   491,  -558,  1044,   141,  -558,  -558,
     172,   510,  -558,   458,  -558,  -558,  -558,  -558,   229,  1315,
    1315,  1315,  1044,  -558,  -558,  -558,    91,    91,  -558,   806,
     417,   360,   333,   510,   444,  -558,   417,   458,  -558,    27,
    -558,  -558,  -558,   806,  -558,   333,   417,  -558,  -558,   510,
    -558,    37,  -558,  1044,  -558,  -558,  -558,  -558,  -558,  -558,
    -558,  -558,  -558,  -558,   201,   451,  -558,  -558,  1342,    88,
      88,  -558,   372,  -558,    43,  -558,  -558,  -558,  -558,  -558,
     993,  -558,  -558,  -558,   160,   507,  -558,   437,  -558,   465,
    -558,  -558,  1315,   494,   333,  -558,  -558,   494,   506,   333,
    -558,  -558,   379,   539,  -558,  -558,  -558,   314,   524,    60,
     392,  -558,  -558,   396,   395,  1315,  -558,   473,  -558,  -558,
    -558,  -558,  1044,   486,  -558,  -558,   514,   401,    28,  -558,
    -558,  -558,  1315,   471,   417,   333,  -558,  -558,  -558,  -558,
    -558,  -558,  -558,  1044,  1044,  -558,  -558,  -558,   229,  -558,
     229,  -558,  -558,  -558,  -558,    27,  -558,  -558,  -558,     8,
      37,  -558,   -62,  -558,   333,   417,  1315,  1044,   531,  -558,
    -558,  -558,  -558,  1044,   545,  -558,  -558,  -558,  1044,  1044,
    1315,  1315,  -558,  -558,  -558,    27,   412,  -558,   499,  -558,
    -558,   314,  -558,   415,  -558,  -558,  -558,   538,   109,    15,
    1315,  -558,   254,  1315,  -558,   207,  -558,  -558,   229,    27,
    -558,   806,   461,  1044,   109,  -558,  -558,   449,  -558,  -558,
     284,  -558,  -558,  -558,  -558,  -558,  -558,   806,   484,  -558,
    -558,  -558,  -558,  -558,   229,   434,   510,  1315,  -558,  -558,
    -558,  -558,  -558,   806,  -558,  -558,  -558,   567,  -558,  -558,
    -558,  -558,  -558
};

  /* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
     Performed when YYTABLE does not specify something else to do.  Zero
     means the default is an error.  */
static const yytype_uint16 yydefact[] =
{
       7,     2,     0,     0,     0,     0,    17,     0,   302,   419,
     351,   350,   419,   402,     0,   346,   340,   339,     0,   352,
       0,   284,   279,     0,     0,     0,     0,     0,     0,   394,
     277,   278,   300,   276,   303,     0,   281,   419,     0,     4,
     391,   393,   419,   419,   334,     5,   332,     6,   182,     1,
      16,     0,     0,     8,    23,   419,     0,     3,     0,     0,
     335,   337,     0,   401,   353,     0,     0,   419,     0,     0,
       0,     0,   314,     0,   298,   299,   419,   304,   303,     0,
     277,   276,     0,     0,     0,   283,   405,     0,     0,     0,
     409,   411,   413,   389,   390,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   294,   292,     0,   306,
       0,     0,     0,     0,     0,   280,     0,   345,     0,     0,
       0,   395,   403,   333,     0,   419,   419,     0,     0,     0,
       0,     0,    18,    38,   335,     0,   419,     0,     0,     0,
     367,   368,   369,   370,   371,   372,   362,   347,     0,   361,
     357,     0,     0,   399,     0,     0,     0,     0,   419,   378,
       0,     0,   301,   322,   400,   312,   313,   415,   287,   387,
       0,   315,   317,   319,   318,   321,   320,   406,     0,   410,
     412,   414,   286,   289,   288,   290,   291,     0,     0,   316,
       0,     0,   419,   419,   311,     0,   396,   397,   419,     0,
       0,     0,   392,     0,     0,   196,   193,   192,   194,   195,
     191,   183,     0,     0,     0,    72,    12,    71,    14,    11,
       9,    26,    25,    20,    19,   420,   419,    46,   419,    48,
      40,     0,    24,     0,   419,     0,    30,     0,   338,   344,
     354,   282,   348,     0,   419,     0,   258,   260,     0,   305,
     383,     0,   381,   376,   285,     0,   377,   374,   386,   296,
     388,   416,   323,   324,   325,   326,   419,   419,   327,   330,
     331,   295,   419,   293,   363,     0,     0,     0,   309,   418,
     310,     0,   355,     0,   336,   343,   341,   342,     0,   211,
     184,     0,   185,   188,     0,   419,   419,   230,   230,    22,
      36,    47,    33,    41,    42,    43,    44,    45,    49,     0,
     230,     0,     0,     0,     0,    28,   227,   230,   230,   230,
       0,     0,     0,   419,   230,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   229,   228,
       0,     0,     0,     0,     0,   230,     0,    39,    89,   419,
     230,    94,    95,   135,   419,     0,   419,   230,   101,    29,
       0,    35,   419,   358,     0,   261,   419,   264,   266,   419,
       0,     0,   379,   375,   373,   419,   385,     0,   328,     0,
     359,   329,     0,   364,   365,   408,     0,   308,   417,     0,
       0,   404,   187,     0,     0,   190,    13,    73,    15,   419,
     419,   419,   419,    50,   230,   230,   419,   419,   419,     0,
      61,   419,   230,   419,   230,     0,   419,   179,    85,    84,
       0,   119,   118,    87,   177,     0,     0,   419,   419,   197,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   419,     0,   132,     0,
     419,     0,   152,    92,   214,   151,     0,   145,   100,     0,
       0,   234,   419,   419,   349,   265,     0,   263,   267,     0,
     262,   269,   259,     0,     0,   382,     0,     0,     0,     0,
     307,   356,   398,     0,   189,    10,     0,    37,    34,     0,
     230,     0,   419,   419,     0,     0,     0,    74,     0,    81,
       0,    83,    68,   419,    67,    57,     0,    70,   419,    69,
     419,   241,   419,   240,   419,   137,   419,   419,    99,     0,
      86,   198,   201,   178,   199,   201,   181,   419,   419,   114,
     115,     0,   110,     0,   106,     0,   107,   112,   113,     0,
       0,     0,     0,   109,   111,   230,   139,   129,   419,   130,
       0,   131,   133,   122,     0,   226,     0,     0,   232,   150,
       0,   419,   231,   419,   257,   235,   146,   224,   419,   268,
     270,   384,     0,   297,   360,   366,   407,   186,    21,     0,
     419,   419,   419,   419,   419,    82,   419,   419,    55,     0,
      62,    65,   225,     0,   147,   419,   419,   149,   180,   419,
     200,     0,   212,     0,    97,   117,    98,    96,   104,   102,
      90,    91,   103,   105,     0,   419,   134,   121,     0,     0,
       0,   153,   154,   157,   155,   164,   166,   160,   201,   219,
       0,   221,   238,   216,     0,     0,   243,     0,   108,   419,
     272,    31,   380,   419,   419,    77,    76,   419,     0,   419,
      79,   419,     0,     0,   419,   242,   148,   419,     0,   419,
     202,   204,   205,   332,     0,   116,   140,     0,   142,   144,
     236,   143,     0,   419,   123,    93,   276,   276,     0,   163,
     233,   220,   218,   419,   419,   419,   245,   251,   250,   248,
     244,   246,   213,     0,     0,   271,   274,   419,   419,    75,
     419,    80,    78,    56,    58,     0,    66,   138,    88,   333,
       0,   206,     0,   141,   419,   419,   124,     0,   420,   125,
     167,   158,   156,     0,     0,   222,   239,   217,   419,   419,
     273,   275,    32,    51,    53,     0,     0,   203,     0,   208,
     209,   419,   237,     0,   127,   120,   128,   419,   419,   419,
     223,   215,   419,   253,   252,   419,   419,   419,   419,     0,
     207,     0,   419,     0,   419,   165,   169,     0,   168,   172,
       0,   171,   175,   159,   162,   161,   249,     0,     0,   247,
     254,    52,    54,    59,   419,     0,   419,   126,   170,   176,
     174,   173,   255,     0,   419,    63,   210,     0,   256,    60,
     419,   136,    64
};

  /* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -558,  -558,  -558,  -558,  -558,  -558,  -558,  -558,  -558,  -558,
    -558,  -558,   463,  -558,  -558,  -558,  -558,  -558,  -558,  -558,
    -558,  -558,  -558,  -558,  -558,  -558,  -558,  -558,  -558,  -558,
    -558,  -558,  -558,  -558,  -558,  -525,   134,  -107,  -266,  -558,
    -558,  -558,    14,  -558,  -558,  -558,  -558,  -558,   194,  -558,
    -558,    75,  -558,  -558,  -558,  -558,  -558,   145,   156,    59,
    -558,  -558,  -558,  -558,  -558,  -342,  -392,  -558,  -558,  -558,
     -61,  -558,  -558,  -558,    -5,  -558,  -558,  -558,  -146,  -118,
    -558,  -224,  -558,     2,  -558,  -558,  -558,  -558,  -558,  -558,
    -558,   115,  -488,  -558,  -558,   -77,  -558,  -558,  -272,  -558,
    -558,  -558,  -558,  -558,  -558,  -558,  -558,    22,  -237,  -468,
    -558,  -379,  -558,  -558,  -558,  -558,  -399,  -558,  -557,  -558,
    -558,  -558,  -558,   -92,  -558,   139,   573,  -558,  -109,  -558,
    -194,  -558,  -558,    57,  -558,  -558,    47,   700,  -558,  -558,
    -558,  -558,   619,    19,   -20,  -558,  -203,    -2,     1,   620,
    -114,    -7,   332,  -558,  -558,  -558,  -558,   -24,   525,   303,
     405,    76,  -227,  -558,  -164,  -558,  -558,  -558,   408,  -558,
    -558,  -558,   512,  -558,   296,  -558,  -558,   -33,   -51,   543,
    -558,  -558,  -558,  -558,  -558,  -558,  -558,  -558,  -558,   475,
      -9,   -45
};

  /* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     5,     7,     6,    53,   297,   295,   296,    54,   132,
     298,   133,   223,   232,   233,   360,   697,   402,   401,   234,
     235,   236,   237,   315,   489,   756,   757,   651,   589,   735,
     794,   506,   653,   800,   654,   503,   508,   216,   396,   406,
     497,   498,   499,   347,   519,   348,   535,   349,   350,   539,
     531,   604,   420,   351,   673,   718,   745,   548,   447,   551,
     352,   596,   670,   353,   354,   453,   454,   557,   621,   622,
     623,   749,   773,   624,   625,   747,   748,   765,   768,   769,
     770,   626,   517,   627,   124,   211,   393,   394,   212,   213,
     428,   523,   600,   601,   660,   661,   738,   761,   288,   526,
     559,   560,   632,   685,   633,   724,   356,   357,   399,   561,
     628,   460,   714,   715,   683,   684,   512,   593,   635,   690,
     729,   728,   691,   752,   779,   563,   564,   246,   365,   366,
     367,   467,   470,   638,   639,   695,    29,    30,    70,   188,
     187,   377,    31,    32,    33,   190,   271,   662,    46,    34,
      35,   134,    36,    67,   362,    37,    38,    63,   115,   147,
     378,   148,   273,   383,   149,   157,   252,   158,   253,   474,
     374,   375,   159,   371,   257,   171,   108,    39,    40,    41,
     283,    42,   121,   109,   386,   110,   111,   112,   113,   278,
     513,   299
};

  /* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
     positive, shift that token.  If negative, reduce the rule whose
     number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      61,    45,    60,    64,   201,    48,    47,   135,    81,   292,
     355,   390,   457,   117,   493,   139,   363,   516,   169,   218,
     485,   486,    44,    44,   274,   583,   647,    43,    64,   137,
     398,     8,    76,   122,    61,   255,   123,   602,    49,    43,
      43,    82,   658,    62,   507,   129,    61,   502,   417,   659,
     170,   555,   125,   126,    57,   437,   430,   320,   150,    65,
     198,   400,   196,   567,   199,    68,   558,    61,  -419,    66,
     197,    72,   130,   407,   529,    79,    69,   215,   767,   274,
     413,   415,   416,  -419,    83,    84,    71,   423,   392,   301,
     739,   114,   325,   582,   327,   328,   127,   128,   740,     8,
      55,    10,    11,   116,    56,    14,    15,   438,   450,   131,
     155,   592,   239,   456,   530,   595,   217,   217,   698,   300,
     462,   302,   700,   320,    16,    58,    20,    64,    59,   164,
     165,   166,   119,   594,   238,   487,   488,   597,    20,    20,
     680,   439,    83,    84,    83,    84,    50,    51,    20,   258,
      52,   106,   289,    43,   107,   320,   120,   619,   325,   118,
     327,   328,   136,    17,   151,   152,   119,   491,   492,   119,
    -336,   242,   767,    27,   476,   510,   629,   514,   630,   631,
      73,   644,   645,   279,   279,    27,    27,   649,   620,    61,
     325,   284,   327,   328,   479,    27,   480,   657,    19,    20,
     200,    21,   250,   646,    22,   316,   666,   667,   668,    23,
      83,    84,   425,   104,   105,   106,   656,   217,   107,   217,
      58,   426,    10,    11,   427,   358,    14,    15,   163,   797,
      83,    84,   289,   221,   222,   368,    24,   107,    25,    26,
       1,     2,     3,     4,   494,    16,    27,   167,    28,   203,
     574,   290,    20,   580,   215,   619,   219,   380,   380,   686,
     687,   688,   689,   384,   220,   699,   338,   339,   224,   289,
     702,   404,   405,     8,    55,    10,    11,   289,    56,    14,
      15,   669,   434,   435,    17,   726,   397,   397,   495,   537,
     538,   240,   336,   337,   786,   243,   177,   248,    16,    27,
     254,   620,    84,   151,   152,   260,   727,   403,   614,   178,
     496,   777,   778,   274,   422,   707,   742,    85,   275,    19,
     285,   505,   385,   179,   180,   181,    48,   424,    44,   790,
     791,   261,    85,   605,   605,   741,   286,    17,   443,   287,
     455,   395,   379,   379,    44,   455,   293,   461,   359,   762,
     361,   364,   294,   150,   369,   370,   251,   468,   408,    44,
     471,   411,   410,   382,   244,   245,   258,   412,   414,   511,
     421,   418,    19,    20,   391,    21,   419,   198,    22,    85,
     449,   431,   433,    23,   458,   703,   432,   436,   706,   440,
     461,   461,   397,   397,   451,   441,   588,   455,   501,   504,
     442,   591,   509,   521,   445,   452,   459,   463,   469,   472,
      88,   473,    25,    26,   466,   255,   477,   478,    64,   524,
      27,   482,    73,   483,   763,    88,   511,   490,   518,   520,
     204,   732,    59,   522,    85,   525,   545,   552,   205,   206,
     207,   208,   209,   210,   550,   562,   553,   101,   102,   103,
     104,   105,   106,   114,   509,   107,   566,   556,   578,   241,
     572,   641,   101,   102,   103,   104,   105,   106,   579,   558,
     107,   584,    88,   590,   262,   263,   264,   265,   266,   267,
     268,   269,   270,   573,   562,   575,   599,   664,   434,   785,
     781,   782,   585,   291,   217,   303,   304,   305,   306,   217,
     307,   308,   586,   461,   607,   609,   610,   461,   524,   101,
     102,   103,   104,   105,   106,   616,   617,   107,   368,   368,
     634,   637,   496,    85,   771,   672,   576,    88,   799,   694,
     577,   678,   692,   693,   802,   760,   502,   701,   704,   552,
     771,   102,   103,   104,   105,   106,   643,   705,   107,   708,
     711,   710,   636,   713,   640,   720,   744,   712,    48,   217,
     655,   717,   721,   723,   101,   102,   103,   104,   105,   106,
     751,   759,   107,   461,   636,   501,    44,   764,   640,   140,
     141,   142,   143,   144,   145,   146,   461,   652,   793,   789,
     636,   733,   801,   734,   225,   796,   664,   568,   648,   676,
     677,   500,   663,   606,   565,   554,   674,   615,    44,   140,
     141,   142,   143,   144,   145,   272,    88,   722,   788,   679,
      44,   262,   263,   264,   265,   266,   267,   268,   269,   270,
     696,   774,   598,   737,   504,   461,   671,   755,   504,   587,
     461,   153,   397,   776,   650,   397,    77,    78,   455,   214,
      61,   783,   709,   101,   102,   103,   104,   105,   106,   429,
     373,   107,   202,   281,   719,   464,    79,    79,   280,   282,
     256,   475,   381,   746,   725,     0,   461,   795,     0,    48,
     309,   310,   311,   312,     0,   313,   314,     0,   397,   217,
       0,   217,     0,     0,     0,     0,     0,    44,     0,     0,
       0,     0,     0,   736,     0,   461,     0,     0,     0,     0,
     289,   663,     0,     0,     0,     0,     0,     0,     0,   754,
     754,     0,     0,     0,    44,    74,    75,     0,    80,    44,
       0,     0,   455,   758,     0,     0,     0,     0,   766,   772,
     772,     0,    85,   368,   792,     0,   780,   397,   397,   217,
      48,   775,     0,   562,    44,   772,     0,   784,     0,     0,
     798,     0,     0,     0,     0,   138,     0,     0,    44,   154,
     156,   160,     0,   161,     0,   217,     0,   636,    44,     0,
       0,     0,     0,     0,     0,   397,     0,     0,   168,     0,
       0,   397,     0,     0,     0,   172,   173,   174,   175,   176,
       0,   182,   183,   184,   185,   186,     0,     0,   189,     0,
     191,   192,   193,   194,   195,     0,     0,     8,     9,    10,
      11,    12,    13,    14,    15,     0,     0,     0,     0,     0,
       0,     8,    55,    10,    11,    88,    56,    14,    15,     0,
       0,     0,    16,     8,    55,    10,    11,     0,    56,    14,
      15,   247,     0,     0,     0,     0,    16,   -27,   -27,   -27,
     -27,   226,   -27,   -27,   227,   228,   229,     0,    16,   230,
     231,     0,   101,   102,   103,   104,   105,   106,     0,     0,
     107,    17,     0,     0,   249,     0,     8,    55,    10,    11,
       0,    56,    14,    15,     0,    17,     0,     0,     8,    55,
      10,    11,     0,    56,    14,    15,     0,    17,     0,     0,
       0,    16,     0,     0,     0,    18,    19,    20,   446,    21,
       0,     0,    22,    16,     0,     0,     0,    23,     0,     0,
      19,    20,     0,    21,   155,     0,    22,     0,     0,     0,
       0,    23,    19,    20,     0,    21,     0,     0,    22,     0,
      17,   372,     0,    23,    24,   376,    25,    26,    85,     0,
       0,   534,    17,     0,    27,     0,    28,     0,     0,     0,
      25,    26,     0,   547,     0,     0,   387,   388,    27,     0,
      73,   389,    25,    26,     0,    19,    20,     0,    21,     0,
      27,    22,    73,     0,     0,     0,    23,    19,    20,     0,
      21,     0,     0,    22,     8,    55,    10,    11,    23,    56,
      14,    15,   409,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    25,    26,     0,     0,    16,
       0,     0,     0,    27,     0,    73,     0,    25,    26,     0,
       0,   444,     0,   448,    85,    27,     0,    73,     0,     0,
       0,    88,     0,     0,     0,     8,    55,    10,    11,     0,
      56,    14,    15,     0,   465,     0,     0,     0,    17,     0,
       0,     0,     0,   681,     0,     0,     0,     0,     0,     0,
      16,     0,     0,     0,     0,     0,     0,    85,   101,   102,
     103,   104,   105,   106,   484,     0,   107,     0,     0,     0,
     162,     0,     0,    19,    20,    85,    21,     0,     0,    22,
       0,     0,     0,     0,    23,   515,     0,     0,     0,    17,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   527,   528,    85,   532,   533,   536,    88,   540,   541,
     542,   543,   544,    25,    26,   549,     0,     0,     0,   448,
       0,    27,     0,    73,    19,    20,     0,    21,    86,   549,
      22,     0,    85,     0,     0,    23,   569,     0,     0,   570,
       0,    87,     0,   571,   101,   102,   103,   104,   105,   106,
      88,    85,   107,    89,     0,    90,    91,    92,     0,     0,
     481,   581,     0,     0,    25,    26,     0,     0,    88,     0,
       0,     0,    27,     0,    73,    85,     0,     0,     0,    93,
      94,    95,    96,    97,    98,    99,   100,   101,   102,   103,
     104,   105,   106,     0,    85,   107,    88,     0,   251,   162,
     546,     0,     0,    86,     0,   101,   102,   103,   104,   105,
     106,     0,     0,   107,     0,   259,    87,     0,    85,     0,
       0,     0,     0,     0,     0,    88,   618,    85,    89,     0,
      90,    91,    92,   101,   102,   103,   104,   105,   106,     0,
      85,   107,   642,     0,    88,     0,   608,     0,     0,     0,
       0,     0,     0,     0,    93,    94,    95,    96,    97,    98,
      99,   100,   101,   102,   103,   104,   105,   106,    88,     0,
     107,     0,   276,   665,    85,     0,   277,     0,     0,     0,
     611,   101,   102,   103,   104,   105,   106,    88,    85,   107,
       0,     0,     0,     0,   612,     0,     0,   603,     0,     0,
     682,     0,     0,     0,    85,   101,   102,   103,   104,   105,
     106,    88,     0,   107,     0,     0,     0,    85,     0,     0,
    -420,     0,     0,   613,   101,   102,   103,   104,   105,   106,
       0,    85,   107,    88,     0,     0,     0,   675,     0,     0,
       0,     0,   716,     0,     0,     0,     0,     0,   101,   102,
     103,   104,   105,   106,     0,     0,   107,   101,   102,   103,
     104,   105,   106,   730,   731,   107,     0,    88,     0,     0,
     101,   102,   103,   104,   105,   106,     0,     0,   107,     0,
       0,    88,     0,     0,     0,     0,     0,   743,     0,     0,
       0,     0,     0,   750,     0,     0,     0,    88,   753,   753,
       0,     0,     0,     0,   101,   102,   103,   104,   105,   106,
      88,     0,   107,     0,     0,     0,     0,     0,   101,   102,
     103,   104,   105,   106,    88,     0,   107,     0,     0,     0,
       0,     0,     0,   787,   101,   102,   103,   104,   105,   106,
       0,     0,   107,   316,   317,   318,   319,   101,   102,   103,
     104,   105,   106,   320,     0,   107,     0,     0,     0,     0,
       0,   101,   102,   103,   104,   105,   106,     0,     0,   107,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   321,   322,   323,   324,   325,   326,
     327,   328,   329,   330,   331,   332,   333,   334,   335,   336,
     337,     0,     0,     0,   338,   339,     0,   340,   341,   342,
     343,   344,     0,     0,     0,     0,     0,     0,     0,   345,
       0,     0,   346
};

static const yytype_int16 yycheck[] =
{
       9,     3,     9,    12,   118,     4,     4,    58,    28,   212,
     234,   283,   354,    37,   406,    66,   243,   416,   116,   126,
     399,   400,     3,     4,   188,   493,   583,    12,    37,    62,
     296,    11,    12,    42,    43,    39,    43,   525,     0,    12,
      12,    96,   599,   160,    41,     3,    55,    42,   320,    12,
     148,   450,    27,    28,     7,    10,   328,    14,    67,   160,
      12,   298,   152,   462,    16,    18,     8,    76,    10,   160,
     160,    24,    30,   310,    45,    28,   160,    25,    63,   243,
     317,   318,   319,    25,   139,   140,   160,   324,   291,    37,
     152,   164,    49,   492,    51,    52,    27,    28,   160,    11,
      12,    13,    14,   162,    16,    17,    18,    62,   345,    67,
     114,   510,   136,   350,    85,   514,   125,   126,   643,   226,
     357,   228,   647,    14,    36,   160,   111,   136,   163,    82,
      83,    84,   159,   512,   161,   401,   402,   516,   111,   111,
     628,    96,   139,   140,   139,   140,    25,    26,   111,   158,
      29,   154,   203,    12,   157,    14,   162,   114,    49,   160,
      51,    52,    12,    75,    93,    94,   159,   404,   405,   159,
     162,   161,    63,   158,   377,   412,     4,   414,     6,     7,
     160,   580,   581,   192,   193,   158,   158,   586,   160,   198,
      49,   198,    51,    52,   159,   158,   161,   596,   110,   111,
     152,   113,   155,   582,   116,     4,     5,     6,     7,   121,
     139,   140,   326,   152,   153,   154,   595,   226,   157,   228,
     160,    12,    13,    14,    15,   234,    17,    18,   161,   786,
     139,   140,   283,    81,    82,   244,   148,   157,   150,   151,
      21,    22,    23,    24,    12,    36,   158,   119,   160,   160,
     477,   204,   111,   490,    25,   114,    25,   266,   267,    99,
     100,   101,   102,   272,    25,   644,    65,    66,    25,   320,
     649,     6,     7,    11,    12,    13,    14,   328,    16,    17,
      18,    80,    95,    96,    75,   684,   295,   296,    56,    87,
      88,   161,    60,    61,   762,    96,    90,    12,    36,   158,
       3,   160,   140,    93,    94,   116,   685,   309,   545,   103,
      78,   104,   105,   477,   323,   657,   715,    19,   160,   110,
     161,     8,   275,   117,   118,   119,   325,   325,   309,    45,
      46,   119,    19,   527,   528,   714,   161,    75,   340,   161,
     349,   294,   266,   267,   325,   354,   141,   356,    25,   741,
      25,    97,   141,   362,   102,   163,   114,   366,   311,   340,
     369,   314,    31,   160,   102,   103,   375,    80,    80,     9,
     323,    25,   110,   111,   161,   113,    25,    12,   116,    19,
      73,    95,    83,   121,    25,   651,    96,    96,   654,    96,
     399,   400,   401,   402,    84,    95,   503,   406,   407,   408,
      95,   508,   411,   427,    96,    91,    73,   360,    97,    12,
     112,    41,   150,   151,   120,    39,    96,    11,   427,   428,
     158,   161,   160,   141,     9,   112,     9,    80,    25,    25,
     141,   697,   163,    89,    19,     8,    95,   446,   149,   150,
     151,   152,   153,   154,    76,   454,    25,   149,   150,   151,
     152,   153,   154,   164,   463,   157,    25,    96,    25,   161,
      41,   568,   149,   150,   151,   152,   153,   154,    90,     8,
     157,    77,   112,   506,   122,   123,   124,   125,   126,   127,
     128,   129,   130,   161,   493,   161,   519,   601,    95,   761,
     756,   757,    79,   141,   503,    31,    32,    33,    34,   508,
      36,    37,     5,   512,    25,    25,    25,   516,   517,   149,
     150,   151,   152,   153,   154,    12,    25,   157,   527,   528,
      10,    63,    78,    19,   748,    74,   479,   112,   794,    64,
     483,   159,    25,    96,   800,   738,    42,    31,   159,   548,
     764,   150,   151,   152,   153,   154,   579,     8,   157,    25,
     154,   159,   561,    80,   563,    41,    25,   162,   557,   568,
     593,    75,   161,    92,   149,   150,   151,   152,   153,   154,
      25,   159,   157,   582,   583,   584,   557,    39,   587,   131,
     132,   133,   134,   135,   136,   137,   595,   589,   104,   140,
     599,   698,    25,   700,   131,   161,   710,   463,   584,   619,
     620,   407,   601,   528,   459,   449,   615,   548,   589,   131,
     132,   133,   134,   135,   136,   137,   112,   678,   764,   624,
     601,   122,   123,   124,   125,   126,   127,   128,   129,   130,
     639,   749,   517,   710,   643,   644,   614,   729,   647,   500,
     649,    68,   651,   752,   587,   654,    27,    27,   657,   124,
     659,   758,   659,   149,   150,   151,   152,   153,   154,   327,
     252,   157,   119,   159,   673,   362,   619,   620,   193,   165,
     158,   375,   267,   718,   683,    -1,   685,   784,    -1,   678,
      31,    32,    33,    34,    -1,    36,    37,    -1,   697,   698,
      -1,   700,    -1,    -1,    -1,    -1,    -1,   678,    -1,    -1,
      -1,    -1,    -1,   705,    -1,   714,    -1,    -1,    -1,    -1,
     761,   710,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   728,
     729,    -1,    -1,    -1,   705,    25,    26,    -1,    28,   710,
      -1,    -1,   741,   735,    -1,    -1,    -1,    -1,   747,   748,
     749,    -1,    19,   752,   777,    -1,   755,   756,   757,   758,
     749,   749,    -1,   762,   735,   764,    -1,   759,    -1,    -1,
     793,    -1,    -1,    -1,    -1,    65,    -1,    -1,   749,    69,
      70,    71,    -1,    73,    -1,   784,    -1,   786,   759,    -1,
      -1,    -1,    -1,    -1,    -1,   794,    -1,    -1,    88,    -1,
      -1,   800,    -1,    -1,    -1,    95,    96,    97,    98,    99,
      -1,   101,   102,   103,   104,   105,    -1,    -1,   108,    -1,
     110,   111,   112,   113,   114,    -1,    -1,    11,    12,    13,
      14,    15,    16,    17,    18,    -1,    -1,    -1,    -1,    -1,
      -1,    11,    12,    13,    14,   112,    16,    17,    18,    -1,
      -1,    -1,    36,    11,    12,    13,    14,    -1,    16,    17,
      18,   151,    -1,    -1,    -1,    -1,    36,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    -1,    36,    43,
      44,    -1,   149,   150,   151,   152,   153,   154,    -1,    -1,
     157,    75,    -1,    -1,   161,    -1,    11,    12,    13,    14,
      -1,    16,    17,    18,    -1,    75,    -1,    -1,    11,    12,
      13,    14,    -1,    16,    17,    18,    -1,    75,    -1,    -1,
      -1,    36,    -1,    -1,    -1,   109,   110,   111,    86,   113,
      -1,    -1,   116,    36,    -1,    -1,    -1,   121,    -1,    -1,
     110,   111,    -1,   113,   114,    -1,   116,    -1,    -1,    -1,
      -1,   121,   110,   111,    -1,   113,    -1,    -1,   116,    -1,
      75,   251,    -1,   121,   148,   255,   150,   151,    19,    -1,
      -1,    86,    75,    -1,   158,    -1,   160,    -1,    -1,    -1,
     150,   151,    -1,    86,    -1,    -1,   276,   277,   158,    -1,
     160,   281,   150,   151,    -1,   110,   111,    -1,   113,    -1,
     158,   116,   160,    -1,    -1,    -1,   121,   110,   111,    -1,
     113,    -1,    -1,   116,    11,    12,    13,    14,   121,    16,
      17,    18,   312,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   150,   151,    -1,    -1,    36,
      -1,    -1,    -1,   158,    -1,   160,    -1,   150,   151,    -1,
      -1,   341,    -1,   343,    19,   158,    -1,   160,    -1,    -1,
      -1,   112,    -1,    -1,    -1,    11,    12,    13,    14,    -1,
      16,    17,    18,    -1,   364,    -1,    -1,    -1,    75,    -1,
      -1,    -1,    -1,    80,    -1,    -1,    -1,    -1,    -1,    -1,
      36,    -1,    -1,    -1,    -1,    -1,    -1,    19,   149,   150,
     151,   152,   153,   154,   394,    -1,   157,    -1,    -1,    -1,
     161,    -1,    -1,   110,   111,    19,   113,    -1,    -1,   116,
      -1,    -1,    -1,    -1,   121,   415,    -1,    -1,    -1,    75,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   431,   432,    19,   434,   435,   436,   112,   438,   439,
     440,   441,   442,   150,   151,   445,    -1,    -1,    -1,   449,
      -1,   158,    -1,   160,   110,   111,    -1,   113,    90,   459,
     116,    -1,    19,    -1,    -1,   121,   466,    -1,    -1,   469,
      -1,   103,    -1,   473,   149,   150,   151,   152,   153,   154,
     112,    19,   157,   115,    -1,   117,   118,   119,    -1,    -1,
     165,   491,    -1,    -1,   150,   151,    -1,    -1,   112,    -1,
      -1,    -1,   158,    -1,   160,    19,    -1,    -1,    -1,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,    -1,    19,   157,   112,    -1,   114,   161,
      25,    -1,    -1,    90,    -1,   149,   150,   151,   152,   153,
     154,    -1,    -1,   157,    -1,   159,   103,    -1,    19,    -1,
      -1,    -1,    -1,    -1,    -1,   112,   556,    19,   115,    -1,
     117,   118,   119,   149,   150,   151,   152,   153,   154,    -1,
      19,   157,   572,    -1,   112,    -1,    25,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   141,   142,   143,   144,   145,   146,
     147,   148,   149,   150,   151,   152,   153,   154,   112,    -1,
     157,    -1,   140,   603,    19,    -1,   120,    -1,    -1,    -1,
      25,   149,   150,   151,   152,   153,   154,   112,    19,   157,
      -1,    -1,    -1,    -1,    25,    -1,    -1,    98,    -1,    -1,
     630,    -1,    -1,    -1,    19,   149,   150,   151,   152,   153,
     154,   112,    -1,   157,    -1,    -1,    -1,    19,    -1,    -1,
     112,    -1,    -1,    25,   149,   150,   151,   152,   153,   154,
      -1,    19,   157,   112,    -1,    -1,    -1,    25,    -1,    -1,
      -1,    -1,   672,    -1,    -1,    -1,    -1,    -1,   149,   150,
     151,   152,   153,   154,    -1,    -1,   157,   149,   150,   151,
     152,   153,   154,   693,   694,   157,    -1,   112,    -1,    -1,
     149,   150,   151,   152,   153,   154,    -1,    -1,   157,    -1,
      -1,   112,    -1,    -1,    -1,    -1,    -1,   717,    -1,    -1,
      -1,    -1,    -1,   723,    -1,    -1,    -1,   112,   728,   729,
      -1,    -1,    -1,    -1,   149,   150,   151,   152,   153,   154,
     112,    -1,   157,    -1,    -1,    -1,    -1,    -1,   149,   150,
     151,   152,   153,   154,   112,    -1,   157,    -1,    -1,    -1,
      -1,    -1,    -1,   763,   149,   150,   151,   152,   153,   154,
      -1,    -1,   157,     4,     5,     6,     7,   149,   150,   151,
     152,   153,   154,    14,    -1,   157,    -1,    -1,    -1,    -1,
      -1,   149,   150,   151,   152,   153,   154,    -1,    -1,   157,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    45,    46,    47,    48,    49,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    -1,    -1,    -1,    65,    66,    -1,    68,    69,    70,
      71,    72,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    80,
      -1,    -1,    83
};

  /* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
     symbol of state STATE-NUM.  */
static const yytype_uint16 yystos[] =
{
       0,    21,    22,    23,    24,   167,   169,   168,    11,    12,
      13,    14,    15,    16,    17,    18,    36,    75,   109,   110,
     111,   113,   116,   121,   148,   150,   151,   158,   160,   302,
     303,   308,   309,   310,   315,   316,   318,   321,   322,   343,
     344,   345,   347,    12,   309,   313,   314,   249,   314,     0,
      25,    26,    29,   170,   174,    12,    16,   302,   160,   163,
     317,   356,   160,   323,   356,   160,   160,   319,   302,   160,
     304,   160,   302,   160,   303,   303,    12,   308,   315,   302,
     303,   310,    96,   139,   140,    19,    90,   103,   112,   115,
     117,   118,   119,   141,   142,   143,   144,   145,   146,   147,
     148,   149,   150,   151,   152,   153,   154,   157,   342,   349,
     351,   352,   353,   354,   164,   324,   162,   323,   160,   159,
     162,   348,   356,   317,   250,    27,    28,    27,    28,     3,
      30,    67,   175,   177,   317,   344,    12,   343,   303,   344,
     131,   132,   133,   134,   135,   136,   137,   325,   327,   330,
     356,    93,    94,   292,   303,   114,   303,   331,   333,   338,
     303,   303,   161,   161,   302,   302,   302,   119,   303,   116,
     148,   341,   303,   303,   303,   303,   303,    90,   103,   117,
     118,   119,   303,   303,   303,   303,   303,   306,   305,   303,
     311,   303,   303,   303,   303,   303,   152,   160,    12,    16,
     152,   316,   345,   160,   141,   149,   150,   151,   152,   153,
     154,   251,   254,   255,   324,    25,   203,   356,   203,    25,
      25,    81,    82,   178,    25,   178,    35,    38,    39,    40,
      43,    44,   179,   180,   185,   186,   187,   188,   161,   323,
     161,   161,   161,    96,   102,   103,   293,   303,    12,   161,
     302,   114,   332,   334,     3,    39,   338,   340,   356,   159,
     116,   119,   122,   123,   124,   125,   126,   127,   128,   129,
     130,   312,   137,   328,   330,   160,   140,   120,   355,   356,
     355,   159,   165,   346,   317,   161,   161,   161,   264,   344,
     302,   141,   312,   141,   141,   172,   173,   171,   176,   357,
     203,    37,   203,    31,    32,    33,    34,    36,    37,    31,
      32,    33,    34,    36,    37,   189,     4,     5,     6,     7,
      14,    45,    46,    47,    48,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    59,    60,    61,    65,    66,
      68,    69,    70,    71,    72,    80,    83,   209,   211,   213,
     214,   219,   226,   229,   230,   247,   272,   273,   356,    25,
     181,    25,   320,   328,    97,   294,   295,   296,   356,   102,
     163,   339,   303,   334,   336,   337,   303,   307,   326,   327,
     356,   326,   160,   329,   356,   302,   350,   303,   303,   303,
     264,   161,   312,   252,   253,   302,   204,   356,   204,   274,
     274,   184,   183,   313,     6,     7,   205,   274,   302,   303,
      31,   302,    80,   274,    80,   274,   274,   264,    25,    25,
     218,   302,   356,   274,   249,   316,    12,    15,   256,   318,
     264,    95,    96,    83,    95,    96,    96,    10,    62,    96,
      96,    95,    95,   313,   303,    96,    86,   224,   303,    73,
     274,    84,    91,   231,   232,   356,   274,   231,    25,    73,
     277,   356,   274,   302,   325,   303,   120,   297,   356,    97,
     298,   356,    12,    41,   335,   340,   312,    96,    11,   159,
     161,   165,   161,   141,   303,   277,   277,   204,   204,   190,
      80,   274,   274,   232,    12,    56,    78,   206,   207,   208,
     214,   356,    42,   201,   356,     8,   197,    41,   202,   356,
     274,     9,   282,   356,   274,   303,   282,   248,    25,   210,
      25,   323,    89,   257,   356,     8,   265,   303,   303,    45,
      85,   216,   303,   303,    86,   212,   303,    87,    88,   215,
     303,   303,   303,   303,   303,    95,    25,    86,   223,   303,
      76,   225,   356,    25,   224,   282,    96,   233,     8,   266,
     267,   275,   356,   291,   292,   223,    25,   282,   202,   303,
     303,   303,    41,   161,   328,   161,   302,   302,    25,    90,
     274,   303,   282,   275,    77,    79,     5,   291,   203,   194,
     343,   203,   282,   283,   277,   282,   227,   277,   257,   343,
     258,   259,   258,    98,   217,   296,   217,    25,    25,    25,
      25,    25,    25,    25,   274,   225,    12,    25,   303,   114,
     160,   234,   235,   236,   239,   240,   247,   249,   276,     4,
       6,     7,   268,   270,    10,   284,   356,    63,   299,   300,
     356,   203,   303,   343,   282,   282,   277,   284,   208,   282,
     299,   193,   313,   198,   200,   343,   277,   282,   284,    12,
     260,   261,   313,   314,   316,   303,     5,     6,     7,    80,
     228,   273,    74,   220,   356,    25,   310,   310,   159,   240,
     258,    80,   303,   280,   281,   269,    99,   100,   101,   102,
     285,   288,    25,    96,    64,   301,   356,   182,   201,   277,
     201,    31,   277,   204,   159,     8,   204,   231,    25,   317,
     159,   154,   162,    80,   278,   279,   303,    75,   221,   356,
      41,   161,   236,    92,   271,   356,   282,   277,   287,   286,
     303,   303,   204,   203,   203,   195,   313,   261,   262,   152,
     160,   277,   282,   303,    25,   222,   357,   241,   242,   237,
     303,    25,   289,   303,   356,   289,   191,   192,   313,   159,
     312,   263,   232,     9,    39,   243,   356,    63,   244,   245,
     246,   247,   356,   238,   245,   249,   294,   104,   105,   290,
     356,   204,   204,   203,   313,   264,   275,   303,   244,   140,
      45,    46,   343,   104,   196,   203,   161,   284,   343,   204,
     199,    25,   204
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
     251,   254,   255,   255,   255,   255,   255,   256,   256,   257,
     257,   259,   258,   260,   260,   261,   262,   261,   261,   263,
     261,   264,   265,   266,   267,   266,   269,   268,   268,   270,
     270,   270,   271,   271,   272,   272,   272,   273,   273,   273,
     274,   275,   276,   275,   277,   277,   279,   278,   281,   280,
     282,   283,   282,   284,   284,   285,   286,   285,   287,   285,
     288,   288,   289,   289,   290,   290,   290,   291,   292,   292,
     293,   293,   293,   294,   295,   295,   296,   297,   297,   298,
     298,   299,   300,   300,   301,   301,   302,   302,   303,   303,
     303,   303,   303,   303,   304,   303,   303,   303,   303,   303,
     303,   303,   305,   303,   306,   303,   307,   303,   303,   303,
     303,   308,   308,   308,   309,   309,   311,   310,   310,   310,
     310,   310,   310,   310,   310,   310,   310,   310,   310,   310,
     310,   310,   310,   312,   312,   312,   312,   312,   312,   312,
     312,   312,   313,   314,   314,   315,   316,   317,   317,   318,
     318,   318,   318,   318,   318,   318,   319,   318,   320,   318,
     321,   321,   322,   323,   323,   324,   324,   325,   325,   326,
     326,   327,   327,   328,   328,   329,   329,   330,   330,   330,
     330,   330,   330,   331,   331,   332,   332,   333,   333,   335,
     334,   337,   336,   339,   338,   340,   340,   341,   341,   342,
     342,   343,   344,   344,   345,   345,   345,   346,   345,   345,
     345,   347,   347,   348,   348,   349,   349,   350,   350,   351,
     351,   352,   352,   353,   353,   354,   354,   355,   355,   356,
     357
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
       3,     1,     1,     1,     1,     1,     1,     1,     2,     1,
       2,     0,     2,     3,     1,     1,     0,     4,     3,     0,
       6,     1,     2,     3,     0,     5,     0,     3,     2,     1,
       2,     1,     1,     2,     3,     4,     3,     1,     1,     1,
       0,     1,     0,     3,     1,     2,     0,     2,     0,     2,
       1,     0,     3,     1,     2,     1,     0,     4,     0,     4,
       1,     1,     1,     1,     1,     2,     3,     1,     2,     4,
       1,     2,     3,     2,     1,     2,     1,     1,     2,     1,
       2,     2,     1,     3,     1,     2,     1,     1,     1,     1,
       2,     1,     4,     2,     0,     4,     3,     3,     3,     3,
       3,     3,     0,     4,     0,     4,     0,     7,     2,     2,
       1,     3,     1,     1,     2,     4,     0,     6,     5,     4,
       4,     3,     3,     3,     2,     3,     3,     3,     3,     3,
       3,     3,     3,     1,     1,     1,     1,     1,     2,     2,
       1,     1,     1,     2,     1,     2,     2,     1,     3,     1,
       1,     4,     4,     4,     4,     2,     0,     3,     0,     6,
       1,     1,     1,     1,     3,     3,     5,     1,     3,     1,
       3,     1,     1,     1,     2,     1,     3,     1,     1,     1,
       1,     1,     1,     3,     2,     2,     1,     2,     1,     0,
       5,     0,     2,     0,     5,     2,     1,     1,     2,     1,
       1,     1,     3,     1,     1,     2,     3,     0,     6,     3,
       3,     2,     1,     1,     4,     1,     2,     3,     1,     1,
       2,     1,     2,     1,     2,     2,     3,     2,     1,     0,
       0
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
#line 291 "csqpy.y" /* yacc.c:1646  */
    { pstate->runneroptions|=RT_CANRUNSLEEP; }
#line 2346 "csqpy.c" /* yacc.c:1646  */
    break;

  case 3:
#line 291 "csqpy.y" /* yacc.c:1646  */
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
#line 2363 "csqpy.c" /* yacc.c:1646  */
    break;

  case 4:
#line 303 "csqpy.y" /* yacc.c:1646  */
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
#line 2380 "csqpy.c" /* yacc.c:1646  */
    break;

  case 5:
#line 315 "csqpy.y" /* yacc.c:1646  */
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
#line 2397 "csqpy.c" /* yacc.c:1646  */
    break;

  case 6:
#line 327 "csqpy.y" /* yacc.c:1646  */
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
#line 2414 "csqpy.c" /* yacc.c:1646  */
    break;

  case 7:
#line 339 "csqpy.y" /* yacc.c:1646  */
    {
		pstate->runneroptions|=(RT_CANRUNSLEEP|RT_CANSYSTEM);
	  }
#line 2422 "csqpy.c" /* yacc.c:1646  */
    break;

  case 9:
#line 348 "csqpy.y" /* yacc.c:1646  */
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
#line 2440 "csqpy.c" /* yacc.c:1646  */
    break;

  case 10:
#line 360 "csqpy.y" /* yacc.c:1646  */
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
#line 2458 "csqpy.c" /* yacc.c:1646  */
    break;

  case 11:
#line 373 "csqpy.y" /* yacc.c:1646  */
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
#line 2477 "csqpy.c" /* yacc.c:1646  */
    break;

  case 12:
#line 387 "csqpy.y" /* yacc.c:1646  */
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
#line 2508 "csqpy.c" /* yacc.c:1646  */
    break;

  case 14:
#line 413 "csqpy.y" /* yacc.c:1646  */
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
#line 2539 "csqpy.c" /* yacc.c:1646  */
    break;

  case 17:
#line 440 "csqpy.y" /* yacc.c:1646  */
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
#line 2579 "csqpy.c" /* yacc.c:1646  */
    break;

  case 19:
#line 476 "csqpy.y" /* yacc.c:1646  */
    {
			    if (pstate->flags & PF_QUIT)
				rsx_quit();
			    else
				FAILSYN;
			}
#line 2590 "csqpy.c" /* yacc.c:1646  */
    break;

  case 20:
#line 482 "csqpy.y" /* yacc.c:1646  */
    {
			    if (!pstate->control.count)
				FAILSYN;
			    if (((controlstack_t *)
				fgw_stackpeek(&pstate->control))->stmt_type!=
				(yyvsp[0].stack).type)
				FAILSYN;
			}
#line 2603 "csqpy.c" /* yacc.c:1646  */
    break;

  case 21:
#line 489 "csqpy.y" /* yacc.c:1646  */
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
#line 2619 "csqpy.c" /* yacc.c:1646  */
    break;

  case 22:
#line 500 "csqpy.y" /* yacc.c:1646  */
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
#line 2648 "csqpy.c" /* yacc.c:1646  */
    break;

  case 23:
#line 524 "csqpy.y" /* yacc.c:1646  */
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
#line 2665 "csqpy.c" /* yacc.c:1646  */
    break;

  case 25:
#line 537 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_FUNCTION; }
#line 2671 "csqpy.c" /* yacc.c:1646  */
    break;

  case 26:
#line 538 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_PROCEDURE; }
#line 2677 "csqpy.c" /* yacc.c:1646  */
    break;

  case 27:
#line 543 "csqpy.y" /* yacc.c:1646  */
    {
/*
** if we don't have to do anything, we don't parse, just accept
*/
	    if (pstate->control.count &&
		((controlstack_t *) fgw_stackpeek(&pstate->control))->state<
							S_ACTIVE)
	    {
		controlstack_t c;

		memset(&c, 0, sizeof(c));
		switch (yychar)
		{
		  case KW_IF:
		    c.stmt_type=T_IF;
		    break;
		  case KW_WHILE:
		    c.stmt_type=T_WHILE;
		    break;
		  case KW_FOR:
		    c.stmt_type=T_FOR;
		    break;
		  case KW_FOREACH:
		    c.stmt_type=T_FOREACH;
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
		NEXT_STMT
	    }
	  }
#line 2719 "csqpy.c" /* yacc.c:1646  */
    break;

  case 29:
#line 580 "csqpy.y" /* yacc.c:1646  */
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
#line 2757 "csqpy.c" /* yacc.c:1646  */
    break;

  case 30:
#line 613 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_IF)
				FAILSYN;
			}
#line 2771 "csqpy.c" /* yacc.c:1646  */
    break;

  case 31:
#line 621 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_elif();
                            FAILCHECK;
			}
#line 2780 "csqpy.c" /* yacc.c:1646  */
    break;

  case 33:
#line 625 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_IF)
				FAILSYN;
			    rsx_else(c);
			}
#line 2795 "csqpy.c" /* yacc.c:1646  */
    break;

  case 35:
#line 635 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_IF)
				FAILSYN;
			    rsx_endctrl();
			}
#line 2810 "csqpy.c" /* yacc.c:1646  */
    break;

  case 36:
#line 645 "csqpy.y" /* yacc.c:1646  */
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
#line 2832 "csqpy.c" /* yacc.c:1646  */
    break;

  case 38:
#line 662 "csqpy.y" /* yacc.c:1646  */
    { 
	    if (pstate->control.count &&
		((controlstack_t *) fgw_stackpeek(&pstate->control))->state!=
		  S_ACTIVE)
		{
		    NEXT_STMT
		}
	  }
#line 2845 "csqpy.c" /* yacc.c:1646  */
    break;

  case 40:
#line 672 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_DONE; }
#line 2851 "csqpy.c" /* yacc.c:1646  */
    break;

  case 41:
#line 673 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_FOR; }
#line 2857 "csqpy.c" /* yacc.c:1646  */
    break;

  case 42:
#line 674 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_FOREACH; }
#line 2863 "csqpy.c" /* yacc.c:1646  */
    break;

  case 43:
#line 675 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_WHILE; }
#line 2869 "csqpy.c" /* yacc.c:1646  */
    break;

  case 44:
#line 676 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_CLONE; }
#line 2875 "csqpy.c" /* yacc.c:1646  */
    break;

  case 45:
#line 677 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_WAIT; }
#line 2881 "csqpy.c" /* yacc.c:1646  */
    break;

  case 50:
#line 688 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t c;

			    memset(&c, 0, sizeof(c));
			    rxx_swappcode(&pstate->pcode, &c.destvar);
			    c.stmt_type=T_FOR;
			    fgw_stackpush(&pstate->control, (char *) &c);
			    pstate->parseroptions|=SAFECOPYHACK;
			}
#line 2895 "csqpy.c" /* yacc.c:1646  */
    break;

  case 51:
#line 696 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions&=~SAFECOPYHACK;
			    rsx_for();
			    FAILCHECK;
			}
#line 2905 "csqpy.c" /* yacc.c:1646  */
    break;

  case 53:
#line 701 "csqpy.y" /* yacc.c:1646  */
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
#line 2926 "csqpy.c" /* yacc.c:1646  */
    break;

  case 55:
#line 717 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_while();
			    FAILCHECK;
			}
#line 2935 "csqpy.c" /* yacc.c:1646  */
    break;

  case 57:
#line 721 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t c;

			    memset(&c, 0, sizeof(c));

			    /* count is in destvar */
			    rxx_swappcode(&pstate->pcode, &c.destvar);
			    c.stmt_type=T_CLONE;
			    fgw_stackpush(&pstate->control, (char *) &c);
			}
#line 2950 "csqpy.c" /* yacc.c:1646  */
    break;

  case 58:
#line 730 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);

			    /* destvar is in destvar, count in pcode */
			    rxx_swappcode(&pstate->pcode, &c->destvar);

			    /* count is in clone */
			    rxx_swappcode(&pstate->pcode, &c->clone);

			}
#line 2967 "csqpy.c" /* yacc.c:1646  */
    break;

  case 59:
#line 741 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);

			    /* pid is in clone, count in pcode */
			    rxx_swappcode(&pstate->pcode, &c->clone);
			    rsx_clone(c);
			    FAILCHECK;
			}
#line 2982 "csqpy.c" /* yacc.c:1646  */
    break;

  case 61:
#line 751 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions|=SAFECOPYHACK;
			}
#line 2990 "csqpy.c" /* yacc.c:1646  */
    break;

  case 62:
#line 753 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t c;

			    memset(&c, 0, sizeof(c));
			    rxx_swappcode(&pstate->pcode, &c.destvar);
			    c.stmt_type=T_WAIT;
			    fgw_stackpush(&pstate->control, (char *) &c);
			    pstate->parseroptions&=~SAFECOPYHACK;
			}
#line 3004 "csqpy.c" /* yacc.c:1646  */
    break;

  case 63:
#line 761 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    rxx_swappcode(&pstate->pcode, &c->destvar);
			    rsx_wait(c);
			    FAILCHECK;
			}
#line 3017 "csqpy.c" /* yacc.c:1646  */
    break;

  case 65:
#line 769 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_if();
                            FAILCHECK;
			}
#line 3026 "csqpy.c" /* yacc.c:1646  */
    break;

  case 71:
#line 785 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->phase1.next_stmt_start=pstate->tokstart;
			}
#line 3034 "csqpy.c" /* yacc.c:1646  */
    break;

  case 73:
#line 790 "csqpy.y" /* yacc.c:1646  */
    {
			    YYACCEPT;
			}
#line 3042 "csqpy.c" /* yacc.c:1646  */
    break;

  case 74:
#line 794 "csqpy.y" /* yacc.c:1646  */
    { (yyval.var)=(yyvsp[0].var); }
#line 3048 "csqpy.c" /* yacc.c:1646  */
    break;

  case 75:
#line 795 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->ssp->sqlstart=(yyvsp[-4].tstart);
			    (yyval.var)=NULL;
			}
#line 3057 "csqpy.c" /* yacc.c:1646  */
    break;

  case 76:
#line 799 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->ssp->sqlstart=(yyvsp[-3].tstart);
			    (yyval.var)=NULL;
			}
#line 3066 "csqpy.c" /* yacc.c:1646  */
    break;

  case 77:
#line 803 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_executeout;
			    markend_sql((yyvsp[-3].tstart));
			    endstmt_sql();
			    (yyval.var)=NULL;
			}
#line 3081 "csqpy.c" /* yacc.c:1646  */
    break;

  case 78:
#line 814 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->ssp->sqlstart=(yyvsp[-2].tstart);
			    (yyval.var)=(yyvsp[-3].var);
			}
#line 3090 "csqpy.c" /* yacc.c:1646  */
    break;

  case 79:
#line 818 "csqpy.y" /* yacc.c:1646  */
    { (yyval.var)=NULL; }
#line 3096 "csqpy.c" /* yacc.c:1646  */
    break;

  case 80:
#line 820 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.var)=(yyvsp[-3].var);
				}
#line 3104 "csqpy.c" /* yacc.c:1646  */
    break;

  case 81:
#line 823 "csqpy.y" /* yacc.c:1646  */
    { (yyval.var)=NULL; }
#line 3110 "csqpy.c" /* yacc.c:1646  */
    break;

  case 82:
#line 825 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->stmt->options|=SO_WITHHOLD; }
#line 3116 "csqpy.c" /* yacc.c:1646  */
    break;

  case 84:
#line 832 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_breaks(S_DISABLED);
			    FAILCHECK;
			}
#line 3125 "csqpy.c" /* yacc.c:1646  */
    break;

  case 85:
#line 836 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_breaks(S_CONTINUE);
			    FAILCHECK;
			}
#line 3134 "csqpy.c" /* yacc.c:1646  */
    break;

  case 86:
#line 840 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[-1].instr), sizeof(instruction_t));
			    rsx_dispose();
			    FAILCHECK;
			}
#line 3148 "csqpy.c" /* yacc.c:1646  */
    break;

  case 87:
#line 849 "csqpy.y" /* yacc.c:1646  */
    {
			    rqf_setwidth(pstate->ssp->stmt, pstate->width);
	  		}
#line 3156 "csqpy.c" /* yacc.c:1646  */
    break;

  case 88:
#line 851 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_display(&(yyvsp[-1].pcode));
			    FAILCHECK;
			}
#line 3165 "csqpy.c" /* yacc.c:1646  */
    break;

  case 91:
#line 857 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_width();
			    FAILCHECK;
			}
#line 3174 "csqpy.c" /* yacc.c:1646  */
    break;

  case 93:
#line 862 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_errorlog();
			    FAILCHECK;
			}
#line 3183 "csqpy.c" /* yacc.c:1646  */
    break;

  case 97:
#line 870 "csqpy.y" /* yacc.c:1646  */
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
#line 3202 "csqpy.c" /* yacc.c:1646  */
    break;

  case 98:
#line 885 "csqpy.y" /* yacc.c:1646  */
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
#line 3221 "csqpy.c" /* yacc.c:1646  */
    break;

  case 99:
#line 899 "csqpy.y" /* yacc.c:1646  */
    {
			    if (rsx_exit())
				FAILCHECK;
			}
#line 3230 "csqpy.c" /* yacc.c:1646  */
    break;

  case 100:
#line 903 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_evalexpr();
			    FAILCHECK;
			}
#line 3239 "csqpy.c" /* yacc.c:1646  */
    break;

  case 103:
#line 910 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_outputto("w");
			    FAILCHECK;
			}
#line 3248 "csqpy.c" /* yacc.c:1646  */
    break;

  case 104:
#line 914 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_pipeto();
			    FAILCHECK;
			}
#line 3257 "csqpy.c" /* yacc.c:1646  */
    break;

  case 105:
#line 918 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_writeto();
			    FAILCHECK;
			}
#line 3266 "csqpy.c" /* yacc.c:1646  */
    break;

  case 106:
#line 922 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_appenddefault();
			    FAILCHECK;
			}
#line 3275 "csqpy.c" /* yacc.c:1646  */
    break;

  case 107:
#line 926 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_outputto("a");
			    FAILCHECK;
			}
#line 3284 "csqpy.c" /* yacc.c:1646  */
    break;

  case 109:
#line 933 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_inputfrom;
			}
#line 3296 "csqpy.c" /* yacc.c:1646  */
    break;

  case 110:
#line 940 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_pipefrom;
			}
#line 3308 "csqpy.c" /* yacc.c:1646  */
    break;

  case 111:
#line 947 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_readfrom;
			}
#line 3320 "csqpy.c" /* yacc.c:1646  */
    break;

  case 112:
#line 955 "csqpy.y" /* yacc.c:1646  */
    {
			    if (pstate->style!=F_NONE)
				FAIL(RC_NOFMT)
			    rsx_flagreset(PF_ISHTML);
			}
#line 3330 "csqpy.c" /* yacc.c:1646  */
    break;

  case 113:
#line 960 "csqpy.y" /* yacc.c:1646  */
    { rsx_flagset(PF_ISHTML); }
#line 3336 "csqpy.c" /* yacc.c:1646  */
    break;

  case 114:
#line 962 "csqpy.y" /* yacc.c:1646  */
    { rsx_flagset(PF_ERRORCONT); }
#line 3342 "csqpy.c" /* yacc.c:1646  */
    break;

  case 115:
#line 963 "csqpy.y" /* yacc.c:1646  */
    { rsx_flagreset(PF_ERRORCONT); }
#line 3348 "csqpy.c" /* yacc.c:1646  */
    break;

  case 120:
#line 971 "csqpy.y" /* yacc.c:1646  */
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
#line 3378 "csqpy.c" /* yacc.c:1646  */
    break;

  case 121:
#line 996 "csqpy.y" /* yacc.c:1646  */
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
#line 3400 "csqpy.c" /* yacc.c:1646  */
    break;

  case 122:
#line 1013 "csqpy.y" /* yacc.c:1646  */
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
#line 3422 "csqpy.c" /* yacc.c:1646  */
    break;

  case 123:
#line 1031 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=0; }
#line 3428 "csqpy.c" /* yacc.c:1646  */
    break;

  case 124:
#line 1032 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_AS; }
#line 3434 "csqpy.c" /* yacc.c:1646  */
    break;

  case 125:
#line 1034 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=0; }
#line 3440 "csqpy.c" /* yacc.c:1646  */
    break;

  case 126:
#line 1035 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_USER; }
#line 3446 "csqpy.c" /* yacc.c:1646  */
    break;

  case 127:
#line 1037 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=-1; }
#line 3452 "csqpy.c" /* yacc.c:1646  */
    break;

  case 128:
#line 1038 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=(yyvsp[0].tstart); }
#line 3458 "csqpy.c" /* yacc.c:1646  */
    break;

  case 129:
#line 1040 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_DEFAULT; }
#line 3464 "csqpy.c" /* yacc.c:1646  */
    break;

  case 130:
#line 1041 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_CONNECTION; }
#line 3470 "csqpy.c" /* yacc.c:1646  */
    break;

  case 131:
#line 1043 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack)=(yyvsp[0].stack); }
#line 3476 "csqpy.c" /* yacc.c:1646  */
    break;

  case 132:
#line 1044 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_CONNECTION; }
#line 3482 "csqpy.c" /* yacc.c:1646  */
    break;

  case 133:
#line 1046 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).val.string=NULL;
			    (yyval.stack).type=KW_DEFAULT;
			}
#line 3491 "csqpy.c" /* yacc.c:1646  */
    break;

  case 134:
#line 1050 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).val.string=(yyvsp[0].var);
			    (yyval.stack).type=KW_SOURCE;
			}
#line 3500 "csqpy.c" /* yacc.c:1646  */
    break;

  case 136:
#line 1060 "csqpy.y" /* yacc.c:1646  */
    {
			    endstmt_sql();
			    if (rsx_prepare(&(yyvsp[-1].pcode)))
				FAILCHECK;
			}
#line 3510 "csqpy.c" /* yacc.c:1646  */
    break;

  case 137:
#line 1067 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

                            i=rxx_newinstr(pstate);
                            FAILCHECK
                            i->func=rsx_executeout;
			}
#line 3522 "csqpy.c" /* yacc.c:1646  */
    break;

  case 139:
#line 1074 "csqpy.y" /* yacc.c:1646  */
    {
			    if (rsx_free())
				FAILCHECK;
			}
#line 3531 "csqpy.c" /* yacc.c:1646  */
    break;

  case 140:
#line 1080 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 3537 "csqpy.c" /* yacc.c:1646  */
    break;

  case 141:
#line 1081 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[-1].tstart); }
#line 3543 "csqpy.c" /* yacc.c:1646  */
    break;

  case 142:
#line 1082 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 3549 "csqpy.c" /* yacc.c:1646  */
    break;

  case 144:
#line 1086 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=pstate->tokstart; }
#line 3555 "csqpy.c" /* yacc.c:1646  */
    break;

  case 146:
#line 1089 "csqpy.y" /* yacc.c:1646  */
    {
			    endstmt_sql();
			    if (rsx_sqlrun(STMTPTR(pstate->ssp)))
		    		FAILCHECK;
			}
#line 3565 "csqpy.c" /* yacc.c:1646  */
    break;

  case 152:
#line 1103 "csqpy.y" /* yacc.c:1646  */
    {
			    rxx_swappcode(&pstate->pcode,
					  &pstate->ssp->stmt->aggregates);
			    pstate->parseroptions|=AGGREGATEHACK;
	  }
#line 3575 "csqpy.c" /* yacc.c:1646  */
    break;

  case 153:
#line 1107 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions&=~AGGREGATEHACK;
			    rxx_swappcode(&pstate->pcode,
					  &pstate->ssp->stmt->aggregates);
			    markend_sql((yyvsp[-2].tstart));
			}
#line 3586 "csqpy.c" /* yacc.c:1646  */
    break;

  case 158:
#line 1120 "csqpy.y" /* yacc.c:1646  */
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
#line 3602 "csqpy.c" /* yacc.c:1646  */
    break;

  case 159:
#line 1130 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *e;
			    parsestack_t *p;

			    p=(parsestack_t *) fgw_stackpop(&pstate->parsestack);
			    p->instr->skip_to=rxx_setjump(pstate);
			}
#line 3614 "csqpy.c" /* yacc.c:1646  */
    break;

  case 167:
#line 1148 "csqpy.y" /* yacc.c:1646  */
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
#line 3630 "csqpy.c" /* yacc.c:1646  */
    break;

  case 168:
#line 1158 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *e;
			    parsestack_t *p;

			    p=(parsestack_t *) fgw_stackpop(&pstate->parsestack);
			    p->instr->skip_to=rxx_setjump(pstate);
			}
#line 3642 "csqpy.c" /* yacc.c:1646  */
    break;

  case 173:
#line 1172 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_aggrbreak;
			    if ((yyvsp[-1].stack).type==KW_REJECT)
				i->flags|=RT_HASREJECT;
			}
#line 3656 "csqpy.c" /* yacc.c:1646  */
    break;

  case 174:
#line 1181 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_aggrcont;
			    if ((yyvsp[-1].stack).type==KW_REJECT)
				i->flags|=RT_HASREJECT;
			}
#line 3670 "csqpy.c" /* yacc.c:1646  */
    break;

  case 175:
#line 1191 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=0; }
#line 3676 "csqpy.c" /* yacc.c:1646  */
    break;

  case 176:
#line 1192 "csqpy.y" /* yacc.c:1646  */
    {
			    if (!(pstate->parseroptions & REJECTHACK))
				FAIL(RC_NRJCT)
			    (yyval.stack).type=KW_REJECT;
			}
#line 3686 "csqpy.c" /* yacc.c:1646  */
    break;

  case 178:
#line 1199 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign2;
			}
#line 3698 "csqpy.c" /* yacc.c:1646  */
    break;

  case 179:
#line 1206 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    if ((yyvsp[0].stack).count!=(yyvsp[-1].fntok)->tl_parmcount && (yyvsp[-1].fntok)->tl_parmcount>=0)
				FAIL(RC_WACNT)
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=(yyvsp[-1].fntok)->tl_func;
			}
#line 3712 "csqpy.c" /* yacc.c:1646  */
    break;

  case 180:
#line 1214 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign2;
			    i->flags|=RT_DITCHRES;
			}
#line 3725 "csqpy.c" /* yacc.c:1646  */
    break;

  case 181:
#line 1222 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign2;
			}
#line 3737 "csqpy.c" /* yacc.c:1646  */
    break;

  case 182:
#line 1230 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[0].instr), sizeof(instruction_t));
			}
#line 3749 "csqpy.c" /* yacc.c:1646  */
    break;

  case 184:
#line 1238 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign;
			}
#line 3761 "csqpy.c" /* yacc.c:1646  */
    break;

  case 185:
#line 1245 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions&=~FUNCHACK;
			}
#line 3769 "csqpy.c" /* yacc.c:1646  */
    break;

  case 186:
#line 1247 "csqpy.y" /* yacc.c:1646  */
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
#line 3787 "csqpy.c" /* yacc.c:1646  */
    break;

  case 187:
#line 1260 "csqpy.y" /* yacc.c:1646  */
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
#line 3809 "csqpy.c" /* yacc.c:1646  */
    break;

  case 188:
#line 1277 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_variable2;
			}
#line 3821 "csqpy.c" /* yacc.c:1646  */
    break;

  case 189:
#line 1283 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=(yyvsp[-3].instr).func;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign;
			}
#line 3836 "csqpy.c" /* yacc.c:1646  */
    break;

  case 190:
#line 1293 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign;
			    i->flags=(yyvsp[-2].instr).flags;
			}
#line 3849 "csqpy.c" /* yacc.c:1646  */
    break;

  case 191:
#line 1305 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 3855 "csqpy.c" /* yacc.c:1646  */
    break;

  case 192:
#line 1307 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_add;
			}
#line 3863 "csqpy.c" /* yacc.c:1646  */
    break;

  case 193:
#line 1310 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_sub;
			}
#line 3871 "csqpy.c" /* yacc.c:1646  */
    break;

  case 194:
#line 1313 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_mul;
			}
#line 3879 "csqpy.c" /* yacc.c:1646  */
    break;

  case 195:
#line 1316 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_div;
			}
#line 3887 "csqpy.c" /* yacc.c:1646  */
    break;

  case 196:
#line 1319 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_dpipe;
			}
#line 3895 "csqpy.c" /* yacc.c:1646  */
    break;

  case 198:
#line 1324 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    if ((yyvsp[-1].fntok)->tl_parmcount>=0)
				(yyvsp[0].insptr)->constant.val.intvalue=(yyvsp[-1].fntok)->tl_parmcount;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=(yyvsp[-1].fntok)->tl_func;
			}
#line 3909 "csqpy.c" /* yacc.c:1646  */
    break;

  case 199:
#line 1334 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_emptylist;
			    i->constant.count=0;
			}
#line 3922 "csqpy.c" /* yacc.c:1646  */
    break;

  case 200:
#line 1342 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_listcount;
			    i->constant.count=(yyvsp[0].stack).count;
			    i->constant.flags|=(yyvsp[0].stack).flags;
			}
#line 3936 "csqpy.c" /* yacc.c:1646  */
    break;

  case 201:
#line 1352 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions|=RESVARHACK;
			}
#line 3944 "csqpy.c" /* yacc.c:1646  */
    break;

  case 202:
#line 1354 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions&=~RESVARHACK;
			    (yyval.stack)=(yyvsp[0].stack);
			}
#line 3953 "csqpy.c" /* yacc.c:1646  */
    break;

  case 203:
#line 1359 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).count=(yyvsp[-2].stack).count+1;
			    (yyval.stack).flags=(yyvsp[-2].stack).flags|(yyvsp[0].stack).flags;
			}
#line 3962 "csqpy.c" /* yacc.c:1646  */
    break;

  case 204:
#line 1363 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).count=1;
			    (yyval.stack).flags=(yyvsp[0].stack).flags;
			}
#line 3971 "csqpy.c" /* yacc.c:1646  */
    break;

  case 205:
#line 1368 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).flags=0;
			}
#line 3979 "csqpy.c" /* yacc.c:1646  */
    break;

  case 206:
#line 1371 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 3985 "csqpy.c" /* yacc.c:1646  */
    break;

  case 207:
#line 1371 "csqpy.y" /* yacc.c:1646  */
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
#line 4001 "csqpy.c" /* yacc.c:1646  */
    break;

  case 208:
#line 1382 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    (yyval.stack).flags=EF_VARIABLEDEST;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[-2].instr), sizeof(instruction_t));
			    i->flags|=RT_RESVAR;
			    i->constant.flags|=EF_EXPANDHASH;
			}
#line 4016 "csqpy.c" /* yacc.c:1646  */
    break;

  case 209:
#line 1392 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[-2].instr), sizeof(instruction_t));
			    i->flags|=RT_RESVAR;
			}
#line 4029 "csqpy.c" /* yacc.c:1646  */
    break;

  case 210:
#line 1399 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_identlist;
			    (yyval.stack).flags=EF_VARIABLELIST;
			}
#line 4042 "csqpy.c" /* yacc.c:1646  */
    break;

  case 211:
#line 1408 "csqpy.y" /* yacc.c:1646  */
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
#line 4058 "csqpy.c" /* yacc.c:1646  */
    break;

  case 212:
#line 1420 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_listcount;
			    i->constant.count=(yyvsp[0].stack).count;
			    i->constant.flags|=(yyvsp[0].stack).flags;
			}
#line 4072 "csqpy.c" /* yacc.c:1646  */
    break;

  case 213:
#line 1430 "csqpy.y" /* yacc.c:1646  */
    {
			    endstmt_sql();
			    if (rsx_nonredirected(&(yyvsp[-1].pcode)))
				FAILCHECK;
			}
#line 4082 "csqpy.c" /* yacc.c:1646  */
    break;

  case 214:
#line 1435 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

                            i=rxx_newinstr(pstate);
                            FAILCHECK
			    i->func=rsx_redirect;
			}
#line 4094 "csqpy.c" /* yacc.c:1646  */
    break;

  case 215:
#line 1441 "csqpy.y" /* yacc.c:1646  */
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
#line 4110 "csqpy.c" /* yacc.c:1646  */
    break;

  case 216:
#line 1453 "csqpy.y" /* yacc.c:1646  */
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
#line 4125 "csqpy.c" /* yacc.c:1646  */
    break;

  case 218:
#line 1463 "csqpy.y" /* yacc.c:1646  */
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
#line 4141 "csqpy.c" /* yacc.c:1646  */
    break;

  case 219:
#line 1475 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=(yyvsp[0].tstart); }
#line 4147 "csqpy.c" /* yacc.c:1646  */
    break;

  case 220:
#line 1476 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=(yyvsp[-1].tstart); }
#line 4153 "csqpy.c" /* yacc.c:1646  */
    break;

  case 221:
#line 1477 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=(yyvsp[0].tstart); }
#line 4159 "csqpy.c" /* yacc.c:1646  */
    break;

  case 223:
#line 1480 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

			    markend_sql((yyvsp[-1].tstart));
                            i=rxx_newinstr(pstate);
                            FAILCHECK
                            i->func=rsx_autocommit;
			}
#line 4172 "csqpy.c" /* yacc.c:1646  */
    break;

  case 224:
#line 1489 "csqpy.y" /* yacc.c:1646  */
    {}
#line 4178 "csqpy.c" /* yacc.c:1646  */
    break;

  case 225:
#line 1490 "csqpy.y" /* yacc.c:1646  */
    {}
#line 4184 "csqpy.c" /* yacc.c:1646  */
    break;

  case 226:
#line 1491 "csqpy.y" /* yacc.c:1646  */
    {}
#line 4190 "csqpy.c" /* yacc.c:1646  */
    break;

  case 227:
#line 1493 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 4196 "csqpy.c" /* yacc.c:1646  */
    break;

  case 228:
#line 1494 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 4202 "csqpy.c" /* yacc.c:1646  */
    break;

  case 229:
#line 1495 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 4208 "csqpy.c" /* yacc.c:1646  */
    break;

  case 230:
#line 1497 "csqpy.y" /* yacc.c:1646  */
    {
			    if (rqx_registerstatement(pstate, rqx_newstatement(pstate)))
				FAIL(RC_NOMEM);
			    pstate->parseroptions&=~REJECTHACK;
			}
#line 4218 "csqpy.c" /* yacc.c:1646  */
    break;

  case 232:
#line 1504 "csqpy.y" /* yacc.c:1646  */
    {
			    rxx_swappcode(&pstate->pcode, &pstate->ssp->stmt->intovars);
	  }
#line 4226 "csqpy.c" /* yacc.c:1646  */
    break;

  case 233:
#line 1506 "csqpy.y" /* yacc.c:1646  */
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
#line 4245 "csqpy.c" /* yacc.c:1646  */
    break;

  case 234:
#line 1521 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

                            i=rxx_newinstr(pstate);
                            FAILCHECK
                            i->func=rsx_curcon;
			}
#line 4257 "csqpy.c" /* yacc.c:1646  */
    break;

  case 235:
#line 1528 "csqpy.y" /* yacc.c:1646  */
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
#line 4280 "csqpy.c" /* yacc.c:1646  */
    break;

  case 236:
#line 1547 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=RESVARHACK; }
#line 4286 "csqpy.c" /* yacc.c:1646  */
    break;

  case 237:
#line 1548 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions&=~RESVARHACK; }
#line 4292 "csqpy.c" /* yacc.c:1646  */
    break;

  case 238:
#line 1549 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=AGGREGATEHACK; }
#line 4298 "csqpy.c" /* yacc.c:1646  */
    break;

  case 239:
#line 1550 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions&=~AGGREGATEHACK; }
#line 4304 "csqpy.c" /* yacc.c:1646  */
    break;

  case 241:
#line 1553 "csqpy.y" /* yacc.c:1646  */
    {
			    rxx_swappcode(&pstate->pcode,
					  &pstate->ssp->stmt->usingvars);
	  }
#line 4313 "csqpy.c" /* yacc.c:1646  */
    break;

  case 242:
#line 1556 "csqpy.y" /* yacc.c:1646  */
    {
			    markend_sql((yyvsp[-2].tstart));
			    rxx_swappcode(&pstate->pcode,
					  &pstate->ssp->stmt->usingvars);
			}
#line 4323 "csqpy.c" /* yacc.c:1646  */
    break;

  case 243:
#line 1568 "csqpy.y" /* yacc.c:1646  */
    {
			    memset(&(yyval.pcode), 0, sizeof(pcode_t));
			}
#line 4331 "csqpy.c" /* yacc.c:1646  */
    break;

  case 244:
#line 1571 "csqpy.y" /* yacc.c:1646  */
    {
			    markend_sql((yyvsp[-1].tstart));
			    pstate->ssp->stmt->width=pstate->width;
			    memcpy(&(yyval.pcode), &(yyvsp[0].pcode), sizeof(pcode_t));
			}
#line 4341 "csqpy.c" /* yacc.c:1646  */
    break;

  case 245:
#line 1577 "csqpy.y" /* yacc.c:1646  */
    {
			    memset(&(yyval.pcode), 0, sizeof(pcode_t));
			    pstate->ssp->stmt->fmt_type=FMT_BRIEF;
			}
#line 4350 "csqpy.c" /* yacc.c:1646  */
    break;

  case 246:
#line 1581 "csqpy.y" /* yacc.c:1646  */
    {
			    memset(&(yyval.pcode), 0, sizeof(pcode_t));
			    rxx_swappcode(&pstate->pcode, &(yyval.pcode));
			}
#line 4359 "csqpy.c" /* yacc.c:1646  */
    break;

  case 247:
#line 1584 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.pcode)=(yyvsp[-2].pcode);
			    rxx_swappcode(&pstate->pcode, &(yyval.pcode));
			}
#line 4368 "csqpy.c" /* yacc.c:1646  */
    break;

  case 248:
#line 1588 "csqpy.y" /* yacc.c:1646  */
    {
			    memset(&(yyval.pcode), 0, sizeof(pcode_t));
			    rxx_swappcode(&pstate->pcode, &(yyval.pcode));
			}
#line 4377 "csqpy.c" /* yacc.c:1646  */
    break;

  case 249:
#line 1591 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.pcode)=(yyvsp[-2].pcode);
			    rxx_swappcode(&pstate->pcode, &(yyval.pcode));
			    pstate->ssp->stmt->fmt_type=FMT_DELIMITED;
			}
#line 4387 "csqpy.c" /* yacc.c:1646  */
    break;

  case 250:
#line 1597 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->stmt->fmt_type=FMT_FULL; }
#line 4393 "csqpy.c" /* yacc.c:1646  */
    break;

  case 251:
#line 1598 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->stmt->fmt_type=FMT_VERTICAL; }
#line 4399 "csqpy.c" /* yacc.c:1646  */
    break;

  case 252:
#line 1600 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_constant;
			    rxu_setnull(&i->constant, CINTTYPE);
		        }
#line 4412 "csqpy.c" /* yacc.c:1646  */
    break;

  case 254:
#line 1610 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_emptylist;
			}
#line 4424 "csqpy.c" /* yacc.c:1646  */
    break;

  case 256:
#line 1618 "csqpy.y" /* yacc.c:1646  */
    {
			    if (pstate->ssp->stmt->fmt_type!=FMT_FULL)
				FAIL(RC_NOFMT)
			    pstate->ssp->stmt->options|=SO_REPEATHEADERS;
			}
#line 4434 "csqpy.c" /* yacc.c:1646  */
    break;

  case 257:
#line 1624 "csqpy.y" /* yacc.c:1646  */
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
#line 4460 "csqpy.c" /* yacc.c:1646  */
    break;

  case 258:
#line 1646 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).type=(yyvsp[0].stack).type;
			}
#line 4468 "csqpy.c" /* yacc.c:1646  */
    break;

  case 259:
#line 1649 "csqpy.y" /* yacc.c:1646  */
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
#line 4492 "csqpy.c" /* yacc.c:1646  */
    break;

  case 260:
#line 1669 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).type=KW_PATTERN;
			}
#line 4500 "csqpy.c" /* yacc.c:1646  */
    break;

  case 261:
#line 1672 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).type=KW_DELIMITED;
			}
#line 4508 "csqpy.c" /* yacc.c:1646  */
    break;

  case 262:
#line 1675 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).type=~KW_DELIMITED;
			}
#line 4516 "csqpy.c" /* yacc.c:1646  */
    break;

  case 266:
#line 1684 "csqpy.y" /* yacc.c:1646  */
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
#line 4533 "csqpy.c" /* yacc.c:1646  */
    break;

  case 267:
#line 1697 "csqpy.y" /* yacc.c:1646  */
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
#line 4549 "csqpy.c" /* yacc.c:1646  */
    break;

  case 269:
#line 1710 "csqpy.y" /* yacc.c:1646  */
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
#line 4565 "csqpy.c" /* yacc.c:1646  */
    break;

  case 273:
#line 1726 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_rejectfile;
			    pstate->parseroptions|=REJECTHACK;
			}
#line 4578 "csqpy.c" /* yacc.c:1646  */
    break;

  case 275:
#line 1736 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_rejectsize;
			}
#line 4590 "csqpy.c" /* yacc.c:1646  */
    break;

  case 279:
#line 1755 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_constant;
				    rxu_setnull(&i->constant, CINTTYPE);
				}
#line 4603 "csqpy.c" /* yacc.c:1646  */
    break;

  case 280:
#line 1767 "csqpy.y" /* yacc.c:1646  */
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
#line 4619 "csqpy.c" /* yacc.c:1646  */
    break;

  case 281:
#line 1778 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_checkfunc;
				}
#line 4631 "csqpy.c" /* yacc.c:1646  */
    break;

  case 282:
#line 1785 "csqpy.y" /* yacc.c:1646  */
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
#line 4650 "csqpy.c" /* yacc.c:1646  */
    break;

  case 283:
#line 1799 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    i->func=rxo_listcount;
				    i->constant.count=1;
				    i=rxx_newinstr(pstate);
				    i->func=(yyvsp[0].fntok)->tl_func;
				}
#line 4664 "csqpy.c" /* yacc.c:1646  */
    break;

  case 284:
#line 1808 "csqpy.y" /* yacc.c:1646  */
    {
		   parsestack_t p;

		   p.type=KW_CASE;
		   fgw_stackpush(&pstate->parsestack, (char *) &p);
	       }
#line 4675 "csqpy.c" /* yacc.c:1646  */
    break;

  case 285:
#line 1813 "csqpy.y" /* yacc.c:1646  */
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
#line 4695 "csqpy.c" /* yacc.c:1646  */
    break;

  case 286:
#line 1828 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_dpipe;
				}
#line 4707 "csqpy.c" /* yacc.c:1646  */
    break;

  case 287:
#line 1835 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_picture;
				}
#line 4719 "csqpy.c" /* yacc.c:1646  */
    break;

  case 288:
#line 1842 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_add;
				}
#line 4731 "csqpy.c" /* yacc.c:1646  */
    break;

  case 289:
#line 1849 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_sub;
				}
#line 4743 "csqpy.c" /* yacc.c:1646  */
    break;

  case 290:
#line 1856 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_mul;
				}
#line 4755 "csqpy.c" /* yacc.c:1646  */
    break;

  case 291:
#line 1863 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_div;
				}
#line 4767 "csqpy.c" /* yacc.c:1646  */
    break;

  case 292:
#line 1870 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 4773 "csqpy.c" /* yacc.c:1646  */
    break;

  case 293:
#line 1870 "csqpy.y" /* yacc.c:1646  */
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
#line 4789 "csqpy.c" /* yacc.c:1646  */
    break;

  case 294:
#line 1881 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 4795 "csqpy.c" /* yacc.c:1646  */
    break;

  case 295:
#line 1881 "csqpy.y" /* yacc.c:1646  */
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
#line 4811 "csqpy.c" /* yacc.c:1646  */
    break;

  case 296:
#line 1892 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 4817 "csqpy.c" /* yacc.c:1646  */
    break;

  case 297:
#line 1892 "csqpy.y" /* yacc.c:1646  */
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
#line 4833 "csqpy.c" /* yacc.c:1646  */
    break;

  case 298:
#line 1903 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    i->func=rxo_minus;
				}
#line 4844 "csqpy.c" /* yacc.c:1646  */
    break;

  case 299:
#line 1909 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    i->func=rxo_plus;
				}
#line 4855 "csqpy.c" /* yacc.c:1646  */
    break;

  case 300:
#line 1915 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    if (!(pstate->parseroptions & AGGREGATEHACK))
					FAILSYN
				    i=rxx_newinstr(pstate);
				    i->func=rxo_colvalue;
				}
#line 4868 "csqpy.c" /* yacc.c:1646  */
    break;

  case 302:
#line 1929 "csqpy.y" /* yacc.c:1646  */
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
#line 4890 "csqpy.c" /* yacc.c:1646  */
    break;

  case 303:
#line 1946 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    (yyvsp[0].instr).func=rxo_variable;
				    if (pstate->parseroptions & SAFECOPYHACK)
					(yyvsp[0].instr).flags|=RT_SAFECOPY;
				    fgw_move(i, &(yyvsp[0].instr), sizeof(instruction_t));
				}
#line 4905 "csqpy.c" /* yacc.c:1646  */
    break;

  case 306:
#line 1963 "csqpy.y" /* yacc.c:1646  */
    {
			    parsestack_t p;

			    p.type=KW_IN;
			    fgw_stackpush(&pstate->parsestack, (char *) &p);
			}
#line 4916 "csqpy.c" /* yacc.c:1646  */
    break;

  case 307:
#line 1968 "csqpy.y" /* yacc.c:1646  */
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
#line 4944 "csqpy.c" /* yacc.c:1646  */
    break;

  case 308:
#line 1991 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_between;
				    i->constant.type=((yyvsp[-3].stack).type==KW_BETWEEN);
				}
#line 4957 "csqpy.c" /* yacc.c:1646  */
    break;

  case 309:
#line 1999 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_matches;
				    i->constant.type=((yyvsp[-2].stack).type==KW_MATCHES);
				}
#line 4970 "csqpy.c" /* yacc.c:1646  */
    break;

  case 310:
#line 2007 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_like;
				    i->constant.type=((yyvsp[-2].stack).type==KW_LIKE);
				}
#line 4983 "csqpy.c" /* yacc.c:1646  */
    break;

  case 311:
#line 2015 "csqpy.y" /* yacc.c:1646  */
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
#line 5000 "csqpy.c" /* yacc.c:1646  */
    break;

  case 312:
#line 2027 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_or;
				}
#line 5012 "csqpy.c" /* yacc.c:1646  */
    break;

  case 313:
#line 2034 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_and;
				}
#line 5024 "csqpy.c" /* yacc.c:1646  */
    break;

  case 314:
#line 2041 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_not;
				}
#line 5036 "csqpy.c" /* yacc.c:1646  */
    break;

  case 315:
#line 2048 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_isnull;
				    i->constant.type=CINTTYPE;
				    i->constant.val.intvalue=((yyvsp[0].stack).type==KW_NULLVALUE);
				}
#line 5050 "csqpy.c" /* yacc.c:1646  */
    break;

  case 316:
#line 2057 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_eq;
				}
#line 5062 "csqpy.c" /* yacc.c:1646  */
    break;

  case 317:
#line 2064 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_ne;
				}
#line 5074 "csqpy.c" /* yacc.c:1646  */
    break;

  case 318:
#line 2071 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_le;
				}
#line 5086 "csqpy.c" /* yacc.c:1646  */
    break;

  case 319:
#line 2078 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_lt;
				}
#line 5098 "csqpy.c" /* yacc.c:1646  */
    break;

  case 320:
#line 2085 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_ge;
				}
#line 5110 "csqpy.c" /* yacc.c:1646  */
    break;

  case 321:
#line 2092 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_gt;
				}
#line 5122 "csqpy.c" /* yacc.c:1646  */
    break;

  case 323:
#line 2101 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_tointeger;
				    (yyval.instr).constant.totype=CINTTYPE;
				}
#line 5131 "csqpy.c" /* yacc.c:1646  */
    break;

  case 324:
#line 2105 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todouble;
				    (yyval.instr).constant.totype=CFLOATTYPE;
				}
#line 5140 "csqpy.c" /* yacc.c:1646  */
    break;

  case 325:
#line 2109 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todecimal;
				    (yyval.instr).constant.type=CDECIMALTYPE;
				    (yyval.instr).constant.totype=CDECIMALTYPE;
				}
#line 5150 "csqpy.c" /* yacc.c:1646  */
    break;

  case 326:
#line 2114 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todecimal;
				    (yyval.instr).constant.type=CMONEYTYPE;
				    (yyval.instr).constant.totype=CMONEYTYPE;
				}
#line 5160 "csqpy.c" /* yacc.c:1646  */
    break;

  case 327:
#line 2119 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todate;
				    (yyval.instr).constant.totype=CDATETYPE;
				}
#line 5169 "csqpy.c" /* yacc.c:1646  */
    break;

  case 328:
#line 2123 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todatetime;
				    (yyval.instr).constant.type=CINTTYPE;
				    (yyval.instr).constant.totype=CDTIMETYPE;
				    (yyval.instr).constant.val.intvalue=(yyvsp[0].stack).val.intvalue;
				}
#line 5180 "csqpy.c" /* yacc.c:1646  */
    break;

  case 329:
#line 2129 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_tointerval;
				    (yyval.instr).constant.type=CINTTYPE;
				    (yyval.instr).constant.totype=CINVTYPE;
				    (yyval.instr).constant.val.intvalue=(yyvsp[0].stack).val.intvalue;
				}
#line 5191 "csqpy.c" /* yacc.c:1646  */
    break;

  case 330:
#line 2135 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_tostring;
				    (yyval.instr).constant.totype=CSTRINGTYPE;
				}
#line 5200 "csqpy.c" /* yacc.c:1646  */
    break;

  case 331:
#line 2139 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_tobyte;
				    (yyval.instr).constant.totype=FGWBYTETYPE;
				}
#line 5209 "csqpy.c" /* yacc.c:1646  */
    break;

  case 332:
#line 2144 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    fgw_move(i, &(yyvsp[0].instr), sizeof(instruction_t));
				}
#line 5221 "csqpy.c" /* yacc.c:1646  */
    break;

  case 333:
#line 2152 "csqpy.y" /* yacc.c:1646  */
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
#line 5267 "csqpy.c" /* yacc.c:1646  */
    break;

  case 334:
#line 2193 "csqpy.y" /* yacc.c:1646  */
    {
				    if (!(pstate->parseroptions & AGGREGATEHACK))
					FAILSYN
				    (yyval.instr).func=rxo_column;
				}
#line 5277 "csqpy.c" /* yacc.c:1646  */
    break;

  case 335:
#line 2199 "csqpy.y" /* yacc.c:1646  */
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
#line 5325 "csqpy.c" /* yacc.c:1646  */
    break;

  case 336:
#line 2243 "csqpy.y" /* yacc.c:1646  */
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
#line 5366 "csqpy.c" /* yacc.c:1646  */
    break;

  case 337:
#line 2280 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=0;
				    (yyval.stack).count=0;
				    (yyval.stack).flags=0;
				}
#line 5376 "csqpy.c" /* yacc.c:1646  */
    break;

  case 338:
#line 2285 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=RT_HASHASH;
				    (yyval.stack).count=(yyvsp[-1].stack).count;
				    (yyval.stack).flags=(yyvsp[-1].stack).flags;
				}
#line 5386 "csqpy.c" /* yacc.c:1646  */
    break;

  case 339:
#line 2295 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxf_user;
				}
#line 5401 "csqpy.c" /* yacc.c:1646  */
    break;

  case 340:
#line 2308 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxf_wait;
				}
#line 5416 "csqpy.c" /* yacc.c:1646  */
    break;

  case 341:
#line 2321 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    if (!(pstate->parseroptions & AGGREGATEHACK))
					FAILSYN
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_countstar;
				}
#line 5430 "csqpy.c" /* yacc.c:1646  */
    break;

  case 342:
#line 2330 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    fgw_move(i, &(yyvsp[-1].instr), sizeof(instruction_t));
				    i->func=rxo_counthash;
				    i->flags|=RT_RESVAR;
				}
#line 5444 "csqpy.c" /* yacc.c:1646  */
    break;

  case 343:
#line 2339 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=(yyvsp[-1].fntok)->tl_func;
				    i->constant.flags=EF_FUNCCOUNT;
				}
#line 5457 "csqpy.c" /* yacc.c:1646  */
    break;

  case 344:
#line 2347 "csqpy.y" /* yacc.c:1646  */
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
#line 5475 "csqpy.c" /* yacc.c:1646  */
    break;

  case 345:
#line 2360 "csqpy.y" /* yacc.c:1646  */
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
#line 5491 "csqpy.c" /* yacc.c:1646  */
    break;

  case 346:
#line 2371 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 5497 "csqpy.c" /* yacc.c:1646  */
    break;

  case 347:
#line 2371 "csqpy.y" /* yacc.c:1646  */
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
#line 5519 "csqpy.c" /* yacc.c:1646  */
    break;

  case 348:
#line 2396 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 5525 "csqpy.c" /* yacc.c:1646  */
    break;

  case 349:
#line 2396 "csqpy.y" /* yacc.c:1646  */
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
#line 5553 "csqpy.c" /* yacc.c:1646  */
    break;

  case 350:
#line 2420 "csqpy.y" /* yacc.c:1646  */
    { (yyval.fntok)=(yyvsp[0].fntok); }
#line 5559 "csqpy.c" /* yacc.c:1646  */
    break;

  case 351:
#line 2421 "csqpy.y" /* yacc.c:1646  */
    { (yyval.fntok)=(yyvsp[0].fntok); }
#line 5565 "csqpy.c" /* yacc.c:1646  */
    break;

  case 352:
#line 2423 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				}
#line 5577 "csqpy.c" /* yacc.c:1646  */
    break;

  case 353:
#line 2431 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.insptr)=rxx_newinstr(pstate);
				    FAILCHECK
				    (yyval.insptr)->func=rxo_emptylist;
				}
#line 5587 "csqpy.c" /* yacc.c:1646  */
    break;

  case 354:
#line 2436 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.insptr)=(yyvsp[-1].insptr);
				}
#line 5595 "csqpy.c" /* yacc.c:1646  */
    break;

  case 355:
#line 2440 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).flags=RT_HASSUB1;
				}
#line 5603 "csqpy.c" /* yacc.c:1646  */
    break;

  case 356:
#line 2443 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).flags=RT_HASSUB2;
				}
#line 5611 "csqpy.c" /* yacc.c:1646  */
    break;

  case 357:
#line 2447 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_constant;
				    (yyval.instr).constant.type=CINTTYPE;
				    (yyval.instr).constant.val.intvalue=-1;
				}
#line 5621 "csqpy.c" /* yacc.c:1646  */
    break;

  case 358:
#line 2452 "csqpy.y" /* yacc.c:1646  */
    {
				    if ((yyvsp[-2].stack).type>(yyvsp[0].stack).type)
					FAIL(RC_IQUAL)
				    (yyval.instr).func=rxo_constant;
				    (yyval.instr).constant.type=CINTTYPE;
				    (yyval.instr).constant.val.intvalue=TU_DTENCODE((yyvsp[-2].stack).type,
								     (yyvsp[0].stack).type);
				}
#line 5634 "csqpy.c" /* yacc.c:1646  */
    break;

  case 359:
#line 2461 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=CINTTYPE;
				    (yyval.stack).val.intvalue=-1;
				}
#line 5643 "csqpy.c" /* yacc.c:1646  */
    break;

  case 360:
#line 2465 "csqpy.y" /* yacc.c:1646  */
    {
				    if ((yyvsp[-2].stack).type>(yyvsp[0].stack).type)
					FAIL(RC_IQUAL)
				    (yyval.stack).type=CINTTYPE;
				    (yyval.stack).val.intvalue=TU_DTENCODE((yyvsp[-2].stack).type,
								(yyvsp[0].stack).type);
				}
#line 5655 "csqpy.c" /* yacc.c:1646  */
    break;

  case 361:
#line 2473 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack)=(yyvsp[0].stack);
				}
#line 5663 "csqpy.c" /* yacc.c:1646  */
    break;

  case 362:
#line 2476 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_F1;
				}
#line 5671 "csqpy.c" /* yacc.c:1646  */
    break;

  case 363:
#line 2480 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack)=(yyvsp[0].stack);
				}
#line 5679 "csqpy.c" /* yacc.c:1646  */
    break;

  case 364:
#line 2483 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack)=(yyvsp[0].stack);
				}
#line 5687 "csqpy.c" /* yacc.c:1646  */
    break;

  case 365:
#line 2487 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_F5;
				}
#line 5695 "csqpy.c" /* yacc.c:1646  */
    break;

  case 366:
#line 2490 "csqpy.y" /* yacc.c:1646  */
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
#line 5724 "csqpy.c" /* yacc.c:1646  */
    break;

  case 367:
#line 2515 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_YEAR;
				}
#line 5732 "csqpy.c" /* yacc.c:1646  */
    break;

  case 368:
#line 2518 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_MONTH;
				}
#line 5740 "csqpy.c" /* yacc.c:1646  */
    break;

  case 369:
#line 2521 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_DAY;
				}
#line 5748 "csqpy.c" /* yacc.c:1646  */
    break;

  case 370:
#line 2524 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_HOUR;
				}
#line 5756 "csqpy.c" /* yacc.c:1646  */
    break;

  case 371:
#line 2527 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_MINUTE;
				}
#line 5764 "csqpy.c" /* yacc.c:1646  */
    break;

  case 372:
#line 2530 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_SECOND;
				}
#line 5772 "csqpy.c" /* yacc.c:1646  */
    break;

  case 379:
#line 2543 "csqpy.y" /* yacc.c:1646  */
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
#line 5788 "csqpy.c" /* yacc.c:1646  */
    break;

  case 380:
#line 2553 "csqpy.y" /* yacc.c:1646  */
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
#line 5807 "csqpy.c" /* yacc.c:1646  */
    break;

  case 381:
#line 2568 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_elseexpr;
				}
#line 5819 "csqpy.c" /* yacc.c:1646  */
    break;

  case 383:
#line 2576 "csqpy.y" /* yacc.c:1646  */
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
#line 5835 "csqpy.c" /* yacc.c:1646  */
    break;

  case 384:
#line 2586 "csqpy.y" /* yacc.c:1646  */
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
#line 5854 "csqpy.c" /* yacc.c:1646  */
    break;

  case 386:
#line 2602 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_constant;
				    rxu_setnull(&i->constant, CINTTYPE);
				}
#line 5867 "csqpy.c" /* yacc.c:1646  */
    break;

  case 387:
#line 2611 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_NULLVALUE;
				}
#line 5875 "csqpy.c" /* yacc.c:1646  */
    break;

  case 388:
#line 2614 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_NULLVALUE;
				}
#line 5883 "csqpy.c" /* yacc.c:1646  */
    break;

  case 391:
#line 2621 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.insptr)=rxx_newinstr(pstate);
			    FAILCHECK
			    (yyval.insptr)->func=rxo_listcount;
			    (yyval.insptr)->constant.count=(yyvsp[0].stack).count;
			    (yyval.insptr)->constant.flags=(yyvsp[0].stack).flags;
			}
#line 5895 "csqpy.c" /* yacc.c:1646  */
    break;

  case 392:
#line 2629 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).count=(yyvsp[-2].stack).count+1;
				    (yyval.stack).flags=(yyvsp[-2].stack).flags|(yyvsp[0].stack).flags;
				}
#line 5904 "csqpy.c" /* yacc.c:1646  */
    break;

  case 393:
#line 2633 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).count=1;
				    (yyval.stack).flags|=(yyvsp[0].stack).flags;
				}
#line 5913 "csqpy.c" /* yacc.c:1646  */
    break;

  case 394:
#line 2638 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).flags=0;
				}
#line 5921 "csqpy.c" /* yacc.c:1646  */
    break;

  case 395:
#line 2641 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=(yyvsp[-1].fntok)->tl_func;
				    i->constant.flags|=(yyvsp[0].stack).flags;
				    (yyval.stack).flags=EF_VARIABLELIST;
				}
#line 5935 "csqpy.c" /* yacc.c:1646  */
    break;

  case 396:
#line 2650 "csqpy.y" /* yacc.c:1646  */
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
#line 5951 "csqpy.c" /* yacc.c:1646  */
    break;

  case 397:
#line 2661 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;
	
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    fgw_move(i, &(yyvsp[-2].instr), sizeof(instruction_t));
				}
#line 5963 "csqpy.c" /* yacc.c:1646  */
    break;

  case 398:
#line 2667 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;
	
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_varlist;
				    if (pstate->parseroptions & SAFECOPYHACK)
					 i->flags|=RT_SAFECOPY;
				    (yyval.stack).flags=EF_VARIABLELIST;
				}
#line 5978 "csqpy.c" /* yacc.c:1646  */
    break;

  case 399:
#line 2677 "csqpy.y" /* yacc.c:1646  */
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
#line 6016 "csqpy.c" /* yacc.c:1646  */
    break;

  case 400:
#line 2710 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_to;
				    (yyval.stack).flags=EF_VARIABLELIST;
				}
#line 6029 "csqpy.c" /* yacc.c:1646  */
    break;

  case 401:
#line 2719 "csqpy.y" /* yacc.c:1646  */
    {
				    if ((yyvsp[0].insptr)->constant.count && (yyvsp[-1].fntok)->tl_parmcount==0)
					FAIL(RC_WACNT)
				    if ((yyvsp[-1].fntok)->tl_parmcount>0)
					(yyvsp[0].insptr)->constant.val.intvalue=(yyvsp[-1].fntok)->tl_parmcount;
				    (yyval.fntok)=(yyvsp[-1].fntok);
				}
#line 6041 "csqpy.c" /* yacc.c:1646  */
    break;

  case 402:
#line 2726 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				    (yyval.fntok)=(yyvsp[0].fntok);
				}
#line 6054 "csqpy.c" /* yacc.c:1646  */
    break;

  case 403:
#line 2735 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).flags=0;
				}
#line 6062 "csqpy.c" /* yacc.c:1646  */
    break;

  case 404:
#line 2738 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).flags=EF_FUNCHASH;
				}
#line 6070 "csqpy.c" /* yacc.c:1646  */
    break;

  case 405:
#line 2742 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_IN;
				}
#line 6078 "csqpy.c" /* yacc.c:1646  */
    break;

  case 406:
#line 2745 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_IN;
				}
#line 6086 "csqpy.c" /* yacc.c:1646  */
    break;

  case 407:
#line 2749 "csqpy.y" /* yacc.c:1646  */
    {
				    parsestack_t p;
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    p.type=~KW_IN;
				    p.instr=i;
				    fgw_stackpush(&pstate->parsestack, (char *) &p);
				}
#line 6101 "csqpy.c" /* yacc.c:1646  */
    break;

  case 408:
#line 2759 "csqpy.y" /* yacc.c:1646  */
    {
				    parsestack_t p;
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    p.type=~KW_IN;
				    p.instr=i;
				    fgw_stackpush(&pstate->parsestack, (char *) &p);
				}
#line 6116 "csqpy.c" /* yacc.c:1646  */
    break;

  case 409:
#line 2770 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_BETWEEN;
				}
#line 6124 "csqpy.c" /* yacc.c:1646  */
    break;

  case 410:
#line 2773 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_BETWEEN;
				}
#line 6132 "csqpy.c" /* yacc.c:1646  */
    break;

  case 411:
#line 2777 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_MATCHES;
				}
#line 6140 "csqpy.c" /* yacc.c:1646  */
    break;

  case 412:
#line 2780 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_MATCHES;
				}
#line 6148 "csqpy.c" /* yacc.c:1646  */
    break;

  case 413:
#line 2784 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_LIKE;
				}
#line 6156 "csqpy.c" /* yacc.c:1646  */
    break;

  case 414:
#line 2787 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_LIKE;
				}
#line 6164 "csqpy.c" /* yacc.c:1646  */
    break;

  case 415:
#line 2791 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_REGEXP;
				}
#line 6172 "csqpy.c" /* yacc.c:1646  */
    break;

  case 416:
#line 2794 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_REGEXP;
				}
#line 6180 "csqpy.c" /* yacc.c:1646  */
    break;

  case 418:
#line 2799 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_constant;
				    i->constant.type=CSTRINGTYPE;
				    i->constant.flags|=EF_NOTONTSS;
				    i->constant.val.string="\\";
				}
#line 6195 "csqpy.c" /* yacc.c:1646  */
    break;

  case 419:
#line 2816 "csqpy.y" /* yacc.c:1646  */
    {
				    if (yychar==TOK_ERROR)
					YYERROR;
				}
#line 6204 "csqpy.c" /* yacc.c:1646  */
    break;

  case 420:
#line 2823 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.tstart)=pstate->tokstart;

/* hack alert - we want the parsing to terminate, but we don't want to accept yet
   hence we fool the parser into thinking that the input has ended */
				    yychar=0;
				    DRAIN_STMT;
				}
#line 6217 "csqpy.c" /* yacc.c:1646  */
    break;


#line 6221 "csqpy.c" /* yacc.c:1646  */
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
#line 2831 "csqpy.y" /* yacc.c:1906  */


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

#ifdef HAS_DTFMT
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
	else if (c=='\"' && (delimident || (dir==PD_IDENT)))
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
