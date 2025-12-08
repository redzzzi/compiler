#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ast.h"

static Data nil = {.tag=TNIL, .pv=NULL};

Data *mknat(Nat n) {
    Data *d = (Data *)malloc(sizeof(Data));
    d->tag = TNAT;
    d->nv = n;
    return d;
}

Data *mkvar(Var v) {
    Data *d = (Data *)malloc(sizeof(Data));
    d->tag = TVAR;
    d->sv = strdup(v);
    return d;
}

Data *mknil() {
  return &nil;
}

Data *mkcons(Data *car, Data *cdr) {
    Pair *p = malloc(sizeof(Pair));
    p->d[0] = car;
    p->d[1] = cdr;
    Data *d = malloc(sizeof(Data));
    d->tag = TCONS;
    d->pv = p;
    return d;
}

int printAst(Data* r) {
  switch (r->tag) {
    case TNAT: printf("%d", r->nv); return 0;
    case TVAR: printf("%s", r->sv); return 0;
    case TNIL: printf("()"); return 0;
    case TCONS: {
      printf("(");
      printAst(r->pv->d[0]);
      printf(" . ");
      printAst(r->pv->d[1]);
      printf(")");

      return 0;
      /* . 없이 출력하고 싶을 때 */
      // printf("(");
      // Data *cur = r;
      // while (cur->tag == TCONS) {
      //   printAst(cur->pv->d[0]);
      //   cur = cur->pv->d[1];
      //   if (cur->tag == TCONS) printf(" ");
      // }
      // if (cur->tag != TNIL) {
      //   printf(" . ");
      //   printAst(cur);
      // }
      // printf(")");
    }
    default : printf("Could not recognize TAG."); return 0;
  }
}
