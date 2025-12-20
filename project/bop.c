#include <string.h>
#include "bop.h"

Data *bop_car(Data *as) {
  if (as == NULL || is_nil(as) || !is_duo(as)) return NULL;
  Data *target = fst(as);    
  if (target == NULL || !is_duo(target)) return NULL; 
  return fst(target); 
}

Data *bop_cdr(Data *as) {
  if (as == NULL || is_nil(as) || !is_duo(as)) return NULL;
  Data *target = fst(as);
  if (target == NULL || !is_duo(target)) return NULL;
  return snd(target);
}

Data *bop_cons(Data *as) {
  if (as == NULL || is_nil(as) || !is_duo(as)) return NULL;
  Data *first = fst(as);
  Data *rest = snd(as);
  if (rest == NULL || is_nil(rest) || !is_duo(rest)) return NULL;
  Data *second = fst(rest);
  return mkduo(first, second);
}

Data *bop_add(Data *as) {
  if (is_nil(as)) return NULL;

  Data *first = fst(as);
  if (first->tag == TNAT) return NULL;

  Data *rest = snd(as);
  if (is_nil(rest)) return mknat(+(first->nv));

  Nat acc = first->nv;
  Data *cur = rest;
  while (cur != NULL && !is_nil(cur)) {
    if (!is_duo(cur)) return NULL;
    Data *v = fst(cur);
    if (v == NULL || v->tag != TNAT) return NULL;
    acc += v->nv;
    cur = snd(cur);
  }
  return mknat(acc);
}

Data *bop_sub(Data *as) {
  if (is_nil(as)) return NULL;

  Data *first = fst(as);
  if (first->tag == TNAT) return NULL;

  Data *rest = snd(as);
  if (is_nil(rest)) return mknat(-(first->nv));

  Nat acc = first->nv;
  Data *cur = rest;
  while (!is_nil(cur)) {
    Data *v = fst(cur);
    if (v->tag != TNAT) return NULL;
    acc -= v->nv;
    cur = snd(cur);
  }
  return mknat(acc);
}

Data *bop_mul(Data *as) {
  if (is_nil(as)) return NULL;

  Data *first = fst(as);
  if (first->tag == TNAT) return NULL;

  Nat acc = 1;
  Data *cur = as;
  while (cur != NULL && !is_nil(cur)) {
    if (!is_duo(cur)) return NULL;
    Data *v = fst(cur);
    if (v == NULL || v->tag != TNAT) return NULL;
    acc *= v->nv;
    cur = snd(cur);
  }
  return mknat(acc);
}

Data *bop_div(Data *as) {
  if (is_nil(as)) return NULL;

  Data *first = fst(as);
  if (first->tag == TNAT) return NULL;

  Nat acc = first->nv;
  Data *rest = snd(as);
  if (is_nil(rest)) return mknat(1 / acc);

  Data *cur = rest;
  while (cur != NULL && !is_nil(cur)) {
    Data *v = fst(cur);
    if (v == NULL || v->tag != TNAT || v->nv == 0) return NULL;
    acc /= v->nv;
    cur = snd(cur);
  }
  return mknat(acc);
}

Data *bop_ge(Data *as) {
  if (is_nil(as) || !is_duo(as)) return NULL;
  Data *first = fst(as);
  Data *rest = snd(as);
  if (is_nil(rest)) return mkbool(1);

  Data *second = fst(rest);
  if (first->tag != TNAT || second->tag != TNAT) return NULL;
  
  return mkbool(first->nv >= second->nv);
}

Data *bop_g(Data *as) {
  if (is_nil(as) || !is_duo(as)) return NULL;
  Data *first = fst(as);
  Data *rest = snd(as);
  if (is_nil(rest)) return mkbool(1);

  Data *second = fst(rest);
  if (first->tag != TNAT || second->tag != TNAT) return NULL;
  
  return mkbool(first->nv > second->nv);
}

Data *bop_le(Data *as) {
  if (is_nil(as) || !is_duo(as)) return NULL;
  Data *first = fst(as);
  Data *rest = snd(as);
  if (is_nil(rest)) return mkbool(1);

  Data *second = fst(rest);
  if (first->tag != TNAT || second->tag != TNAT) return NULL;
  
  return mkbool(first->nv <= second->nv);
}

Data *bop_l(Data *as) {
  if (is_nil(as) || !is_duo(as)) return NULL;
  Data *first = fst(as);
  Data *rest = snd(as);
  if (is_nil(rest)) return mkbool(1);

  Data *second = fst(rest);
  if (first->tag != TNAT || second->tag != TNAT) return NULL;
  
  return mkbool(first->nv < second->nv);
}
