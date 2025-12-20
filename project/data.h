#ifndef __DATA_H__
#define __DATA_H__

typedef enum { TINT, TCHR, TSTR, TSYM, TNIL, TDUO, TBOP, TBOOL, TRAT, TLAMB, TUNDEF } Tag;

typedef int Int;
typedef char Chr;
typedef char *Str;
typedef struct _Pair *Duo;
typedef struct _Data *(*Bop)(struct _Data *as);

typedef struct _Data {
  Tag tag;
  union {
    Int nv;
    Chr cv;
    Duo pv;
    Str sv;
    Bop fv;
  };
} Data;

typedef struct _Pair {
  Data *d[2];
} Pair;

typedef struct _Rat {
  int num;
  int den;
} Rat;

Data *mkint(Int n);
Data *mkchr(Chr c);
Data *mkstr(Str s);
Data *mksym(Str s);
Data *mknil();
Data *mkduo(Data *a, Data *b);
Data *mkbop(Bop fn);
Data *mkbool(Int n);
Data *mkrat(Int num, Int den);
Data *mklambda(Data *params, Data *body, Data *env);
Data *mkundef();

Data *fst(Data *duo);
Data *snd(Data *duo);
Data **pfst(Data *duo);
Data **psnd(Data *duo);

int is_atom(Data *);
int is_list(Data *);
int is_nil(Data *);
int is_duo(Data *);
int is_symbol(Data *);
int is_keyword(Data *);

int is_type(Data *d, Tag t);

int is_int(Data *d);
int is_rat(Data *d);
int is_bool(Data *d);
int is_str(Data *d);
int is_sym(Data *d);
int is_nilv(Data *d);
int is_pair(Data *d);
int is_bop(Data *d);
int is_lambda(Data *d);

const char *type_name(Data *d);
Tag tag_of_name(const char *s);

int pr_ast(Data *root);
int pr_data(Data *d);
int pr_atom(Data *d);
int pr_duo(Data *d);

#endif
