#include <string.h>
#include "bop.h"

Data *bop_car(Data *as) {
  if (as == NULL || is_nil(as) || !is_duo(as)) return NULL;
  Data *x = fst(as);    
  if (x == NULL || !is_duo(x)) return NULL; 
  return fst(x); 
}

Data *bop_cdr(Data *as) {
  if (as == NULL || is_nil(as) || !is_duo(as)) return NULL;
  Data *x = fst(as);
  if (x == NULL || !is_duo(x)) return NULL;
  return snd(x);
}

Data *bop_cons(Data *as) {
  if (as == NULL || is_nil(as) || !is_duo(as)) return NULL;
  Data *a1 = fst(as);
  Data *rest = snd(as);
  if (rest == NULL || is_nil(rest) || !is_duo(rest)) return NULL;
  Data *a2 = fst(rest);
  return mkduo(a1, a2);
}

Data *bop_add(Data *as) {
  Nat acc = 0;
  Data *cur = as;
  while (cur != NULL && !is_nil(cur)) {
    if (!is_duo(cur)) return NULL;
    Data *v = fst(cur);
    if (v == NULL || v->tag != TNAT) return NULL;
    acc += v->nv;
    cur = snd(cur);
  }
  return mknat(acc);
}

Data *bop_mul(Data *as) {
  Nat acc = 1;
  Data *cur = as;
  if (cur == NULL || is_nil(cur)) return mknat(acc);

  while (cur != NULL && !is_nil(cur)) {
    if (!is_duo(cur)) return NULL;
    Data *v = fst(cur);
    if (v == NULL || v->tag != TNAT) return NULL;
    acc *= v->nv;
    cur = snd(cur);
  }
  return mknat(acc);
}
