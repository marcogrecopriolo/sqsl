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
    KW_ESAC = 296,
    KW_THEN = 297,
    KW_DO = 298,
    KW_DONE = 299,
    KW_C_END = 300,
    KW_CONTINUE = 301,
    KW_BREAK = 302,
    KW_EXIT = 303,
    KW_DISPLAY = 304,
    KW_LET = 305,
    KW_DISPOSE = 306,
    KW_INVOKE = 307,
    KW_STORE = 308,
    KW_LOAD = 309,
    KW_UNLOAD = 310,
    KW_WHENEVER = 311,
    KW_PIPE = 312,
    KW_APPEND = 313,
    KW_OUTPUT = 314,
    KW_WRITE = 315,
    KW_INPUT = 316,
    KW_READ = 317,
    KW_WIDTH = 318,
    KW_REJECT = 319,
    KW_BLOCKSIZE = 320,
    KW_DELETE = 321,
    KW_UPDATE = 322,
    KW_CREATE = 323,
    KW_PREPARE = 324,
    KW_FREE = 325,
    KW_CONNECT = 326,
    KW_DISCONNECT = 327,
    KW_S_SET = 328,
    KW_CONNECTION = 329,
    KW_AS = 330,
    KW_USER = 331,
    KW_SOURCE = 332,
    KW_CURSOR = 333,
    KW_WITH = 334,
    KW_HOLD = 335,
    KW_SQLTOK = 336,
    KW_PROCEDURE = 337,
    KW_FUNCTION = 338,
    KW_ERROR = 339,
    KW_LOG = 340,
    KW_STOP = 341,
    KW_DEFAULT = 342,
    KW_PLAIN = 343,
    KW_HTML = 344,
    KW_RETURNING = 345,
    KW_IN = 346,
    KW_AGGREGATE = 347,
    KW_AUTOCOMMIT = 348,
    KW_PATTERN = 349,
    KW_EXTRACTOR = 350,
    KW_FROM = 351,
    KW_TO = 352,
    KW_BY = 353,
    KW_DELIMITER = 354,
    KW_BRIEF = 355,
    KW_VERTICAL = 356,
    KW_FULL = 357,
    KW_DELIMITED = 358,
    KW_REGEXP = 359,
    KW_HEADERS = 360,
    KW_REPEAT = 361,
    KW_TEMP = 362,
    KW_SCRATCH = 363,
    KW_EXTERNAL = 364,
    KW_SPLIT = 365,
    KW_COUNT = 366,
    KW_COLUMN = 367,
    KW_PICTURE = 368,
    KW_CASE = 369,
    KW_WHEN = 370,
    KW_IS = 371,
    KW_NULLVALUE = 372,
    KW_BETWEEN = 373,
    KW_MATCHES = 374,
    KW_LIKE = 375,
    KW_ESCAPE = 376,
    KW_KWCAST = 377,
    KW_TYPEINT = 378,
    KW_TYPEFLOAT = 379,
    KW_TYPEDEC = 380,
    KW_TYPEMONEY = 381,
    KW_TYPEDTIME = 382,
    KW_TYPEINTVL = 383,
    KW_TYPEDATE = 384,
    KW_TYPESTRING = 385,
    KW_TYPEBYTE = 386,
    KW_YEAR = 387,
    KW_MONTH = 388,
    KW_DAY = 389,
    KW_HOUR = 390,
    KW_MINUTE = 391,
    KW_SECOND = 392,
    KW_FRACTION = 393,
    KW_ASSIGN = 394,
    KW_OR = 395,
    KW_AND = 396,
    KW_EQ = 397,
    KW_NEQ = 398,
    KW_LEQ = 399,
    KW_GEQ = 400,
    KW_NOT = 401,
    KW_DPIPE = 402,
    KW_OPCAST = 403,
    KW_NEG = 404,
    KW_PLUS = 405,
    KW_UNITS = 406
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

#line 470 "csqpy.c" /* yacc.c:355  */
};

typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE csqpylval;

int csqpyparse (void);



/* Copy the second part of user declarations.  */

#line 487 "csqpy.c" /* yacc.c:358  */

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
#define YYLAST   1672

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  167
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  200
/* YYNRULES -- Number of rules.  */
#define YYNRULES  436
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  834

/* YYTRANSLATE[YYX] -- Symbol number corresponding to YYX as returned
   by yylex, with out-of-bounds checking.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   406

#define YYTRANSLATE(YYX)                                                \
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, without out-of-bounds checking.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,   159,     2,     2,     2,
     161,   162,   153,   152,   160,   151,   163,   154,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,   164,     2,
     145,   142,   147,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,   165,     2,   166,     2,     2,     2,     2,     2,     2,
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
     135,   136,   137,   138,   139,   140,   141,   143,   144,   146,
     148,   149,   150,   155,   156,   157,   158
};

#if YYDEBUG
  /* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   294,   294,   294,   306,   318,   330,   342,   342,   351,
     351,   376,   390,   390,   416,   416,   442,   443,   443,   479,
     485,   485,   503,   527,   527,   540,   541,   546,   546,   597,
     630,   638,   630,   642,   650,   642,   654,   654,   664,   674,
     684,   684,   701,   701,   711,   712,   713,   714,   715,   716,
     718,   719,   721,   722,   724,   725,   730,   738,   730,   743,
     743,   759,   759,   763,   772,   783,   763,   793,   795,   803,
     793,   811,   811,   815,   815,   819,   819,   824,   825,   827,
     828,   835,   838,   840,   844,   845,   849,   853,   864,   868,
     870,   873,   875,   876,   882,   886,   890,   899,   899,   905,
     906,   907,   911,   912,   916,   917,   918,   919,   934,   949,
     953,   957,   959,   960,   964,   968,   972,   976,   981,   983,
     990,   997,  1005,  1010,  1012,  1013,  1015,  1016,  1018,  1019,
    1021,  1046,  1063,  1081,  1082,  1084,  1085,  1087,  1088,  1090,
    1091,  1093,  1094,  1096,  1100,  1108,  1109,  1117,  1117,  1124,
    1130,  1131,  1132,  1133,  1136,  1138,  1139,  1146,  1147,  1148,
    1150,  1152,  1153,  1153,  1164,  1165,  1167,  1168,  1170,  1170,
    1187,  1189,  1190,  1192,  1193,  1195,  1196,  1198,  1198,  1216,
    1217,  1219,  1220,  1222,  1231,  1241,  1242,  1248,  1249,  1256,
    1256,  1272,  1280,  1280,  1288,  1295,  1295,  1310,  1327,  1327,
    1343,  1351,  1359,  1351,  1374,  1376,  1379,  1382,  1385,  1388,
    1392,  1393,  1403,  1411,  1421,  1421,  1428,  1432,  1437,  1440,
    1440,  1451,  1461,  1461,  1477,  1489,  1499,  1504,  1504,  1522,
    1522,  1532,  1544,  1545,  1546,  1548,  1549,  1558,  1559,  1560,
    1562,  1563,  1564,  1566,  1572,  1573,  1573,  1590,  1597,  1616,
    1616,  1618,  1618,  1621,  1622,  1622,  1637,  1640,  1646,  1650,
    1650,  1657,  1657,  1666,  1667,  1669,  1677,  1679,  1686,  1687,
    1693,  1715,  1718,  1738,  1741,  1744,  1748,  1750,  1751,  1753,
    1766,  1777,  1779,  1790,  1792,  1794,  1795,  1804,  1805,  1817,
    1818,  1823,  1824,  1836,  1847,  1857,  1871,  1880,  1880,  1900,
    1907,  1914,  1921,  1928,  1935,  1942,  1942,  1953,  1953,  1964,
    1964,  1975,  1981,  1987,  2000,  2001,  2018,  2029,  2030,  2035,
    2035,  2063,  2071,  2079,  2087,  2099,  2106,  2113,  2120,  2129,
    2136,  2143,  2150,  2157,  2164,  2171,  2173,  2177,  2181,  2186,
    2191,  2195,  2201,  2207,  2211,  2216,  2224,  2265,  2271,  2315,
    2352,  2357,  2367,  2380,  2393,  2402,  2411,  2419,  2432,  2443,
    2443,  2468,  2468,  2492,  2493,  2495,  2503,  2504,  2506,  2511,
    2516,  2520,  2523,  2527,  2532,  2541,  2545,  2553,  2556,  2560,
    2563,  2567,  2570,  2595,  2598,  2601,  2604,  2607,  2610,  2614,
    2615,  2617,  2618,  2620,  2621,  2623,  2623,  2648,  2648,  2656,
    2656,  2681,  2682,  2691,  2694,  2698,  2699,  2701,  2709,  2713,
    2718,  2721,  2730,  2741,  2741,  2757,  2790,  2799,  2806,  2815,
    2818,  2822,  2825,  2829,  2839,  2850,  2853,  2857,  2860,  2864,
    2867,  2871,  2874,  2878,  2879,  2896,  2903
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
  "KW_FI", "KW_ESAC", "KW_THEN", "KW_DO", "KW_DONE", "KW_C_END",
  "KW_CONTINUE", "KW_BREAK", "KW_EXIT", "KW_DISPLAY", "KW_LET",
  "KW_DISPOSE", "KW_INVOKE", "KW_STORE", "KW_LOAD", "KW_UNLOAD",
  "KW_WHENEVER", "KW_PIPE", "KW_APPEND", "KW_OUTPUT", "KW_WRITE",
  "KW_INPUT", "KW_READ", "KW_WIDTH", "KW_REJECT", "KW_BLOCKSIZE",
  "KW_DELETE", "KW_UPDATE", "KW_CREATE", "KW_PREPARE", "KW_FREE",
  "KW_CONNECT", "KW_DISCONNECT", "KW_S_SET", "KW_CONNECTION", "KW_AS",
  "KW_USER", "KW_SOURCE", "KW_CURSOR", "KW_WITH", "KW_HOLD", "KW_SQLTOK",
  "KW_PROCEDURE", "KW_FUNCTION", "KW_ERROR", "KW_LOG", "KW_STOP",
  "KW_DEFAULT", "KW_PLAIN", "KW_HTML", "KW_RETURNING", "KW_IN",
  "KW_AGGREGATE", "KW_AUTOCOMMIT", "KW_PATTERN", "KW_EXTRACTOR", "KW_FROM",
  "KW_TO", "KW_BY", "KW_DELIMITER", "KW_BRIEF", "KW_VERTICAL", "KW_FULL",
  "KW_DELIMITED", "KW_REGEXP", "KW_HEADERS", "KW_REPEAT", "KW_TEMP",
  "KW_SCRATCH", "KW_EXTERNAL", "KW_SPLIT", "KW_COUNT", "KW_COLUMN",
  "KW_PICTURE", "KW_CASE", "KW_WHEN", "KW_IS", "KW_NULLVALUE",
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
  "$@13", "$@14", "$@15", "$@16", "done", "elif", "endif", "endcase",
  "ctrl", "$@17", "$@18", "$@19", "$@20", "$@21", "$@22", "$@23", "$@24",
  "$@25", "$@26", "$@27", "$@28", "$@29", "do", "then", "lastok",
  "lastok1", "fselect", "fsel1", "cursor", "whold", "plain", "$@30",
  "output", "append", "input", "input1", "outfmt", "errcl", "del",
  "exitcl", "connect", "as", "user", "conopt", "con", "con1", "src", "sql",
  "$@31", "psql", "sql1", "select", "destcl", "aggcl", "$@32", "agglst",
  "aglst1", "agasn1", "$@33", "aggas1", "aglst2", "agasn2", "aggas2",
  "$@34", "aggas3", "aggas4", "aggas5", "aggas6", "plainsub", "$@35",
  "assign", "$@36", "assign2", "$@37", "$@38", "$@39", "$@40", "assign3",
  "assign4", "funcl", "retcl", "retlist", "$@41", "retl1", "retl2", "$@42",
  "$@43", "alist", "intocl", "dstcl", "$@44", "dstcl1", "$@45", "dstcl2",
  "dstcl3", "sql2", "dml", "newstcl", "into", "$@46", "tmpcon", "usingres",
  "$@47", "usingagg", "$@48", "using", "$@49", "format", "ftype", "@50",
  "@51", "ftype1", "fspec", "headers", "pattern", "patcl", "pat1", "pdel",
  "pdel1", "pdel2", "delesc", "rdel", "reject", "reject1", "reject2",
  "t_aexp", "t_exp", "$@52", "$@53", "$@54", "$@55", "t_exp1", "t_exp2",
  "t_bexp", "$@56", "typecl", "ovarcl", "ovarcl1", "ivarcl", "dvarcl",
  "ivarcl1", "funcl1", "$@57", "$@58", "fncl1", "countcl", "optempty",
  "flist", "rangecl", "qualcl", "castql", "unitcls", "unitcle", "fractcl",
  "unitcl", "casecl", "olcase", "obcase", "lcase", "$@59", "lelse", "$@60",
  "bcase", "$@61", "elsecl", "nullcl", "eqcl", "t_elstc", "t_elist",
  "t_elst1", "$@62", "t_elst2", "t_elst3", "incl", "inlist", "betweencl",
  "mrexcl", "lrexcl", "rrexcl", "escape", "_empty_", "draincl", YY_NULLPTR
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
     395,   396,    61,   397,   398,    60,   399,    62,   400,   401,
     402,    45,    43,    42,    47,   403,   404,   405,   406,    36,
      44,    40,    41,    46,    58,    91,    93
};
# endif

#define YYPACT_NINF -601

#define yypact_value_is_default(Yystate) \
  (!!((Yystate) == (-601)))

#define YYTABLE_NINF -436

#define yytable_value_is_error(Yytable_value) \
  (!!((Yytable_value) == (-436)))

  /* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
     STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     254,  -601,   889,    32,    32,    31,    65,   980,  -601,    53,
    -601,  -601,  -101,   -95,   -73,  -601,   -35,   -35,   980,  -601,
      18,  -601,  -601,    20,   980,  1299,  1299,    14,   980,   -48,
    1386,  -601,  -601,  -601,   -17,   -11,  -601,  -101,    49,  -601,
       3,  -601,    29,    74,  -601,  -601,  -601,  -601,  -601,  -601,
    -601,   106,   172,  -601,    72,    53,   -95,    90,   889,   176,
      33,  -601,   873,  -601,  -601,  1299,   889,   618,    64,  -601,
    -601,  -601,   -18,  1299,  1069,  1299,  -601,  1299,    75,    75,
      74,  -601,  -601,    90,  1321,    76,   980,   980,   980,  -601,
    -601,   122,  1299,   -66,  -601,  -601,  -601,  -601,  -601,  1299,
    1299,  1299,  1299,  1299,   267,  1299,  1299,  1299,  1299,  1299,
    -601,  -601,  1299,  -601,  1299,  1299,  1299,  1299,  1299,  -601,
     -91,  -601,    27,   889,    83,  -601,  -601,  -601,   442,   221,
     221,   229,   234,   158,   247,   158,  -601,  1557,  -601,   -21,
    -101,  -601,   102,   288,    -1,  -601,  -601,  -601,  -601,  -601,
    -601,  -601,  -601,   169,  -601,  -601,  -601,   901,   274,  -601,
     503,   980,   547,   292,    15,  -601,   485,   571,  -601,  -601,
      90,   156,  -601,  -601,   960,  -601,   183,  -601,  1127,  1127,
    1127,  1127,  1127,  -601,   184,  -601,  -601,  -601,   374,   159,
     159,   -60,   -60,   996,   678,  1127,   145,   816,  1334,  1334,
    1127,   130,  -601,  -601,    74,   154,   166,   182,  -601,   889,
     980,  -601,  -601,  -601,  -601,  -601,  -601,  -601,  -601,   817,
     178,   192,  -601,  -601,  -601,  -601,  -601,  -601,  -601,  -601,
    -601,  -601,  -601,   221,  -601,    87,  -601,  -601,  -601,    73,
    -601,  -601,   290,  1571,   293,  -601,   318,   334,  -601,  -601,
    -601,  -601,  -601,   678,   265,   264,  -601,  1127,   206,  -601,
      90,  1299,   257,  -601,  -601,  1299,  -601,  -601,  -601,  -601,
    -601,  -601,  -601,  -601,  -601,  -601,   618,   618,  -601,  -601,
    -601,  -601,   213,  -601,  -601,   980,  1299,  1299,  -601,  -601,
    -601,  1299,  -601,   889,  -601,  -601,  -601,  -601,   218,     3,
      90,  -601,    35,   996,  -601,  -601,   980,  -601,  -601,  -601,
    -601,  -601,  -601,  -601,  -601,  -601,  -601,  -601,  -601,  -601,
    -601,  -601,   889,    32,   250,   980,  1299,   346,   980,  1052,
    -601,  -601,   300,   302,  -601,   889,   359,   370,   980,  -601,
      32,   384,   235,   889,   303,   301,   319,   165,   315,    45,
     322,   324,   328,  -601,  -601,    32,  1299,   331,  1140,   355,
    -601,   347,  -601,  -601,   342,  -601,  -601,  -601,  -601,   342,
     410,   362,  -601,  -601,  -601,   980,  -601,  -601,   618,  -601,
    1299,  -601,   316,  -601,  -601,   351,   440,   411,  1127,  -601,
    -601,   415,  1127,   996,  -601,   358,  -601,  -601,   448,  -601,
    -601,    90,    67,  1127,  1127,   239,   299,  -601,   320,    74,
     305,  -601,  -601,   311,   306,  -601,   326,  1299,    90,  -601,
    -601,  -601,   362,   362,  -601,  -601,   428,  -601,   391,  -601,
     342,    89,   -13,    19,  -601,    44,  -601,    25,  -601,   465,
    -601,  1299,   465,  -601,  -601,  -601,   452,    90,  -601,  -601,
    -601,   453,   317,  -101,   397,  -601,   486,  1299,  1299,    -4,
    1299,  1299,  1220,   181,  1299,  1299,  1299,  1299,  1299,   400,
    1042,  1232,   416,   477,  1127,  1140,   465,   406,  -601,  -601,
      59,  -601,   215,  -601,  -601,  1232,   480,  -601,   465,    44,
    -601,  1127,  1299,  -601,  -601,  1299,  -601,  -601,  -601,  1299,
     464,  -601,   345,   678,   353,   980,  -601,  -601,  -601,  -601,
      33,    35,  -601,   -81,   980,  1127,  -601,   483,  -601,  -601,
    -601,   221,  -601,   418,  -601,  1299,   465,   505,   438,   423,
     441,  -601,   515,  -601,   215,  -601,  -601,   221,  -601,  -601,
     889,   221,  -601,  -601,   465,  -601,   362,  -601,   465,  1127,
     362,   397,  -601,   889,  -601,  -601,  -601,  -601,  -601,  -601,
    -601,   719,   719,  -601,  -601,   506,  1127,  1343,  -601,   509,
    1127,  -601,  -601,   511,  1367,  1395,  1410,  1127,  1127,  -601,
    -601,  -601,   416,  1127,   518,  -601,  -601,  -601,   513,  -601,
    1299,   104,  -601,  -601,   113,   533,  -601,   481,  -601,  -601,
    -601,  -601,   221,  1127,  1127,  1127,  1299,  -601,  -601,  -601,
      90,   889,  -601,   996,  -601,  -601,    90,  -601,  -601,   889,
     465,    54,   362,   533,   468,  -601,   465,   481,  -601,    32,
    -601,  -601,  -601,  -601,  -601,   889,  -601,   362,   465,  -601,
    -601,   533,  -601,  -601,  1299,  -601,  -601,  -601,  -601,  -601,
    -601,  -601,  -601,  -601,  -601,   615,   469,  -601,  -601,  1429,
     980,   980,  -601,   388,  -601,    47,  -601,  -601,  -601,  -601,
    -601,  1247,  -601,  -601,  -601,   248,   524,  -601,   454,  -601,
     489,  -601,  -601,  1127,  -601,  -601,   889,  -601,   507,   362,
    -601,  -601,   507,   525,   362,  -601,  -601,   398,   549,  -601,
    -601,  -601,  -601,   342,   534,  1127,  -601,   482,  -601,  -601,
    -601,  -601,  1299,   491,  -601,  -601,   519,   403,    17,  -601,
    -601,  -601,  1127,   478,   465,   362,  -601,  -601,  -601,  -601,
    -601,  -601,  -601,  1299,  1299,  -601,  -601,  -601,   408,  -601,
     221,  -601,   221,  -601,  -601,  -601,  -601,    32,  -601,  -601,
    -601,  -601,   362,   465,  1127,  1299,   537,  -601,  -601,  -601,
    -601,  1299,   550,  -601,  -601,  -601,  1299,  1299,  1127,  1127,
    -601,  -601,  -601,  -601,    32,   412,   342,  -601,    70,  -601,
    -601,  -601,   535,   241,    23,  1127,  -601,   265,  1127,  -601,
     227,  -601,  -601,   221,    32,   505,  1299,   241,  -601,  -601,
     435,  -601,  -601,   291,  -601,  -601,  -601,  -601,  -601,  -601,
     889,   472,  -601,  -601,  -601,  -601,  -601,   221,   533,  1127,
    -601,  -601,  -601,  -601,  -601,   889,  -601,  -601,   553,  -601,
    -601,  -601,  -601,  -601
};

  /* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
     Performed when YYTABLE does not specify something else to do.  Zero
     means the default is an error.  */
static const yytype_uint16 yydefact[] =
{
       7,     2,     0,     0,     0,     0,    17,     0,   315,   435,
     364,   363,   435,   418,     0,   359,   435,   435,     0,   365,
       0,   297,   292,     0,     0,     0,     0,     0,     0,   410,
     290,   291,   313,   289,   316,     0,   294,   435,     0,     4,
     407,   409,   435,   435,   347,     5,   345,     6,   192,     1,
      16,     0,     0,     8,    23,   435,     0,     3,     0,     0,
     348,   350,     0,   417,   368,     0,     0,   435,     0,   353,
     366,   352,     0,     0,     0,     0,   327,     0,   311,   312,
     435,   317,   316,     0,   290,   289,     0,     0,     0,   296,
     421,     0,     0,     0,   425,   427,   429,   405,   406,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     307,   305,     0,   319,     0,     0,     0,     0,     0,   293,
       0,   358,     0,     0,     0,   411,   419,   346,     0,   435,
     435,     0,     0,     0,     0,     0,    18,    42,   348,     0,
     435,   369,     0,     0,     0,   383,   384,   385,   386,   387,
     388,   378,   360,     0,   377,   373,   367,     0,     0,   415,
       0,     0,     0,     0,   435,   394,     0,     0,   314,   335,
     416,   325,   326,   431,   300,   403,     0,   328,   330,   332,
     331,   334,   333,   422,     0,   426,   428,   430,   299,   302,
     301,   303,   304,     0,     0,   329,     0,     0,   435,   435,
     324,     0,   412,   413,   435,     0,     0,     0,   408,     0,
       0,   209,   206,   205,   207,   208,   204,   214,   193,     0,
       0,     0,    82,    12,    81,    14,    11,     9,    26,    25,
      20,    19,   436,   435,    50,   435,    52,    54,    44,     0,
      33,    24,     0,   435,     0,    30,     0,     0,   351,   357,
     370,   295,   361,     0,   435,     0,   271,   273,     0,   318,
     399,     0,   397,   392,   298,     0,   393,   390,   402,   309,
     404,   432,   336,   337,   338,   339,   435,   435,   340,   343,
     344,   308,   435,   306,   379,     0,     0,     0,   322,   434,
     323,     0,   371,     0,   349,   356,   354,   355,     0,   224,
     194,   201,     0,     0,   195,   198,     0,   435,   435,   243,
     243,    22,    40,    51,    36,    45,    46,    47,    48,    49,
      53,    55,     0,     0,   243,     0,     0,     0,     0,   435,
      28,   240,   243,   243,   243,     0,     0,     0,   435,   243,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   242,   241,     0,     0,     0,     0,     0,
     243,     0,    43,    99,   435,   243,   104,   105,   145,   435,
       0,   435,   243,   111,    29,     0,    38,    39,   435,   374,
       0,   274,   435,   277,   279,   435,     0,     0,   395,   391,
     389,   435,   401,     0,   341,     0,   375,   342,     0,   380,
     381,   424,     0,   321,   433,     0,     0,   420,     0,   435,
     215,   217,   218,   345,     0,   197,     0,     0,   200,    13,
      83,    15,   435,   435,   435,   435,   435,    56,   243,   243,
     435,   435,   435,     0,    67,   435,    73,   435,   243,   435,
     243,     0,   435,   189,    95,    94,     0,   129,   128,    97,
     187,     0,     0,   435,   435,   210,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   435,     0,   142,     0,   435,     0,   162,   102,
     227,   161,     0,   155,   110,     0,     0,   247,   435,   435,
     362,   278,     0,   276,   280,     0,   275,   282,   272,     0,
       0,   398,     0,     0,     0,     0,   320,   372,   414,   202,
     346,     0,   219,     0,     0,   199,    10,     0,    41,    37,
      80,   435,    79,     0,   243,     0,   435,   435,     0,     0,
       0,    84,     0,    91,     0,    93,    78,   435,    77,    63,
       0,   435,   435,    75,   435,   254,   435,   253,   435,   147,
     435,   435,   109,     0,    96,   211,   214,   188,   212,   214,
     191,   435,   435,   124,   125,     0,   120,     0,   116,     0,
     117,   122,   123,     0,     0,     0,     0,   119,   121,   243,
     149,   139,   435,   140,     0,   141,   143,   132,     0,   239,
       0,     0,   245,   160,     0,   435,   244,   435,   270,   248,
     156,   237,   435,   281,   283,   400,     0,   310,   376,   382,
     423,     0,   216,     0,   221,   222,   196,    21,    34,     0,
     435,   435,   435,   435,   435,    92,   435,   435,    61,     0,
      68,    71,    74,   435,   238,     0,   157,   435,   435,   159,
     190,   435,   213,   225,     0,   107,   127,   108,   106,   114,
     112,   100,   101,   113,   115,     0,   435,   144,   131,     0,
       0,     0,   163,   164,   167,   165,   174,   176,   170,   214,
     232,     0,   234,   251,   229,     0,     0,   256,     0,   118,
     435,   285,    31,   396,   203,   220,     0,   435,   435,   435,
      87,    86,   435,     0,   435,    89,   435,     0,     0,   435,
      76,   255,   158,   435,     0,   126,   150,     0,   152,   154,
     249,   153,     0,   435,   133,   103,   289,   289,     0,   173,
     246,   233,   231,   435,   435,   435,   258,   264,   263,   261,
     257,   259,   226,     0,     0,   284,   287,   435,     0,    35,
     435,    85,   435,    90,    88,    62,    64,     0,    72,   148,
      98,   151,   435,   435,   134,     0,   436,   135,   177,   168,
     166,     0,     0,   235,   252,   230,   435,   435,   286,   288,
      32,   223,    57,    59,     0,     0,   435,   250,     0,   137,
     130,   138,   435,   435,   435,   236,   228,   435,   266,   265,
     435,   435,   435,   435,     0,   435,     0,   435,   175,   179,
       0,   178,   182,     0,   181,   185,   169,   172,   171,   262,
       0,     0,   260,   267,    58,    60,    65,   435,   435,   136,
     180,   186,   184,   183,   268,     0,   435,    69,     0,   269,
      66,   435,   146,    70
};

  /* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -601,  -601,  -601,  -601,  -601,  -601,  -601,  -601,  -601,  -601,
    -601,  -601,   444,  -601,  -601,  -601,  -601,  -601,  -601,  -601,
    -601,  -601,  -601,  -601,  -601,  -601,  -601,  -601,  -601,  -601,
    -601,  -601,  -601,  -601,  -601,  -601,  -601,  -601,  -601,  -601,
    -577,  -376,   -90,  -223,  -601,  -601,  -601,   -44,  -601,  -601,
    -601,  -601,  -601,   151,  -601,  -601,    21,  -601,  -601,  -601,
    -601,  -601,   100,   112,    24,  -601,  -601,  -601,  -601,  -601,
    -349,  -415,  -601,  -601,  -601,  -119,  -601,  -601,  -601,   -65,
    -601,  -601,  -601,  -196,  -175,  -601,  -237,  -601,     5,  -601,
    -601,  -601,  -601,  -601,  -601,  -601,  -601,  -601,    95,  -511,
    -601,  -601,    99,  -601,  -601,  -279,  -601,  -601,  -601,  -601,
    -601,  -601,  -601,  -601,   -32,   495,  -506,  -601,  -386,  -601,
    -601,  -601,  -601,  -423,  -601,  -600,  -601,  -601,  -601,  -601,
    -142,  -601,    92,   555,  -601,  -146,  -601,  -220,  -601,  -601,
      22,  -601,  -601,    50,   383,  -601,  -601,  -601,  -601,   624,
      13,   -27,  -601,  -207,     2,     0,   632,  -109,     9,   321,
    -601,  -601,  -601,  -601,   647,   -26,   538,   289,   395,    88,
    -229,  -601,  -172,  -601,  -601,  -601,   413,  -601,  -601,  -601,
     504,  -601,   282,  -601,  -601,   -30,   -56,   554,  -601,  -601,
    -601,  -601,  -601,  -601,  -601,  -601,  -601,   487,    -9,   -80
};

  /* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     5,     7,     6,    53,   309,   307,   308,    54,   136,
     310,   137,   230,   241,   242,   375,   737,   322,   687,   425,
     424,   243,   244,   245,   246,   247,   330,   523,   791,   792,
     696,   629,   774,   826,   540,   698,   831,   699,   542,   633,
     537,   521,   223,   419,   430,   531,   532,   533,   362,   553,
     363,   569,   364,   365,   573,   565,   645,   446,   366,   713,
     756,   780,   582,   473,   585,   367,   638,   710,   368,   369,
     479,   480,   591,   662,   663,   664,   784,   806,   665,   666,
     782,   783,   798,   801,   802,   803,   667,   551,   668,   128,
     218,   416,   417,   408,   611,   219,   220,   454,   557,   301,
     302,   410,   411,   613,   686,   298,   560,   593,   594,   673,
     725,   674,   762,   371,   372,   422,   595,   669,   486,   752,
     753,   723,   724,   546,   635,   676,   730,   767,   766,   731,
     787,   812,   597,   598,   256,   381,   382,   383,   493,   496,
     679,   680,   735,    29,    30,    74,   194,   193,   393,    31,
      32,    33,   196,   281,   412,    46,    34,    35,   138,    36,
      67,   378,    37,    38,    69,    63,   119,   152,   394,   153,
     283,   399,   154,   163,   262,   164,   263,   500,   390,   391,
     165,   387,   267,   177,   112,    39,    40,    41,   293,    42,
     125,   113,   402,   114,   115,   116,   117,   288,   224,   311
};

  /* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
     positive, shift that token.  If negative, reduce the rule whose
     number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      61,    85,   139,    64,    48,    45,   370,    70,    70,    47,
     144,   121,   304,   207,   406,   527,    44,    44,    60,   550,
     483,   623,   284,   692,   379,     8,    80,   539,    64,    43,
     536,    49,   142,   126,    61,    43,   516,   517,    89,   204,
     225,   704,   563,   205,    43,   642,    61,   409,   643,    86,
     222,   175,   127,   589,   265,   463,   443,    57,   155,   541,
      62,   335,   202,   545,   456,   601,    65,   592,    72,  -435,
     203,    61,   614,    89,    76,   133,   157,   158,    83,   796,
     615,   284,   564,   176,  -435,   421,   520,   800,    66,    89,
      50,    51,    87,    88,    52,   110,   415,   340,   111,   342,
     343,   528,   134,   622,   315,   316,   317,   318,   464,   319,
     320,   740,   222,   602,   249,   742,    43,   670,   335,   671,
     672,   634,    87,    88,   313,   637,    68,    87,    88,    20,
     161,    64,    92,   129,   130,    20,   170,   171,   172,   123,
     135,   248,   465,   312,    20,   314,   529,    20,   118,    89,
     351,   352,   120,   299,   340,   268,   342,   343,   720,   123,
     636,   252,   660,   123,   639,    87,    88,    92,   530,   105,
     106,   107,   108,   109,   110,    77,    27,   111,   661,    73,
     206,    75,    27,    92,    87,    88,   502,   321,   140,   289,
     289,    27,   124,   414,    27,    61,  -349,   689,   690,   131,
     132,   518,   519,   694,   105,   106,   107,   108,   109,   110,
     122,   260,   111,   294,    58,   703,    20,    59,   828,   660,
     105,   106,   107,   108,   109,   110,   156,   505,   111,   506,
      87,    88,   451,   111,   373,    58,   691,   299,   169,   436,
     228,   229,   173,    92,   209,   384,   222,   452,    10,    11,
     453,   702,    14,    15,   226,   335,   428,   429,    89,   227,
     300,   460,   461,    27,   250,   661,   253,   396,   396,   571,
     572,    16,   231,   400,   608,     1,     2,     3,     4,   299,
     105,   106,   107,   108,   109,   110,   258,   299,   111,   818,
     291,   340,   426,   342,   343,   264,   292,    88,   420,   420,
     270,   764,   413,   741,   271,   800,   285,    89,   744,   157,
     158,    17,   108,   109,   110,    44,   295,   111,   374,   632,
     305,   323,   324,   325,   326,   427,   327,   328,   296,   448,
     777,   284,   810,   811,   306,   401,    44,   822,   823,   765,
      48,   646,   646,   376,   297,   450,    19,   543,   726,   727,
     728,   729,    92,    44,   749,   481,   418,   469,   183,   377,
     481,   795,   487,   380,   395,   395,   776,   385,    44,   155,
     386,   184,   261,   494,   398,   432,   497,   434,   435,   437,
     407,   438,   268,   440,   444,   185,   186,   187,   447,   105,
     106,   107,   108,   109,   110,   445,   204,   111,   458,   457,
      61,    92,   414,   459,   329,   507,   685,   738,    78,    79,
     700,    84,   462,   487,   487,   420,   420,   522,   510,   466,
     467,   481,   535,   538,   468,   489,   522,   555,   471,   475,
     547,   618,   477,   547,   478,   484,   485,   492,   105,   106,
     107,   108,   109,   110,    64,   558,   111,   628,   143,   495,
     251,   631,   498,   499,   265,   503,   160,   162,   166,   504,
     167,   508,   509,   586,   739,   511,   512,   547,   514,   513,
     520,   596,   524,   745,   545,   174,   748,   552,   554,   547,
     522,    59,   178,   179,   180,   181,   182,   556,   188,   189,
     190,   191,   192,   584,   559,   195,   579,   197,   198,   199,
     200,   201,   587,   590,    89,   600,   606,   607,   617,   619,
     630,   413,   682,   592,   770,   609,   624,   547,   596,   460,
     626,   625,    89,   641,    44,   106,   107,   108,   109,   110,
     657,   648,   111,   420,   650,   547,   651,   487,   658,   547,
     257,   487,   558,   675,   712,   678,   804,   530,   718,   732,
     536,   733,   384,   384,   734,   610,   743,   747,   746,   750,
     804,   758,   779,   751,   616,   759,    89,   755,   814,   815,
     771,   761,   794,   586,   797,   786,   821,   825,   832,   232,
     693,   684,   534,   647,   210,   599,   677,   588,   681,   688,
      89,    48,   211,   212,   213,   214,   215,   216,    92,   760,
     719,   820,   217,   830,    44,   701,   656,   118,   833,   807,
     612,   547,   547,   487,   677,   535,    92,   547,   681,   331,
     706,   707,   708,   711,   420,   790,   627,   159,   487,   547,
     299,   697,   677,   716,   717,   105,   106,   107,   108,   109,
     110,   809,    44,   111,   388,   269,   640,   714,   392,   695,
     772,    81,   773,   105,   106,   107,   108,   109,   110,    82,
      92,   111,   261,   455,    71,   259,   221,   490,   266,   403,
     404,   736,   397,   501,   405,   389,   781,   208,   420,   538,
     487,   353,   354,   538,    92,   487,   290,   420,     0,     0,
     420,     0,     0,     0,   481,     0,   709,   105,   106,   107,
     108,   109,   110,   816,   757,   111,     0,     0,     0,   433,
      83,    83,     0,     0,   763,   547,   487,     0,    48,     0,
       0,   105,   106,   107,   108,   109,   110,   827,   420,   111,
       0,    44,     0,   168,     0,     0,     0,     0,    89,   470,
       0,   474,     0,   487,   547,     0,     0,     0,     0,   775,
     145,   146,   147,   148,   149,   150,   151,   789,   789,     0,
      44,     0,     0,   491,     0,     0,     0,   481,     0,     0,
       0,     0,     0,   799,   805,   805,   793,     0,   384,     0,
     824,   813,   420,   420,    48,     0,   596,    44,   805,   808,
       0,     0,     0,     0,     0,   829,   817,    44,     0,     0,
     515,     0,     0,     0,     0,   423,     0,    44,     0,   677,
     145,   146,   147,   148,   149,   150,   282,   420,   644,   431,
       0,     0,   420,     0,   549,     0,     0,   439,   441,   442,
       0,     0,    92,     0,   449,    89,     0,     0,     0,     0,
     561,   562,     0,   566,   567,   570,     0,   574,   575,   576,
     577,   578,     0,     0,   583,   476,     0,     0,   474,     0,
     482,     0,     0,     0,     0,     0,     0,   488,   583,   105,
     106,   107,   108,   109,   110,   603,     0,   111,   604,     0,
       0,     0,   605,     0,     8,     9,    10,    11,    12,    13,
      14,    15,     0,     0,     0,     0,     0,     0,     0,     0,
       8,     9,    10,    11,    12,    13,    14,    15,   621,    16,
       0,     0,     8,    55,    10,    11,     0,    56,    14,    15,
       0,     0,     0,   525,   526,    16,     0,     0,     0,    92,
       0,     0,     0,   544,     0,   548,     0,    16,     0,     0,
     272,   273,   274,   275,   276,   277,   278,   279,   280,    17,
       0,     0,     0,     0,     0,     0,     0,   286,     0,   303,
       0,     0,     0,     0,     0,    17,   105,   106,   107,   108,
     109,   110,     0,   659,   111,     0,     0,    17,     0,    89,
       0,     0,     0,    18,    19,    20,     0,    21,     0,   683,
      22,     8,    55,    10,    11,    23,    56,    14,    15,    18,
      19,    20,     0,    21,   254,   255,    22,     0,     0,     0,
       0,    23,    19,    20,     0,    21,    16,     0,    22,   620,
       0,     0,    24,    23,    25,    26,     0,   705,     0,     0,
       0,     0,    27,     0,    28,   141,     0,     0,    24,     0,
      25,    26,     0,     0,     0,     0,     0,     0,    27,     0,
      28,     0,    25,    26,   722,     0,    17,     0,     0,     0,
      27,    89,    77,     8,    55,    10,    11,   580,    56,    14,
      15,     0,     0,  -436,   655,     0,     0,   222,     0,     0,
       8,    55,    10,    11,     0,    56,    14,    15,    16,     0,
       0,    19,    20,     0,    21,   754,     0,    22,     0,     0,
       0,     0,    23,     0,     0,    16,     0,     0,     0,     0,
     105,   106,   107,   108,   109,   110,   768,   769,   111,   272,
     273,   274,   275,   276,   277,   278,   279,   280,    17,    24,
       0,    25,    26,     0,     0,     0,     0,     0,   778,    27,
       0,    28,     0,     0,   785,    17,    89,     0,     0,   788,
     788,     8,    55,    10,    11,    92,    56,    14,    15,     0,
       0,     0,     0,    19,    20,     0,    21,     0,     0,    22,
       0,     0,     0,     0,    23,     0,    16,     0,     0,   819,
      19,    20,     0,    21,   161,     0,    22,     0,     0,     0,
       0,    23,   105,   106,   107,   108,   109,   110,     0,     0,
     111,    24,     0,    25,    26,     0,     0,     0,     0,     0,
       0,    27,     0,    28,     0,     0,    17,     0,     0,     0,
      25,    26,     0,     0,     0,     0,     0,   472,    27,     0,
      77,     8,    55,    10,    11,     0,    56,    14,    15,     0,
      92,     0,     0,     8,    55,    10,    11,     0,    56,    14,
      15,    19,    20,     0,    21,     0,    16,    22,     8,    55,
      10,    11,    23,    56,    14,    15,     0,     0,    16,     0,
       0,     0,     0,     0,     0,     0,     0,   105,   106,   107,
     108,   109,   110,    16,     0,   111,     0,     0,     0,     0,
       0,    25,    26,     0,     0,     0,    17,     0,     0,    27,
       0,    77,     0,     0,     0,     0,     0,   568,    17,     0,
       8,    55,    10,    11,     0,    56,    14,    15,     0,   581,
       0,     0,     0,    17,     0,     0,     0,     0,   721,     0,
       0,    19,    20,     0,    21,    16,     0,    22,     0,     0,
      89,     0,    23,    19,    20,     0,    21,     0,     0,    22,
       0,     0,     0,    89,    23,     0,     0,     0,    19,    20,
       0,    21,    89,     0,    22,     0,     0,     0,   649,    23,
       0,    25,    26,     0,     0,    17,     0,     0,     0,    27,
       0,    77,     0,    25,    26,     0,    89,     0,     0,     0,
       0,    27,   652,    77,     0,     0,     0,     0,    25,    26,
       0,     0,     0,     0,     0,    89,    27,     0,    77,     0,
      19,    20,    90,    21,    89,     0,    22,     0,     0,     0,
     653,    23,     0,     0,     0,    91,     0,     0,     0,    89,
       0,     0,     0,     0,    92,   654,     0,    93,     0,    94,
      95,    96,     0,     0,     0,     0,     0,    92,    89,     0,
      25,    26,     0,     0,   715,   287,    92,     0,    27,     0,
      77,     0,     0,    97,    98,    99,   100,   101,   102,   103,
     104,   105,   106,   107,   108,   109,   110,    90,     0,   111,
      92,     0,     0,   168,   105,   106,   107,   108,   109,   110,
      91,     0,   111,   105,   106,   107,   108,   109,   110,    92,
       0,   111,    93,     0,    94,    95,    96,     0,    92,     0,
       0,     0,     0,     0,     0,     0,     0,   105,   106,   107,
     108,   109,   110,    92,     0,   111,     0,     0,    97,    98,
      99,   100,   101,   102,   103,   104,   105,   106,   107,   108,
     109,   110,    92,     0,   111,   105,   106,   107,   108,   109,
     110,     0,     0,   111,     0,     0,     0,     0,     0,     0,
     105,   106,   107,   108,   109,   110,     0,     0,   111,     0,
       0,     0,     0,     0,     0,   331,   332,   333,   334,   105,
     106,   107,   108,   109,   110,   335,     0,   111,   -27,   -27,
     -27,   -27,   233,   -27,   -27,   234,   235,   236,   237,     0,
       0,   238,   239,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   336,   337,   338,
     339,   340,   341,   342,   343,   344,   345,   346,   347,   348,
     349,   350,   351,   352,     0,     0,     0,   353,   354,     0,
     355,   356,   357,   358,   359,     0,     0,     0,     0,     0,
       0,     0,   360,     0,     0,   361,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   -27,   240
};

static const yytype_int16 yycheck[] =
{
       9,    28,    58,    12,     4,     3,   243,    16,    17,     4,
      66,    37,   219,   122,   293,   430,     3,     4,     9,   442,
     369,   527,   194,   623,   253,    11,    12,     8,    37,    12,
      43,     0,    62,    42,    43,    12,   422,   423,    19,    12,
     130,   641,    46,    16,    12,   556,    55,    12,   559,    97,
      25,   117,    43,   476,    39,    10,   335,     7,    67,   435,
     161,    14,   153,     9,   343,   488,   161,     8,    18,    10,
     161,    80,   153,    19,    24,     3,    94,    95,    28,     9,
     161,   253,    86,   149,    25,   308,    42,    64,   161,    19,
      25,    26,   140,   141,    29,   155,   303,    50,   158,    52,
      53,    12,    30,   526,    31,    32,    33,    34,    63,    36,
      37,   688,    25,   489,   140,   692,    12,     4,    14,     6,
       7,   544,   140,   141,    37,   548,   161,   140,   141,   112,
     115,   140,   113,    27,    28,   112,    86,    87,    88,   160,
      68,   162,    97,   233,   112,   235,    57,   112,   165,    19,
      61,    62,   163,   209,    50,   164,    52,    53,   669,   160,
     546,   162,   115,   160,   550,   140,   141,   113,    79,   150,
     151,   152,   153,   154,   155,   161,   159,   158,   161,   161,
     153,   161,   159,   113,   140,   141,   393,   114,    12,   198,
     199,   159,   163,   302,   159,   204,   163,   620,   621,    27,
      28,   424,   425,   626,   150,   151,   152,   153,   154,   155,
     161,   161,   158,   204,   161,   638,   112,   164,   818,   115,
     150,   151,   152,   153,   154,   155,   162,   160,   158,   162,
     140,   141,   341,   158,   243,   161,   622,   293,   162,   329,
      82,    83,   120,   113,   161,   254,    25,    12,    13,    14,
      15,   637,    17,    18,    25,    14,     6,     7,    19,    25,
     210,    96,    97,   159,   162,   161,    97,   276,   277,    88,
      89,    36,    25,   282,   503,    21,    22,    23,    24,   335,
     150,   151,   152,   153,   154,   155,    12,   343,   158,   795,
     160,    50,   322,    52,    53,     3,   166,   141,   307,   308,
     117,   724,   302,   689,   120,    64,   161,    19,   694,    94,
      95,    76,   153,   154,   155,   302,   162,   158,    25,   542,
     142,    31,    32,    33,    34,   323,    36,    37,   162,   338,
     753,   503,   105,   106,   142,   285,   323,    46,    47,   725,
     340,   561,   562,    25,   162,   340,   111,   437,   100,   101,
     102,   103,   113,   340,   703,   364,   306,   355,    91,    25,
     369,   776,   371,    98,   276,   277,   752,   103,   355,   378,
     164,   104,   115,   382,   161,   325,   385,    31,   328,   329,
     162,    81,   391,    81,    25,   118,   119,   120,   338,   150,
     151,   152,   153,   154,   155,    25,    12,   158,    97,    96,
     409,   113,   511,    84,   114,   166,   613,   686,    25,    26,
     633,    28,    97,   422,   423,   424,   425,   426,   409,    97,
      96,   430,   431,   432,    96,   375,   435,   453,    97,    74,
     439,   521,    85,   442,    92,    25,    74,   121,   150,   151,
     152,   153,   154,   155,   453,   454,   158,   537,    65,    98,
     162,   541,    12,    42,    39,    97,    73,    74,    75,    11,
      77,   162,   142,   472,   687,   160,   155,   476,   142,   163,
      42,   480,    81,   696,     9,    92,   699,    25,    25,   488,
     489,   164,    99,   100,   101,   102,   103,    90,   105,   106,
     107,   108,   109,    77,     8,   112,    96,   114,   115,   116,
     117,   118,    25,    97,    19,    25,    42,   162,    25,    91,
     540,   511,   602,     8,   737,   162,    78,   526,   527,    96,
       5,    80,    19,   553,   511,   151,   152,   153,   154,   155,
      12,    25,   158,   542,    25,   544,    25,   546,    25,   548,
     157,   550,   551,    10,    75,    64,   783,    79,   160,    25,
      43,    97,   561,   562,    65,   505,    31,     8,   160,    25,
     797,    42,    25,    81,   514,   162,    19,    76,   791,   792,
     162,    93,   160,   582,    39,    25,   141,   105,    25,   135,
     624,   611,   431,   562,   142,   485,   595,   475,   597,   619,
      19,   591,   150,   151,   152,   153,   154,   155,   113,   718,
     665,   797,   160,   826,   591,   635,   582,   165,   831,   784,
     511,   620,   621,   622,   623,   624,   113,   626,   627,     4,
       5,     6,     7,   655,   633,   767,   534,    72,   637,   638,
     686,   629,   641,   660,   661,   150,   151,   152,   153,   154,
     155,   787,   629,   158,   261,   160,   551,   656,   265,   627,
     740,    27,   742,   150,   151,   152,   153,   154,   155,    27,
     113,   158,   115,   342,    17,   162,   128,   378,   164,   286,
     287,   680,   277,   391,   291,   262,   756,   123,   687,   688,
     689,    66,    67,   692,   113,   694,   199,   696,    -1,    -1,
     699,    -1,    -1,    -1,   703,    -1,    81,   150,   151,   152,
     153,   154,   155,   793,   713,   158,    -1,    -1,    -1,   326,
     660,   661,    -1,    -1,   723,   724,   725,    -1,   718,    -1,
      -1,   150,   151,   152,   153,   154,   155,   817,   737,   158,
      -1,   718,    -1,   162,    -1,    -1,    -1,    -1,    19,   356,
      -1,   358,    -1,   752,   753,    -1,    -1,    -1,    -1,   747,
     132,   133,   134,   135,   136,   137,   138,   766,   767,    -1,
     747,    -1,    -1,   380,    -1,    -1,    -1,   776,    -1,    -1,
      -1,    -1,    -1,   782,   783,   784,   774,    -1,   787,    -1,
     810,   790,   791,   792,   784,    -1,   795,   774,   797,   784,
      -1,    -1,    -1,    -1,    -1,   825,   794,   784,    -1,    -1,
     417,    -1,    -1,    -1,    -1,   310,    -1,   794,    -1,   818,
     132,   133,   134,   135,   136,   137,   138,   826,    99,   324,
      -1,    -1,   831,    -1,   441,    -1,    -1,   332,   333,   334,
      -1,    -1,   113,    -1,   339,    19,    -1,    -1,    -1,    -1,
     457,   458,    -1,   460,   461,   462,    -1,   464,   465,   466,
     467,   468,    -1,    -1,   471,   360,    -1,    -1,   475,    -1,
     365,    -1,    -1,    -1,    -1,    -1,    -1,   372,   485,   150,
     151,   152,   153,   154,   155,   492,    -1,   158,   495,    -1,
      -1,    -1,   499,    -1,    11,    12,    13,    14,    15,    16,
      17,    18,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      11,    12,    13,    14,    15,    16,    17,    18,   525,    36,
      -1,    -1,    11,    12,    13,    14,    -1,    16,    17,    18,
      -1,    -1,    -1,   428,   429,    36,    -1,    -1,    -1,   113,
      -1,    -1,    -1,   438,    -1,   440,    -1,    36,    -1,    -1,
     123,   124,   125,   126,   127,   128,   129,   130,   131,    76,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   141,    -1,   142,
      -1,    -1,    -1,    -1,    -1,    76,   150,   151,   152,   153,
     154,   155,    -1,   590,   158,    -1,    -1,    76,    -1,    19,
      -1,    -1,    -1,   110,   111,   112,    -1,   114,    -1,   606,
     117,    11,    12,    13,    14,   122,    16,    17,    18,   110,
     111,   112,    -1,   114,   103,   104,   117,    -1,    -1,    -1,
      -1,   122,   111,   112,    -1,   114,    36,    -1,   117,   524,
      -1,    -1,   149,   122,   151,   152,    -1,   644,    -1,    -1,
      -1,    -1,   159,    -1,   161,   162,    -1,    -1,   149,    -1,
     151,   152,    -1,    -1,    -1,    -1,    -1,    -1,   159,    -1,
     161,    -1,   151,   152,   671,    -1,    76,    -1,    -1,    -1,
     159,    19,   161,    11,    12,    13,    14,    25,    16,    17,
      18,    -1,    -1,   113,   579,    -1,    -1,    25,    -1,    -1,
      11,    12,    13,    14,    -1,    16,    17,    18,    36,    -1,
      -1,   111,   112,    -1,   114,   712,    -1,   117,    -1,    -1,
      -1,    -1,   122,    -1,    -1,    36,    -1,    -1,    -1,    -1,
     150,   151,   152,   153,   154,   155,   733,   734,   158,   123,
     124,   125,   126,   127,   128,   129,   130,   131,    76,   149,
      -1,   151,   152,    -1,    -1,    -1,    -1,    -1,   755,   159,
      -1,   161,    -1,    -1,   761,    76,    19,    -1,    -1,   766,
     767,    11,    12,    13,    14,   113,    16,    17,    18,    -1,
      -1,    -1,    -1,   111,   112,    -1,   114,    -1,    -1,   117,
      -1,    -1,    -1,    -1,   122,    -1,    36,    -1,    -1,   796,
     111,   112,    -1,   114,   115,    -1,   117,    -1,    -1,    -1,
      -1,   122,   150,   151,   152,   153,   154,   155,    -1,    -1,
     158,   149,    -1,   151,   152,    -1,    -1,    -1,    -1,    -1,
      -1,   159,    -1,   161,    -1,    -1,    76,    -1,    -1,    -1,
     151,   152,    -1,    -1,    -1,    -1,    -1,    87,   159,    -1,
     161,    11,    12,    13,    14,    -1,    16,    17,    18,    -1,
     113,    -1,    -1,    11,    12,    13,    14,    -1,    16,    17,
      18,   111,   112,    -1,   114,    -1,    36,   117,    11,    12,
      13,    14,   122,    16,    17,    18,    -1,    -1,    36,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   150,   151,   152,
     153,   154,   155,    36,    -1,   158,    -1,    -1,    -1,    -1,
      -1,   151,   152,    -1,    -1,    -1,    76,    -1,    -1,   159,
      -1,   161,    -1,    -1,    -1,    -1,    -1,    87,    76,    -1,
      11,    12,    13,    14,    -1,    16,    17,    18,    -1,    87,
      -1,    -1,    -1,    76,    -1,    -1,    -1,    -1,    81,    -1,
      -1,   111,   112,    -1,   114,    36,    -1,   117,    -1,    -1,
      19,    -1,   122,   111,   112,    -1,   114,    -1,    -1,   117,
      -1,    -1,    -1,    19,   122,    -1,    -1,    -1,   111,   112,
      -1,   114,    19,    -1,   117,    -1,    -1,    -1,    25,   122,
      -1,   151,   152,    -1,    -1,    76,    -1,    -1,    -1,   159,
      -1,   161,    -1,   151,   152,    -1,    19,    -1,    -1,    -1,
      -1,   159,    25,   161,    -1,    -1,    -1,    -1,   151,   152,
      -1,    -1,    -1,    -1,    -1,    19,   159,    -1,   161,    -1,
     111,   112,    91,   114,    19,    -1,   117,    -1,    -1,    -1,
      25,   122,    -1,    -1,    -1,   104,    -1,    -1,    -1,    19,
      -1,    -1,    -1,    -1,   113,    25,    -1,   116,    -1,   118,
     119,   120,    -1,    -1,    -1,    -1,    -1,   113,    19,    -1,
     151,   152,    -1,    -1,    25,   121,   113,    -1,   159,    -1,
     161,    -1,    -1,   142,   143,   144,   145,   146,   147,   148,
     149,   150,   151,   152,   153,   154,   155,    91,    -1,   158,
     113,    -1,    -1,   162,   150,   151,   152,   153,   154,   155,
     104,    -1,   158,   150,   151,   152,   153,   154,   155,   113,
      -1,   158,   116,    -1,   118,   119,   120,    -1,   113,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   150,   151,   152,
     153,   154,   155,   113,    -1,   158,    -1,    -1,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   155,   113,    -1,   158,   150,   151,   152,   153,   154,
     155,    -1,    -1,   158,    -1,    -1,    -1,    -1,    -1,    -1,
     150,   151,   152,   153,   154,   155,    -1,    -1,   158,    -1,
      -1,    -1,    -1,    -1,    -1,     4,     5,     6,     7,   150,
     151,   152,   153,   154,   155,    14,    -1,   158,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    -1,
      -1,    44,    45,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    46,    47,    48,
      49,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    -1,    -1,    -1,    66,    67,    -1,
      69,    70,    71,    72,    73,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    81,    -1,    -1,    84,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   114,   115
};

  /* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
     symbol of state STATE-NUM.  */
static const yytype_uint16 yystos[] =
{
       0,    21,    22,    23,    24,   168,   170,   169,    11,    12,
      13,    14,    15,    16,    17,    18,    36,    76,   110,   111,
     112,   114,   117,   122,   149,   151,   152,   159,   161,   310,
     311,   316,   317,   318,   323,   324,   326,   329,   330,   352,
     353,   354,   356,    12,   317,   321,   322,   255,   322,     0,
      25,    26,    29,   171,   175,    12,    16,   310,   161,   164,
     325,   365,   161,   332,   365,   161,   161,   327,   161,   331,
     365,   331,   310,   161,   312,   161,   310,   161,   311,   311,
      12,   316,   323,   310,   311,   318,    97,   140,   141,    19,
      91,   104,   113,   116,   118,   119,   120,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   158,   351,   358,   360,   361,   362,   363,   165,   333,
     163,   332,   161,   160,   163,   357,   365,   325,   256,    27,
      28,    27,    28,     3,    30,    68,   176,   178,   325,   353,
      12,   162,   352,   311,   353,   132,   133,   134,   135,   136,
     137,   138,   334,   336,   339,   365,   162,    94,    95,   300,
     311,   115,   311,   340,   342,   347,   311,   311,   162,   162,
     310,   310,   310,   120,   311,   117,   149,   350,   311,   311,
     311,   311,   311,    91,   104,   118,   119,   120,   311,   311,
     311,   311,   311,   314,   313,   311,   319,   311,   311,   311,
     311,   311,   153,   161,    12,    16,   153,   324,   354,   161,
     142,   150,   151,   152,   153,   154,   155,   160,   257,   262,
     263,   333,    25,   209,   365,   209,    25,    25,    82,    83,
     179,    25,   179,    35,    38,    39,    40,    41,    44,    45,
     115,   180,   181,   188,   189,   190,   191,   192,   162,   332,
     162,   162,   162,    97,   103,   104,   301,   311,    12,   162,
     310,   115,   341,   343,     3,    39,   347,   349,   365,   160,
     117,   120,   123,   124,   125,   126,   127,   128,   129,   130,
     131,   320,   138,   337,   339,   161,   141,   121,   364,   365,
     364,   160,   166,   355,   325,   162,   162,   162,   272,   353,
     310,   266,   267,   142,   320,   142,   142,   173,   174,   172,
     177,   366,   209,    37,   209,    31,    32,    33,    34,    36,
      37,   114,   184,    31,    32,    33,    34,    36,    37,   114,
     193,     4,     5,     6,     7,    14,    46,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    66,    67,    69,    70,    71,    72,    73,
      81,    84,   215,   217,   219,   220,   225,   232,   235,   236,
     253,   280,   281,   365,    25,   182,    25,    25,   328,   337,
      98,   302,   303,   304,   365,   103,   164,   348,   311,   343,
     345,   346,   311,   315,   335,   336,   365,   335,   161,   338,
     365,   310,   359,   311,   311,   311,   272,   162,   260,    12,
     268,   269,   321,   322,   324,   320,   258,   259,   310,   210,
     365,   210,   282,   282,   187,   186,   352,   321,     6,     7,
     211,   282,   310,   311,    31,   310,   209,   310,    81,   282,
      81,   282,   282,   272,    25,    25,   224,   310,   365,   282,
     255,   324,    12,    15,   264,   326,   272,    96,    97,    84,
      96,    97,    97,    10,    63,    97,    97,    96,    96,   321,
     311,    97,    87,   230,   311,    74,   282,    85,    92,   237,
     238,   365,   282,   237,    25,    74,   285,   365,   282,   310,
     334,   311,   121,   305,   365,    98,   306,   365,    12,    42,
     344,   349,   320,    97,    11,   160,   162,   166,   162,   142,
     325,   160,   155,   163,   142,   311,   285,   285,   210,   210,
      42,   208,   365,   194,    81,   282,   282,   238,    12,    57,
      79,   212,   213,   214,   220,   365,    43,   207,   365,     8,
     201,   208,   205,   209,   282,     9,   290,   365,   282,   311,
     290,   254,    25,   216,    25,   332,    90,   265,   365,     8,
     273,   311,   311,    46,    86,   222,   311,   311,    87,   218,
     311,    88,    89,   221,   311,   311,   311,   311,   311,    96,
      25,    87,   229,   311,    77,   231,   365,    25,   230,   290,
      97,   239,     8,   274,   275,   283,   365,   299,   300,   229,
      25,   290,   208,   311,   311,   311,    42,   162,   337,   162,
     310,   261,   269,   270,   153,   161,   310,    25,   209,    91,
     282,   311,   290,   283,    78,    80,     5,   299,   209,   198,
     352,   209,   210,   206,   290,   291,   285,   290,   233,   285,
     265,   352,   266,   266,    99,   223,   304,   223,    25,    25,
      25,    25,    25,    25,    25,   282,   231,    12,    25,   311,
     115,   161,   240,   241,   242,   245,   246,   253,   255,   284,
       4,     6,     7,   276,   278,    10,   292,   365,    64,   307,
     308,   365,   209,   311,   352,   320,   271,   185,   352,   290,
     290,   285,   292,   214,   290,   307,   197,   321,   202,   204,
     210,   352,   285,   290,   292,   311,     5,     6,     7,    81,
     234,   281,    75,   226,   365,    25,   318,   318,   160,   246,
     266,    81,   311,   288,   289,   277,   100,   101,   102,   103,
     293,   296,    25,    97,    65,   309,   365,   183,   272,   210,
     207,   285,   207,    31,   285,   210,   160,     8,   210,   237,
      25,    81,   286,   287,   311,    76,   227,   365,    42,   162,
     242,    93,   279,   365,   290,   285,   295,   294,   311,   311,
     210,   162,   209,   209,   199,   321,   285,   290,   311,    25,
     228,   366,   247,   248,   243,   311,    25,   297,   311,   365,
     297,   195,   196,   321,   160,   238,     9,    39,   249,   365,
      64,   250,   251,   252,   253,   365,   244,   251,   255,   302,
     105,   106,   298,   365,   210,   210,   209,   321,   283,   311,
     250,   141,    46,    47,   352,   105,   200,   209,   292,   352,
     210,   203,    25,   210
};

  /* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint16 yyr1[] =
{
       0,   167,   169,   168,   168,   168,   168,   170,   168,   172,
     171,   171,   173,   171,   174,   171,   171,   175,   171,   176,
     177,   176,   176,   178,   176,   179,   179,   181,   180,   180,
     182,   183,   180,   184,   185,   180,   186,   180,   180,   180,
     187,   180,   188,   180,   189,   189,   189,   189,   189,   189,
     190,   190,   191,   191,   192,   192,   194,   195,   193,   196,
     193,   197,   193,   198,   199,   200,   193,   201,   202,   203,
     193,   204,   193,   205,   193,   206,   193,   207,   207,   208,
     208,   209,   209,   210,   211,   211,   211,   211,   212,   212,
     213,   213,   214,   214,   215,   215,   215,   216,   215,   215,
     215,   215,   215,   215,   215,   215,   215,   215,   215,   215,
     215,   215,   217,   217,   217,   217,   218,   218,   219,   220,
     220,   220,   221,   221,   222,   222,   223,   223,   224,   224,
     225,   225,   225,   226,   226,   227,   227,   228,   228,   229,
     229,   230,   230,   231,   231,   232,   232,   233,   232,   232,
     234,   234,   234,   234,   234,   235,   235,   236,   236,   236,
     237,   238,   239,   238,   240,   240,   241,   241,   243,   242,
     242,   244,   244,   245,   245,   246,   246,   248,   247,   249,
     249,   250,   250,   251,   251,   252,   252,   253,   253,   254,
     253,   253,   256,   255,   257,   258,   257,   257,   259,   257,
     257,   260,   261,   257,   262,   263,   263,   263,   263,   263,
     264,   264,   265,   265,   267,   266,   268,   268,   269,   270,
     269,   269,   271,   269,   272,   273,   274,   275,   274,   277,
     276,   276,   278,   278,   278,   279,   279,   280,   280,   280,
     281,   281,   281,   282,   283,   284,   283,   285,   285,   287,
     286,   289,   288,   290,   291,   290,   292,   292,   293,   294,
     293,   295,   293,   296,   296,   297,   297,   298,   298,   298,
     299,   300,   300,   301,   301,   301,   302,   303,   303,   304,
     305,   305,   306,   306,   307,   308,   308,   309,   309,   310,
     310,   311,   311,   311,   311,   311,   311,   312,   311,   311,
     311,   311,   311,   311,   311,   313,   311,   314,   311,   315,
     311,   311,   311,   311,   316,   316,   316,   317,   317,   319,
     318,   318,   318,   318,   318,   318,   318,   318,   318,   318,
     318,   318,   318,   318,   318,   318,   320,   320,   320,   320,
     320,   320,   320,   320,   320,   321,   322,   322,   323,   324,
     325,   325,   326,   326,   326,   326,   326,   326,   326,   327,
     326,   328,   326,   329,   329,   330,   331,   331,   332,   332,
     332,   333,   333,   334,   334,   335,   335,   336,   336,   337,
     337,   338,   338,   339,   339,   339,   339,   339,   339,   340,
     340,   341,   341,   342,   342,   344,   343,   346,   345,   348,
     347,   349,   349,   350,   350,   351,   351,   352,   353,   353,
     354,   354,   354,   355,   354,   354,   354,   356,   356,   357,
     357,   358,   358,   359,   359,   360,   360,   361,   361,   362,
     362,   363,   363,   364,   364,   365,   366
};

  /* YYR2[YYN] -- Number of symbols on the right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     0,     3,     2,     2,     2,     0,     2,     0,
       6,     3,     0,     5,     0,     5,     1,     0,     2,     2,
       0,     6,     3,     0,     2,     1,     1,     0,     2,     2,
       0,     0,     7,     0,     0,     7,     0,     4,     2,     2,
       0,     4,     0,     2,     1,     2,     2,     2,     2,     2,
       1,     2,     1,     2,     1,     2,     0,     0,     9,     0,
       9,     0,     6,     0,     0,     0,    11,     0,     0,     0,
      12,     0,     6,     0,     4,     0,     5,     1,     1,     1,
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
#line 2387 "csqpy.c" /* yacc.c:1646  */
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
#line 2404 "csqpy.c" /* yacc.c:1646  */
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
#line 2421 "csqpy.c" /* yacc.c:1646  */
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
#line 2438 "csqpy.c" /* yacc.c:1646  */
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
#line 2455 "csqpy.c" /* yacc.c:1646  */
    break;

  case 7:
#line 342 "csqpy.y" /* yacc.c:1646  */
    {
		pstate->runneroptions|=(RT_CANRUNSLEEP|RT_CANSYSTEM);
	  }
#line 2463 "csqpy.c" /* yacc.c:1646  */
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
#line 2481 "csqpy.c" /* yacc.c:1646  */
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
#line 2499 "csqpy.c" /* yacc.c:1646  */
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
#line 2518 "csqpy.c" /* yacc.c:1646  */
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
#line 2549 "csqpy.c" /* yacc.c:1646  */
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
#line 2580 "csqpy.c" /* yacc.c:1646  */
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
#line 2620 "csqpy.c" /* yacc.c:1646  */
    break;

  case 19:
#line 479 "csqpy.y" /* yacc.c:1646  */
    {
			    if (pstate->flags & PF_QUIT)
				rsx_quit();
			    else
				FAILSYN;
			}
#line 2631 "csqpy.c" /* yacc.c:1646  */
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
#line 2644 "csqpy.c" /* yacc.c:1646  */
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
#line 2660 "csqpy.c" /* yacc.c:1646  */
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
#line 2689 "csqpy.c" /* yacc.c:1646  */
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
#line 2706 "csqpy.c" /* yacc.c:1646  */
    break;

  case 25:
#line 540 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_FUNCTION; }
#line 2712 "csqpy.c" /* yacc.c:1646  */
    break;

  case 26:
#line 541 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_PROCEDURE; }
#line 2718 "csqpy.c" /* yacc.c:1646  */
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
		  case KW_CASE:
		    c.stmt_type=T_CASE;
		    stop_tok=KW_WHEN;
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
#line 2774 "csqpy.c" /* yacc.c:1646  */
    break;

  case 29:
#line 597 "csqpy.y" /* yacc.c:1646  */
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
#line 2812 "csqpy.c" /* yacc.c:1646  */
    break;

  case 30:
#line 630 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_IF)
				FAILSYN;
			}
#line 2826 "csqpy.c" /* yacc.c:1646  */
    break;

  case 31:
#line 638 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_elif();
                            FAILCHECK;
			}
#line 2835 "csqpy.c" /* yacc.c:1646  */
    break;

  case 33:
#line 642 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_CASE)
				FAILSYN;
			}
#line 2849 "csqpy.c" /* yacc.c:1646  */
    break;

  case 34:
#line 650 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_when();
			    FAILCHECK;
			}
#line 2858 "csqpy.c" /* yacc.c:1646  */
    break;

  case 36:
#line 654 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_IF && c->stmt_type!=T_CASE)
				FAILSYN;
			    rsx_else(c);
			}
#line 2873 "csqpy.c" /* yacc.c:1646  */
    break;

  case 38:
#line 664 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_IF)
				FAILSYN;
			    rsx_endctrl();
			}
#line 2888 "csqpy.c" /* yacc.c:1646  */
    break;

  case 39:
#line 674 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_CASE)
				FAILSYN;
			    rsx_endcase(c);
			}
#line 2903 "csqpy.c" /* yacc.c:1646  */
    break;

  case 40:
#line 684 "csqpy.y" /* yacc.c:1646  */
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
#line 2925 "csqpy.c" /* yacc.c:1646  */
    break;

  case 42:
#line 701 "csqpy.y" /* yacc.c:1646  */
    { 
	    if (pstate->control.count &&
		((controlstack_t *) fgw_stackpeek(&pstate->control))->state!=
		  S_ACTIVE)
		{
		    NEXT_STMT
		}
	  }
#line 2938 "csqpy.c" /* yacc.c:1646  */
    break;

  case 44:
#line 711 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_DONE; }
#line 2944 "csqpy.c" /* yacc.c:1646  */
    break;

  case 45:
#line 712 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_FOR; }
#line 2950 "csqpy.c" /* yacc.c:1646  */
    break;

  case 46:
#line 713 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_FOREACH; }
#line 2956 "csqpy.c" /* yacc.c:1646  */
    break;

  case 47:
#line 714 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_WHILE; }
#line 2962 "csqpy.c" /* yacc.c:1646  */
    break;

  case 48:
#line 715 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_CLONE; }
#line 2968 "csqpy.c" /* yacc.c:1646  */
    break;

  case 49:
#line 716 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_WAIT; }
#line 2974 "csqpy.c" /* yacc.c:1646  */
    break;

  case 56:
#line 730 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t c;

			    memset(&c, 0, sizeof(c));
			    rxx_swappcode(&pstate->pcode, &c.destvar);
			    c.stmt_type=T_FOR;
			    fgw_stackpush(&pstate->control, (char *) &c);
			    pstate->parseroptions|=SAFECOPYHACK;
			}
#line 2988 "csqpy.c" /* yacc.c:1646  */
    break;

  case 57:
#line 738 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions&=~SAFECOPYHACK;
			    rsx_for();
			    FAILCHECK;
			}
#line 2998 "csqpy.c" /* yacc.c:1646  */
    break;

  case 59:
#line 743 "csqpy.y" /* yacc.c:1646  */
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
#line 3019 "csqpy.c" /* yacc.c:1646  */
    break;

  case 61:
#line 759 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_while();
			    FAILCHECK;
			}
#line 3028 "csqpy.c" /* yacc.c:1646  */
    break;

  case 63:
#line 763 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t c;

			    memset(&c, 0, sizeof(c));

			    /* count is in destvar */
			    rxx_swappcode(&pstate->pcode, &c.destvar);
			    c.stmt_type=T_CLONE;
			    fgw_stackpush(&pstate->control, (char *) &c);
			}
#line 3043 "csqpy.c" /* yacc.c:1646  */
    break;

  case 64:
#line 772 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);

			    /* destvar is in destvar, count in pcode */
			    rxx_swappcode(&pstate->pcode, &c->destvar);

			    /* count is in clone */
			    rxx_swappcode(&pstate->pcode, &c->clone);

			}
#line 3060 "csqpy.c" /* yacc.c:1646  */
    break;

  case 65:
#line 783 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);

			    /* pid is in clone, count in pcode */
			    rxx_swappcode(&pstate->pcode, &c->clone);
			    rsx_clone(c);
			    FAILCHECK;
			}
#line 3075 "csqpy.c" /* yacc.c:1646  */
    break;

  case 67:
#line 793 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions|=SAFECOPYHACK;
			}
#line 3083 "csqpy.c" /* yacc.c:1646  */
    break;

  case 68:
#line 795 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t c;

			    memset(&c, 0, sizeof(c));
			    rxx_swappcode(&pstate->pcode, &c.destvar);
			    c.stmt_type=T_WAIT;
			    fgw_stackpush(&pstate->control, (char *) &c);
			    pstate->parseroptions&=~SAFECOPYHACK;
			}
#line 3097 "csqpy.c" /* yacc.c:1646  */
    break;

  case 69:
#line 803 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    rxx_swappcode(&pstate->pcode, &c->destvar);
			    rsx_wait(c);
			    FAILCHECK;
			}
#line 3110 "csqpy.c" /* yacc.c:1646  */
    break;

  case 71:
#line 811 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_if();
                            FAILCHECK;
			}
#line 3119 "csqpy.c" /* yacc.c:1646  */
    break;

  case 73:
#line 815 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_case(0);
			    FAILCHECK;
			}
#line 3128 "csqpy.c" /* yacc.c:1646  */
    break;

  case 75:
#line 819 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_case(1);
			    FAILCHECK;
			}
#line 3137 "csqpy.c" /* yacc.c:1646  */
    break;

  case 81:
#line 835 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->phase1.next_stmt_start=pstate->tokstart;
			}
#line 3145 "csqpy.c" /* yacc.c:1646  */
    break;

  case 83:
#line 840 "csqpy.y" /* yacc.c:1646  */
    {
			    YYACCEPT;
			}
#line 3153 "csqpy.c" /* yacc.c:1646  */
    break;

  case 84:
#line 844 "csqpy.y" /* yacc.c:1646  */
    { (yyval.var)=(yyvsp[0].var); }
#line 3159 "csqpy.c" /* yacc.c:1646  */
    break;

  case 85:
#line 845 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->ssp->sqlstart=(yyvsp[-4].tstart);
			    (yyval.var)=NULL;
			}
#line 3168 "csqpy.c" /* yacc.c:1646  */
    break;

  case 86:
#line 849 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->ssp->sqlstart=(yyvsp[-3].tstart);
			    (yyval.var)=NULL;
			}
#line 3177 "csqpy.c" /* yacc.c:1646  */
    break;

  case 87:
#line 853 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_executeout;
			    markend_sql((yyvsp[-3].tstart));
			    endstmt_sql();
			    (yyval.var)=NULL;
			}
#line 3192 "csqpy.c" /* yacc.c:1646  */
    break;

  case 88:
#line 864 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->ssp->sqlstart=(yyvsp[-2].tstart);
			    (yyval.var)=(yyvsp[-3].var);
			}
#line 3201 "csqpy.c" /* yacc.c:1646  */
    break;

  case 89:
#line 868 "csqpy.y" /* yacc.c:1646  */
    { (yyval.var)=NULL; }
#line 3207 "csqpy.c" /* yacc.c:1646  */
    break;

  case 90:
#line 870 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.var)=(yyvsp[-3].var);
				}
#line 3215 "csqpy.c" /* yacc.c:1646  */
    break;

  case 91:
#line 873 "csqpy.y" /* yacc.c:1646  */
    { (yyval.var)=NULL; }
#line 3221 "csqpy.c" /* yacc.c:1646  */
    break;

  case 92:
#line 875 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->stmt->options|=SO_WITHHOLD; }
#line 3227 "csqpy.c" /* yacc.c:1646  */
    break;

  case 94:
#line 882 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_breaks(S_DISABLED);
			    FAILCHECK;
			}
#line 3236 "csqpy.c" /* yacc.c:1646  */
    break;

  case 95:
#line 886 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_breaks(S_CONTINUE);
			    FAILCHECK;
			}
#line 3245 "csqpy.c" /* yacc.c:1646  */
    break;

  case 96:
#line 890 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[-1].instr), sizeof(instruction_t));
			    rsx_dispose();
			    FAILCHECK;
			}
#line 3259 "csqpy.c" /* yacc.c:1646  */
    break;

  case 97:
#line 899 "csqpy.y" /* yacc.c:1646  */
    {
			    rqf_setwidth(pstate->ssp->stmt, pstate->width);
	  		}
#line 3267 "csqpy.c" /* yacc.c:1646  */
    break;

  case 98:
#line 901 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_display(&(yyvsp[-1].pcode));
			    FAILCHECK;
			}
#line 3276 "csqpy.c" /* yacc.c:1646  */
    break;

  case 101:
#line 907 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_width();
			    FAILCHECK;
			}
#line 3285 "csqpy.c" /* yacc.c:1646  */
    break;

  case 103:
#line 912 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_errorlog();
			    FAILCHECK;
			}
#line 3294 "csqpy.c" /* yacc.c:1646  */
    break;

  case 107:
#line 920 "csqpy.y" /* yacc.c:1646  */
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
#line 3313 "csqpy.c" /* yacc.c:1646  */
    break;

  case 108:
#line 935 "csqpy.y" /* yacc.c:1646  */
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
#line 3332 "csqpy.c" /* yacc.c:1646  */
    break;

  case 109:
#line 949 "csqpy.y" /* yacc.c:1646  */
    {
			    if (rsx_exit())
				FAILCHECK;
			}
#line 3341 "csqpy.c" /* yacc.c:1646  */
    break;

  case 110:
#line 953 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_evalexpr();
			    FAILCHECK;
			}
#line 3350 "csqpy.c" /* yacc.c:1646  */
    break;

  case 113:
#line 960 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_outputto("w");
			    FAILCHECK;
			}
#line 3359 "csqpy.c" /* yacc.c:1646  */
    break;

  case 114:
#line 964 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_pipeto();
			    FAILCHECK;
			}
#line 3368 "csqpy.c" /* yacc.c:1646  */
    break;

  case 115:
#line 968 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_writeto();
			    FAILCHECK;
			}
#line 3377 "csqpy.c" /* yacc.c:1646  */
    break;

  case 116:
#line 972 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_appenddefault();
			    FAILCHECK;
			}
#line 3386 "csqpy.c" /* yacc.c:1646  */
    break;

  case 117:
#line 976 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_outputto("a");
			    FAILCHECK;
			}
#line 3395 "csqpy.c" /* yacc.c:1646  */
    break;

  case 119:
#line 983 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_inputfrom;
			}
#line 3407 "csqpy.c" /* yacc.c:1646  */
    break;

  case 120:
#line 990 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_pipefrom;
			}
#line 3419 "csqpy.c" /* yacc.c:1646  */
    break;

  case 121:
#line 997 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_readfrom;
			}
#line 3431 "csqpy.c" /* yacc.c:1646  */
    break;

  case 122:
#line 1005 "csqpy.y" /* yacc.c:1646  */
    {
			    if (pstate->style!=F_NONE)
				FAIL(RC_NOFMT)
			    rsx_flagreset(PF_ISHTML);
			}
#line 3441 "csqpy.c" /* yacc.c:1646  */
    break;

  case 123:
#line 1010 "csqpy.y" /* yacc.c:1646  */
    { rsx_flagset(PF_ISHTML); }
#line 3447 "csqpy.c" /* yacc.c:1646  */
    break;

  case 124:
#line 1012 "csqpy.y" /* yacc.c:1646  */
    { rsx_flagset(PF_ERRORCONT); }
#line 3453 "csqpy.c" /* yacc.c:1646  */
    break;

  case 125:
#line 1013 "csqpy.y" /* yacc.c:1646  */
    { rsx_flagreset(PF_ERRORCONT); }
#line 3459 "csqpy.c" /* yacc.c:1646  */
    break;

  case 130:
#line 1021 "csqpy.y" /* yacc.c:1646  */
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
#line 3489 "csqpy.c" /* yacc.c:1646  */
    break;

  case 131:
#line 1046 "csqpy.y" /* yacc.c:1646  */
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
#line 3511 "csqpy.c" /* yacc.c:1646  */
    break;

  case 132:
#line 1063 "csqpy.y" /* yacc.c:1646  */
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
#line 3533 "csqpy.c" /* yacc.c:1646  */
    break;

  case 133:
#line 1081 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=0; }
#line 3539 "csqpy.c" /* yacc.c:1646  */
    break;

  case 134:
#line 1082 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_AS; }
#line 3545 "csqpy.c" /* yacc.c:1646  */
    break;

  case 135:
#line 1084 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=0; }
#line 3551 "csqpy.c" /* yacc.c:1646  */
    break;

  case 136:
#line 1085 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_USER; }
#line 3557 "csqpy.c" /* yacc.c:1646  */
    break;

  case 137:
#line 1087 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=-1; }
#line 3563 "csqpy.c" /* yacc.c:1646  */
    break;

  case 138:
#line 1088 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=(yyvsp[0].tstart); }
#line 3569 "csqpy.c" /* yacc.c:1646  */
    break;

  case 139:
#line 1090 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_DEFAULT; }
#line 3575 "csqpy.c" /* yacc.c:1646  */
    break;

  case 140:
#line 1091 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_CONNECTION; }
#line 3581 "csqpy.c" /* yacc.c:1646  */
    break;

  case 141:
#line 1093 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack)=(yyvsp[0].stack); }
#line 3587 "csqpy.c" /* yacc.c:1646  */
    break;

  case 142:
#line 1094 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_CONNECTION; }
#line 3593 "csqpy.c" /* yacc.c:1646  */
    break;

  case 143:
#line 1096 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).val.string=NULL;
			    (yyval.stack).type=KW_DEFAULT;
			}
#line 3602 "csqpy.c" /* yacc.c:1646  */
    break;

  case 144:
#line 1100 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).val.string=(yyvsp[0].var);
			    (yyval.stack).type=KW_SOURCE;
			}
#line 3611 "csqpy.c" /* yacc.c:1646  */
    break;

  case 146:
#line 1110 "csqpy.y" /* yacc.c:1646  */
    {
			    endstmt_sql();
			    if (rsx_prepare(&(yyvsp[-1].pcode)))
				FAILCHECK;
			}
#line 3621 "csqpy.c" /* yacc.c:1646  */
    break;

  case 147:
#line 1117 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

                            i=rxx_newinstr(pstate);
                            FAILCHECK
                            i->func=rsx_executeout;
			}
#line 3633 "csqpy.c" /* yacc.c:1646  */
    break;

  case 149:
#line 1124 "csqpy.y" /* yacc.c:1646  */
    {
			    if (rsx_free())
				FAILCHECK;
			}
#line 3642 "csqpy.c" /* yacc.c:1646  */
    break;

  case 150:
#line 1130 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 3648 "csqpy.c" /* yacc.c:1646  */
    break;

  case 151:
#line 1131 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[-1].tstart); }
#line 3654 "csqpy.c" /* yacc.c:1646  */
    break;

  case 152:
#line 1132 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 3660 "csqpy.c" /* yacc.c:1646  */
    break;

  case 154:
#line 1136 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=pstate->tokstart; }
#line 3666 "csqpy.c" /* yacc.c:1646  */
    break;

  case 156:
#line 1139 "csqpy.y" /* yacc.c:1646  */
    {
			    endstmt_sql();
			    if (rsx_sqlrun(STMTPTR(pstate->ssp)))
		    		FAILCHECK;
			}
#line 3676 "csqpy.c" /* yacc.c:1646  */
    break;

  case 162:
#line 1153 "csqpy.y" /* yacc.c:1646  */
    {
			    rxx_swappcode(&pstate->pcode,
					  &pstate->ssp->stmt->aggregates);
			    pstate->parseroptions|=AGGREGATEHACK;
	  }
#line 3686 "csqpy.c" /* yacc.c:1646  */
    break;

  case 163:
#line 1157 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions&=~AGGREGATEHACK;
			    rxx_swappcode(&pstate->pcode,
					  &pstate->ssp->stmt->aggregates);
			    markend_sql((yyvsp[-2].tstart));
			}
#line 3697 "csqpy.c" /* yacc.c:1646  */
    break;

  case 168:
#line 1170 "csqpy.y" /* yacc.c:1646  */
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
#line 3713 "csqpy.c" /* yacc.c:1646  */
    break;

  case 169:
#line 1180 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *e;
			    parsestack_t *p;

			    p=(parsestack_t *) fgw_stackpop(&pstate->parsestack);
			    p->instr->skip_to=rxx_setjump(pstate);
			}
#line 3725 "csqpy.c" /* yacc.c:1646  */
    break;

  case 177:
#line 1198 "csqpy.y" /* yacc.c:1646  */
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
#line 3741 "csqpy.c" /* yacc.c:1646  */
    break;

  case 178:
#line 1208 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *e;
			    parsestack_t *p;

			    p=(parsestack_t *) fgw_stackpop(&pstate->parsestack);
			    p->instr->skip_to=rxx_setjump(pstate);
			}
#line 3753 "csqpy.c" /* yacc.c:1646  */
    break;

  case 183:
#line 1222 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_aggrbreak;
			    if ((yyvsp[-1].stack).type==KW_REJECT)
				i->flags|=RT_HASREJECT;
			}
#line 3767 "csqpy.c" /* yacc.c:1646  */
    break;

  case 184:
#line 1231 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_aggrcont;
			    if ((yyvsp[-1].stack).type==KW_REJECT)
				i->flags|=RT_HASREJECT;
			}
#line 3781 "csqpy.c" /* yacc.c:1646  */
    break;

  case 185:
#line 1241 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=0; }
#line 3787 "csqpy.c" /* yacc.c:1646  */
    break;

  case 186:
#line 1242 "csqpy.y" /* yacc.c:1646  */
    {
			    if (!(pstate->parseroptions & REJECTHACK))
				FAIL(RC_NRJCT)
			    (yyval.stack).type=KW_REJECT;
			}
#line 3797 "csqpy.c" /* yacc.c:1646  */
    break;

  case 188:
#line 1249 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign2;
			}
#line 3809 "csqpy.c" /* yacc.c:1646  */
    break;

  case 189:
#line 1256 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    if ((yyvsp[0].stack).count!=(yyvsp[-1].fntok)->tl_parmcount && (yyvsp[-1].fntok)->tl_parmcount>=0)
				FAIL(RC_WACNT)
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=(yyvsp[-1].fntok)->tl_func;
			}
#line 3823 "csqpy.c" /* yacc.c:1646  */
    break;

  case 190:
#line 1264 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign2;
			    i->flags|=RT_DITCHRES;
			}
#line 3836 "csqpy.c" /* yacc.c:1646  */
    break;

  case 191:
#line 1272 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign2;
			}
#line 3848 "csqpy.c" /* yacc.c:1646  */
    break;

  case 192:
#line 1280 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[0].instr), sizeof(instruction_t));
			}
#line 3860 "csqpy.c" /* yacc.c:1646  */
    break;

  case 194:
#line 1288 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign;
			}
#line 3872 "csqpy.c" /* yacc.c:1646  */
    break;

  case 195:
#line 1295 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions&=~FUNCHACK;
			}
#line 3880 "csqpy.c" /* yacc.c:1646  */
    break;

  case 196:
#line 1297 "csqpy.y" /* yacc.c:1646  */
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
#line 3898 "csqpy.c" /* yacc.c:1646  */
    break;

  case 197:
#line 1310 "csqpy.y" /* yacc.c:1646  */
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
#line 3920 "csqpy.c" /* yacc.c:1646  */
    break;

  case 198:
#line 1327 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_variable2;
			}
#line 3932 "csqpy.c" /* yacc.c:1646  */
    break;

  case 199:
#line 1333 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=(yyvsp[-3].instr).func;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign;
			}
#line 3947 "csqpy.c" /* yacc.c:1646  */
    break;

  case 200:
#line 1343 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign;
			    i->flags=(yyvsp[-2].instr).flags;
			}
#line 3960 "csqpy.c" /* yacc.c:1646  */
    break;

  case 201:
#line 1351 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_listcount;
			    i->constant.count=(yyvsp[0].stack).count+1;
			    i->constant.flags|=(yyvsp[0].stack).flags;
			}
#line 3974 "csqpy.c" /* yacc.c:1646  */
    break;

  case 202:
#line 1359 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions|=MULTIASSNHACK;
			}
#line 3982 "csqpy.c" /* yacc.c:1646  */
    break;

  case 203:
#line 1361 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    pstate->parseroptions&=~MULTIASSNHACK;
			    (yyvsp[0].insptr)->constant.flags|=EF_VARIABLELIST;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign3;
			}
#line 3996 "csqpy.c" /* yacc.c:1646  */
    break;

  case 204:
#line 1374 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 4002 "csqpy.c" /* yacc.c:1646  */
    break;

  case 205:
#line 1376 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_add;
			}
#line 4010 "csqpy.c" /* yacc.c:1646  */
    break;

  case 206:
#line 1379 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_sub;
			}
#line 4018 "csqpy.c" /* yacc.c:1646  */
    break;

  case 207:
#line 1382 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_mul;
			}
#line 4026 "csqpy.c" /* yacc.c:1646  */
    break;

  case 208:
#line 1385 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_div;
			}
#line 4034 "csqpy.c" /* yacc.c:1646  */
    break;

  case 209:
#line 1388 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_dpipe;
			}
#line 4042 "csqpy.c" /* yacc.c:1646  */
    break;

  case 211:
#line 1393 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    if ((yyvsp[-1].fntok)->tl_parmcount>=0)
				(yyvsp[0].insptr)->constant.val.intvalue=(yyvsp[-1].fntok)->tl_parmcount;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=(yyvsp[-1].fntok)->tl_func;
			}
#line 4056 "csqpy.c" /* yacc.c:1646  */
    break;

  case 212:
#line 1403 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_emptylist;
			    i->constant.count=0;
			}
#line 4069 "csqpy.c" /* yacc.c:1646  */
    break;

  case 213:
#line 1411 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_listcount;
			    i->constant.count=(yyvsp[0].stack).count;
			    i->constant.flags|=(yyvsp[0].stack).flags;
			}
#line 4083 "csqpy.c" /* yacc.c:1646  */
    break;

  case 214:
#line 1421 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions|=RESVARHACK;
			}
#line 4091 "csqpy.c" /* yacc.c:1646  */
    break;

  case 215:
#line 1423 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions&=~RESVARHACK;
			    (yyval.stack)=(yyvsp[0].stack);
			}
#line 4100 "csqpy.c" /* yacc.c:1646  */
    break;

  case 216:
#line 1428 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).count=(yyvsp[-2].stack).count+1;
			    (yyval.stack).flags=(yyvsp[-2].stack).flags|(yyvsp[0].stack).flags;
			}
#line 4109 "csqpy.c" /* yacc.c:1646  */
    break;

  case 217:
#line 1432 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).count=1;
			    (yyval.stack).flags=(yyvsp[0].stack).flags;
			}
#line 4118 "csqpy.c" /* yacc.c:1646  */
    break;

  case 218:
#line 1437 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).flags=0;
			}
#line 4126 "csqpy.c" /* yacc.c:1646  */
    break;

  case 219:
#line 1440 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 4132 "csqpy.c" /* yacc.c:1646  */
    break;

  case 220:
#line 1440 "csqpy.y" /* yacc.c:1646  */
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
#line 4148 "csqpy.c" /* yacc.c:1646  */
    break;

  case 221:
#line 1451 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    (yyval.stack).flags=EF_VARIABLEDEST;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[-2].instr), sizeof(instruction_t));
			    i->flags|=RT_RESVAR;
			    i->constant.flags|=EF_EXPANDHASH;
			}
#line 4163 "csqpy.c" /* yacc.c:1646  */
    break;

  case 222:
#line 1461 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[-2].instr), sizeof(instruction_t));
			    i->flags|=RT_RESVAR;
			}
#line 4176 "csqpy.c" /* yacc.c:1646  */
    break;

  case 223:
#line 1468 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_identlist;
			    (yyval.stack).flags=EF_VARIABLELIST;
			}
#line 4189 "csqpy.c" /* yacc.c:1646  */
    break;

  case 224:
#line 1477 "csqpy.y" /* yacc.c:1646  */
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
#line 4205 "csqpy.c" /* yacc.c:1646  */
    break;

  case 225:
#line 1489 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_listcount;
			    i->constant.count=(yyvsp[0].stack).count;
			    i->constant.flags|=(yyvsp[0].stack).flags;
			}
#line 4219 "csqpy.c" /* yacc.c:1646  */
    break;

  case 226:
#line 1499 "csqpy.y" /* yacc.c:1646  */
    {
			    endstmt_sql();
			    if (rsx_nonredirected(&(yyvsp[-1].pcode)))
				FAILCHECK;
			}
#line 4229 "csqpy.c" /* yacc.c:1646  */
    break;

  case 227:
#line 1504 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

                            i=rxx_newinstr(pstate);
                            FAILCHECK
			    i->func=rsx_redirect;
			}
#line 4241 "csqpy.c" /* yacc.c:1646  */
    break;

  case 228:
#line 1510 "csqpy.y" /* yacc.c:1646  */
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
#line 4257 "csqpy.c" /* yacc.c:1646  */
    break;

  case 229:
#line 1522 "csqpy.y" /* yacc.c:1646  */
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
#line 4272 "csqpy.c" /* yacc.c:1646  */
    break;

  case 231:
#line 1532 "csqpy.y" /* yacc.c:1646  */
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
#line 4288 "csqpy.c" /* yacc.c:1646  */
    break;

  case 232:
#line 1544 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=(yyvsp[0].tstart); }
#line 4294 "csqpy.c" /* yacc.c:1646  */
    break;

  case 233:
#line 1545 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=(yyvsp[-1].tstart); }
#line 4300 "csqpy.c" /* yacc.c:1646  */
    break;

  case 234:
#line 1546 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=(yyvsp[0].tstart); }
#line 4306 "csqpy.c" /* yacc.c:1646  */
    break;

  case 236:
#line 1549 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

			    markend_sql((yyvsp[-1].tstart));
                            i=rxx_newinstr(pstate);
                            FAILCHECK
                            i->func=rsx_autocommit;
			}
#line 4319 "csqpy.c" /* yacc.c:1646  */
    break;

  case 237:
#line 1558 "csqpy.y" /* yacc.c:1646  */
    {}
#line 4325 "csqpy.c" /* yacc.c:1646  */
    break;

  case 238:
#line 1559 "csqpy.y" /* yacc.c:1646  */
    {}
#line 4331 "csqpy.c" /* yacc.c:1646  */
    break;

  case 239:
#line 1560 "csqpy.y" /* yacc.c:1646  */
    {}
#line 4337 "csqpy.c" /* yacc.c:1646  */
    break;

  case 240:
#line 1562 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 4343 "csqpy.c" /* yacc.c:1646  */
    break;

  case 241:
#line 1563 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 4349 "csqpy.c" /* yacc.c:1646  */
    break;

  case 242:
#line 1564 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 4355 "csqpy.c" /* yacc.c:1646  */
    break;

  case 243:
#line 1566 "csqpy.y" /* yacc.c:1646  */
    {
			    if (rqx_registerstatement(pstate, rqx_newstatement(pstate)))
				FAIL(RC_NOMEM);
			    pstate->parseroptions&=~REJECTHACK;
			}
#line 4365 "csqpy.c" /* yacc.c:1646  */
    break;

  case 245:
#line 1573 "csqpy.y" /* yacc.c:1646  */
    {
			    rxx_swappcode(&pstate->pcode, &pstate->ssp->stmt->intovars);
	  }
#line 4373 "csqpy.c" /* yacc.c:1646  */
    break;

  case 246:
#line 1575 "csqpy.y" /* yacc.c:1646  */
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
#line 4392 "csqpy.c" /* yacc.c:1646  */
    break;

  case 247:
#line 1590 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

                            i=rxx_newinstr(pstate);
                            FAILCHECK
                            i->func=rsx_curcon;
			}
#line 4404 "csqpy.c" /* yacc.c:1646  */
    break;

  case 248:
#line 1597 "csqpy.y" /* yacc.c:1646  */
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
#line 4427 "csqpy.c" /* yacc.c:1646  */
    break;

  case 249:
#line 1616 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=RESVARHACK; }
#line 4433 "csqpy.c" /* yacc.c:1646  */
    break;

  case 250:
#line 1617 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions&=~RESVARHACK; }
#line 4439 "csqpy.c" /* yacc.c:1646  */
    break;

  case 251:
#line 1618 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=AGGREGATEHACK; }
#line 4445 "csqpy.c" /* yacc.c:1646  */
    break;

  case 252:
#line 1619 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions&=~AGGREGATEHACK; }
#line 4451 "csqpy.c" /* yacc.c:1646  */
    break;

  case 254:
#line 1622 "csqpy.y" /* yacc.c:1646  */
    {
			    rxx_swappcode(&pstate->pcode,
					  &pstate->ssp->stmt->usingvars);
	  }
#line 4460 "csqpy.c" /* yacc.c:1646  */
    break;

  case 255:
#line 1625 "csqpy.y" /* yacc.c:1646  */
    {
			    markend_sql((yyvsp[-2].tstart));
			    rxx_swappcode(&pstate->pcode,
					  &pstate->ssp->stmt->usingvars);
			}
#line 4470 "csqpy.c" /* yacc.c:1646  */
    break;

  case 256:
#line 1637 "csqpy.y" /* yacc.c:1646  */
    {
			    memset(&(yyval.pcode), 0, sizeof(pcode_t));
			}
#line 4478 "csqpy.c" /* yacc.c:1646  */
    break;

  case 257:
#line 1640 "csqpy.y" /* yacc.c:1646  */
    {
			    markend_sql((yyvsp[-1].tstart));
			    pstate->ssp->stmt->width=pstate->width;
			    memcpy(&(yyval.pcode), &(yyvsp[0].pcode), sizeof(pcode_t));
			}
#line 4488 "csqpy.c" /* yacc.c:1646  */
    break;

  case 258:
#line 1646 "csqpy.y" /* yacc.c:1646  */
    {
			    memset(&(yyval.pcode), 0, sizeof(pcode_t));
			    pstate->ssp->stmt->fmt_type=FMT_BRIEF;
			}
#line 4497 "csqpy.c" /* yacc.c:1646  */
    break;

  case 259:
#line 1650 "csqpy.y" /* yacc.c:1646  */
    {
			    memset(&(yyval.pcode), 0, sizeof(pcode_t));
			    rxx_swappcode(&pstate->pcode, &(yyval.pcode));
			}
#line 4506 "csqpy.c" /* yacc.c:1646  */
    break;

  case 260:
#line 1653 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.pcode)=(yyvsp[-2].pcode);
			    rxx_swappcode(&pstate->pcode, &(yyval.pcode));
			}
#line 4515 "csqpy.c" /* yacc.c:1646  */
    break;

  case 261:
#line 1657 "csqpy.y" /* yacc.c:1646  */
    {
			    memset(&(yyval.pcode), 0, sizeof(pcode_t));
			    rxx_swappcode(&pstate->pcode, &(yyval.pcode));
			}
#line 4524 "csqpy.c" /* yacc.c:1646  */
    break;

  case 262:
#line 1660 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.pcode)=(yyvsp[-2].pcode);
			    rxx_swappcode(&pstate->pcode, &(yyval.pcode));
			    pstate->ssp->stmt->fmt_type=FMT_DELIMITED;
			}
#line 4534 "csqpy.c" /* yacc.c:1646  */
    break;

  case 263:
#line 1666 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->stmt->fmt_type=FMT_FULL; }
#line 4540 "csqpy.c" /* yacc.c:1646  */
    break;

  case 264:
#line 1667 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->stmt->fmt_type=FMT_VERTICAL; }
#line 4546 "csqpy.c" /* yacc.c:1646  */
    break;

  case 265:
#line 1669 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_constant;
			    rxu_setnull(&i->constant, CINTTYPE);
		        }
#line 4559 "csqpy.c" /* yacc.c:1646  */
    break;

  case 267:
#line 1679 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_emptylist;
			}
#line 4571 "csqpy.c" /* yacc.c:1646  */
    break;

  case 269:
#line 1687 "csqpy.y" /* yacc.c:1646  */
    {
			    if (pstate->ssp->stmt->fmt_type!=FMT_FULL)
				FAIL(RC_NOFMT)
			    pstate->ssp->stmt->options|=SO_REPEATHEADERS;
			}
#line 4581 "csqpy.c" /* yacc.c:1646  */
    break;

  case 270:
#line 1693 "csqpy.y" /* yacc.c:1646  */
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
#line 4607 "csqpy.c" /* yacc.c:1646  */
    break;

  case 271:
#line 1715 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).type=(yyvsp[0].stack).type;
			}
#line 4615 "csqpy.c" /* yacc.c:1646  */
    break;

  case 272:
#line 1718 "csqpy.y" /* yacc.c:1646  */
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
#line 4639 "csqpy.c" /* yacc.c:1646  */
    break;

  case 273:
#line 1738 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).type=KW_PATTERN;
			}
#line 4647 "csqpy.c" /* yacc.c:1646  */
    break;

  case 274:
#line 1741 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).type=KW_DELIMITED;
			}
#line 4655 "csqpy.c" /* yacc.c:1646  */
    break;

  case 275:
#line 1744 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).type=~KW_DELIMITED;
			}
#line 4663 "csqpy.c" /* yacc.c:1646  */
    break;

  case 279:
#line 1753 "csqpy.y" /* yacc.c:1646  */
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
#line 4680 "csqpy.c" /* yacc.c:1646  */
    break;

  case 280:
#line 1766 "csqpy.y" /* yacc.c:1646  */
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
#line 4696 "csqpy.c" /* yacc.c:1646  */
    break;

  case 282:
#line 1779 "csqpy.y" /* yacc.c:1646  */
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
#line 4712 "csqpy.c" /* yacc.c:1646  */
    break;

  case 286:
#line 1795 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_rejectfile;
			    pstate->parseroptions|=REJECTHACK;
			}
#line 4725 "csqpy.c" /* yacc.c:1646  */
    break;

  case 288:
#line 1805 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_rejectsize;
			}
#line 4737 "csqpy.c" /* yacc.c:1646  */
    break;

  case 292:
#line 1824 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_constant;
				    rxu_setnull(&i->constant, CINTTYPE);
				}
#line 4750 "csqpy.c" /* yacc.c:1646  */
    break;

  case 293:
#line 1836 "csqpy.y" /* yacc.c:1646  */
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
#line 4766 "csqpy.c" /* yacc.c:1646  */
    break;

  case 294:
#line 1847 "csqpy.y" /* yacc.c:1646  */
    {
				    if (!(pstate->parseroptions & MULTIASSNHACK))
				    {
					instruction_t *i;

					i=rxx_newinstr(pstate);
					FAILCHECK
					i->func=rxo_checkfunc;
				    }
				}
#line 4781 "csqpy.c" /* yacc.c:1646  */
    break;

  case 295:
#line 1857 "csqpy.y" /* yacc.c:1646  */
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
#line 4800 "csqpy.c" /* yacc.c:1646  */
    break;

  case 296:
#line 1871 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    i->func=rxo_listcount;
				    i->constant.count=1;
				    i=rxx_newinstr(pstate);
				    i->func=(yyvsp[0].fntok)->tl_func;
				}
#line 4814 "csqpy.c" /* yacc.c:1646  */
    break;

  case 297:
#line 1880 "csqpy.y" /* yacc.c:1646  */
    {
		   parsestack_t p;

		   p.type=KW_CASE;
		   fgw_stackpush(&pstate->parsestack, (char *) &p);
	       }
#line 4825 "csqpy.c" /* yacc.c:1646  */
    break;

  case 298:
#line 1885 "csqpy.y" /* yacc.c:1646  */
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
#line 4845 "csqpy.c" /* yacc.c:1646  */
    break;

  case 299:
#line 1900 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_dpipe;
				}
#line 4857 "csqpy.c" /* yacc.c:1646  */
    break;

  case 300:
#line 1907 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_picture;
				}
#line 4869 "csqpy.c" /* yacc.c:1646  */
    break;

  case 301:
#line 1914 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_add;
				}
#line 4881 "csqpy.c" /* yacc.c:1646  */
    break;

  case 302:
#line 1921 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_sub;
				}
#line 4893 "csqpy.c" /* yacc.c:1646  */
    break;

  case 303:
#line 1928 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_mul;
				}
#line 4905 "csqpy.c" /* yacc.c:1646  */
    break;

  case 304:
#line 1935 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_div;
				}
#line 4917 "csqpy.c" /* yacc.c:1646  */
    break;

  case 305:
#line 1942 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 4923 "csqpy.c" /* yacc.c:1646  */
    break;

  case 306:
#line 1942 "csqpy.y" /* yacc.c:1646  */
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
#line 4939 "csqpy.c" /* yacc.c:1646  */
    break;

  case 307:
#line 1953 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 4945 "csqpy.c" /* yacc.c:1646  */
    break;

  case 308:
#line 1953 "csqpy.y" /* yacc.c:1646  */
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
#line 4961 "csqpy.c" /* yacc.c:1646  */
    break;

  case 309:
#line 1964 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 4967 "csqpy.c" /* yacc.c:1646  */
    break;

  case 310:
#line 1964 "csqpy.y" /* yacc.c:1646  */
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
#line 4983 "csqpy.c" /* yacc.c:1646  */
    break;

  case 311:
#line 1975 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    i->func=rxo_minus;
				}
#line 4994 "csqpy.c" /* yacc.c:1646  */
    break;

  case 312:
#line 1981 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    i->func=rxo_plus;
				}
#line 5005 "csqpy.c" /* yacc.c:1646  */
    break;

  case 313:
#line 1987 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    if (!(pstate->parseroptions & AGGREGATEHACK))
					FAILSYN
				    i=rxx_newinstr(pstate);
				    i->func=rxo_colvalue;
				}
#line 5018 "csqpy.c" /* yacc.c:1646  */
    break;

  case 315:
#line 2001 "csqpy.y" /* yacc.c:1646  */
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
#line 5040 "csqpy.c" /* yacc.c:1646  */
    break;

  case 316:
#line 2018 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    (yyvsp[0].instr).func=rxo_variable;
				    if (pstate->parseroptions & SAFECOPYHACK)
					(yyvsp[0].instr).flags|=RT_SAFECOPY;
				    fgw_move(i, &(yyvsp[0].instr), sizeof(instruction_t));
				}
#line 5055 "csqpy.c" /* yacc.c:1646  */
    break;

  case 319:
#line 2035 "csqpy.y" /* yacc.c:1646  */
    {
			    parsestack_t p;

			    p.type=KW_IN;
			    fgw_stackpush(&pstate->parsestack, (char *) &p);
			}
#line 5066 "csqpy.c" /* yacc.c:1646  */
    break;

  case 320:
#line 2040 "csqpy.y" /* yacc.c:1646  */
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
#line 5094 "csqpy.c" /* yacc.c:1646  */
    break;

  case 321:
#line 2063 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_between;
				    i->constant.type=((yyvsp[-3].stack).type==KW_BETWEEN);
				}
#line 5107 "csqpy.c" /* yacc.c:1646  */
    break;

  case 322:
#line 2071 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_matches;
				    i->constant.type=((yyvsp[-2].stack).type==KW_MATCHES);
				}
#line 5120 "csqpy.c" /* yacc.c:1646  */
    break;

  case 323:
#line 2079 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_like;
				    i->constant.type=((yyvsp[-2].stack).type==KW_LIKE);
				}
#line 5133 "csqpy.c" /* yacc.c:1646  */
    break;

  case 324:
#line 2087 "csqpy.y" /* yacc.c:1646  */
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
#line 5150 "csqpy.c" /* yacc.c:1646  */
    break;

  case 325:
#line 2099 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_or;
				}
#line 5162 "csqpy.c" /* yacc.c:1646  */
    break;

  case 326:
#line 2106 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_and;
				}
#line 5174 "csqpy.c" /* yacc.c:1646  */
    break;

  case 327:
#line 2113 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_not;
				}
#line 5186 "csqpy.c" /* yacc.c:1646  */
    break;

  case 328:
#line 2120 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_isnull;
				    i->constant.type=CINTTYPE;
				    i->constant.val.intvalue=((yyvsp[0].stack).type==KW_NULLVALUE);
				}
#line 5200 "csqpy.c" /* yacc.c:1646  */
    break;

  case 329:
#line 2129 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_eq;
				}
#line 5212 "csqpy.c" /* yacc.c:1646  */
    break;

  case 330:
#line 2136 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_ne;
				}
#line 5224 "csqpy.c" /* yacc.c:1646  */
    break;

  case 331:
#line 2143 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_le;
				}
#line 5236 "csqpy.c" /* yacc.c:1646  */
    break;

  case 332:
#line 2150 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_lt;
				}
#line 5248 "csqpy.c" /* yacc.c:1646  */
    break;

  case 333:
#line 2157 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_ge;
				}
#line 5260 "csqpy.c" /* yacc.c:1646  */
    break;

  case 334:
#line 2164 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_gt;
				}
#line 5272 "csqpy.c" /* yacc.c:1646  */
    break;

  case 336:
#line 2173 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_tointeger;
				    (yyval.instr).constant.totype=CINTTYPE;
				}
#line 5281 "csqpy.c" /* yacc.c:1646  */
    break;

  case 337:
#line 2177 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todouble;
				    (yyval.instr).constant.totype=CFLOATTYPE;
				}
#line 5290 "csqpy.c" /* yacc.c:1646  */
    break;

  case 338:
#line 2181 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todecimal;
				    (yyval.instr).constant.type=CDECIMALTYPE;
				    (yyval.instr).constant.totype=CDECIMALTYPE;
				}
#line 5300 "csqpy.c" /* yacc.c:1646  */
    break;

  case 339:
#line 2186 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todecimal;
				    (yyval.instr).constant.type=CMONEYTYPE;
				    (yyval.instr).constant.totype=CMONEYTYPE;
				}
#line 5310 "csqpy.c" /* yacc.c:1646  */
    break;

  case 340:
#line 2191 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todate;
				    (yyval.instr).constant.totype=CDATETYPE;
				}
#line 5319 "csqpy.c" /* yacc.c:1646  */
    break;

  case 341:
#line 2195 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todatetime;
				    (yyval.instr).constant.type=CINTTYPE;
				    (yyval.instr).constant.totype=CDTIMETYPE;
				    (yyval.instr).constant.val.intvalue=(yyvsp[0].stack).val.intvalue;
				}
#line 5330 "csqpy.c" /* yacc.c:1646  */
    break;

  case 342:
#line 2201 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_tointerval;
				    (yyval.instr).constant.type=CINTTYPE;
				    (yyval.instr).constant.totype=CINVTYPE;
				    (yyval.instr).constant.val.intvalue=(yyvsp[0].stack).val.intvalue;
				}
#line 5341 "csqpy.c" /* yacc.c:1646  */
    break;

  case 343:
#line 2207 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_tostring;
				    (yyval.instr).constant.totype=CSTRINGTYPE;
				}
#line 5350 "csqpy.c" /* yacc.c:1646  */
    break;

  case 344:
#line 2211 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_tobyte;
				    (yyval.instr).constant.totype=FGWBYTETYPE;
				}
#line 5359 "csqpy.c" /* yacc.c:1646  */
    break;

  case 345:
#line 2216 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    fgw_move(i, &(yyvsp[0].instr), sizeof(instruction_t));
				}
#line 5371 "csqpy.c" /* yacc.c:1646  */
    break;

  case 346:
#line 2224 "csqpy.y" /* yacc.c:1646  */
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
#line 5417 "csqpy.c" /* yacc.c:1646  */
    break;

  case 347:
#line 2265 "csqpy.y" /* yacc.c:1646  */
    {
				    if (!(pstate->parseroptions & AGGREGATEHACK))
					FAILSYN
				    (yyval.instr).func=rxo_column;
				}
#line 5427 "csqpy.c" /* yacc.c:1646  */
    break;

  case 348:
#line 2271 "csqpy.y" /* yacc.c:1646  */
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
#line 5475 "csqpy.c" /* yacc.c:1646  */
    break;

  case 349:
#line 2315 "csqpy.y" /* yacc.c:1646  */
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
#line 5516 "csqpy.c" /* yacc.c:1646  */
    break;

  case 350:
#line 2352 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=0;
				    (yyval.stack).count=0;
				    (yyval.stack).flags=0;
				}
#line 5526 "csqpy.c" /* yacc.c:1646  */
    break;

  case 351:
#line 2357 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=RT_HASHASH;
				    (yyval.stack).count=(yyvsp[-1].stack).count;
				    (yyval.stack).flags=(yyvsp[-1].stack).flags;
				}
#line 5536 "csqpy.c" /* yacc.c:1646  */
    break;

  case 352:
#line 2367 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxf_user;
				}
#line 5551 "csqpy.c" /* yacc.c:1646  */
    break;

  case 353:
#line 2380 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxf_wait;
				}
#line 5566 "csqpy.c" /* yacc.c:1646  */
    break;

  case 354:
#line 2393 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    if (!(pstate->parseroptions & AGGREGATEHACK))
					FAILSYN
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_countstar;
				}
#line 5580 "csqpy.c" /* yacc.c:1646  */
    break;

  case 355:
#line 2402 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    fgw_move(i, &(yyvsp[-1].instr), sizeof(instruction_t));
				    i->func=rxo_counthash;
				    i->flags|=RT_RESVAR;
				}
#line 5594 "csqpy.c" /* yacc.c:1646  */
    break;

  case 356:
#line 2411 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=(yyvsp[-1].fntok)->tl_func;
				    i->constant.flags=EF_FUNCCOUNT;
				}
#line 5607 "csqpy.c" /* yacc.c:1646  */
    break;

  case 357:
#line 2419 "csqpy.y" /* yacc.c:1646  */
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
#line 5625 "csqpy.c" /* yacc.c:1646  */
    break;

  case 358:
#line 2432 "csqpy.y" /* yacc.c:1646  */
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
#line 5641 "csqpy.c" /* yacc.c:1646  */
    break;

  case 359:
#line 2443 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 5647 "csqpy.c" /* yacc.c:1646  */
    break;

  case 360:
#line 2443 "csqpy.y" /* yacc.c:1646  */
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
#line 5669 "csqpy.c" /* yacc.c:1646  */
    break;

  case 361:
#line 2468 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 5675 "csqpy.c" /* yacc.c:1646  */
    break;

  case 362:
#line 2468 "csqpy.y" /* yacc.c:1646  */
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
#line 5703 "csqpy.c" /* yacc.c:1646  */
    break;

  case 363:
#line 2492 "csqpy.y" /* yacc.c:1646  */
    { (yyval.fntok)=(yyvsp[0].fntok); }
#line 5709 "csqpy.c" /* yacc.c:1646  */
    break;

  case 364:
#line 2493 "csqpy.y" /* yacc.c:1646  */
    { (yyval.fntok)=(yyvsp[0].fntok); }
#line 5715 "csqpy.c" /* yacc.c:1646  */
    break;

  case 365:
#line 2495 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				}
#line 5727 "csqpy.c" /* yacc.c:1646  */
    break;

  case 368:
#line 2506 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.insptr)=rxx_newinstr(pstate);
				    FAILCHECK
				    (yyval.insptr)->func=rxo_emptylist;
				}
#line 5737 "csqpy.c" /* yacc.c:1646  */
    break;

  case 369:
#line 2511 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.insptr)=rxx_newinstr(pstate);
				    FAILCHECK
				    (yyval.insptr)->func=rxo_emptylist;
				}
#line 5747 "csqpy.c" /* yacc.c:1646  */
    break;

  case 370:
#line 2516 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.insptr)=(yyvsp[-1].insptr);
				}
#line 5755 "csqpy.c" /* yacc.c:1646  */
    break;

  case 371:
#line 2520 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).flags=RT_HASSUB1;
				}
#line 5763 "csqpy.c" /* yacc.c:1646  */
    break;

  case 372:
#line 2523 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).flags=RT_HASSUB2;
				}
#line 5771 "csqpy.c" /* yacc.c:1646  */
    break;

  case 373:
#line 2527 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_constant;
				    (yyval.instr).constant.type=CINTTYPE;
				    (yyval.instr).constant.val.intvalue=-1;
				}
#line 5781 "csqpy.c" /* yacc.c:1646  */
    break;

  case 374:
#line 2532 "csqpy.y" /* yacc.c:1646  */
    {
				    if ((yyvsp[-2].stack).type>(yyvsp[0].stack).type)
					FAIL(RC_IQUAL)
				    (yyval.instr).func=rxo_constant;
				    (yyval.instr).constant.type=CINTTYPE;
				    (yyval.instr).constant.val.intvalue=TU_DTENCODE((yyvsp[-2].stack).type,
								     (yyvsp[0].stack).type);
				}
#line 5794 "csqpy.c" /* yacc.c:1646  */
    break;

  case 375:
#line 2541 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=CINTTYPE;
				    (yyval.stack).val.intvalue=-1;
				}
#line 5803 "csqpy.c" /* yacc.c:1646  */
    break;

  case 376:
#line 2545 "csqpy.y" /* yacc.c:1646  */
    {
				    if ((yyvsp[-2].stack).type>(yyvsp[0].stack).type)
					FAIL(RC_IQUAL)
				    (yyval.stack).type=CINTTYPE;
				    (yyval.stack).val.intvalue=TU_DTENCODE((yyvsp[-2].stack).type,
								(yyvsp[0].stack).type);
				}
#line 5815 "csqpy.c" /* yacc.c:1646  */
    break;

  case 377:
#line 2553 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack)=(yyvsp[0].stack);
				}
#line 5823 "csqpy.c" /* yacc.c:1646  */
    break;

  case 378:
#line 2556 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_F1;
				}
#line 5831 "csqpy.c" /* yacc.c:1646  */
    break;

  case 379:
#line 2560 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack)=(yyvsp[0].stack);
				}
#line 5839 "csqpy.c" /* yacc.c:1646  */
    break;

  case 380:
#line 2563 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack)=(yyvsp[0].stack);
				}
#line 5847 "csqpy.c" /* yacc.c:1646  */
    break;

  case 381:
#line 2567 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_F5;
				}
#line 5855 "csqpy.c" /* yacc.c:1646  */
    break;

  case 382:
#line 2570 "csqpy.y" /* yacc.c:1646  */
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
#line 5884 "csqpy.c" /* yacc.c:1646  */
    break;

  case 383:
#line 2595 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_YEAR;
				}
#line 5892 "csqpy.c" /* yacc.c:1646  */
    break;

  case 384:
#line 2598 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_MONTH;
				}
#line 5900 "csqpy.c" /* yacc.c:1646  */
    break;

  case 385:
#line 2601 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_DAY;
				}
#line 5908 "csqpy.c" /* yacc.c:1646  */
    break;

  case 386:
#line 2604 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_HOUR;
				}
#line 5916 "csqpy.c" /* yacc.c:1646  */
    break;

  case 387:
#line 2607 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_MINUTE;
				}
#line 5924 "csqpy.c" /* yacc.c:1646  */
    break;

  case 388:
#line 2610 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_SECOND;
				}
#line 5932 "csqpy.c" /* yacc.c:1646  */
    break;

  case 395:
#line 2623 "csqpy.y" /* yacc.c:1646  */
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
#line 5948 "csqpy.c" /* yacc.c:1646  */
    break;

  case 396:
#line 2633 "csqpy.y" /* yacc.c:1646  */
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
#line 5967 "csqpy.c" /* yacc.c:1646  */
    break;

  case 397:
#line 2648 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_elseexpr;
				}
#line 5979 "csqpy.c" /* yacc.c:1646  */
    break;

  case 399:
#line 2656 "csqpy.y" /* yacc.c:1646  */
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
#line 5995 "csqpy.c" /* yacc.c:1646  */
    break;

  case 400:
#line 2666 "csqpy.y" /* yacc.c:1646  */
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
#line 6014 "csqpy.c" /* yacc.c:1646  */
    break;

  case 402:
#line 2682 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_constant;
				    rxu_setnull(&i->constant, CINTTYPE);
				}
#line 6027 "csqpy.c" /* yacc.c:1646  */
    break;

  case 403:
#line 2691 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_NULLVALUE;
				}
#line 6035 "csqpy.c" /* yacc.c:1646  */
    break;

  case 404:
#line 2694 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_NULLVALUE;
				}
#line 6043 "csqpy.c" /* yacc.c:1646  */
    break;

  case 407:
#line 2701 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.insptr)=rxx_newinstr(pstate);
			    FAILCHECK
			    (yyval.insptr)->func=rxo_listcount;
			    (yyval.insptr)->constant.count=(yyvsp[0].stack).count;
			    (yyval.insptr)->constant.flags=(yyvsp[0].stack).flags;
			}
#line 6055 "csqpy.c" /* yacc.c:1646  */
    break;

  case 408:
#line 2709 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).count=(yyvsp[-2].stack).count+1;
				    (yyval.stack).flags=(yyvsp[-2].stack).flags|(yyvsp[0].stack).flags;
				}
#line 6064 "csqpy.c" /* yacc.c:1646  */
    break;

  case 409:
#line 2713 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).count=1;
				    (yyval.stack).flags|=(yyvsp[0].stack).flags;
				}
#line 6073 "csqpy.c" /* yacc.c:1646  */
    break;

  case 410:
#line 2718 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).flags=0;
				}
#line 6081 "csqpy.c" /* yacc.c:1646  */
    break;

  case 411:
#line 2721 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=(yyvsp[-1].fntok)->tl_func;
				    i->constant.flags|=(yyvsp[0].stack).flags;
				    (yyval.stack).flags=EF_VARIABLELIST;
				}
#line 6095 "csqpy.c" /* yacc.c:1646  */
    break;

  case 412:
#line 2730 "csqpy.y" /* yacc.c:1646  */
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
#line 6111 "csqpy.c" /* yacc.c:1646  */
    break;

  case 413:
#line 2741 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;
	
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    fgw_move(i, &(yyvsp[-2].instr), sizeof(instruction_t));
				}
#line 6123 "csqpy.c" /* yacc.c:1646  */
    break;

  case 414:
#line 2747 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;
	
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_varlist;
				    if (pstate->parseroptions & SAFECOPYHACK)
					 i->flags|=RT_SAFECOPY;
				    (yyval.stack).flags=EF_VARIABLELIST;
				}
#line 6138 "csqpy.c" /* yacc.c:1646  */
    break;

  case 415:
#line 2757 "csqpy.y" /* yacc.c:1646  */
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
#line 6176 "csqpy.c" /* yacc.c:1646  */
    break;

  case 416:
#line 2790 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_to;
				    (yyval.stack).flags=EF_VARIABLELIST;
				}
#line 6189 "csqpy.c" /* yacc.c:1646  */
    break;

  case 417:
#line 2799 "csqpy.y" /* yacc.c:1646  */
    {
				    if ((yyvsp[0].insptr)->constant.count && (yyvsp[-1].fntok)->tl_parmcount==0)
					FAIL(RC_WACNT)
				    if ((yyvsp[-1].fntok)->tl_parmcount>0)
					(yyvsp[0].insptr)->constant.val.intvalue=(yyvsp[-1].fntok)->tl_parmcount;
				    (yyval.fntok)=(yyvsp[-1].fntok);
				}
#line 6201 "csqpy.c" /* yacc.c:1646  */
    break;

  case 418:
#line 2806 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				    (yyval.fntok)=(yyvsp[0].fntok);
				}
#line 6214 "csqpy.c" /* yacc.c:1646  */
    break;

  case 419:
#line 2815 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).flags=0;
				}
#line 6222 "csqpy.c" /* yacc.c:1646  */
    break;

  case 420:
#line 2818 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).flags=EF_FUNCHASH;
				}
#line 6230 "csqpy.c" /* yacc.c:1646  */
    break;

  case 421:
#line 2822 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_IN;
				}
#line 6238 "csqpy.c" /* yacc.c:1646  */
    break;

  case 422:
#line 2825 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_IN;
				}
#line 6246 "csqpy.c" /* yacc.c:1646  */
    break;

  case 423:
#line 2829 "csqpy.y" /* yacc.c:1646  */
    {
				    parsestack_t p;
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    p.type=~KW_IN;
				    p.instr=i;
				    fgw_stackpush(&pstate->parsestack, (char *) &p);
				}
#line 6261 "csqpy.c" /* yacc.c:1646  */
    break;

  case 424:
#line 2839 "csqpy.y" /* yacc.c:1646  */
    {
				    parsestack_t p;
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    p.type=~KW_IN;
				    p.instr=i;
				    fgw_stackpush(&pstate->parsestack, (char *) &p);
				}
#line 6276 "csqpy.c" /* yacc.c:1646  */
    break;

  case 425:
#line 2850 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_BETWEEN;
				}
#line 6284 "csqpy.c" /* yacc.c:1646  */
    break;

  case 426:
#line 2853 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_BETWEEN;
				}
#line 6292 "csqpy.c" /* yacc.c:1646  */
    break;

  case 427:
#line 2857 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_MATCHES;
				}
#line 6300 "csqpy.c" /* yacc.c:1646  */
    break;

  case 428:
#line 2860 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_MATCHES;
				}
#line 6308 "csqpy.c" /* yacc.c:1646  */
    break;

  case 429:
#line 2864 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_LIKE;
				}
#line 6316 "csqpy.c" /* yacc.c:1646  */
    break;

  case 430:
#line 2867 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_LIKE;
				}
#line 6324 "csqpy.c" /* yacc.c:1646  */
    break;

  case 431:
#line 2871 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_REGEXP;
				}
#line 6332 "csqpy.c" /* yacc.c:1646  */
    break;

  case 432:
#line 2874 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_REGEXP;
				}
#line 6340 "csqpy.c" /* yacc.c:1646  */
    break;

  case 434:
#line 2879 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_constant;
				    i->constant.type=CSTRINGTYPE;
				    i->constant.flags|=EF_NOTONTSS;
				    i->constant.val.string="\\";
				}
#line 6355 "csqpy.c" /* yacc.c:1646  */
    break;

  case 435:
#line 2896 "csqpy.y" /* yacc.c:1646  */
    {
				    if (yychar==TOK_ERROR)
					YYERROR;
				}
#line 6364 "csqpy.c" /* yacc.c:1646  */
    break;

  case 436:
#line 2903 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.tstart)=pstate->tokstart;

/* hack alert - we want the parsing to terminate, but we don't want to accept yet
   hence we fool the parser into thinking that the input has ended */
				    yychar=0;
				    DRAIN_STMT;
				}
#line 6377 "csqpy.c" /* yacc.c:1646  */
    break;


#line 6381 "csqpy.c" /* yacc.c:1646  */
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
#line 2911 "csqpy.y" /* yacc.c:1906  */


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
    "esac", NULL, KW_ESAC, 0, 0, NULL,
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
    "initcap", rxf_initcap, KW_FNCT, 0, 1, NULL,
    "getopt", rxf_getopt, KW_FNCT, 0, -1, NULL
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
	    else if (stop_tok==KW_WHEN)
	    {
		pstate->phase1.next_stmt_start=pstate->tokstart;
		goto end;
	    }
	    break;
	  case TOK_ERROR:
	  case ';':
	  case 0:
	    pstate->phase1.next_stmt_start=pstate->ibufp;
	    goto end;
	  default:
	    if (stop_tok && tok==stop_tok && case_depth==0)
	    {
		pstate->phase1.next_stmt_start=(stop_tok==KW_WHEN)?
						pstate->tokstart:
						pstate->ibufp;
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
	      case KW_CASE:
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
