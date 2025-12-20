#include <stdio.h>
#include <malloc.h>
#include <string.h>
#include "data.h"

const char *keywords[10] = { "quote", "=", "if", "cond", "lambda", "and", "or", "not", "print", NULL };
static Data nil = { .tag = TNIL };
static inline Nat iabs(Nat x) { return x < 0 ? -x : x; }

Data *mknat(Nat n) {
  Data *d = malloc(sizeof(Data));
  d->tag = TNAT;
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

Data *mkbool(Nat n) {
Data *d = (Data *)malloc(sizeof(Data));
  d->tag = TBOOL;
  d->nv = n;
  return d;
}

Nat gcd(Nat a, Nat b) {
  a = iabs(a);
  b = iabs(b);
  while (b != 0) {
    Nat tmp = a % b;
    a = b;
    b = tmp;
  }
  return a == 0 ? 1 : a;
}

// 분수 생성
Data *mkrat(Nat num, Nat den) {
  if (den == 0) return NULL;
  if (num == 0) return mknat(0);
  if (den < 0) { den = -den; num = -num; }
  Nat common = gcd(num, den);
  num /= common;
  den /= common;
  if (den == 1) return mknat(num);
  Data *d = mkduo(mknat(num), mknat(den));
  d->tag = TRAT;
  return d;
}

Data *mklambda(Data *params, Data *body, Data *env) {
  Data *in = mkduo(body, env);
  Data *out = mkduo(params, in);
  out->tag = TLAMB;
  return out;
}

Data *mknil() { return &nil; }

Data *fst(Data *d) { return d->pv->d[0]; }
Data *snd(Data *d) { return d->pv->d[1]; }
Data **pfst(Data *d) { return &d->pv->d[0]; }
Data **psnd(Data *d) { return &d->pv->d[1]; }

int is_atom(Data *d) { return d != NULL && d->tag != TDUO; }
int is_list(Data *d) { return d != NULL && (d->tag == TDUO || d->tag == TNIL); }
int is_nil(Data *d) { return d != NULL && d->tag == TNIL; } 
int is_duo(Data *d) { return d != NULL && d->tag == TDUO; }
int is_symbol(Data *d) { return d != NULL && d->tag == TSYM; }
int is_keyword(Data *d) {
  if (!is_symbol(d) || d->sv == NULL) return 0;
  for (int i = 0; keywords[i] != NULL; i++) {
    if (strcmp(d->sv, keywords[i]) == 0) return 1;
  }
  return 0;
}

int pr_ast(Data *root) {
  if (root == NULL) return 0;
  switch (root->tag) {
    case TNAT: printf("%d", root->nv); return 0;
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
    case TNAT:
      printf("%u", d->nv);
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
