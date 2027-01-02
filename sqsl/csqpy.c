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
	Copyright (C) 1992-2027 Marco Greco (marcogrecopriolo@gmail.com)

	Initial release: Mar 00
	Current release: Jan 27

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
    KW_DEFINE = 259,
    KW_INSERT = 260,
    KW_SELECT = 261,
    KW_EXECUTE = 262,
    KW_CALL = 263,
    KW_INTO = 264,
    KW_USING = 265,
    KW_FORMAT = 266,
    KW_CNST = 267,
    KW_VAR = 268,
    KW_FNCT = 269,
    KW_FNCS = 270,
    KW_FNCL = 271,
    KW_FNCV = 272,
    KW_FNDP = 273,
    KW_FNDN = 274,
    KW_PFIXFNCT = 275,
    TOK_ERROR = 276,
    KW_XPRTOK = 277,
    KW_LSTTOK = 278,
    KW_VARTOK = 279,
    KW_VASTOK = 280,
    KW_LASTOK = 281,
    KW_BEGIN = 282,
    KW_IMMEDIATE = 283,
    KW_COMPOUND = 284,
    KW_S_END = 285,
    KW_QUIT = 286,
    KW_FOR = 287,
    KW_FOREACH = 288,
    KW_WHILE = 289,
    KW_CLONE = 290,
    KW_PARENT = 291,
    KW_WAIT = 292,
    KW_IF = 293,
    KW_ELIF = 294,
    KW_ELSE = 295,
    KW_FI = 296,
    KW_ESAC = 297,
    KW_THEN = 298,
    KW_DO = 299,
    KW_DONE = 300,
    KW_C_END = 301,
    KW_CONTINUE = 302,
    KW_BREAK = 303,
    KW_EXIT = 304,
    KW_RETURN = 305,
    KW_DISPLAY = 306,
    KW_LET = 307,
    KW_DISPOSE = 308,
    KW_STORE = 309,
    KW_LOAD = 310,
    KW_UNLOAD = 311,
    KW_WHENEVER = 312,
    KW_PIPE = 313,
    KW_APPEND = 314,
    KW_OUTPUT = 315,
    KW_WRITE = 316,
    KW_INPUT = 317,
    KW_READ = 318,
    KW_WIDTH = 319,
    KW_REJECT = 320,
    KW_BLOCKSIZE = 321,
    KW_DELETE = 322,
    KW_UPDATE = 323,
    KW_CREATE = 324,
    KW_PREPARE = 325,
    KW_FREE = 326,
    KW_CONNECT = 327,
    KW_DISCONNECT = 328,
    KW_S_SET = 329,
    KW_CONNECTION = 330,
    KW_AS = 331,
    KW_USER = 332,
    KW_SOURCE = 333,
    KW_CURSOR = 334,
    KW_WITH = 335,
    KW_HOLD = 336,
    KW_SQLTOK = 337,
    KW_PROCEDURE = 338,
    KW_FUNCTION = 339,
    KW_ERROR = 340,
    KW_LOG = 341,
    KW_STOP = 342,
    KW_DEFAULT = 343,
    KW_PLAIN = 344,
    KW_HTML = 345,
    KW_RETURNING = 346,
    KW_IN = 347,
    KW_AGGREGATE = 348,
    KW_AUTOCOMMIT = 349,
    KW_PATTERN = 350,
    KW_EXTRACTOR = 351,
    KW_FROM = 352,
    KW_TO = 353,
    KW_BY = 354,
    KW_DELIMITER = 355,
    KW_BRIEF = 356,
    KW_VERTICAL = 357,
    KW_FULL = 358,
    KW_DELIMITED = 359,
    KW_REGEXP = 360,
    KW_HEADERS = 361,
    KW_REPEAT = 362,
    KW_TEMP = 363,
    KW_SCRATCH = 364,
    KW_EXTERNAL = 365,
    KW_SPLIT = 366,
    KW_COUNT = 367,
    KW_COLUMN = 368,
    KW_PICTURE = 369,
    KW_CASE = 370,
    KW_WHEN = 371,
    KW_IS = 372,
    KW_NULLVALUE = 373,
    KW_BETWEEN = 374,
    KW_MATCHES = 375,
    KW_LIKE = 376,
    KW_ESCAPE = 377,
    KW_KWCAST = 378,
    KW_TYPEINT = 379,
    KW_TYPEFLOAT = 380,
    KW_TYPEDEC = 381,
    KW_TYPEMONEY = 382,
    KW_TYPEDTIME = 383,
    KW_TYPEINTVL = 384,
    KW_TYPEDATE = 385,
    KW_TYPESTRING = 386,
    KW_TYPEBYTE = 387,
    KW_YEAR = 388,
    KW_MONTH = 389,
    KW_DAY = 390,
    KW_HOUR = 391,
    KW_MINUTE = 392,
    KW_SECOND = 393,
    KW_FRACTION = 394,
    KW_ASSIGN = 395,
    KW_OR = 396,
    KW_AND = 397,
    KW_EQ = 398,
    KW_NEQ = 399,
    KW_LEQ = 400,
    KW_GEQ = 401,
    KW_NOT = 402,
    KW_DPIPE = 403,
    KW_OPCAST = 404,
    KW_NEG = 405,
    KW_PLUS = 406,
    KW_UNITS = 407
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

#line 471 "csqpy.c" /* yacc.c:355  */
};

typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE csqpylval;

int csqpyparse (void);



/* Copy the second part of user declarations.  */

#line 488 "csqpy.c" /* yacc.c:358  */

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
#define YYLAST   1682

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  168
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  206
/* YYNRULES -- Number of rules.  */
#define YYNRULES  447
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  851

/* YYTRANSLATE[YYX] -- Symbol number corresponding to YYX as returned
   by yylex, with out-of-bounds checking.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   407

#define YYTRANSLATE(YYX)                                                \
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, without out-of-bounds checking.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,   160,     2,     2,     2,
     161,   162,   154,   153,   163,   152,   164,   155,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,   167,     2,
     146,   143,   148,     2,     2,     2,     2,     2,     2,     2,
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
     135,   136,   137,   138,   139,   140,   141,   142,   144,   145,
     147,   149,   150,   151,   156,   157,   158,   159
};

#if YYDEBUG
  /* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   293,   293,   293,   305,   317,   329,   341,   341,   350,
     350,   375,   389,   389,   415,   415,   441,   442,   442,   478,
     484,   484,   510,   514,   510,   544,   570,   570,   585,   586,
     588,   593,   599,   600,   605,   605,   656,   689,   697,   689,
     701,   709,   701,   713,   713,   723,   733,   743,   743,   760,
     760,   770,   771,   772,   773,   774,   775,   777,   778,   780,
     781,   783,   784,   789,   797,   789,   802,   802,   818,   818,
     822,   831,   842,   822,   852,   854,   862,   852,   870,   870,
     874,   874,   878,   878,   883,   884,   886,   887,   894,   897,
     899,   903,   904,   908,   912,   912,   930,   934,   936,   939,
     941,   942,   948,   952,   956,   960,   964,   968,   977,   977,
     983,   984,   985,   989,   990,   994,   995,   996,   997,  1012,
    1027,  1031,  1035,  1037,  1038,  1042,  1046,  1050,  1054,  1059,
    1061,  1068,  1075,  1083,  1088,  1090,  1091,  1093,  1094,  1096,
    1097,  1099,  1124,  1141,  1159,  1160,  1162,  1163,  1165,  1166,
    1168,  1169,  1171,  1172,  1174,  1178,  1186,  1187,  1195,  1195,
    1208,  1208,  1226,  1232,  1233,  1234,  1235,  1238,  1240,  1241,
    1248,  1249,  1250,  1252,  1254,  1255,  1255,  1266,  1267,  1269,
    1270,  1272,  1272,  1289,  1291,  1292,  1294,  1295,  1297,  1298,
    1300,  1300,  1318,  1319,  1321,  1322,  1324,  1333,  1343,  1344,
    1350,  1351,  1351,  1367,  1375,  1375,  1383,  1390,  1390,  1405,
    1422,  1422,  1438,  1446,  1438,  1461,  1463,  1466,  1469,  1472,
    1475,  1479,  1480,  1490,  1498,  1508,  1508,  1515,  1519,  1524,
    1527,  1527,  1538,  1548,  1548,  1564,  1576,  1586,  1591,  1591,
    1609,  1609,  1619,  1637,  1638,  1639,  1641,  1642,  1651,  1652,
    1653,  1655,  1656,  1657,  1659,  1665,  1666,  1666,  1683,  1690,
    1709,  1709,  1711,  1711,  1714,  1715,  1715,  1730,  1733,  1739,
    1743,  1743,  1750,  1750,  1759,  1760,  1762,  1770,  1772,  1779,
    1780,  1786,  1808,  1811,  1831,  1834,  1837,  1841,  1843,  1844,
    1846,  1859,  1870,  1872,  1883,  1885,  1887,  1888,  1897,  1898,
    1910,  1911,  1916,  1917,  1926,  1936,  1950,  1959,  1959,  1979,
    1986,  1993,  2000,  2007,  2014,  2021,  2021,  2032,  2032,  2043,
    2043,  2054,  2060,  2066,  2079,  2080,  2097,  2108,  2109,  2114,
    2114,  2142,  2150,  2158,  2166,  2178,  2185,  2192,  2199,  2208,
    2215,  2222,  2229,  2236,  2243,  2250,  2252,  2256,  2260,  2265,
    2270,  2274,  2280,  2286,  2290,  2295,  2303,  2344,  2350,  2394,
    2431,  2436,  2446,  2459,  2472,  2481,  2490,  2498,  2511,  2523,
    2534,  2534,  2559,  2559,  2583,  2584,  2586,  2594,  2595,  2597,
    2602,  2607,  2611,  2616,  2620,  2625,  2634,  2638,  2646,  2649,
    2653,  2656,  2660,  2663,  2688,  2691,  2694,  2697,  2700,  2703,
    2707,  2708,  2710,  2711,  2713,  2714,  2716,  2716,  2741,  2741,
    2749,  2749,  2774,  2775,  2784,  2787,  2791,  2792,  2794,  2802,
    2806,  2811,  2814,  2823,  2834,  2834,  2850,  2883,  2892,  2899,
    2908,  2911,  2915,  2918,  2922,  2932,  2943,  2946,  2950,  2953,
    2957,  2960,  2964,  2967,  2971,  2972,  2989,  2996
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || 0
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "KW_END", "KW_DEFINE", "KW_INSERT",
  "KW_SELECT", "KW_EXECUTE", "KW_CALL", "KW_INTO", "KW_USING", "KW_FORMAT",
  "KW_CNST", "KW_VAR", "KW_FNCT", "KW_FNCS", "KW_FNCL", "KW_FNCV",
  "KW_FNDP", "KW_FNDN", "KW_PFIXFNCT", "TOK_ERROR", "KW_XPRTOK",
  "KW_LSTTOK", "KW_VARTOK", "KW_VASTOK", "KW_LASTOK", "KW_BEGIN",
  "KW_IMMEDIATE", "KW_COMPOUND", "KW_S_END", "KW_QUIT", "KW_FOR",
  "KW_FOREACH", "KW_WHILE", "KW_CLONE", "KW_PARENT", "KW_WAIT", "KW_IF",
  "KW_ELIF", "KW_ELSE", "KW_FI", "KW_ESAC", "KW_THEN", "KW_DO", "KW_DONE",
  "KW_C_END", "KW_CONTINUE", "KW_BREAK", "KW_EXIT", "KW_RETURN",
  "KW_DISPLAY", "KW_LET", "KW_DISPOSE", "KW_STORE", "KW_LOAD", "KW_UNLOAD",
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
  "KW_UNITS", "'$'", "'('", "')'", "','", "'.'", "'['", "']'", "':'",
  "$accept", "target", "$@1", "$@2", "stmt", "$@3", "$@4", "$@5", "$@6",
  "stmt1", "$@7", "$@8", "$@9", "$@10", "fparams", "fparaml", "fnproc",
  "stmt2", "$@11", "$@12", "$@13", "$@14", "$@15", "$@16", "$@17", "$@18",
  "done", "elif", "endif", "endcase", "ctrl", "$@19", "$@20", "$@21",
  "$@22", "$@23", "$@24", "$@25", "$@26", "$@27", "$@28", "$@29", "$@30",
  "$@31", "do", "then", "lastok", "lastok1", "fselect", "$@32", "fsel1",
  "cursor", "whold", "plain", "$@33", "output", "append", "input",
  "input1", "outfmt", "errcl", "del", "exitcl", "connect", "as", "user",
  "conopt", "con", "con1", "src", "sql", "$@34", "$@35", "psql", "sql1",
  "select", "destcl", "aggcl", "$@36", "agglst", "aglst1", "agasn1",
  "$@37", "aggas1", "aglst2", "agasn2", "aggas2", "$@38", "aggas3",
  "aggas4", "aggas5", "aggas6", "plainsub", "$@39", "assign", "$@40",
  "assign2", "$@41", "$@42", "$@43", "$@44", "assign3", "assign4", "funcl",
  "retcl", "retlist", "$@45", "retl1", "retl2", "$@46", "$@47", "alist",
  "intocl", "dstcl", "$@48", "dstcl1", "$@49", "dstcl2", "dstcl3", "sql2",
  "dml", "newstcl", "into", "$@50", "tmpcon", "usingres", "$@51",
  "usingagg", "$@52", "using", "$@53", "format", "ftype", "@54", "@55",
  "ftype1", "fspec", "headers", "pattern", "patcl", "pat1", "pdel",
  "pdel1", "pdel2", "delesc", "rdel", "reject", "reject1", "reject2",
  "t_aexp", "t_exp", "$@56", "$@57", "$@58", "$@59", "t_exp1", "t_exp2",
  "t_bexp", "$@60", "typecl", "ovarcl", "ovarcl1", "ivarcl", "dvarcl",
  "ivarcl1", "funcl1", "$@61", "$@62", "fncl1", "countcl", "optempty",
  "flist", "uflist", "qualcl", "castql", "unitcls", "unitcle", "fractcl",
  "unitcl", "casecl", "olcase", "obcase", "lcase", "$@63", "lelse", "$@64",
  "bcase", "$@65", "elsecl", "nullcl", "eqcl", "t_elstc", "t_elist",
  "t_elst1", "$@66", "t_elst2", "t_elst3", "incl", "inlist", "betweencl",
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
     395,   396,   397,    61,   398,   399,    60,   400,    62,   401,
     402,   403,    45,    43,    42,    47,   404,   405,   406,   407,
      36,    40,    41,    44,    46,    91,    93,    58
};
# endif

#define YYPACT_NINF -608

#define yypact_value_is_default(Yystate) \
  (!!((Yystate) == (-608)))

#define YYTABLE_NINF -447

#define yytable_value_is_error(Yytable_value) \
  (!!((Yytable_value) == (-447)))

  /* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
     STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     316,  -608,   930,    24,    24,    49,   260,  1150,  -608,    16,
    -608,  -608,  -102,   -96,   -77,  -608,   -63,   -63,  1150,  -608,
     -45,  -608,  -608,   -40,  1150,   448,   448,    38,  1150,   -54,
    1352,  -608,  -608,  -608,  -608,   -53,  -608,  -102,   -22,  -608,
     -16,  -608,   -15,    -7,  -608,  -608,  -608,  -608,  -608,  -608,
    -608,    98,   184,  -608,    60,    16,   -96,   171,   851,   930,
     160,    31,  -608,  -608,   864,  -608,  -608,   448,   930,   694,
      35,  -608,  -608,  -608,    79,   448,    88,   448,  -608,   448,
      21,    21,    -7,  -608,   171,  1277,    45,  1150,  1150,  1150,
    -608,  -608,    94,   448,   -46,  -608,  -608,  -608,  -608,  -608,
     448,   448,   448,   448,   448,   153,   448,   448,   448,   448,
     448,  -608,  -608,   448,  -608,   448,   448,   448,   448,   -80,
    -608,    28,   930,    66,  -608,  -608,  -608,   531,   207,   207,
     210,   213,   248,   166,   218,   248,  -608,  1566,  -608,  -608,
     115,   -73,  -102,  -608,   118,   112,   172,  -608,  -608,  -608,
    -608,  -608,  -608,  -608,  -608,   162,  -608,  -608,  -608,  1037,
     249,  -608,   341,  1150,   757,   281,    22,  -608,   237,   556,
    -608,  -608,   171,   140,  -608,  -608,  1395,  -608,   176,  -608,
    1425,  1425,  1425,  1425,  1425,  -608,   168,  -608,  -608,  -608,
     147,   155,   155,    46,    46,   620,   784,  1425,   135,   933,
     906,   906,  1425,  -608,  -608,    -7,   164,   180,   182,  -608,
     930,  1150,  -608,  -608,  -608,  -608,  -608,  -608,  -608,  -608,
     521,   179,  -608,  -608,  -608,  -608,  -608,  -608,  -608,  -608,
    -608,   311,  -608,  -608,   207,  -608,    51,  -608,  -608,  -608,
     406,  -608,  -608,   441,  1580,   302,  -608,   326,   328,  -608,
    -608,  -608,  -608,  -608,  -608,   784,   259,   273,  -608,  1425,
     212,  -608,   171,   448,   265,  -608,  -608,   448,  -608,  -608,
    -608,  -608,  -608,  -608,  -608,  -608,  -608,  -608,   694,   694,
    -608,  -608,  -608,  -608,   226,  -608,  -608,  1150,   448,   448,
    -608,  -608,  -608,   930,  -608,  -608,  -608,  -608,   238,   -16,
     171,  -608,    57,   620,  -608,  -608,  -608,  -608,  -608,  -608,
    -608,  -608,  -608,  -608,  -608,  -608,  -608,  -608,  -608,  -608,
    -608,  -608,   930,    24,   342,  1150,   448,   373,  1150,  1119,
    -608,  -608,   336,   643,  -608,   930,   397,   398,  1150,   877,
    -608,    24,    44,   930,   329,   330,   348,   266,   334,    71,
     338,   337,   345,  -608,  -608,    24,   448,   350,  1163,   352,
    -608,   359,  -608,  -608,   357,  -608,  -608,  -608,  -608,   357,
     426,   378,  -608,  -608,  -608,  1150,  -608,  -608,   694,  -608,
     448,  -608,   332,  -608,  -608,   372,   464,   439,  1425,  -608,
    -608,   446,  1425,   620,  -608,   389,  -608,  -608,   476,  -608,
    -608,   171,   205,  1425,  1425,   324,  -608,   356,    -7,   335,
    -608,  -608,   346,   327,  -608,   358,   448,  -608,  -608,  -608,
     378,   378,   343,  -608,  -608,   462,  -608,    52,  -608,   357,
     470,    12,    34,  -608,    10,  -608,    26,  -608,   496,  -102,
    -608,  -608,  -608,  -608,   496,  -608,  -608,  -608,   482,   171,
    -608,  -608,   484,  -608,  -608,   498,   488,   507,   448,   448,
      32,   448,   448,  1240,   282,   448,   448,   448,   448,   448,
     423,   952,  1325,   451,   500,  1425,  1163,   496,   432,  -608,
    -608,   133,  -608,   279,  -608,  -608,  1325,   505,  -608,   496,
      10,  -608,  1425,   448,  -608,  -608,   448,  -608,  -608,  -608,
     448,   481,  -608,   375,   784,   377,  -608,  1150,  -608,  -608,
      31,    57,  -608,   -79,  1150,  1425,  -608,   509,   527,  -608,
    -608,  -608,   207,  -608,   454,  -608,  -608,   496,   534,   468,
     455,   474,  -608,   545,  -608,   279,  -608,  -608,   207,  -608,
    -608,   930,   207,  -608,  -608,   496,  -608,   378,  -608,  -608,
     496,   466,  -608,   378,   466,  -608,  -608,   930,   532,  -608,
    -608,  -608,  1379,  1379,  -608,  -608,   533,  1425,   965,  -608,
     536,  1425,  -608,  -608,   538,  1153,  1300,  1415,  1425,  1425,
    -608,  -608,  -608,   451,  1425,   552,  -608,  -608,  -608,   542,
    -608,   448,    63,  -608,  -608,   312,   558,  -608,   508,  -608,
    -608,  -608,  -608,   207,  1425,  1425,  1425,   448,  -608,  -608,
    -608,   171,   930,  -608,   620,  -608,  -608,   171,  -608,  -608,
     408,   409,  -608,  -608,   930,   496,  -608,   378,   558,   495,
    -608,   496,   508,  -608,    24,  -608,  -608,  -608,  -608,  -608,
     930,  -608,   378,  -608,   551,  -608,   496,  -608,  -608,   558,
    -608,  -608,   448,  -608,  -608,  -608,  -608,  -608,  -608,  -608,
    -608,  -608,  -608,   402,   503,  -608,  -608,  1438,  1150,  1150,
    -608,   417,  -608,    40,  -608,  -608,  -608,  -608,  -608,    58,
    -608,  -608,  -608,   355,   555,  -608,   486,  -608,   519,  -608,
    -608,  1425,  -608,  -608,   930,   207,   573,  -608,   547,   378,
     496,  -608,   547,   560,   378,  -608,  -608,   430,   586,  -608,
    -608,  -608,  -608,  -608,  -608,   357,   570,  1425,  -608,   515,
    -608,  -608,  -608,  -608,   448,   522,  -608,  -608,   559,   443,
      48,  -608,  -608,  -608,  -608,   513,   496,   378,  -608,  -608,
    -608,  -608,  -608,  -608,  -608,   448,   448,  -608,  -608,  -608,
     437,  -608,  -608,  -608,   207,  -608,  -608,   207,  -608,  -608,
    -608,  -608,    24,  -608,  -608,  -608,  -608,   378,   496,  1425,
     448,   584,  -608,  -608,  -608,  -608,   448,   585,  -608,  -608,
    -608,   448,   448,  1425,  1425,  -608,  -608,  -608,  -608,  -608,
      24,   449,   357,  -608,   100,  -608,  -608,  -608,   574,   227,
      18,  1425,  -608,   259,  1425,  -608,   278,  -608,  -608,  -608,
     207,    24,   534,   448,   227,  -608,  -608,   471,  -608,  -608,
     347,  -608,  -608,  -608,  -608,  -608,  -608,   930,   511,  -608,
    -608,  -608,  -608,  -608,   207,   558,  1425,  -608,  -608,  -608,
    -608,  -608,   930,  -608,  -608,   589,  -608,  -608,  -608,  -608,
    -608
};

  /* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
     Performed when YYTABLE does not specify something else to do.  Zero
     means the default is an error.  */
static const yytype_uint16 yydefact[] =
{
       7,     2,     0,     0,     0,     0,    17,     0,   325,   446,
     375,   374,   446,   429,     0,   370,   446,   446,     0,   376,
       0,   307,   303,     0,     0,     0,     0,     0,     0,   421,
     301,   302,   323,   300,   326,     0,   304,   446,     0,     4,
     418,   420,   446,   446,   357,     5,   355,     6,   204,     1,
      16,     0,     0,     8,    26,   446,     0,     3,     0,     0,
       0,   358,   368,   360,     0,   428,   379,     0,     0,   446,
       0,   363,   377,   362,     0,     0,     0,     0,   337,     0,
     321,   322,   446,   327,     0,   301,   300,     0,     0,     0,
     306,   432,     0,     0,     0,   436,   438,   440,   416,   417,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   317,   315,     0,   329,     0,     0,     0,     0,     0,
     369,     0,     0,     0,   422,   430,   356,     0,   446,   446,
       0,     0,     0,     0,     0,     0,    18,    49,   358,   382,
       0,     0,   446,   380,     0,     0,     0,   394,   395,   396,
     397,   398,   399,   389,   371,     0,   388,   384,   378,     0,
       0,   426,     0,     0,     0,     0,   446,   405,     0,     0,
     324,   345,   427,   335,   336,   442,   310,   414,     0,   338,
     340,   342,   341,   344,   343,   433,     0,   437,   439,   441,
     309,   312,   311,   313,   314,     0,     0,   339,     0,     0,
     446,   446,   334,   423,   424,   446,     0,     0,     0,   419,
       0,     0,   220,   217,   216,   218,   219,   215,   225,   205,
       0,     0,    89,    12,    88,    14,    11,     9,    33,    32,
      20,     0,    19,   447,   446,    57,   446,    59,    61,    51,
       0,    40,    27,     0,   446,     0,    37,     0,     0,   383,
     361,   367,   381,   305,   372,     0,   446,     0,   282,   284,
       0,   328,   410,     0,   408,   403,   308,     0,   404,   401,
     413,   319,   415,   443,   346,   347,   348,   349,   446,   446,
     350,   353,   354,   318,   446,   316,   390,     0,     0,     0,
     332,   445,   333,     0,   359,   366,   364,   365,     0,   235,
     206,   212,     0,     0,   207,   210,   446,   446,   254,   254,
      22,    25,    47,    58,    43,    52,    53,    54,    55,    56,
      60,    62,     0,     0,   254,     0,     0,     0,     0,   446,
      35,   251,   254,     0,   254,     0,     0,     0,   446,     0,
     254,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   253,   252,     0,     0,     0,     0,     0,
     254,     0,    50,   110,   446,   254,   115,   116,   156,   446,
       0,   446,   254,   122,    36,     0,    45,    46,   446,   385,
       0,   285,   446,   288,   290,   446,     0,     0,   406,   402,
     400,   446,   412,     0,   351,     0,   386,   352,     0,   391,
     392,   435,     0,   331,   444,     0,   431,     0,   446,   226,
     228,   229,   355,     0,   209,     0,     0,    13,    90,    15,
     446,   446,     0,   446,   446,   446,    63,     0,   254,   446,
     446,   446,     0,    74,   446,    80,   446,   254,   446,   446,
     254,   160,   254,   221,   446,   201,   103,   102,     0,   140,
     139,   104,     0,   108,   200,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   446,     0,   153,     0,   446,     0,   175,
     113,   238,   174,     0,   168,   121,     0,     0,   258,   446,
     446,   373,   289,     0,   287,   291,     0,   286,   293,   283,
       0,     0,   409,     0,     0,     0,   330,     0,   425,   213,
     356,     0,   230,     0,     0,   211,    10,     0,   446,    48,
      44,    87,   446,    86,     0,   254,   254,   446,   446,     0,
       0,     0,    91,     0,    99,     0,   101,    85,   446,    84,
      70,     0,   446,   446,    82,   446,   265,   446,   264,   222,
     446,   446,   158,   446,   446,   120,   105,     0,     0,   107,
     225,   203,   446,   446,   135,   136,     0,   131,     0,   127,
       0,   128,   133,   134,     0,     0,     0,     0,   130,   132,
     254,   162,   150,   446,   151,     0,   152,   154,   143,     0,
     250,     0,     0,   256,   173,     0,   446,   255,   446,   281,
     259,   169,   248,   446,   292,   294,   411,     0,   320,   387,
     393,   434,     0,   227,     0,   232,   233,   208,    21,    30,
       0,    29,    28,    41,     0,   446,    94,   446,   446,   446,
     100,   446,   446,    68,     0,    75,    78,    81,   446,   249,
       0,   170,   446,   225,     0,   223,   446,   172,   202,   446,
     106,   236,     0,   118,   138,   119,   117,   125,   123,   111,
     112,   124,   126,     0,   446,   155,   142,     0,     0,     0,
     176,   177,   180,   178,   187,   189,   183,   225,   243,     0,
     245,   262,   240,     0,     0,   267,     0,   129,   446,   296,
      38,   407,   214,   231,     0,   446,     0,   446,   446,   446,
     446,    93,   446,     0,   446,    97,   446,     0,     0,   446,
      83,   266,   171,   224,   161,   446,     0,   137,   163,     0,
     165,   167,   260,   166,     0,   446,   144,   114,   300,   300,
       0,   186,   257,   244,   242,   446,   446,   446,   269,   275,
     274,   272,   268,   270,   237,     0,     0,   295,   298,   446,
       0,    23,    31,    42,   446,    92,    95,   446,    98,    96,
      69,    71,     0,    79,   159,   109,   164,   446,   446,   145,
       0,   447,   146,   190,   181,   179,     0,     0,   246,   263,
     241,   446,   446,   297,   299,    39,   234,   446,    64,    66,
       0,     0,   446,   261,     0,   148,   141,   149,   446,   446,
     446,   247,   239,   446,   277,   276,   446,    24,   446,   446,
     446,     0,   446,     0,   446,   188,   192,     0,   191,   195,
       0,   194,   198,   182,   185,   184,   273,     0,     0,   271,
     278,    65,    67,    72,   446,   446,   147,   193,   199,   197,
     196,   279,     0,   446,    76,     0,   280,    73,   446,   157,
      77
};

  /* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -608,  -608,  -608,  -608,  -608,  -608,  -608,  -608,  -608,  -608,
    -608,  -608,  -608,  -608,  -608,  -608,   489,  -608,  -608,  -608,
    -608,  -608,  -608,  -608,  -608,  -608,  -608,  -608,  -608,  -608,
    -608,  -608,  -608,  -608,  -608,  -608,  -608,  -608,  -608,  -608,
    -608,  -608,  -608,  -608,  -473,  -367,   -91,  -260,  -608,  -608,
    -608,  -608,    -8,  -608,  -608,  -608,  -608,  -608,   195,  -608,
    -608,    64,  -608,  -608,  -608,  -608,  -608,   142,   150,    47,
    -608,  -608,  -608,  -608,  -608,  -608,  -349,  -412,  -608,  -608,
    -608,   -99,  -608,  -608,  -608,   -39,  -608,  -608,  -608,  -179,
    -162,  -608,  -232,  -608,     7,  -608,  -608,  -608,  -608,  -608,
    -608,  -608,  -608,  -608,    85,  -531,  -608,  -608,   130,  -608,
    -608,  -277,  -608,  -608,  -608,  -608,  -608,  -608,  -608,  -608,
      -3,  -210,  -505,  -608,  -381,  -608,  -608,  -608,  -608,  -409,
    -608,  -607,  -608,  -608,  -608,  -608,  -128,  -608,   132,   591,
    -608,  -135,  -608,  -165,  -608,  -608,    37,  -608,  -608,     8,
     743,  -608,  -608,  -608,  -608,   644,     2,   -26,  -608,  -195,
      -2,     6,  -314,  -108,     5,   339,  -608,  -608,  -608,  -608,
     656,   -33,  -608,   297,   399,   123,  -228,  -608,  -174,  -608,
    -608,  -608,   428,  -608,  -608,  -608,   530,  -608,   290,  -608,
    -608,   -34,   -50,   576,  -608,  -608,  -608,  -608,  -608,  -608,
    -608,  -608,  -608,   501,    -9,   -72
};

  /* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     5,     7,     6,    53,   308,   306,   307,    54,   136,
     309,   422,   787,   137,   620,   621,   230,   242,   243,   375,
     749,   322,   697,   424,   423,   244,   245,   246,   247,   248,
     330,   524,   808,   809,   706,   634,   790,   843,   541,   708,
     848,   709,   543,   638,   538,   522,   223,   417,   429,   700,
     532,   533,   534,   362,   557,   363,   570,   364,   365,   574,
     566,   653,   448,   366,   725,   771,   796,   583,   474,   586,
     367,   646,   551,   722,   368,   369,   480,   481,   592,   670,
     671,   672,   800,   823,   673,   674,   798,   799,   815,   818,
     819,   820,   675,   554,   676,   127,   219,   415,   416,   407,
     612,   220,   221,   441,   644,   301,   302,   409,   410,   614,
     694,   298,   561,   594,   595,   681,   737,   682,   777,   371,
     372,   420,   596,   677,   487,   767,   768,   735,   736,   547,
     640,   684,   742,   782,   781,   743,   803,   829,   598,   599,
     258,   381,   382,   383,   494,   497,   687,   688,   747,    29,
      30,    76,   196,   195,   393,    31,    32,    33,   198,   283,
     411,    46,    34,    35,   138,    36,    69,   378,    37,    38,
      71,    65,    62,   154,   394,   155,   285,   399,   156,   165,
     264,   166,   265,   501,   390,   391,   167,   387,   269,   179,
     113,    39,    40,    41,   293,    42,   124,   114,   402,   115,
     116,   117,   118,   290,   224,   311
};

  /* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
     positive, shift that token.  If negative, reduce the rule whose
     number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      63,    45,    86,    66,   120,    44,    44,    72,    72,   141,
      48,    47,   370,   208,    61,    57,   405,   528,   146,   442,
     484,   702,   286,   628,   140,   304,    74,   379,    66,   651,
     144,    43,    78,   125,    63,   553,    84,    43,   225,   516,
     517,   205,   716,   540,    87,   206,    63,   419,   126,    49,
       8,    82,   222,   521,    90,   335,   537,   205,   445,    64,
     157,    43,   267,   132,   133,    82,   457,   542,   590,    67,
     408,    82,   177,    63,   203,   615,    43,   222,   335,   564,
     602,   286,   464,   817,    68,   204,   616,    88,    89,   313,
     122,   134,   341,   250,   343,   172,   173,   174,    70,   421,
       8,    55,    10,    11,   178,    56,    14,    15,   414,   251,
     813,   119,   713,   526,   430,   341,    75,   343,   627,   565,
      90,    77,   438,   603,   444,    16,   128,   129,   455,   135,
     453,    20,    90,    66,   525,   465,   639,    20,   163,   121,
     733,   642,   593,   312,  -446,   314,   732,   122,    93,   123,
     477,    88,    89,    88,    89,   483,   668,   270,    59,  -446,
     299,    20,   489,   519,   520,    17,   641,    88,    89,   466,
      20,   262,   647,   142,   159,   160,    20,    58,    27,   668,
     112,    59,   207,    60,    27,   106,   107,   108,   109,   110,
     111,   291,   291,   112,   413,  -359,    63,   158,   503,    79,
      19,    20,   111,    21,   163,   112,    22,   171,    27,   669,
     294,    23,   130,   131,    93,   175,   699,    27,   527,   300,
      88,    89,   704,    27,   669,   754,    93,   545,   845,   757,
     550,   210,   552,   222,   456,   373,   226,   715,   435,   227,
      25,    26,   335,   299,   232,   185,   701,   384,    27,    79,
     231,   106,   107,   108,   109,   110,   111,    90,   186,   112,
     255,   712,   260,   106,   107,   108,   109,   110,   111,   396,
     396,   112,   187,   188,   189,   400,   609,   249,   253,   341,
     252,   343,    89,   637,   266,   299,    50,    51,   425,   273,
      52,   756,   817,   299,   272,   401,   287,   418,   418,   107,
     108,   109,   110,   111,    44,   452,   112,   835,   412,   109,
     110,   111,    88,    89,   112,   625,   626,   678,   755,   679,
     680,   426,   305,   759,   310,    44,   295,   779,   374,   450,
     286,   228,   229,   431,   254,   122,   434,   436,     1,     2,
       3,     4,   296,    44,   297,   544,   449,    48,   454,   427,
     428,    93,   376,   470,   377,   482,   780,    44,   380,   793,
     482,    90,   488,   461,   462,   734,   764,   506,   507,   157,
     663,   572,   573,   495,   159,   160,   498,   385,   710,   386,
     812,   263,   270,   490,   827,   828,   792,   398,   106,   107,
     108,   109,   110,   111,   839,   840,   112,   654,   654,    63,
     271,   395,   395,   413,   406,   433,   549,   331,   718,   719,
     720,   488,   488,   510,   418,   418,   523,   750,   437,   693,
     482,   536,   539,   446,   447,   523,   458,   476,   459,   548,
      66,   623,   463,   460,   468,   548,   467,   753,   315,   316,
     317,   318,   469,   319,   320,   478,   760,   633,   472,   763,
     479,   636,   485,   486,   493,    93,   738,   739,   740,   741,
       8,    55,    10,    11,   587,    56,    14,    15,   548,   353,
     354,   496,   597,   323,   324,   325,   326,   499,   327,   328,
     548,   523,   500,   529,   721,    16,   267,   504,   505,   785,
     508,   513,   106,   107,   108,   109,   110,   111,   511,   509,
     112,   514,   512,   261,   518,   521,   546,   635,   555,   622,
     556,   558,   690,    44,   559,   611,   560,   412,   548,   597,
     580,   321,   617,   649,   607,    17,   588,   807,   530,   585,
     591,   601,   351,   352,   418,   618,   548,   608,   488,   610,
     619,   548,   645,   593,   488,   645,   624,   629,   831,   832,
     531,   631,   461,   384,   384,   630,   329,   643,   650,   656,
      19,    20,   658,    21,   659,   665,    22,   821,   666,   683,
     695,    23,   696,   686,   587,   531,    90,   714,   692,   724,
     730,   744,   821,   847,   745,   746,   752,   685,   850,   689,
     698,   537,   758,   761,    44,   762,   765,   766,    48,   770,
      25,    26,   773,   786,   751,   774,   711,   776,    27,    79,
     795,   802,   811,   838,   814,   849,   548,   842,   488,   685,
     536,   703,   548,   689,   233,   535,   589,   655,   600,   418,
     664,   775,   707,   488,   731,   837,    44,   548,   824,   648,
     685,   613,   728,   729,   299,   274,   275,   276,   277,   278,
     279,   280,   281,   282,   806,   726,    55,    10,    11,   439,
     723,    14,    15,   788,   303,   161,   789,   632,   826,   705,
      93,    83,   443,    73,   211,   491,    84,    84,   397,   748,
      16,   502,   212,   213,   214,   215,   216,   217,   418,   539,
     488,   548,   389,   539,   218,   488,   268,   418,   209,   797,
     418,     0,   292,     0,     0,     0,   482,   106,   107,   108,
     109,   110,   111,     0,     0,   112,   772,     0,   170,   833,
      17,     0,     0,     0,     0,   440,   778,   548,   488,     0,
       0,     0,    44,     0,     0,     0,    48,     0,     0,     0,
     418,     0,     0,   844,   274,   275,   276,   277,   278,   279,
     280,   281,   282,     0,     0,    19,     0,     0,   488,   548,
     791,     0,     0,     0,    44,     0,     0,     0,    80,    81,
       0,    85,   805,   805,     0,     0,     0,    90,   418,     0,
       0,     0,     0,   482,     0,     0,     0,     0,   810,   816,
     822,   822,    44,   841,   384,     0,     0,   830,     0,   418,
     418,     0,    44,   597,     0,   822,    48,   825,   846,   834,
     145,     0,     0,    44,     0,     0,     0,     0,   162,   164,
     168,     0,   169,     0,     0,     0,   685,   147,   148,   149,
     150,   151,   152,   153,   418,     0,   176,     0,     0,   418,
       0,     0,     0,   180,   181,   182,   183,   184,     0,   190,
     191,   192,   193,   194,     0,     0,   197,     0,   199,   200,
     201,   202,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    93,     0,   263,     0,     0,     8,     9,    10,    11,
      12,    13,    14,    15,     0,     0,     0,     0,    16,     8,
       9,    10,    11,    12,    13,    14,    15,     0,     0,     0,
       0,    16,   259,   451,     0,     0,     0,     0,   106,   107,
     108,   109,   110,   111,    16,     0,   112,   147,   148,   149,
     150,   151,   152,   284,     0,     0,    90,     0,    17,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    17,     8,     9,    10,    11,    12,    13,    14,    15,
       0,     0,     0,    90,    17,     0,     0,     0,     0,     0,
       0,     0,    18,    19,    20,     0,    21,    16,     0,    22,
       0,     0,    90,     0,    23,    18,    19,    20,   581,    21,
       0,     0,    22,     0,     0,    90,     0,    23,    18,    19,
      20,   657,    21,     0,     0,    22,     0,     0,     0,     0,
      23,    24,     0,    25,    26,     0,   388,    17,     0,     0,
     392,    27,    28,   139,    24,     0,    25,    26,     0,     0,
      93,     0,     0,     0,    27,    28,   143,    24,   289,    25,
      26,   403,   404,     0,     0,     0,     0,    27,    28,     0,
       0,    18,    19,    20,     0,    21,     0,    93,    22,     8,
      55,    10,    11,    23,    56,    14,    15,   106,   107,   108,
     109,   110,   111,     0,     0,   112,    93,     0,     0,   432,
       0,     0,     0,     0,    16,   288,     0,     0,     0,    93,
      24,     0,    25,    26,   106,   107,   108,   109,   110,   111,
      27,    28,   112,     0,     0,     0,     0,     0,     0,   471,
       0,   475,     0,   106,   107,   108,   109,   110,   111,     0,
       0,   112,     0,     0,    17,     0,   106,   107,   108,   109,
     110,   111,     0,   492,   112,     0,     0,     0,     0,     0,
       0,     8,    55,    10,    11,     0,    56,    14,    15,     0,
       0,   256,   257,     0,     0,   222,     0,     0,     0,    19,
      20,     0,    21,     0,     0,    22,    16,     0,     0,   515,
      23,     0,     8,    55,    10,    11,     0,    56,    14,    15,
       0,     0,     0,    90,     0,     8,    55,    10,    11,   660,
      56,    14,    15,     0,     0,     0,     0,    16,     0,    25,
      26,     0,     0,     0,     0,     0,    17,    27,    79,     0,
      16,   562,   563,     0,   567,   568,   571,     0,   575,   576,
     577,   578,   579,     0,     0,   584,     0,     0,     0,   475,
       0,     0,     0,     0,     0,     0,     0,    17,     0,   584,
       0,    19,    20,     0,    21,     0,   604,    22,     0,   605,
      17,     0,    23,   606,     0,     0,     0,     0,     0,     0,
       0,   473,     8,    55,    10,    11,     0,    56,    14,    15,
       0,     0,    19,    20,     0,    21,     0,    93,    22,    24,
       0,    25,    26,    23,     0,    19,    20,    16,    21,    27,
      28,    22,     0,     0,     0,     0,    23,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    90,     0,     0,
      24,     0,    25,    26,   106,   107,   108,   109,   110,   111,
      27,    28,   112,     0,     0,    25,    26,    17,     0,     0,
      90,     0,     0,    27,    79,     0,   661,     0,   569,     0,
       0,     0,     0,     0,   667,     0,     0,     8,    55,    10,
      11,     0,    56,    14,    15,     0,     0,     0,     0,     0,
     691,     0,    19,    20,     0,    21,     0,     0,    22,     0,
       0,     0,    16,    23,     0,     0,     0,     0,     0,    91,
       0,     0,    90,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    92,     0,     0,     0,     0,     0,     0,     0,
       0,    93,    25,    26,    94,   717,    95,    96,    97,    90,
      27,    79,    17,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   582,    93,    90,     0,     0,     0,     0,
      98,    99,   100,   101,   102,   103,   104,   105,   106,   107,
     108,   109,   110,   111,     0,    90,   112,    19,    20,   170,
      21,   662,     0,    22,    91,    90,     0,     0,    23,     0,
       0,   106,   107,   108,   109,   110,   111,    92,    90,   112,
       0,     0,     0,     0,   727,     0,    93,   769,     0,    94,
       0,    95,    96,    97,     0,     0,     0,    25,    26,   652,
       0,     0,     0,     0,     0,    27,    79,     0,   783,   784,
       0,     0,     0,    93,     0,    98,    99,   100,   101,   102,
     103,   104,   105,   106,   107,   108,   109,   110,   111,  -447,
       0,   112,     0,   794,     0,     0,     0,     0,     0,   801,
       0,     0,     0,     0,   804,   804,     0,     0,     0,    93,
     106,   107,   108,   109,   110,   111,     0,     0,   112,    93,
       0,     0,     0,     0,     0,     0,   106,   107,   108,   109,
     110,   111,    93,     0,   112,     0,   836,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   106,   107,   108,   109,
     110,   111,     0,     0,   112,     0,   106,   107,   108,   109,
     110,   111,     0,     0,   112,   331,   332,   333,   334,   106,
     107,   108,   109,   110,   111,   335,     0,   112,   -34,   -34,
     -34,   -34,   234,   -34,   -34,   235,   236,   237,   238,     0,
       0,   239,   240,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   336,   337,   338,
     339,   340,   341,   342,   343,   344,   345,   346,   347,   348,
     349,   350,   351,   352,     0,     0,     0,   353,   354,     0,
     355,   356,   357,   358,   359,     0,     0,     0,     0,     0,
       0,     0,   360,     0,     0,   361,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   -34,   241
};

static const yytype_int16 yycheck[] =
{
       9,     3,    28,    12,    37,     3,     4,    16,    17,    59,
       4,     4,   244,   121,     9,     7,   293,   429,    68,   333,
     369,   628,   196,   528,    58,   220,    18,   255,    37,   560,
      64,    13,    24,    42,    43,   444,    28,    13,   129,   420,
     421,    13,   649,     9,    98,    17,    55,   307,    43,     0,
      12,    13,    26,    43,    20,    15,    44,    13,   335,   161,
      69,    13,    40,     3,     4,    13,   343,   434,   477,   165,
      13,    13,   118,    82,   154,   154,    13,    26,    15,    47,
     489,   255,    11,    65,   161,   165,   165,   141,   142,    38,
     163,    31,    52,   166,    54,    87,    88,    89,   161,   309,
      12,    13,    14,    15,   150,    17,    18,    19,   303,   142,
      10,   164,   643,   427,   324,    52,   161,    54,   527,    87,
      20,   161,   332,   490,   334,    37,    28,    29,    84,    69,
     340,   113,    20,   142,    82,    64,   545,   113,   116,   161,
      82,   550,     9,   234,    11,   236,   677,   163,   114,   164,
     360,   141,   142,   141,   142,   365,   116,   166,   165,    26,
     210,   113,   372,   423,   424,    77,   547,   141,   142,    98,
     113,   163,   553,    13,    95,    96,   113,   161,   160,   116,
     159,   165,   154,   167,   160,   151,   152,   153,   154,   155,
     156,   200,   201,   159,   302,   164,   205,   162,   393,   161,
     112,   113,   156,   115,   116,   159,   118,   162,   160,   161,
     205,   123,    28,    29,   114,   121,   625,   160,   428,   211,
     141,   142,   631,   160,   161,   698,   114,   437,   835,   702,
     440,   165,   442,    26,   342,   244,    26,   646,   329,    26,
     152,   153,    15,   293,    26,    92,   627,   256,   160,   161,
      84,   151,   152,   153,   154,   155,   156,    20,   105,   159,
      98,   642,    13,   151,   152,   153,   154,   155,   156,   278,
     279,   159,   119,   120,   121,   284,   504,   162,   166,    52,
     162,    54,   142,   543,     3,   335,    26,    27,   322,   121,
      30,   700,    65,   343,   118,   287,   161,   306,   307,   152,
     153,   154,   155,   156,   302,   339,   159,   812,   302,   154,
     155,   156,   141,   142,   159,   525,   526,     5,   699,     7,
       8,   323,   143,   704,    13,   323,   162,   736,    26,   338,
     504,    83,    84,   325,   162,   163,   328,   329,    22,    23,
      24,    25,   162,   341,   162,   436,   338,   341,   341,     7,
       8,   114,    26,   355,    26,   364,   737,   355,    99,   768,
     369,    20,   371,    97,    98,   679,   715,   162,   163,   378,
     580,    89,    90,   382,    95,    96,   385,   104,   638,   167,
     792,   116,   391,   375,   106,   107,   767,   161,   151,   152,
     153,   154,   155,   156,    47,    48,   159,   562,   563,   408,
     163,   278,   279,   511,   166,    32,   439,     5,     6,     7,
       8,   420,   421,   408,   423,   424,   425,   694,    82,   614,
     429,   430,   431,    26,    26,   434,    97,    75,    98,   438,
     439,   522,    98,    85,    97,   444,    98,   697,    32,    33,
      34,    35,    97,    37,    38,    86,   706,   538,    98,   709,
      93,   542,    26,    75,   122,   114,   101,   102,   103,   104,
      12,    13,    14,    15,   473,    17,    18,    19,   477,    67,
      68,    99,   481,    32,    33,    34,    35,    13,    37,    38,
     489,   490,    43,    13,    82,    37,    40,    98,    12,   749,
     166,   164,   151,   152,   153,   154,   155,   156,   163,   143,
     159,   143,   156,   162,   161,    43,    10,   541,    26,   518,
      26,    13,   603,   511,    26,   507,     9,   511,   527,   528,
      97,   115,   514,   557,    43,    77,    26,   787,    58,    78,
      98,    26,    62,    63,   543,    26,   545,   162,   547,   162,
      13,   550,   551,     9,   553,   554,    92,    79,   808,   809,
      80,     6,    97,   562,   563,    81,   115,    91,    26,    26,
     112,   113,    26,   115,    26,    13,   118,   799,    26,    11,
     162,   123,   163,    65,   583,    80,    20,    26,   612,    76,
     163,    26,   814,   843,    98,    66,    13,   596,   848,   598,
     624,    44,    32,   163,   592,     9,    26,    82,   592,    77,
     152,   153,    43,   166,   695,   162,   640,    94,   160,   161,
      26,    26,   163,   142,    40,    26,   625,   106,   627,   628,
     629,   629,   631,   632,   135,   430,   476,   563,   486,   638,
     583,   730,   634,   642,   673,   814,   634,   646,   800,   554,
     649,   511,   668,   669,   694,   124,   125,   126,   127,   128,
     129,   130,   131,   132,   782,   664,    13,    14,    15,    16,
     663,    18,    19,   754,   143,    74,   757,   535,   803,   632,
     114,    27,   333,    17,   143,   378,   668,   669,   279,   688,
      37,   391,   151,   152,   153,   154,   155,   156,   697,   698,
     699,   700,   264,   702,   163,   704,   166,   706,   122,   771,
     709,    -1,   201,    -1,    -1,    -1,   715,   151,   152,   153,
     154,   155,   156,    -1,    -1,   159,   725,    -1,   162,   810,
      77,    -1,    -1,    -1,    -1,    82,   735,   736,   737,    -1,
      -1,    -1,   730,    -1,    -1,    -1,   730,    -1,    -1,    -1,
     749,    -1,    -1,   834,   124,   125,   126,   127,   128,   129,
     130,   131,   132,    -1,    -1,   112,    -1,    -1,   767,   768,
     762,    -1,    -1,    -1,   762,    -1,    -1,    -1,    25,    26,
      -1,    28,   781,   782,    -1,    -1,    -1,    20,   787,    -1,
      -1,    -1,    -1,   792,    -1,    -1,    -1,    -1,   790,   798,
     799,   800,   790,   827,   803,    -1,    -1,   806,    -1,   808,
     809,    -1,   800,   812,    -1,   814,   800,   800,   842,   811,
      67,    -1,    -1,   811,    -1,    -1,    -1,    -1,    75,    76,
      77,    -1,    79,    -1,    -1,    -1,   835,   133,   134,   135,
     136,   137,   138,   139,   843,    -1,    93,    -1,    -1,   848,
      -1,    -1,    -1,   100,   101,   102,   103,   104,    -1,   106,
     107,   108,   109,   110,    -1,    -1,   113,    -1,   115,   116,
     117,   118,    -1,    12,    13,    14,    15,    16,    17,    18,
      19,   114,    -1,   116,    -1,    -1,    12,    13,    14,    15,
      16,    17,    18,    19,    -1,    -1,    -1,    -1,    37,    12,
      13,    14,    15,    16,    17,    18,    19,    -1,    -1,    -1,
      -1,    37,   159,    26,    -1,    -1,    -1,    -1,   151,   152,
     153,   154,   155,   156,    37,    -1,   159,   133,   134,   135,
     136,   137,   138,   139,    -1,    -1,    20,    -1,    77,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    77,    12,    13,    14,    15,    16,    17,    18,    19,
      -1,    -1,    -1,    20,    77,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,   115,    37,    -1,   118,
      -1,    -1,    20,    -1,   123,   111,   112,   113,    26,   115,
      -1,    -1,   118,    -1,    -1,    20,    -1,   123,   111,   112,
     113,    26,   115,    -1,    -1,   118,    -1,    -1,    -1,    -1,
     123,   150,    -1,   152,   153,    -1,   263,    77,    -1,    -1,
     267,   160,   161,   162,   150,    -1,   152,   153,    -1,    -1,
     114,    -1,    -1,    -1,   160,   161,   162,   150,   122,   152,
     153,   288,   289,    -1,    -1,    -1,    -1,   160,   161,    -1,
      -1,   111,   112,   113,    -1,   115,    -1,   114,   118,    12,
      13,    14,    15,   123,    17,    18,    19,   151,   152,   153,
     154,   155,   156,    -1,    -1,   159,   114,    -1,    -1,   326,
      -1,    -1,    -1,    -1,    37,   142,    -1,    -1,    -1,   114,
     150,    -1,   152,   153,   151,   152,   153,   154,   155,   156,
     160,   161,   159,    -1,    -1,    -1,    -1,    -1,    -1,   356,
      -1,   358,    -1,   151,   152,   153,   154,   155,   156,    -1,
      -1,   159,    -1,    -1,    77,    -1,   151,   152,   153,   154,
     155,   156,    -1,   380,   159,    -1,    -1,    -1,    -1,    -1,
      -1,    12,    13,    14,    15,    -1,    17,    18,    19,    -1,
      -1,   104,   105,    -1,    -1,    26,    -1,    -1,    -1,   112,
     113,    -1,   115,    -1,    -1,   118,    37,    -1,    -1,   416,
     123,    -1,    12,    13,    14,    15,    -1,    17,    18,    19,
      -1,    -1,    -1,    20,    -1,    12,    13,    14,    15,    26,
      17,    18,    19,    -1,    -1,    -1,    -1,    37,    -1,   152,
     153,    -1,    -1,    -1,    -1,    -1,    77,   160,   161,    -1,
      37,   458,   459,    -1,   461,   462,   463,    -1,   465,   466,
     467,   468,   469,    -1,    -1,   472,    -1,    -1,    -1,   476,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    77,    -1,   486,
      -1,   112,   113,    -1,   115,    -1,   493,   118,    -1,   496,
      77,    -1,   123,   500,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    88,    12,    13,    14,    15,    -1,    17,    18,    19,
      -1,    -1,   112,   113,    -1,   115,    -1,   114,   118,   150,
      -1,   152,   153,   123,    -1,   112,   113,    37,   115,   160,
     161,   118,    -1,    -1,    -1,    -1,   123,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    20,    -1,    -1,
     150,    -1,   152,   153,   151,   152,   153,   154,   155,   156,
     160,   161,   159,    -1,    -1,   152,   153,    77,    -1,    -1,
      20,    -1,    -1,   160,   161,    -1,    26,    -1,    88,    -1,
      -1,    -1,    -1,    -1,   591,    -1,    -1,    12,    13,    14,
      15,    -1,    17,    18,    19,    -1,    -1,    -1,    -1,    -1,
     607,    -1,   112,   113,    -1,   115,    -1,    -1,   118,    -1,
      -1,    -1,    37,   123,    -1,    -1,    -1,    -1,    -1,    92,
      -1,    -1,    20,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   105,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   114,   152,   153,   117,   652,   119,   120,   121,    20,
     160,   161,    77,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    88,   114,    20,    -1,    -1,    -1,    -1,
     143,   144,   145,   146,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,    -1,    20,   159,   112,   113,   162,
     115,    26,    -1,   118,    92,    20,    -1,    -1,   123,    -1,
      -1,   151,   152,   153,   154,   155,   156,   105,    20,   159,
      -1,    -1,    -1,    -1,    26,    -1,   114,   724,    -1,   117,
      -1,   119,   120,   121,    -1,    -1,    -1,   152,   153,   100,
      -1,    -1,    -1,    -1,    -1,   160,   161,    -1,   745,   746,
      -1,    -1,    -1,   114,    -1,   143,   144,   145,   146,   147,
     148,   149,   150,   151,   152,   153,   154,   155,   156,   114,
      -1,   159,    -1,   770,    -1,    -1,    -1,    -1,    -1,   776,
      -1,    -1,    -1,    -1,   781,   782,    -1,    -1,    -1,   114,
     151,   152,   153,   154,   155,   156,    -1,    -1,   159,   114,
      -1,    -1,    -1,    -1,    -1,    -1,   151,   152,   153,   154,
     155,   156,   114,    -1,   159,    -1,   813,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   151,   152,   153,   154,
     155,   156,    -1,    -1,   159,    -1,   151,   152,   153,   154,
     155,   156,    -1,    -1,   159,     5,     6,     7,     8,   151,
     152,   153,   154,   155,   156,    15,    -1,   159,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    -1,
      -1,    45,    46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    -1,    -1,    -1,    67,    68,    -1,
      70,    71,    72,    73,    74,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    82,    -1,    -1,    85,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   115,   116
};

  /* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
     symbol of state STATE-NUM.  */
static const yytype_uint16 yystos[] =
{
       0,    22,    23,    24,    25,   169,   171,   170,    12,    13,
      14,    15,    16,    17,    18,    19,    37,    77,   111,   112,
     113,   115,   118,   123,   150,   152,   153,   160,   161,   317,
     318,   323,   324,   325,   330,   331,   333,   336,   337,   359,
     360,   361,   363,    13,   324,   328,   329,   262,   329,     0,
      26,    27,    30,   172,   176,    13,    17,   317,   161,   165,
     167,   332,   340,   372,   161,   339,   372,   165,   161,   334,
     161,   338,   372,   338,   317,   161,   319,   161,   317,   161,
     318,   318,    13,   323,   317,   318,   325,    98,   141,   142,
      20,    92,   105,   114,   117,   119,   120,   121,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   159,   358,   365,   367,   368,   369,   370,   164,
     339,   161,   163,   164,   364,   372,   332,   263,    28,    29,
      28,    29,     3,     4,    31,    69,   177,   181,   332,   162,
     359,   360,    13,   162,   359,   318,   360,   133,   134,   135,
     136,   137,   138,   139,   341,   343,   346,   372,   162,    95,
      96,   307,   318,   116,   318,   347,   349,   354,   318,   318,
     162,   162,   317,   317,   317,   121,   318,   118,   150,   357,
     318,   318,   318,   318,   318,    92,   105,   119,   120,   121,
     318,   318,   318,   318,   318,   321,   320,   318,   326,   318,
     318,   318,   318,   154,   165,    13,    17,   154,   331,   361,
     165,   143,   151,   152,   153,   154,   155,   156,   163,   264,
     269,   270,    26,   214,   372,   214,    26,    26,    83,    84,
     184,    84,    26,   184,    36,    39,    40,    41,    42,    45,
      46,   116,   185,   186,   193,   194,   195,   196,   197,   162,
     166,   339,   162,   166,   162,    98,   104,   105,   308,   318,
      13,   162,   317,   116,   348,   350,     3,    40,   354,   356,
     372,   163,   118,   121,   124,   125,   126,   127,   128,   129,
     130,   131,   132,   327,   139,   344,   346,   161,   142,   122,
     371,   372,   371,   362,   332,   162,   162,   162,   279,   360,
     317,   273,   274,   143,   327,   143,   174,   175,   173,   178,
      13,   373,   214,    38,   214,    32,    33,    34,    35,    37,
      38,   115,   189,    32,    33,    34,    35,    37,    38,   115,
     198,     5,     6,     7,     8,    15,    47,    48,    49,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    67,    68,    70,    71,    72,    73,    74,
      82,    85,   221,   223,   225,   226,   231,   238,   242,   243,
     260,   287,   288,   372,    26,   187,    26,    26,   335,   344,
      99,   309,   310,   311,   372,   104,   167,   355,   318,   350,
     352,   353,   318,   322,   342,   343,   372,   342,   161,   345,
     372,   317,   366,   318,   318,   279,   166,   267,    13,   275,
     276,   328,   329,   331,   327,   265,   266,   215,   372,   215,
     289,   289,   179,   192,   191,   359,   328,     7,     8,   216,
     289,   317,   318,    32,   317,   214,   317,    82,   289,    16,
      82,   271,   330,   333,   289,   279,    26,    26,   230,   317,
     372,    26,   359,   289,   262,    84,   331,   279,    97,    98,
      85,    97,    98,    98,    11,    64,    98,    98,    97,    97,
     328,   318,    98,    88,   236,   318,    75,   289,    86,    93,
     244,   245,   372,   289,   244,    26,    75,   292,   372,   289,
     317,   341,   318,   122,   312,   372,    99,   313,   372,    13,
      43,   351,   356,   327,    98,    12,   162,   163,   166,   143,
     332,   163,   156,   164,   143,   318,   292,   292,   161,   215,
     215,    43,   213,   372,   199,    82,   330,   289,   245,    13,
      58,    80,   218,   219,   220,   226,   372,    44,   212,   372,
       9,   206,   213,   210,   214,   289,    10,   297,   372,   339,
     289,   240,   289,   297,   261,    26,    26,   222,    13,    26,
       9,   280,   318,   318,    47,    87,   228,   318,   318,    88,
     224,   318,    89,    90,   227,   318,   318,   318,   318,   318,
      97,    26,    88,   235,   318,    78,   237,   372,    26,   236,
     297,    98,   246,     9,   281,   282,   290,   372,   306,   307,
     235,    26,   297,   213,   318,   318,   318,    43,   162,   344,
     162,   317,   268,   276,   277,   154,   165,   317,    26,    13,
     182,   183,   372,   214,    92,   289,   289,   297,   290,    79,
      81,     6,   306,   214,   203,   359,   214,   215,   211,   297,
     298,   292,   297,    91,   272,   372,   239,   292,   272,   359,
      26,   273,   100,   229,   311,   229,    26,    26,    26,    26,
      26,    26,    26,   289,   237,    13,    26,   318,   116,   161,
     247,   248,   249,   252,   253,   260,   262,   291,     5,     7,
       8,   283,   285,    11,   299,   372,    65,   314,   315,   372,
     214,   318,   359,   327,   278,   162,   163,   190,   359,   297,
     217,   292,   299,   220,   297,   314,   202,   328,   207,   209,
     215,   359,   292,   273,    26,   297,   299,   318,     6,     7,
       8,    82,   241,   288,    76,   232,   372,    26,   325,   325,
     163,   253,   273,    82,   330,   295,   296,   284,   101,   102,
     103,   104,   300,   303,    26,    98,    66,   316,   372,   188,
     279,   214,    13,   215,   212,   292,   297,   212,    32,   292,
     215,   163,     9,   215,   244,    26,    82,   293,   294,   318,
      77,   233,   372,    43,   162,   249,    94,   286,   372,   297,
     292,   302,   301,   318,   318,   215,   166,   180,   214,   214,
     204,   328,   292,   297,   318,    26,   234,   373,   254,   255,
     250,   318,    26,   304,   318,   372,   304,   215,   200,   201,
     328,   163,   245,    10,    40,   256,   372,    65,   257,   258,
     259,   260,   372,   251,   258,   262,   309,   106,   107,   305,
     372,   215,   215,   214,   328,   290,   318,   257,   142,    47,
      48,   359,   106,   205,   214,   299,   359,   215,   208,    26,
     215
};

  /* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint16 yyr1[] =
{
       0,   168,   170,   169,   169,   169,   169,   171,   169,   173,
     172,   172,   174,   172,   175,   172,   172,   176,   172,   177,
     178,   177,   179,   180,   177,   177,   181,   177,   182,   182,
     183,   183,   184,   184,   186,   185,   185,   187,   188,   185,
     189,   190,   185,   191,   185,   185,   185,   192,   185,   193,
     185,   194,   194,   194,   194,   194,   194,   195,   195,   196,
     196,   197,   197,   199,   200,   198,   201,   198,   202,   198,
     203,   204,   205,   198,   206,   207,   208,   198,   209,   198,
     210,   198,   211,   198,   212,   212,   213,   213,   214,   214,
     215,   216,   216,   216,   217,   216,   218,   218,   219,   219,
     220,   220,   221,   221,   221,   221,   221,   221,   222,   221,
     221,   221,   221,   221,   221,   221,   221,   221,   221,   221,
     221,   221,   221,   223,   223,   223,   223,   224,   224,   225,
     226,   226,   226,   227,   227,   228,   228,   229,   229,   230,
     230,   231,   231,   231,   232,   232,   233,   233,   234,   234,
     235,   235,   236,   236,   237,   237,   238,   238,   239,   238,
     240,   238,   238,   241,   241,   241,   241,   241,   242,   242,
     243,   243,   243,   244,   245,   246,   245,   247,   247,   248,
     248,   250,   249,   249,   251,   251,   252,   252,   253,   253,
     255,   254,   256,   256,   257,   257,   258,   258,   259,   259,
     260,   261,   260,   260,   263,   262,   264,   265,   264,   264,
     266,   264,   267,   268,   264,   269,   270,   270,   270,   270,
     270,   271,   271,   272,   272,   274,   273,   275,   275,   276,
     277,   276,   276,   278,   276,   279,   280,   281,   282,   281,
     284,   283,   283,   285,   285,   285,   286,   286,   287,   287,
     287,   288,   288,   288,   289,   290,   291,   290,   292,   292,
     294,   293,   296,   295,   297,   298,   297,   299,   299,   300,
     301,   300,   302,   300,   303,   303,   304,   304,   305,   305,
     305,   306,   307,   307,   308,   308,   308,   309,   310,   310,
     311,   312,   312,   313,   313,   314,   315,   315,   316,   316,
     317,   317,   318,   318,   318,   318,   318,   319,   318,   318,
     318,   318,   318,   318,   318,   320,   318,   321,   318,   322,
     318,   318,   318,   318,   323,   323,   323,   324,   324,   326,
     325,   325,   325,   325,   325,   325,   325,   325,   325,   325,
     325,   325,   325,   325,   325,   325,   327,   327,   327,   327,
     327,   327,   327,   327,   327,   328,   329,   329,   330,   331,
     332,   332,   333,   333,   333,   333,   333,   333,   333,   333,
     334,   333,   335,   333,   336,   336,   337,   338,   338,   339,
     339,   339,   340,   340,   341,   341,   342,   342,   343,   343,
     344,   344,   345,   345,   346,   346,   346,   346,   346,   346,
     347,   347,   348,   348,   349,   349,   351,   350,   353,   352,
     355,   354,   356,   356,   357,   357,   358,   358,   359,   360,
     360,   361,   361,   361,   362,   361,   361,   361,   363,   363,
     364,   364,   365,   365,   366,   366,   367,   367,   368,   368,
     369,   369,   370,   370,   371,   371,   372,   373
};

  /* YYR2[YYN] -- Number of symbols on the right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     0,     3,     2,     2,     2,     0,     2,     0,
       6,     3,     0,     5,     0,     5,     1,     0,     2,     2,
       0,     6,     0,     0,    10,     3,     0,     2,     1,     1,
       1,     3,     1,     1,     0,     2,     2,     0,     0,     7,
       0,     0,     7,     0,     4,     2,     2,     0,     4,     0,
       2,     1,     2,     2,     2,     2,     2,     1,     2,     1,
       2,     1,     2,     0,     0,     9,     0,     9,     0,     6,
       0,     0,     0,    11,     0,     0,     0,    12,     0,     6,
       0,     4,     0,     5,     1,     1,     1,     1,     1,     1,
       1,     2,     5,     4,     0,     5,     4,     3,     4,     1,
       2,     1,     2,     2,     2,     3,     4,     3,     0,     6,
       1,     4,     4,     2,     5,     1,     1,     4,     4,     4,
       3,     2,     1,     4,     4,     4,     4,     1,     1,     4,
       3,     3,     3,     1,     1,     1,     1,     2,     1,     1,
       1,     7,     4,     3,     1,     2,     1,     4,     1,     1,
       1,     1,     2,     1,     1,     2,     1,    11,     0,     6,
       0,     5,     3,     1,     2,     1,     1,     1,     2,     3,
       4,     5,     4,     2,     1,     0,     3,     1,     1,     3,
       1,     0,     5,     1,     1,     1,     2,     1,     5,     1,
       0,     2,     1,     2,     1,     1,     2,     2,     1,     2,
       2,     0,     4,     3,     0,     3,     2,     0,     5,     3,
       0,     4,     0,     0,     6,     1,     1,     1,     1,     1,
       1,     1,     2,     1,     2,     0,     2,     3,     1,     1,
       0,     4,     3,     0,     6,     1,     2,     3,     0,     5,
       0,     3,     2,     1,     2,     1,     1,     2,     3,     4,
       3,     1,     1,     1,     0,     1,     0,     3,     1,     2,
       0,     2,     0,     2,     1,     0,     3,     1,     2,     1,
       0,     4,     0,     4,     1,     1,     1,     1,     1,     2,
       3,     1,     2,     4,     1,     2,     3,     2,     1,     2,
       1,     1,     2,     1,     2,     2,     1,     3,     1,     2,
       1,     1,     1,     1,     1,     4,     2,     0,     4,     3,
       3,     3,     3,     3,     3,     0,     4,     0,     4,     0,
       7,     2,     2,     1,     3,     1,     1,     2,     4,     0,
       6,     5,     4,     4,     3,     3,     3,     2,     3,     3,
       3,     3,     3,     3,     3,     3,     1,     1,     1,     1,
       1,     2,     2,     1,     1,     1,     2,     1,     2,     2,
       1,     3,     2,     2,     4,     4,     4,     4,     2,     2,
       0,     3,     0,     6,     1,     1,     1,     1,     2,     1,
       2,     3,     2,     3,     1,     3,     1,     3,     1,     1,
       1,     2,     1,     3,     1,     1,     1,     1,     1,     1,
       3,     2,     2,     1,     2,     1,     0,     5,     0,     2,
       0,     5,     2,     1,     1,     2,     1,     1,     1,     3,
       1,     1,     2,     3,     0,     6,     3,     3,     2,     1,
       1,     4,     1,     2,     3,     1,     1,     2,     1,     2,
       1,     2,     2,     3,     2,     1,     0,     0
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
#line 293 "csqpy.y" /* yacc.c:1646  */
    { pstate->runneroptions|=RT_CANRUNSLEEP; }
#line 2402 "csqpy.c" /* yacc.c:1646  */
    break;

  case 3:
#line 293 "csqpy.y" /* yacc.c:1646  */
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
#line 2419 "csqpy.c" /* yacc.c:1646  */
    break;

  case 4:
#line 305 "csqpy.y" /* yacc.c:1646  */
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
#line 2436 "csqpy.c" /* yacc.c:1646  */
    break;

  case 5:
#line 317 "csqpy.y" /* yacc.c:1646  */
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
#line 2453 "csqpy.c" /* yacc.c:1646  */
    break;

  case 6:
#line 329 "csqpy.y" /* yacc.c:1646  */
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
#line 2470 "csqpy.c" /* yacc.c:1646  */
    break;

  case 7:
#line 341 "csqpy.y" /* yacc.c:1646  */
    {
		pstate->runneroptions|=(RT_CANRUNSLEEP|RT_CANSYSTEM);
	  }
#line 2478 "csqpy.c" /* yacc.c:1646  */
    break;

  case 9:
#line 350 "csqpy.y" /* yacc.c:1646  */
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
#line 2496 "csqpy.c" /* yacc.c:1646  */
    break;

  case 10:
#line 362 "csqpy.y" /* yacc.c:1646  */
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
#line 2514 "csqpy.c" /* yacc.c:1646  */
    break;

  case 11:
#line 375 "csqpy.y" /* yacc.c:1646  */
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
#line 2533 "csqpy.c" /* yacc.c:1646  */
    break;

  case 12:
#line 389 "csqpy.y" /* yacc.c:1646  */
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
#line 2564 "csqpy.c" /* yacc.c:1646  */
    break;

  case 14:
#line 415 "csqpy.y" /* yacc.c:1646  */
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
#line 2595 "csqpy.c" /* yacc.c:1646  */
    break;

  case 17:
#line 442 "csqpy.y" /* yacc.c:1646  */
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
#line 2635 "csqpy.c" /* yacc.c:1646  */
    break;

  case 19:
#line 478 "csqpy.y" /* yacc.c:1646  */
    {
			    if (pstate->flags & PF_QUIT)
				rsx_quit();
			    else
				FAILSYN;
			}
#line 2646 "csqpy.c" /* yacc.c:1646  */
    break;

  case 20:
#line 484 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type==T_DEF && (yyvsp[0].stack).type==T_FUNCTION)
			    {
				DRAIN_STMT
				rsx_enddef(c, (yyvsp[-1].tstart));
				FAILCHECK
				YYACCEPT;
			    }
			    if (c->stmt_type!=(yyvsp[0].stack).type)
				FAILSYN;
			}
#line 2667 "csqpy.c" /* yacc.c:1646  */
    break;

  case 21:
#line 499 "csqpy.y" /* yacc.c:1646  */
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
#line 2683 "csqpy.c" /* yacc.c:1646  */
    break;

  case 22:
#line 510 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_begindef((yyvsp[0].var));
			    fgw_tssfree(&pstate->lexhead, (yyvsp[0].var));
			    FAILCHECK
			}
#line 2693 "csqpy.c" /* yacc.c:1646  */
    break;

  case 23:
#line 514 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t c;

			    memset(&c, 0, sizeof(c));
			    c.stmt_type=T_DEF;
			    if (pstate->control.count)
				switch (((controlstack_t *)
				    fgw_stackpeek(&pstate->control))->state)
				{
				  case S_ACTIVE:
				    c.state=S_INDEF;
				    break;
				  case S_INDEF:
				  case S_DISDEF:
				  case S_INPROC:
				  case S_DISPROC:
				    rsx_cleardef();
				    FAILSYN;
				    break;
				  default:
				    c.state=S_DISDEF;
				}
			    else
				c.state=S_INDEF;
			    if (c.state==S_DISDEF)
				rsx_cleardef();
			    c.text_start=pstate->phase1.next_stmt_start;
			    c.forcount=pstate->phase1.line_count;
			    fgw_stackpush(&pstate->control, (char *) &c);
			}
#line 2728 "csqpy.c" /* yacc.c:1646  */
    break;

  case 25:
#line 544 "csqpy.y" /* yacc.c:1646  */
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
				  case S_INDEF:
				  case S_DISDEF:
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
#line 2759 "csqpy.c" /* yacc.c:1646  */
    break;

  case 26:
#line 570 "csqpy.y" /* yacc.c:1646  */
    {
	    int s;

	    s=pstate->control.count? ((controlstack_t *)
		fgw_stackpeek(&pstate->control))->state: S_ACTIVE;
	    switch (s)
	    {
	      case S_INDEF:
	      case S_DISDEF:
	      case S_INPROC:
	      case S_DISPROC:
		NEXT_STMT
	    }
	  }
#line 2778 "csqpy.c" /* yacc.c:1646  */
    break;

  case 30:
#line 588 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_defparam((yyvsp[0].var));
			    fgw_tssfree(&pstate->lexhead, (yyvsp[0].var));
			    FAILCHECK
			}
#line 2788 "csqpy.c" /* yacc.c:1646  */
    break;

  case 31:
#line 593 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_defparam((yyvsp[0].var));
			    fgw_tssfree(&pstate->lexhead, (yyvsp[0].var));
			    FAILCHECK
			}
#line 2798 "csqpy.c" /* yacc.c:1646  */
    break;

  case 32:
#line 599 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_FUNCTION; }
#line 2804 "csqpy.c" /* yacc.c:1646  */
    break;

  case 33:
#line 600 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_PROCEDURE; }
#line 2810 "csqpy.c" /* yacc.c:1646  */
    break;

  case 34:
#line 605 "csqpy.y" /* yacc.c:1646  */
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
#line 2866 "csqpy.c" /* yacc.c:1646  */
    break;

  case 36:
#line 656 "csqpy.y" /* yacc.c:1646  */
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
#line 2904 "csqpy.c" /* yacc.c:1646  */
    break;

  case 37:
#line 689 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_IF)
				FAILSYN;
			}
#line 2918 "csqpy.c" /* yacc.c:1646  */
    break;

  case 38:
#line 697 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_elif();
                            FAILCHECK;
			}
#line 2927 "csqpy.c" /* yacc.c:1646  */
    break;

  case 40:
#line 701 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_CASE)
				FAILSYN;
			}
#line 2941 "csqpy.c" /* yacc.c:1646  */
    break;

  case 41:
#line 709 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_when();
			    FAILCHECK;
			}
#line 2950 "csqpy.c" /* yacc.c:1646  */
    break;

  case 43:
#line 713 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_IF && c->stmt_type!=T_CASE)
				FAILSYN;
			    rsx_else(c);
			}
#line 2965 "csqpy.c" /* yacc.c:1646  */
    break;

  case 45:
#line 723 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_IF)
				FAILSYN;
			    rsx_endctrl();
			}
#line 2980 "csqpy.c" /* yacc.c:1646  */
    break;

  case 46:
#line 733 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    if (!pstate->control.count)
				FAILSYN;
			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    if (c->stmt_type!=T_CASE)
				FAILSYN;
			    rsx_endcase(c);
			}
#line 2995 "csqpy.c" /* yacc.c:1646  */
    break;

  case 47:
#line 743 "csqpy.y" /* yacc.c:1646  */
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
#line 3017 "csqpy.c" /* yacc.c:1646  */
    break;

  case 49:
#line 760 "csqpy.y" /* yacc.c:1646  */
    { 
	    if (pstate->control.count &&
		((controlstack_t *) fgw_stackpeek(&pstate->control))->state!=
		  S_ACTIVE)
		{
		    NEXT_STMT
		}
	  }
#line 3030 "csqpy.c" /* yacc.c:1646  */
    break;

  case 51:
#line 770 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_DONE; }
#line 3036 "csqpy.c" /* yacc.c:1646  */
    break;

  case 52:
#line 771 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_FOR; }
#line 3042 "csqpy.c" /* yacc.c:1646  */
    break;

  case 53:
#line 772 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_FOREACH; }
#line 3048 "csqpy.c" /* yacc.c:1646  */
    break;

  case 54:
#line 773 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_WHILE; }
#line 3054 "csqpy.c" /* yacc.c:1646  */
    break;

  case 55:
#line 774 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_CLONE; }
#line 3060 "csqpy.c" /* yacc.c:1646  */
    break;

  case 56:
#line 775 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=T_WAIT; }
#line 3066 "csqpy.c" /* yacc.c:1646  */
    break;

  case 63:
#line 789 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t c;

			    memset(&c, 0, sizeof(c));
			    rxx_swappcode(&pstate->pcode, &c.destvar);
			    c.stmt_type=T_FOR;
			    fgw_stackpush(&pstate->control, (char *) &c);
			    pstate->parseroptions|=SAFECOPYHACK;
			}
#line 3080 "csqpy.c" /* yacc.c:1646  */
    break;

  case 64:
#line 797 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions&=~SAFECOPYHACK;
			    rsx_for();
			    FAILCHECK;
			}
#line 3090 "csqpy.c" /* yacc.c:1646  */
    break;

  case 66:
#line 802 "csqpy.y" /* yacc.c:1646  */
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
#line 3111 "csqpy.c" /* yacc.c:1646  */
    break;

  case 68:
#line 818 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_while();
			    FAILCHECK;
			}
#line 3120 "csqpy.c" /* yacc.c:1646  */
    break;

  case 70:
#line 822 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t c;

			    memset(&c, 0, sizeof(c));

			    /* count is in destvar */
			    rxx_swappcode(&pstate->pcode, &c.destvar);
			    c.stmt_type=T_CLONE;
			    fgw_stackpush(&pstate->control, (char *) &c);
			}
#line 3135 "csqpy.c" /* yacc.c:1646  */
    break;

  case 71:
#line 831 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);

			    /* destvar is in destvar, count in pcode */
			    rxx_swappcode(&pstate->pcode, &c->destvar);

			    /* count is in clone */
			    rxx_swappcode(&pstate->pcode, &c->clone);

			}
#line 3152 "csqpy.c" /* yacc.c:1646  */
    break;

  case 72:
#line 842 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);

			    /* pid is in clone, count in pcode */
			    rxx_swappcode(&pstate->pcode, &c->clone);
			    rsx_clone(c);
			    FAILCHECK;
			}
#line 3167 "csqpy.c" /* yacc.c:1646  */
    break;

  case 74:
#line 852 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions|=SAFECOPYHACK;
			}
#line 3175 "csqpy.c" /* yacc.c:1646  */
    break;

  case 75:
#line 854 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t c;

			    memset(&c, 0, sizeof(c));
			    rxx_swappcode(&pstate->pcode, &c.destvar);
			    c.stmt_type=T_WAIT;
			    fgw_stackpush(&pstate->control, (char *) &c);
			    pstate->parseroptions&=~SAFECOPYHACK;
			}
#line 3189 "csqpy.c" /* yacc.c:1646  */
    break;

  case 76:
#line 862 "csqpy.y" /* yacc.c:1646  */
    {
			    controlstack_t *c;

			    c=(controlstack_t *) fgw_stackpeek(&pstate->control);
			    rxx_swappcode(&pstate->pcode, &c->destvar);
			    rsx_wait(c);
			    FAILCHECK;
			}
#line 3202 "csqpy.c" /* yacc.c:1646  */
    break;

  case 78:
#line 870 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_if();
                            FAILCHECK;
			}
#line 3211 "csqpy.c" /* yacc.c:1646  */
    break;

  case 80:
#line 874 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_case(0);
			    FAILCHECK;
			}
#line 3220 "csqpy.c" /* yacc.c:1646  */
    break;

  case 82:
#line 878 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_case(1);
			    FAILCHECK;
			}
#line 3229 "csqpy.c" /* yacc.c:1646  */
    break;

  case 88:
#line 894 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->phase1.next_stmt_start=pstate->tokstart;
			}
#line 3237 "csqpy.c" /* yacc.c:1646  */
    break;

  case 90:
#line 899 "csqpy.y" /* yacc.c:1646  */
    {
			    YYACCEPT;
			}
#line 3245 "csqpy.c" /* yacc.c:1646  */
    break;

  case 91:
#line 903 "csqpy.y" /* yacc.c:1646  */
    { (yyval.var)=(yyvsp[0].var); }
#line 3251 "csqpy.c" /* yacc.c:1646  */
    break;

  case 92:
#line 904 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->ssp->sqlstart=(yyvsp[-4].tstart);
			    (yyval.var)=NULL;
			}
#line 3260 "csqpy.c" /* yacc.c:1646  */
    break;

  case 93:
#line 908 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->ssp->sqlstart=(yyvsp[-3].tstart);
			    (yyval.var)=NULL;
			}
#line 3269 "csqpy.c" /* yacc.c:1646  */
    break;

  case 94:
#line 912 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    (yyvsp[-1].instr).func=rxo_variable;
			    if (pstate->parseroptions & SAFECOPYHACK)
				(yyvsp[-1].instr).flags|=RT_SAFECOPY;
			    fgw_move(i, &(yyvsp[-1].instr), sizeof(instruction_t));
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_executeout;
			    markend_sql((yyvsp[-2].tstart));
			    endstmt_sql();
			}
#line 3289 "csqpy.c" /* yacc.c:1646  */
    break;

  case 95:
#line 926 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.var)=NULL;
			}
#line 3297 "csqpy.c" /* yacc.c:1646  */
    break;

  case 96:
#line 930 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->ssp->sqlstart=(yyvsp[-2].tstart);
			    (yyval.var)=(yyvsp[-3].var);
			}
#line 3306 "csqpy.c" /* yacc.c:1646  */
    break;

  case 97:
#line 934 "csqpy.y" /* yacc.c:1646  */
    { (yyval.var)=NULL; }
#line 3312 "csqpy.c" /* yacc.c:1646  */
    break;

  case 98:
#line 936 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.var)=(yyvsp[-3].var);
				}
#line 3320 "csqpy.c" /* yacc.c:1646  */
    break;

  case 99:
#line 939 "csqpy.y" /* yacc.c:1646  */
    { (yyval.var)=NULL; }
#line 3326 "csqpy.c" /* yacc.c:1646  */
    break;

  case 100:
#line 941 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->stmt->options|=SO_WITHHOLD; }
#line 3332 "csqpy.c" /* yacc.c:1646  */
    break;

  case 102:
#line 948 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_breaks(S_DISABLED);
			    FAILCHECK;
			}
#line 3341 "csqpy.c" /* yacc.c:1646  */
    break;

  case 103:
#line 952 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_breaks(S_CONTINUE);
			    FAILCHECK;
			}
#line 3350 "csqpy.c" /* yacc.c:1646  */
    break;

  case 104:
#line 956 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_return(0);
			    FAILCHECK;
			}
#line 3359 "csqpy.c" /* yacc.c:1646  */
    break;

  case 105:
#line 960 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_return(1);
			    FAILCHECK;
			}
#line 3368 "csqpy.c" /* yacc.c:1646  */
    break;

  case 106:
#line 964 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_disposefunc((yyvsp[-1].var));
			    fgw_tssfree(&pstate->lexhead, (yyvsp[-1].var));
			}
#line 3377 "csqpy.c" /* yacc.c:1646  */
    break;

  case 107:
#line 968 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[-1].instr), sizeof(instruction_t));
			    rsx_dispose();
			    FAILCHECK;
			}
#line 3391 "csqpy.c" /* yacc.c:1646  */
    break;

  case 108:
#line 977 "csqpy.y" /* yacc.c:1646  */
    {
			    rqf_setwidth(pstate->ssp->stmt, pstate->width);
	  		}
#line 3399 "csqpy.c" /* yacc.c:1646  */
    break;

  case 109:
#line 979 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_display(&(yyvsp[-1].pcode));
			    FAILCHECK;
			}
#line 3408 "csqpy.c" /* yacc.c:1646  */
    break;

  case 112:
#line 985 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_width();
			    FAILCHECK;
			}
#line 3417 "csqpy.c" /* yacc.c:1646  */
    break;

  case 114:
#line 990 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_errorlog();
			    FAILCHECK;
			}
#line 3426 "csqpy.c" /* yacc.c:1646  */
    break;

  case 118:
#line 998 "csqpy.y" /* yacc.c:1646  */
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
#line 3445 "csqpy.c" /* yacc.c:1646  */
    break;

  case 119:
#line 1013 "csqpy.y" /* yacc.c:1646  */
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
#line 3464 "csqpy.c" /* yacc.c:1646  */
    break;

  case 120:
#line 1027 "csqpy.y" /* yacc.c:1646  */
    {
			    if (rsx_exit())
				FAILCHECK;
			}
#line 3473 "csqpy.c" /* yacc.c:1646  */
    break;

  case 121:
#line 1031 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_evalexpr();
			    FAILCHECK;
			}
#line 3482 "csqpy.c" /* yacc.c:1646  */
    break;

  case 124:
#line 1038 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_outputto("w");
			    FAILCHECK;
			}
#line 3491 "csqpy.c" /* yacc.c:1646  */
    break;

  case 125:
#line 1042 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_pipeto();
			    FAILCHECK;
			}
#line 3500 "csqpy.c" /* yacc.c:1646  */
    break;

  case 126:
#line 1046 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_writeto();
			    FAILCHECK;
			}
#line 3509 "csqpy.c" /* yacc.c:1646  */
    break;

  case 127:
#line 1050 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_appenddefault();
			    FAILCHECK;
			}
#line 3518 "csqpy.c" /* yacc.c:1646  */
    break;

  case 128:
#line 1054 "csqpy.y" /* yacc.c:1646  */
    {
			    rsx_outputto("a");
			    FAILCHECK;
			}
#line 3527 "csqpy.c" /* yacc.c:1646  */
    break;

  case 130:
#line 1061 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_inputfrom;
			}
#line 3539 "csqpy.c" /* yacc.c:1646  */
    break;

  case 131:
#line 1068 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_pipefrom;
			}
#line 3551 "csqpy.c" /* yacc.c:1646  */
    break;

  case 132:
#line 1075 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_readfrom;
			}
#line 3563 "csqpy.c" /* yacc.c:1646  */
    break;

  case 133:
#line 1083 "csqpy.y" /* yacc.c:1646  */
    {
			    if (pstate->style!=F_NONE)
				FAIL(RC_NOFMT)
			    rsx_flagreset(PF_ISHTML);
			}
#line 3573 "csqpy.c" /* yacc.c:1646  */
    break;

  case 134:
#line 1088 "csqpy.y" /* yacc.c:1646  */
    { rsx_flagset(PF_ISHTML); }
#line 3579 "csqpy.c" /* yacc.c:1646  */
    break;

  case 135:
#line 1090 "csqpy.y" /* yacc.c:1646  */
    { rsx_flagset(PF_ERRORCONT); }
#line 3585 "csqpy.c" /* yacc.c:1646  */
    break;

  case 136:
#line 1091 "csqpy.y" /* yacc.c:1646  */
    { rsx_flagreset(PF_ERRORCONT); }
#line 3591 "csqpy.c" /* yacc.c:1646  */
    break;

  case 141:
#line 1099 "csqpy.y" /* yacc.c:1646  */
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
#line 3621 "csqpy.c" /* yacc.c:1646  */
    break;

  case 142:
#line 1124 "csqpy.y" /* yacc.c:1646  */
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
#line 3643 "csqpy.c" /* yacc.c:1646  */
    break;

  case 143:
#line 1141 "csqpy.y" /* yacc.c:1646  */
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
#line 3665 "csqpy.c" /* yacc.c:1646  */
    break;

  case 144:
#line 1159 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=0; }
#line 3671 "csqpy.c" /* yacc.c:1646  */
    break;

  case 145:
#line 1160 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_AS; }
#line 3677 "csqpy.c" /* yacc.c:1646  */
    break;

  case 146:
#line 1162 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=0; }
#line 3683 "csqpy.c" /* yacc.c:1646  */
    break;

  case 147:
#line 1163 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_USER; }
#line 3689 "csqpy.c" /* yacc.c:1646  */
    break;

  case 148:
#line 1165 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=-1; }
#line 3695 "csqpy.c" /* yacc.c:1646  */
    break;

  case 149:
#line 1166 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=(yyvsp[0].tstart); }
#line 3701 "csqpy.c" /* yacc.c:1646  */
    break;

  case 150:
#line 1168 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_DEFAULT; }
#line 3707 "csqpy.c" /* yacc.c:1646  */
    break;

  case 151:
#line 1169 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_CONNECTION; }
#line 3713 "csqpy.c" /* yacc.c:1646  */
    break;

  case 152:
#line 1171 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack)=(yyvsp[0].stack); }
#line 3719 "csqpy.c" /* yacc.c:1646  */
    break;

  case 153:
#line 1172 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=KW_CONNECTION; }
#line 3725 "csqpy.c" /* yacc.c:1646  */
    break;

  case 154:
#line 1174 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).val.string=NULL;
			    (yyval.stack).type=KW_DEFAULT;
			}
#line 3734 "csqpy.c" /* yacc.c:1646  */
    break;

  case 155:
#line 1178 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).val.string=(yyvsp[0].var);
			    (yyval.stack).type=KW_SOURCE;
			}
#line 3743 "csqpy.c" /* yacc.c:1646  */
    break;

  case 157:
#line 1188 "csqpy.y" /* yacc.c:1646  */
    {
			    endstmt_sql();
			    if (rsx_prepare(&(yyvsp[-1].pcode)))
				FAILCHECK;
			}
#line 3753 "csqpy.c" /* yacc.c:1646  */
    break;

  case 158:
#line 1195 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    (yyvsp[-1].instr).func=rxo_variable;
			    if (pstate->parseroptions & SAFECOPYHACK)
				(yyvsp[-1].instr).flags|=RT_SAFECOPY;
			    fgw_move(i, &(yyvsp[-1].instr), sizeof(instruction_t));
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_executeout;
			}
#line 3771 "csqpy.c" /* yacc.c:1646  */
    break;

  case 160:
#line 1208 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *f=rxx_setjump(pstate);

			    if (f)
			    {
				f--;
				if (f->func==rxf_callfunc)
				    f->flags|=RT_DITCHRES;
			    }
			}
#line 3786 "csqpy.c" /* yacc.c:1646  */
    break;

  case 161:
#line 1217 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign2;
			    status=rxx_execute(NULL, NULL);
			    FAILCHECK;
			}
#line 3800 "csqpy.c" /* yacc.c:1646  */
    break;

  case 162:
#line 1226 "csqpy.y" /* yacc.c:1646  */
    {
			    if (rsx_free())
				FAILCHECK;
			}
#line 3809 "csqpy.c" /* yacc.c:1646  */
    break;

  case 163:
#line 1232 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 3815 "csqpy.c" /* yacc.c:1646  */
    break;

  case 164:
#line 1233 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[-1].tstart); }
#line 3821 "csqpy.c" /* yacc.c:1646  */
    break;

  case 165:
#line 1234 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 3827 "csqpy.c" /* yacc.c:1646  */
    break;

  case 167:
#line 1238 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=pstate->tokstart; }
#line 3833 "csqpy.c" /* yacc.c:1646  */
    break;

  case 169:
#line 1241 "csqpy.y" /* yacc.c:1646  */
    {
			    endstmt_sql();
			    if (rsx_sqlrun(STMTPTR(pstate->ssp)))
		    		FAILCHECK;
			}
#line 3843 "csqpy.c" /* yacc.c:1646  */
    break;

  case 175:
#line 1255 "csqpy.y" /* yacc.c:1646  */
    {
			    rxx_swappcode(&pstate->pcode,
					  &pstate->ssp->stmt->aggregates);
			    pstate->parseroptions|=AGGREGATEHACK;
	  }
#line 3853 "csqpy.c" /* yacc.c:1646  */
    break;

  case 176:
#line 1259 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions&=~AGGREGATEHACK;
			    rxx_swappcode(&pstate->pcode,
					  &pstate->ssp->stmt->aggregates);
			    markend_sql((yyvsp[-2].tstart));
			}
#line 3864 "csqpy.c" /* yacc.c:1646  */
    break;

  case 181:
#line 1272 "csqpy.y" /* yacc.c:1646  */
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
#line 3880 "csqpy.c" /* yacc.c:1646  */
    break;

  case 182:
#line 1282 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *e;
			    parsestack_t *p;

			    p=(parsestack_t *) fgw_stackpop(&pstate->parsestack);
			    p->instr->skip_to=rxx_setjump(pstate);
			}
#line 3892 "csqpy.c" /* yacc.c:1646  */
    break;

  case 190:
#line 1300 "csqpy.y" /* yacc.c:1646  */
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
#line 3908 "csqpy.c" /* yacc.c:1646  */
    break;

  case 191:
#line 1310 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *e;
			    parsestack_t *p;

			    p=(parsestack_t *) fgw_stackpop(&pstate->parsestack);
			    p->instr->skip_to=rxx_setjump(pstate);
			}
#line 3920 "csqpy.c" /* yacc.c:1646  */
    break;

  case 196:
#line 1324 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_aggrbreak;
			    if ((yyvsp[-1].stack).type==KW_REJECT)
				i->flags|=RT_HASREJECT;
			}
#line 3934 "csqpy.c" /* yacc.c:1646  */
    break;

  case 197:
#line 1333 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_aggrcont;
			    if ((yyvsp[-1].stack).type==KW_REJECT)
				i->flags|=RT_HASREJECT;
			}
#line 3948 "csqpy.c" /* yacc.c:1646  */
    break;

  case 198:
#line 1343 "csqpy.y" /* yacc.c:1646  */
    { (yyval.stack).type=0; }
#line 3954 "csqpy.c" /* yacc.c:1646  */
    break;

  case 199:
#line 1344 "csqpy.y" /* yacc.c:1646  */
    {
			    if (!(pstate->parseroptions & REJECTHACK))
				FAIL(RC_NRJCT)
			    (yyval.stack).type=KW_REJECT;
			}
#line 3964 "csqpy.c" /* yacc.c:1646  */
    break;

  case 201:
#line 1351 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    if ((yyvsp[0].stack).count!=(yyvsp[-1].fntok)->tl_parmcount && (yyvsp[-1].fntok)->tl_parmcount>=0)
				FAIL(RC_WACNT)
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=(yyvsp[-1].fntok)->tl_func;
			}
#line 3978 "csqpy.c" /* yacc.c:1646  */
    break;

  case 202:
#line 1359 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign2;
			    i->flags|=RT_DITCHRES;
			}
#line 3991 "csqpy.c" /* yacc.c:1646  */
    break;

  case 203:
#line 1367 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign2;
			}
#line 4003 "csqpy.c" /* yacc.c:1646  */
    break;

  case 204:
#line 1375 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[0].instr), sizeof(instruction_t));
			}
#line 4015 "csqpy.c" /* yacc.c:1646  */
    break;

  case 206:
#line 1383 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign;
			}
#line 4027 "csqpy.c" /* yacc.c:1646  */
    break;

  case 207:
#line 1390 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions&=~FUNCHACK;
			}
#line 4035 "csqpy.c" /* yacc.c:1646  */
    break;

  case 208:
#line 1392 "csqpy.y" /* yacc.c:1646  */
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
#line 4053 "csqpy.c" /* yacc.c:1646  */
    break;

  case 209:
#line 1405 "csqpy.y" /* yacc.c:1646  */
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
#line 4075 "csqpy.c" /* yacc.c:1646  */
    break;

  case 210:
#line 1422 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_variable2;
			}
#line 4087 "csqpy.c" /* yacc.c:1646  */
    break;

  case 211:
#line 1428 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=(yyvsp[-3].instr).func;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign;
			}
#line 4102 "csqpy.c" /* yacc.c:1646  */
    break;

  case 212:
#line 1438 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_listcount;
			    i->constant.count=(yyvsp[0].stack).count+1;
			    i->constant.flags|=(yyvsp[0].stack).flags;
			}
#line 4116 "csqpy.c" /* yacc.c:1646  */
    break;

  case 213:
#line 1446 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions|=MULTIASSNHACK;
			}
#line 4124 "csqpy.c" /* yacc.c:1646  */
    break;

  case 214:
#line 1448 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    pstate->parseroptions&=~MULTIASSNHACK;
			    (yyvsp[0].insptr)->constant.flags|=EF_VARIABLELIST;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_assign3;
			}
#line 4138 "csqpy.c" /* yacc.c:1646  */
    break;

  case 215:
#line 1461 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 4144 "csqpy.c" /* yacc.c:1646  */
    break;

  case 216:
#line 1463 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_add;
			}
#line 4152 "csqpy.c" /* yacc.c:1646  */
    break;

  case 217:
#line 1466 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_sub;
			}
#line 4160 "csqpy.c" /* yacc.c:1646  */
    break;

  case 218:
#line 1469 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_mul;
			}
#line 4168 "csqpy.c" /* yacc.c:1646  */
    break;

  case 219:
#line 1472 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_div;
			}
#line 4176 "csqpy.c" /* yacc.c:1646  */
    break;

  case 220:
#line 1475 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.instr).func=rxo_dpipe;
			}
#line 4184 "csqpy.c" /* yacc.c:1646  */
    break;

  case 222:
#line 1480 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    if ((yyvsp[-1].fntok)->tl_parmcount>=0)
				(yyvsp[0].insptr)->constant.val.intvalue=(yyvsp[-1].fntok)->tl_parmcount;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=(yyvsp[-1].fntok)->tl_func;
			}
#line 4198 "csqpy.c" /* yacc.c:1646  */
    break;

  case 223:
#line 1490 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_emptylist;
			    i->constant.count=0;
			}
#line 4211 "csqpy.c" /* yacc.c:1646  */
    break;

  case 224:
#line 1498 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_listcount;
			    i->constant.count=(yyvsp[0].stack).count;
			    i->constant.flags|=(yyvsp[0].stack).flags;
			}
#line 4225 "csqpy.c" /* yacc.c:1646  */
    break;

  case 225:
#line 1508 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions|=RESVARHACK;
			}
#line 4233 "csqpy.c" /* yacc.c:1646  */
    break;

  case 226:
#line 1510 "csqpy.y" /* yacc.c:1646  */
    {
			    pstate->parseroptions&=~RESVARHACK;
			    (yyval.stack)=(yyvsp[0].stack);
			}
#line 4242 "csqpy.c" /* yacc.c:1646  */
    break;

  case 227:
#line 1515 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).count=(yyvsp[-2].stack).count+1;
			    (yyval.stack).flags=(yyvsp[-2].stack).flags|(yyvsp[0].stack).flags;
			}
#line 4251 "csqpy.c" /* yacc.c:1646  */
    break;

  case 228:
#line 1519 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).count=1;
			    (yyval.stack).flags=(yyvsp[0].stack).flags;
			}
#line 4260 "csqpy.c" /* yacc.c:1646  */
    break;

  case 229:
#line 1524 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).flags=0;
			}
#line 4268 "csqpy.c" /* yacc.c:1646  */
    break;

  case 230:
#line 1527 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 4274 "csqpy.c" /* yacc.c:1646  */
    break;

  case 231:
#line 1527 "csqpy.y" /* yacc.c:1646  */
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
#line 4290 "csqpy.c" /* yacc.c:1646  */
    break;

  case 232:
#line 1538 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    (yyval.stack).flags=EF_VARIABLEDEST;
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[-2].instr), sizeof(instruction_t));
			    i->flags|=RT_RESVAR;
			    i->constant.flags|=EF_EXPANDHASH;
			}
#line 4305 "csqpy.c" /* yacc.c:1646  */
    break;

  case 233:
#line 1548 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    fgw_move(i, &(yyvsp[-2].instr), sizeof(instruction_t));
			    i->flags|=RT_RESVAR;
			}
#line 4318 "csqpy.c" /* yacc.c:1646  */
    break;

  case 234:
#line 1555 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_identlist;
			    (yyval.stack).flags=EF_VARIABLELIST;
			}
#line 4331 "csqpy.c" /* yacc.c:1646  */
    break;

  case 235:
#line 1564 "csqpy.y" /* yacc.c:1646  */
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
#line 4347 "csqpy.c" /* yacc.c:1646  */
    break;

  case 236:
#line 1576 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_listcount;
			    i->constant.count=(yyvsp[0].stack).count;
			    i->constant.flags|=(yyvsp[0].stack).flags;
			}
#line 4361 "csqpy.c" /* yacc.c:1646  */
    break;

  case 237:
#line 1586 "csqpy.y" /* yacc.c:1646  */
    {
			    endstmt_sql();
			    if (rsx_nonredirected(&(yyvsp[-1].pcode)))
				FAILCHECK;
			}
#line 4371 "csqpy.c" /* yacc.c:1646  */
    break;

  case 238:
#line 1591 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

                            i=rxx_newinstr(pstate);
                            FAILCHECK
			    i->func=rsx_redirect;
			}
#line 4383 "csqpy.c" /* yacc.c:1646  */
    break;

  case 239:
#line 1597 "csqpy.y" /* yacc.c:1646  */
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
#line 4399 "csqpy.c" /* yacc.c:1646  */
    break;

  case 240:
#line 1609 "csqpy.y" /* yacc.c:1646  */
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
#line 4414 "csqpy.c" /* yacc.c:1646  */
    break;

  case 242:
#line 1619 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    (yyvsp[0].instr).func=rxo_variable;
			    if (pstate->parseroptions & SAFECOPYHACK)
				(yyvsp[0].instr).flags|=RT_SAFECOPY;
			    fgw_move(i, &(yyvsp[0].instr), sizeof(instruction_t));
			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_executein;
			    markend_sql((yyvsp[-1].tstart));
			    endstmt_sql();
			    if (rqx_registerstatement(pstate, rqx_newstatement(pstate)))
				FAIL(RC_NOMEM);
			}
#line 4436 "csqpy.c" /* yacc.c:1646  */
    break;

  case 243:
#line 1637 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=(yyvsp[0].tstart); }
#line 4442 "csqpy.c" /* yacc.c:1646  */
    break;

  case 244:
#line 1638 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=(yyvsp[-1].tstart); }
#line 4448 "csqpy.c" /* yacc.c:1646  */
    break;

  case 245:
#line 1639 "csqpy.y" /* yacc.c:1646  */
    { (yyval.tstart)=(yyvsp[0].tstart); }
#line 4454 "csqpy.c" /* yacc.c:1646  */
    break;

  case 247:
#line 1642 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

			    markend_sql((yyvsp[-1].tstart));
                            i=rxx_newinstr(pstate);
                            FAILCHECK
                            i->func=rsx_autocommit;
			}
#line 4467 "csqpy.c" /* yacc.c:1646  */
    break;

  case 248:
#line 1651 "csqpy.y" /* yacc.c:1646  */
    {}
#line 4473 "csqpy.c" /* yacc.c:1646  */
    break;

  case 249:
#line 1652 "csqpy.y" /* yacc.c:1646  */
    {}
#line 4479 "csqpy.c" /* yacc.c:1646  */
    break;

  case 250:
#line 1653 "csqpy.y" /* yacc.c:1646  */
    {}
#line 4485 "csqpy.c" /* yacc.c:1646  */
    break;

  case 251:
#line 1655 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 4491 "csqpy.c" /* yacc.c:1646  */
    break;

  case 252:
#line 1656 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 4497 "csqpy.c" /* yacc.c:1646  */
    break;

  case 253:
#line 1657 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->sqlstart=(yyvsp[0].tstart); }
#line 4503 "csqpy.c" /* yacc.c:1646  */
    break;

  case 254:
#line 1659 "csqpy.y" /* yacc.c:1646  */
    {
			    if (rqx_registerstatement(pstate, rqx_newstatement(pstate)))
				FAIL(RC_NOMEM);
			    pstate->parseroptions&=~REJECTHACK;
			}
#line 4513 "csqpy.c" /* yacc.c:1646  */
    break;

  case 256:
#line 1666 "csqpy.y" /* yacc.c:1646  */
    {
			    rxx_swappcode(&pstate->pcode, &pstate->ssp->stmt->intovars);
	  }
#line 4521 "csqpy.c" /* yacc.c:1646  */
    break;

  case 257:
#line 1668 "csqpy.y" /* yacc.c:1646  */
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
#line 4540 "csqpy.c" /* yacc.c:1646  */
    break;

  case 258:
#line 1683 "csqpy.y" /* yacc.c:1646  */
    {
                            instruction_t *i;

                            i=rxx_newinstr(pstate);
                            FAILCHECK
                            i->func=rsx_curcon;
			}
#line 4552 "csqpy.c" /* yacc.c:1646  */
    break;

  case 259:
#line 1690 "csqpy.y" /* yacc.c:1646  */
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
#line 4575 "csqpy.c" /* yacc.c:1646  */
    break;

  case 260:
#line 1709 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=RESVARHACK; }
#line 4581 "csqpy.c" /* yacc.c:1646  */
    break;

  case 261:
#line 1710 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions&=~RESVARHACK; }
#line 4587 "csqpy.c" /* yacc.c:1646  */
    break;

  case 262:
#line 1711 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=AGGREGATEHACK; }
#line 4593 "csqpy.c" /* yacc.c:1646  */
    break;

  case 263:
#line 1712 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions&=~AGGREGATEHACK; }
#line 4599 "csqpy.c" /* yacc.c:1646  */
    break;

  case 265:
#line 1715 "csqpy.y" /* yacc.c:1646  */
    {
			    rxx_swappcode(&pstate->pcode,
					  &pstate->ssp->stmt->usingvars);
	  }
#line 4608 "csqpy.c" /* yacc.c:1646  */
    break;

  case 266:
#line 1718 "csqpy.y" /* yacc.c:1646  */
    {
			    markend_sql((yyvsp[-2].tstart));
			    rxx_swappcode(&pstate->pcode,
					  &pstate->ssp->stmt->usingvars);
			}
#line 4618 "csqpy.c" /* yacc.c:1646  */
    break;

  case 267:
#line 1730 "csqpy.y" /* yacc.c:1646  */
    {
			    memset(&(yyval.pcode), 0, sizeof(pcode_t));
			}
#line 4626 "csqpy.c" /* yacc.c:1646  */
    break;

  case 268:
#line 1733 "csqpy.y" /* yacc.c:1646  */
    {
			    markend_sql((yyvsp[-1].tstart));
			    pstate->ssp->stmt->width=pstate->width;
			    memcpy(&(yyval.pcode), &(yyvsp[0].pcode), sizeof(pcode_t));
			}
#line 4636 "csqpy.c" /* yacc.c:1646  */
    break;

  case 269:
#line 1739 "csqpy.y" /* yacc.c:1646  */
    {
			    memset(&(yyval.pcode), 0, sizeof(pcode_t));
			    pstate->ssp->stmt->fmt_type=FMT_BRIEF;
			}
#line 4645 "csqpy.c" /* yacc.c:1646  */
    break;

  case 270:
#line 1743 "csqpy.y" /* yacc.c:1646  */
    {
			    memset(&(yyval.pcode), 0, sizeof(pcode_t));
			    rxx_swappcode(&pstate->pcode, &(yyval.pcode));
			}
#line 4654 "csqpy.c" /* yacc.c:1646  */
    break;

  case 271:
#line 1746 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.pcode)=(yyvsp[-2].pcode);
			    rxx_swappcode(&pstate->pcode, &(yyval.pcode));
			}
#line 4663 "csqpy.c" /* yacc.c:1646  */
    break;

  case 272:
#line 1750 "csqpy.y" /* yacc.c:1646  */
    {
			    memset(&(yyval.pcode), 0, sizeof(pcode_t));
			    rxx_swappcode(&pstate->pcode, &(yyval.pcode));
			}
#line 4672 "csqpy.c" /* yacc.c:1646  */
    break;

  case 273:
#line 1753 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.pcode)=(yyvsp[-2].pcode);
			    rxx_swappcode(&pstate->pcode, &(yyval.pcode));
			    pstate->ssp->stmt->fmt_type=FMT_DELIMITED;
			}
#line 4682 "csqpy.c" /* yacc.c:1646  */
    break;

  case 274:
#line 1759 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->stmt->fmt_type=FMT_FULL; }
#line 4688 "csqpy.c" /* yacc.c:1646  */
    break;

  case 275:
#line 1760 "csqpy.y" /* yacc.c:1646  */
    { pstate->ssp->stmt->fmt_type=FMT_VERTICAL; }
#line 4694 "csqpy.c" /* yacc.c:1646  */
    break;

  case 276:
#line 1762 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_constant;
			    rxu_setnull(&i->constant, CINTTYPE);
		        }
#line 4707 "csqpy.c" /* yacc.c:1646  */
    break;

  case 278:
#line 1772 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rxo_emptylist;
			}
#line 4719 "csqpy.c" /* yacc.c:1646  */
    break;

  case 280:
#line 1780 "csqpy.y" /* yacc.c:1646  */
    {
			    if (pstate->ssp->stmt->fmt_type!=FMT_FULL)
				FAIL(RC_NOFMT)
			    pstate->ssp->stmt->options|=SO_REPEATHEADERS;
			}
#line 4729 "csqpy.c" /* yacc.c:1646  */
    break;

  case 281:
#line 1786 "csqpy.y" /* yacc.c:1646  */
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
#line 4755 "csqpy.c" /* yacc.c:1646  */
    break;

  case 282:
#line 1808 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).type=(yyvsp[0].stack).type;
			}
#line 4763 "csqpy.c" /* yacc.c:1646  */
    break;

  case 283:
#line 1811 "csqpy.y" /* yacc.c:1646  */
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
#line 4787 "csqpy.c" /* yacc.c:1646  */
    break;

  case 284:
#line 1831 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).type=KW_PATTERN;
			}
#line 4795 "csqpy.c" /* yacc.c:1646  */
    break;

  case 285:
#line 1834 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).type=KW_DELIMITED;
			}
#line 4803 "csqpy.c" /* yacc.c:1646  */
    break;

  case 286:
#line 1837 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.stack).type=~KW_DELIMITED;
			}
#line 4811 "csqpy.c" /* yacc.c:1646  */
    break;

  case 290:
#line 1846 "csqpy.y" /* yacc.c:1646  */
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
#line 4828 "csqpy.c" /* yacc.c:1646  */
    break;

  case 291:
#line 1859 "csqpy.y" /* yacc.c:1646  */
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
#line 4844 "csqpy.c" /* yacc.c:1646  */
    break;

  case 293:
#line 1872 "csqpy.y" /* yacc.c:1646  */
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
#line 4860 "csqpy.c" /* yacc.c:1646  */
    break;

  case 297:
#line 1888 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_rejectfile;
			    pstate->parseroptions|=REJECTHACK;
			}
#line 4873 "csqpy.c" /* yacc.c:1646  */
    break;

  case 299:
#line 1898 "csqpy.y" /* yacc.c:1646  */
    {
			    instruction_t *i;

			    i=rxx_newinstr(pstate);
			    FAILCHECK
			    i->func=rsx_rejectsize;
			}
#line 4885 "csqpy.c" /* yacc.c:1646  */
    break;

  case 303:
#line 1917 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_constant;
				    rxu_setnull(&i->constant, CINTTYPE);
				}
#line 4898 "csqpy.c" /* yacc.c:1646  */
    break;

  case 304:
#line 1926 "csqpy.y" /* yacc.c:1646  */
    {
				    if (!(pstate->parseroptions & MULTIASSNHACK))
				    {
					instruction_t *i;

					i=rxx_newinstr(pstate);
					FAILCHECK
					i->func=rxo_checkfunc;
				    }
				}
#line 4913 "csqpy.c" /* yacc.c:1646  */
    break;

  case 305:
#line 1936 "csqpy.y" /* yacc.c:1646  */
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
#line 4932 "csqpy.c" /* yacc.c:1646  */
    break;

  case 306:
#line 1950 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    i->func=rxo_listcount;
				    i->constant.count=1;
				    i=rxx_newinstr(pstate);
				    i->func=(yyvsp[0].fntok)->tl_func;
				}
#line 4946 "csqpy.c" /* yacc.c:1646  */
    break;

  case 307:
#line 1959 "csqpy.y" /* yacc.c:1646  */
    {
		   parsestack_t p;

		   p.type=KW_CASE;
		   fgw_stackpush(&pstate->parsestack, (char *) &p);
	       }
#line 4957 "csqpy.c" /* yacc.c:1646  */
    break;

  case 308:
#line 1964 "csqpy.y" /* yacc.c:1646  */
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
#line 4977 "csqpy.c" /* yacc.c:1646  */
    break;

  case 309:
#line 1979 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_dpipe;
				}
#line 4989 "csqpy.c" /* yacc.c:1646  */
    break;

  case 310:
#line 1986 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_picture;
				}
#line 5001 "csqpy.c" /* yacc.c:1646  */
    break;

  case 311:
#line 1993 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_add;
				}
#line 5013 "csqpy.c" /* yacc.c:1646  */
    break;

  case 312:
#line 2000 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_sub;
				}
#line 5025 "csqpy.c" /* yacc.c:1646  */
    break;

  case 313:
#line 2007 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_mul;
				}
#line 5037 "csqpy.c" /* yacc.c:1646  */
    break;

  case 314:
#line 2014 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_div;
				}
#line 5049 "csqpy.c" /* yacc.c:1646  */
    break;

  case 315:
#line 2021 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 5055 "csqpy.c" /* yacc.c:1646  */
    break;

  case 316:
#line 2021 "csqpy.y" /* yacc.c:1646  */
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
#line 5071 "csqpy.c" /* yacc.c:1646  */
    break;

  case 317:
#line 2032 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 5077 "csqpy.c" /* yacc.c:1646  */
    break;

  case 318:
#line 2032 "csqpy.y" /* yacc.c:1646  */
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
#line 5093 "csqpy.c" /* yacc.c:1646  */
    break;

  case 319:
#line 2043 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 5099 "csqpy.c" /* yacc.c:1646  */
    break;

  case 320:
#line 2043 "csqpy.y" /* yacc.c:1646  */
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
#line 5115 "csqpy.c" /* yacc.c:1646  */
    break;

  case 321:
#line 2054 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    i->func=rxo_minus;
				}
#line 5126 "csqpy.c" /* yacc.c:1646  */
    break;

  case 322:
#line 2060 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    i->func=rxo_plus;
				}
#line 5137 "csqpy.c" /* yacc.c:1646  */
    break;

  case 323:
#line 2066 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    if (!(pstate->parseroptions & AGGREGATEHACK))
					FAILSYN
				    i=rxx_newinstr(pstate);
				    i->func=rxo_colvalue;
				}
#line 5150 "csqpy.c" /* yacc.c:1646  */
    break;

  case 325:
#line 2080 "csqpy.y" /* yacc.c:1646  */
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
#line 5172 "csqpy.c" /* yacc.c:1646  */
    break;

  case 326:
#line 2097 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    (yyvsp[0].instr).func=rxo_variable;
				    if (pstate->parseroptions & SAFECOPYHACK)
					(yyvsp[0].instr).flags|=RT_SAFECOPY;
				    fgw_move(i, &(yyvsp[0].instr), sizeof(instruction_t));
				}
#line 5187 "csqpy.c" /* yacc.c:1646  */
    break;

  case 329:
#line 2114 "csqpy.y" /* yacc.c:1646  */
    {
			    parsestack_t p;

			    p.type=KW_IN;
			    fgw_stackpush(&pstate->parsestack, (char *) &p);
			}
#line 5198 "csqpy.c" /* yacc.c:1646  */
    break;

  case 330:
#line 2119 "csqpy.y" /* yacc.c:1646  */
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
#line 5226 "csqpy.c" /* yacc.c:1646  */
    break;

  case 331:
#line 2142 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_between;
				    i->constant.type=((yyvsp[-3].stack).type==KW_BETWEEN);
				}
#line 5239 "csqpy.c" /* yacc.c:1646  */
    break;

  case 332:
#line 2150 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_matches;
				    i->constant.type=((yyvsp[-2].stack).type==KW_MATCHES);
				}
#line 5252 "csqpy.c" /* yacc.c:1646  */
    break;

  case 333:
#line 2158 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_like;
				    i->constant.type=((yyvsp[-2].stack).type==KW_LIKE);
				}
#line 5265 "csqpy.c" /* yacc.c:1646  */
    break;

  case 334:
#line 2166 "csqpy.y" /* yacc.c:1646  */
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
#line 5282 "csqpy.c" /* yacc.c:1646  */
    break;

  case 335:
#line 2178 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_or;
				}
#line 5294 "csqpy.c" /* yacc.c:1646  */
    break;

  case 336:
#line 2185 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_and;
				}
#line 5306 "csqpy.c" /* yacc.c:1646  */
    break;

  case 337:
#line 2192 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_not;
				}
#line 5318 "csqpy.c" /* yacc.c:1646  */
    break;

  case 338:
#line 2199 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_isnull;
				    i->constant.type=CINTTYPE;
				    i->constant.val.intvalue=((yyvsp[0].stack).type==KW_NULLVALUE);
				}
#line 5332 "csqpy.c" /* yacc.c:1646  */
    break;

  case 339:
#line 2208 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_eq;
				}
#line 5344 "csqpy.c" /* yacc.c:1646  */
    break;

  case 340:
#line 2215 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_ne;
				}
#line 5356 "csqpy.c" /* yacc.c:1646  */
    break;

  case 341:
#line 2222 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_le;
				}
#line 5368 "csqpy.c" /* yacc.c:1646  */
    break;

  case 342:
#line 2229 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_lt;
				}
#line 5380 "csqpy.c" /* yacc.c:1646  */
    break;

  case 343:
#line 2236 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_ge;
				}
#line 5392 "csqpy.c" /* yacc.c:1646  */
    break;

  case 344:
#line 2243 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_gt;
				}
#line 5404 "csqpy.c" /* yacc.c:1646  */
    break;

  case 346:
#line 2252 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_tointeger;
				    (yyval.instr).constant.totype=CINTTYPE;
				}
#line 5413 "csqpy.c" /* yacc.c:1646  */
    break;

  case 347:
#line 2256 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todouble;
				    (yyval.instr).constant.totype=CFLOATTYPE;
				}
#line 5422 "csqpy.c" /* yacc.c:1646  */
    break;

  case 348:
#line 2260 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todecimal;
				    (yyval.instr).constant.type=CDECIMALTYPE;
				    (yyval.instr).constant.totype=CDECIMALTYPE;
				}
#line 5432 "csqpy.c" /* yacc.c:1646  */
    break;

  case 349:
#line 2265 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todecimal;
				    (yyval.instr).constant.type=CMONEYTYPE;
				    (yyval.instr).constant.totype=CMONEYTYPE;
				}
#line 5442 "csqpy.c" /* yacc.c:1646  */
    break;

  case 350:
#line 2270 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todate;
				    (yyval.instr).constant.totype=CDATETYPE;
				}
#line 5451 "csqpy.c" /* yacc.c:1646  */
    break;

  case 351:
#line 2274 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_todatetime;
				    (yyval.instr).constant.type=CINTTYPE;
				    (yyval.instr).constant.totype=CDTIMETYPE;
				    (yyval.instr).constant.val.intvalue=(yyvsp[0].stack).val.intvalue;
				}
#line 5462 "csqpy.c" /* yacc.c:1646  */
    break;

  case 352:
#line 2280 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_tointerval;
				    (yyval.instr).constant.type=CINTTYPE;
				    (yyval.instr).constant.totype=CINVTYPE;
				    (yyval.instr).constant.val.intvalue=(yyvsp[0].stack).val.intvalue;
				}
#line 5473 "csqpy.c" /* yacc.c:1646  */
    break;

  case 353:
#line 2286 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_tostring;
				    (yyval.instr).constant.totype=CSTRINGTYPE;
				}
#line 5482 "csqpy.c" /* yacc.c:1646  */
    break;

  case 354:
#line 2290 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_tobyte;
				    (yyval.instr).constant.totype=FGWBYTETYPE;
				}
#line 5491 "csqpy.c" /* yacc.c:1646  */
    break;

  case 355:
#line 2295 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    fgw_move(i, &(yyvsp[0].instr), sizeof(instruction_t));
				}
#line 5503 "csqpy.c" /* yacc.c:1646  */
    break;

  case 356:
#line 2303 "csqpy.y" /* yacc.c:1646  */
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
#line 5549 "csqpy.c" /* yacc.c:1646  */
    break;

  case 357:
#line 2344 "csqpy.y" /* yacc.c:1646  */
    {
				    if (!(pstate->parseroptions & AGGREGATEHACK))
					FAILSYN
				    (yyval.instr).func=rxo_column;
				}
#line 5559 "csqpy.c" /* yacc.c:1646  */
    break;

  case 358:
#line 2350 "csqpy.y" /* yacc.c:1646  */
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
#line 5607 "csqpy.c" /* yacc.c:1646  */
    break;

  case 359:
#line 2394 "csqpy.y" /* yacc.c:1646  */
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
#line 5648 "csqpy.c" /* yacc.c:1646  */
    break;

  case 360:
#line 2431 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=0;
				    (yyval.stack).count=0;
				    (yyval.stack).flags=0;
				}
#line 5658 "csqpy.c" /* yacc.c:1646  */
    break;

  case 361:
#line 2436 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=RT_HASHASH;
				    (yyval.stack).count=(yyvsp[-1].stack).count;
				    (yyval.stack).flags=(yyvsp[-1].stack).flags;
				}
#line 5668 "csqpy.c" /* yacc.c:1646  */
    break;

  case 362:
#line 2446 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxf_user;
				}
#line 5683 "csqpy.c" /* yacc.c:1646  */
    break;

  case 363:
#line 2459 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxf_wait;
				}
#line 5698 "csqpy.c" /* yacc.c:1646  */
    break;

  case 364:
#line 2472 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    if (!(pstate->parseroptions & AGGREGATEHACK))
					FAILSYN
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_countstar;
				}
#line 5712 "csqpy.c" /* yacc.c:1646  */
    break;

  case 365:
#line 2481 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    fgw_move(i, &(yyvsp[-1].instr), sizeof(instruction_t));
				    i->func=rxo_counthash;
				    i->flags|=RT_RESVAR;
				}
#line 5726 "csqpy.c" /* yacc.c:1646  */
    break;

  case 366:
#line 2490 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=(yyvsp[-1].fntok)->tl_func;
				    i->constant.flags=EF_FUNCCOUNT;
				}
#line 5739 "csqpy.c" /* yacc.c:1646  */
    break;

  case 367:
#line 2498 "csqpy.y" /* yacc.c:1646  */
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
#line 5757 "csqpy.c" /* yacc.c:1646  */
    break;

  case 368:
#line 2511 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxf_callfunc;
				    i->constant.type=CSTRINGTYPE;
				    i->constant.val.string=(yyvsp[-1].var);
				    fgw_tssdetach(&pstate->lexhead, (yyvsp[-1].var));
				    fgw_tssattach(&pstate->pcode.parsehead, (yyvsp[-1].var));
				    i->constant.flags|=EF_NOTONTSS;
				}
#line 5774 "csqpy.c" /* yacc.c:1646  */
    break;

  case 369:
#line 2523 "csqpy.y" /* yacc.c:1646  */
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
#line 5790 "csqpy.c" /* yacc.c:1646  */
    break;

  case 370:
#line 2534 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 5796 "csqpy.c" /* yacc.c:1646  */
    break;

  case 371:
#line 2534 "csqpy.y" /* yacc.c:1646  */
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
#line 5818 "csqpy.c" /* yacc.c:1646  */
    break;

  case 372:
#line 2559 "csqpy.y" /* yacc.c:1646  */
    { pstate->parseroptions|=FUNCHACK; }
#line 5824 "csqpy.c" /* yacc.c:1646  */
    break;

  case 373:
#line 2559 "csqpy.y" /* yacc.c:1646  */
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
#line 5852 "csqpy.c" /* yacc.c:1646  */
    break;

  case 374:
#line 2583 "csqpy.y" /* yacc.c:1646  */
    { (yyval.fntok)=(yyvsp[0].fntok); }
#line 5858 "csqpy.c" /* yacc.c:1646  */
    break;

  case 375:
#line 2584 "csqpy.y" /* yacc.c:1646  */
    { (yyval.fntok)=(yyvsp[0].fntok); }
#line 5864 "csqpy.c" /* yacc.c:1646  */
    break;

  case 376:
#line 2586 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				}
#line 5876 "csqpy.c" /* yacc.c:1646  */
    break;

  case 379:
#line 2597 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.insptr)=rxx_newinstr(pstate);
				    FAILCHECK
				    (yyval.insptr)->func=rxo_emptylist;
				}
#line 5886 "csqpy.c" /* yacc.c:1646  */
    break;

  case 380:
#line 2602 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.insptr)=rxx_newinstr(pstate);
				    FAILCHECK
				    (yyval.insptr)->func=rxo_emptylist;
				}
#line 5896 "csqpy.c" /* yacc.c:1646  */
    break;

  case 381:
#line 2607 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.insptr)=(yyvsp[-1].insptr);
				}
#line 5904 "csqpy.c" /* yacc.c:1646  */
    break;

  case 382:
#line 2611 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.insptr)=rxx_newinstr(pstate);
				    FAILCHECK
				    (yyval.insptr)->func=rxo_emptylist;
				}
#line 5914 "csqpy.c" /* yacc.c:1646  */
    break;

  case 383:
#line 2616 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.insptr)=(yyvsp[-1].insptr);
				}
#line 5922 "csqpy.c" /* yacc.c:1646  */
    break;

  case 384:
#line 2620 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.instr).func=rxo_constant;
				    (yyval.instr).constant.type=CINTTYPE;
				    (yyval.instr).constant.val.intvalue=-1;
				}
#line 5932 "csqpy.c" /* yacc.c:1646  */
    break;

  case 385:
#line 2625 "csqpy.y" /* yacc.c:1646  */
    {
				    if ((yyvsp[-2].stack).type>(yyvsp[0].stack).type)
					FAIL(RC_IQUAL)
				    (yyval.instr).func=rxo_constant;
				    (yyval.instr).constant.type=CINTTYPE;
				    (yyval.instr).constant.val.intvalue=TU_DTENCODE((yyvsp[-2].stack).type,
								     (yyvsp[0].stack).type);
				}
#line 5945 "csqpy.c" /* yacc.c:1646  */
    break;

  case 386:
#line 2634 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=CINTTYPE;
				    (yyval.stack).val.intvalue=-1;
				}
#line 5954 "csqpy.c" /* yacc.c:1646  */
    break;

  case 387:
#line 2638 "csqpy.y" /* yacc.c:1646  */
    {
				    if ((yyvsp[-2].stack).type>(yyvsp[0].stack).type)
					FAIL(RC_IQUAL)
				    (yyval.stack).type=CINTTYPE;
				    (yyval.stack).val.intvalue=TU_DTENCODE((yyvsp[-2].stack).type,
								(yyvsp[0].stack).type);
				}
#line 5966 "csqpy.c" /* yacc.c:1646  */
    break;

  case 388:
#line 2646 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack)=(yyvsp[0].stack);
				}
#line 5974 "csqpy.c" /* yacc.c:1646  */
    break;

  case 389:
#line 2649 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_F1;
				}
#line 5982 "csqpy.c" /* yacc.c:1646  */
    break;

  case 390:
#line 2653 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack)=(yyvsp[0].stack);
				}
#line 5990 "csqpy.c" /* yacc.c:1646  */
    break;

  case 391:
#line 2656 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack)=(yyvsp[0].stack);
				}
#line 5998 "csqpy.c" /* yacc.c:1646  */
    break;

  case 392:
#line 2660 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_F5;
				}
#line 6006 "csqpy.c" /* yacc.c:1646  */
    break;

  case 393:
#line 2663 "csqpy.y" /* yacc.c:1646  */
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
#line 6035 "csqpy.c" /* yacc.c:1646  */
    break;

  case 394:
#line 2688 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_YEAR;
				}
#line 6043 "csqpy.c" /* yacc.c:1646  */
    break;

  case 395:
#line 2691 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_MONTH;
				}
#line 6051 "csqpy.c" /* yacc.c:1646  */
    break;

  case 396:
#line 2694 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_DAY;
				}
#line 6059 "csqpy.c" /* yacc.c:1646  */
    break;

  case 397:
#line 2697 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_HOUR;
				}
#line 6067 "csqpy.c" /* yacc.c:1646  */
    break;

  case 398:
#line 2700 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_MINUTE;
				}
#line 6075 "csqpy.c" /* yacc.c:1646  */
    break;

  case 399:
#line 2703 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=TU_SECOND;
				}
#line 6083 "csqpy.c" /* yacc.c:1646  */
    break;

  case 406:
#line 2716 "csqpy.y" /* yacc.c:1646  */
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
#line 6099 "csqpy.c" /* yacc.c:1646  */
    break;

  case 407:
#line 2726 "csqpy.y" /* yacc.c:1646  */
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
#line 6118 "csqpy.c" /* yacc.c:1646  */
    break;

  case 408:
#line 2741 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_elseexpr;
				}
#line 6130 "csqpy.c" /* yacc.c:1646  */
    break;

  case 410:
#line 2749 "csqpy.y" /* yacc.c:1646  */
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
#line 6146 "csqpy.c" /* yacc.c:1646  */
    break;

  case 411:
#line 2759 "csqpy.y" /* yacc.c:1646  */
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
#line 6165 "csqpy.c" /* yacc.c:1646  */
    break;

  case 413:
#line 2775 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_constant;
				    rxu_setnull(&i->constant, CINTTYPE);
				}
#line 6178 "csqpy.c" /* yacc.c:1646  */
    break;

  case 414:
#line 2784 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_NULLVALUE;
				}
#line 6186 "csqpy.c" /* yacc.c:1646  */
    break;

  case 415:
#line 2787 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_NULLVALUE;
				}
#line 6194 "csqpy.c" /* yacc.c:1646  */
    break;

  case 418:
#line 2794 "csqpy.y" /* yacc.c:1646  */
    {
			    (yyval.insptr)=rxx_newinstr(pstate);
			    FAILCHECK
			    (yyval.insptr)->func=rxo_listcount;
			    (yyval.insptr)->constant.count=(yyvsp[0].stack).count;
			    (yyval.insptr)->constant.flags=(yyvsp[0].stack).flags;
			}
#line 6206 "csqpy.c" /* yacc.c:1646  */
    break;

  case 419:
#line 2802 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).count=(yyvsp[-2].stack).count+1;
				    (yyval.stack).flags=(yyvsp[-2].stack).flags|(yyvsp[0].stack).flags;
				}
#line 6215 "csqpy.c" /* yacc.c:1646  */
    break;

  case 420:
#line 2806 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).count=1;
				    (yyval.stack).flags|=(yyvsp[0].stack).flags;
				}
#line 6224 "csqpy.c" /* yacc.c:1646  */
    break;

  case 421:
#line 2811 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).flags=0;
				}
#line 6232 "csqpy.c" /* yacc.c:1646  */
    break;

  case 422:
#line 2814 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=(yyvsp[-1].fntok)->tl_func;
				    i->constant.flags|=(yyvsp[0].stack).flags;
				    (yyval.stack).flags=EF_VARIABLELIST;
				}
#line 6246 "csqpy.c" /* yacc.c:1646  */
    break;

  case 423:
#line 2823 "csqpy.y" /* yacc.c:1646  */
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
#line 6262 "csqpy.c" /* yacc.c:1646  */
    break;

  case 424:
#line 2834 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;
	
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    fgw_move(i, &(yyvsp[-2].instr), sizeof(instruction_t));
				}
#line 6274 "csqpy.c" /* yacc.c:1646  */
    break;

  case 425:
#line 2840 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;
	
				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_varlist;
				    if (pstate->parseroptions & SAFECOPYHACK)
					 i->flags|=RT_SAFECOPY;
				    (yyval.stack).flags=EF_VARIABLELIST;
				}
#line 6289 "csqpy.c" /* yacc.c:1646  */
    break;

  case 426:
#line 2850 "csqpy.y" /* yacc.c:1646  */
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
#line 6327 "csqpy.c" /* yacc.c:1646  */
    break;

  case 427:
#line 2883 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_to;
				    (yyval.stack).flags=EF_VARIABLELIST;
				}
#line 6340 "csqpy.c" /* yacc.c:1646  */
    break;

  case 428:
#line 2892 "csqpy.y" /* yacc.c:1646  */
    {
				    if ((yyvsp[0].insptr)->constant.count && (yyvsp[-1].fntok)->tl_parmcount==0)
					FAIL(RC_WACNT)
				    if ((yyvsp[-1].fntok)->tl_parmcount>0)
					(yyvsp[0].insptr)->constant.val.intvalue=(yyvsp[-1].fntok)->tl_parmcount;
				    (yyval.fntok)=(yyvsp[-1].fntok);
				}
#line 6352 "csqpy.c" /* yacc.c:1646  */
    break;

  case 429:
#line 2899 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_emptylist;
				    (yyval.fntok)=(yyvsp[0].fntok);
				}
#line 6365 "csqpy.c" /* yacc.c:1646  */
    break;

  case 430:
#line 2908 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).flags=0;
				}
#line 6373 "csqpy.c" /* yacc.c:1646  */
    break;

  case 431:
#line 2911 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).flags=EF_FUNCHASH;
				}
#line 6381 "csqpy.c" /* yacc.c:1646  */
    break;

  case 432:
#line 2915 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_IN;
				}
#line 6389 "csqpy.c" /* yacc.c:1646  */
    break;

  case 433:
#line 2918 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_IN;
				}
#line 6397 "csqpy.c" /* yacc.c:1646  */
    break;

  case 434:
#line 2922 "csqpy.y" /* yacc.c:1646  */
    {
				    parsestack_t p;
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    p.type=~KW_IN;
				    p.instr=i;
				    fgw_stackpush(&pstate->parsestack, (char *) &p);
				}
#line 6412 "csqpy.c" /* yacc.c:1646  */
    break;

  case 435:
#line 2932 "csqpy.y" /* yacc.c:1646  */
    {
				    parsestack_t p;
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    p.type=~KW_IN;
				    p.instr=i;
				    fgw_stackpush(&pstate->parsestack, (char *) &p);
				}
#line 6427 "csqpy.c" /* yacc.c:1646  */
    break;

  case 436:
#line 2943 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_BETWEEN;
				}
#line 6435 "csqpy.c" /* yacc.c:1646  */
    break;

  case 437:
#line 2946 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_BETWEEN;
				}
#line 6443 "csqpy.c" /* yacc.c:1646  */
    break;

  case 438:
#line 2950 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_MATCHES;
				}
#line 6451 "csqpy.c" /* yacc.c:1646  */
    break;

  case 439:
#line 2953 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_MATCHES;
				}
#line 6459 "csqpy.c" /* yacc.c:1646  */
    break;

  case 440:
#line 2957 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_LIKE;
				}
#line 6467 "csqpy.c" /* yacc.c:1646  */
    break;

  case 441:
#line 2960 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_LIKE;
				}
#line 6475 "csqpy.c" /* yacc.c:1646  */
    break;

  case 442:
#line 2964 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=KW_REGEXP;
				}
#line 6483 "csqpy.c" /* yacc.c:1646  */
    break;

  case 443:
#line 2967 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.stack).type=~KW_REGEXP;
				}
#line 6491 "csqpy.c" /* yacc.c:1646  */
    break;

  case 445:
#line 2972 "csqpy.y" /* yacc.c:1646  */
    {
				    instruction_t *i;

				    i=rxx_newinstr(pstate);
				    FAILCHECK
				    i->func=rxo_constant;
				    i->constant.type=CSTRINGTYPE;
				    i->constant.flags|=EF_NOTONTSS;
				    i->constant.val.string="\\";
				}
#line 6506 "csqpy.c" /* yacc.c:1646  */
    break;

  case 446:
#line 2989 "csqpy.y" /* yacc.c:1646  */
    {
				    if (yychar==TOK_ERROR)
					YYERROR;
				}
#line 6515 "csqpy.c" /* yacc.c:1646  */
    break;

  case 447:
#line 2996 "csqpy.y" /* yacc.c:1646  */
    {
				    (yyval.tstart)=pstate->tokstart;

/* hack alert - we want the parsing to terminate, but we don't want to accept yet
   hence we fool the parser into thinking that the input has ended */
				    yychar=0;
				    DRAIN_STMT;
				}
#line 6528 "csqpy.c" /* yacc.c:1646  */
    break;


#line 6532 "csqpy.c" /* yacc.c:1646  */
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
#line 3004 "csqpy.y" /* yacc.c:1906  */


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
    "define", NULL, KW_DEFINE, 0, 0, NULL,
    "return", NULL, KW_RETURN, 0, 0, NULL,

    "display", NULL, KW_DISPLAY, 0, 0, NULL,
    "let", NULL, KW_LET, 0, 0, NULL,
    "dispose", NULL, KW_DISPOSE, 0, 0, NULL,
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
			  (pstate->expstate):
			  (c->state==S_INDEF || c->state==S_DISDEF)?
			    ES_PASSTHRU: ES_DISABLED),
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
