#include <stdio.h>
#include <malloc.h>
#include <string.h>
#include "data.h"

const char *keywords[20] = { "quote", "=", "if", "cond", "lambda", "and", "or", "not", "print", "type-of", "int?", "rat?", "bool?", "str?", "pair?", "nil?", "lambda?", "assert", NULL };
static Data nil = { .tag = TNIL };
static inline Int iabs(Int x) { return x < 0 ? -x : x; }

Data *mkint(Int n) {
  Data *d = malloc(sizeof(Data));
  d->tag = TINT;
  d->nv = n;
  return d;
}

Data *mkchr(Chr c) {
  Data *d = malloc(sizeof(Data));
  d->tag = TCHR;
  d->cv = c;
  return d;
}

Data *mkstr(Str s) {
  Data *d = malloc(sizeof(Data));
  d->tag = TSTR;
  d->sv = strdup(s);
  return d;
}
Data *mksym(Str s) {
  Data *d = malloc(sizeof(Data));
  d->tag = TSYM;
  d->sv = strdup(s);
  return d;
}


Data *mkduo(Data *car, Data *cdr) {
  Pair *p = malloc(sizeof(Pair));
  p->d[0] = car;
  p->d[1] = cdr;
  Data *d = malloc(sizeof(Data));
  d->tag = TDUO;
  d->pv = p;
  return d;
}

Data *mkbop(Bop fn) {
  Data *d = malloc(sizeof(Data));
  d->tag = TBOP;
  d->fv = fn;
  return d;
}

Data *mkbool(Int n) {
Data *d = (Data *)malloc(sizeof(Data));
  d->tag = TBOOL;
  d->nv = n;
  return d;
}

Int gcd(Int a, Int b) {
  a = iabs(a);
  b = iabs(b);
  while (b != 0) {
    Int tmp = a % b;
    a = b;
    b = tmp;
  }
  return a == 0 ? 1 : a;
}

// 분수 생성
Data *mkrat(Int num, Int den) {
  if (den == 0) return NULL;
  if (num == 0) return mkint(0);
  if (den < 0) { den = -den; num = -num; }
  Int common = gcd(iabs(num), iabs(den));
  num /= common;
  den /= common;
  if (den == 1) return mkint(num);
  Data *d = mkduo(mkint(num), mkint(den));
  d->tag = TRAT;
  return d;
}

Data *mklambda(Data *params, Data *body, Data *env) {
  Data *in = mkduo(body, env);
  Data *out = mkduo(params, in);
  out->tag = TLAMB;
  return out;
}

Data *mkundef() {
  Data *d = (Data *)malloc(sizeof(Data));
  if (d == NULL) return NULL;
  
  d->tag = TUNDEF;
  d->nv = 0;      
  d->sv = NULL;   
  d->fv = NULL;   
  
  return d;
}

Data *mknil() { return &nil; }

Data *fst(Data *d) { return d->pv->d[0]; }
Data *snd(Data *d) { return d->pv->d[1]; }
Data **pfst(Data *d) { return &d->pv->d[0]; }
Data **psnd(Data *d) { return &d->pv->d[1]; }

int is_atom(Data *d) { return d != NULL && d->tag != TDUO; }
int is_list(Data *d) { return d != NULL && (d->tag == TDUO || d->tag == TNIL); }
int is_duo(Data *d) { return d != NULL && d->tag == TDUO; }
int is_keyword(Data *d) {
  if (!is_symbol(d) || d->sv == NULL) return 0;
  for (int i = 0; keywords[i] != NULL; i++) {
    if (strcmp(d->sv, keywords[i]) == 0) return 1;
  }
  return 0;
}

int is_type(Data *d, Tag t) {
  return (d != NULL && d->tag == t);
}

int is_int(Data *d)    { return is_type(d, TINT); }
int is_rat(Data *d)    { return is_type(d, TRAT); }
int is_bool(Data *d)   { return is_type(d, TBOOL); }
int is_str(Data *d)    { return is_type(d, TSTR); }
int is_symbol(Data *d) { return is_type(d, TSYM); }
int is_nil(Data *d)    { return is_type(d, TNIL); }
int is_pair(Data *d)   { return is_type(d, TDUO); }
int is_bop(Data *d)    { return is_type(d, TBOP); }
int is_lambda(Data *d) { return is_type(d, TLAMB); }


const char *type_name(Data *d) {
  if (d == NULL) return "undefined";

  switch (d->tag) {
    case TINT:  return "int";
    case TRAT:  return "rat";
    case TBOOL: return "bool";
    case TSTR:  return "str";
    case TSYM:  return "sym";
    case TNIL:  return "nil";
    case TDUO:  return "pair";
    case TBOP:  return "bop";
    case TLAMB: return "lambda";
    case TCHR:  return "chr";
    default:    return "unknown";
  }
}

Tag tag_of_name(const char *s) {
  if (s == NULL) return -1;
  if (strcmp(s, "int") == 0) return TINT;
  if (strcmp(s, "rat") == 0) return TRAT;
  if (strcmp(s, "bool") == 0) return TBOOL;
  if (strcmp(s, "str") == 0) return TSTR;
  if (strcmp(s, "sym") == 0) return TSYM;
  if (strcmp(s, "nil") == 0) return TNIL;
  if (strcmp(s, "pair") == 0) return TDUO;
  if (strcmp(s, "bop") == 0) return TBOP;
  if (strcmp(s, "lambda") == 0) return TLAMB;
  if (strcmp(s, "chr") == 0) return TCHR;
  return -1;
}

int pr_ast(Data *root) {
  if (root == NULL) return 0;
  switch (root->tag) {
    case TINT: printf("%d", root->nv); return 0;
    case TCHR: printf("%c", root->cv); return 0;
    case TSTR: printf("%s", root->sv); return 0;
    case TSYM: printf("%s", root->sv); return 0;
    case TNIL: printf("()"); return 0;
    case TRAT:
      printf("%d/%d", fst(root)->nv, snd(root)->nv);
      return 0;
    case TDUO: {
      printf("(");
      pr_ast(root->pv->d[0]);
      printf(" . ");
      pr_ast(root->pv->d[1]);
      printf(")");

      return 0;
    }
    case TBOP: printf("<bop>"); return 0;
    case TLAMB: printf("<lambda>"); return 0;
    default: 
      printf("UNDEFINED");
      return 0;
  }
}

int pr_atom(Data *d) {
  if (d == NULL) return 0;

  switch (d->tag) {
    case TINT:
      printf("%d", d->nv);
      break;
    case TCHR:
      printf("%c", d->cv);
      break;
    case TSTR:
    case TSYM:
      printf("%s", d->sv);
      break;
    case TBOOL:
      printf("%s", d->nv ? "#t" : "#f");
      break;
    case TRAT:
      printf("%d/%d", fst(d)->nv, snd(d)->nv);
      break;
    case TNIL:
      printf("()");
      break;
    // case TBOP:
    //   printf("<bop>");
    //   break;
    // case TLAMB:
    //   printf("<lambda>");
    //   break;
    default:
      printf("UNDEFINED");
      break;
  }
  return 0;
}

int pr_data(Data *d) {
  if (d == NULL) return 0;
  if (d->tag == TDUO) return pr_ast(d);
  return pr_atom(d);
}
