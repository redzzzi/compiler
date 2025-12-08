#ifndef __AST_H__
#define __AST_H__
#define ERR_MSG "_ERROR_"

#include <stdio.h>
#include <stdlib.h>

typedef enum _Tag { TNAT, TVAR, TNIL, TCONS } Tag;
typedef unsigned int Nat;
typedef char *Var;
typedef struct _Pair *Cons;

typedef struct _Data {
  Tag tag;
  union {
    Nat nv;
    Var sv;
    Cons pv;
  };
} Data;

typedef struct _Pair {
  Data *d[2];
} Pair;

Data *mknat(Nat);
Data *mkvar(Var);
Data *mknil();
Data *mkcons(Data *, Data *);

int printAst(Data *);
#endif
