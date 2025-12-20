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
  if (is_nil(as)) return mknat(0);

  Nat num_acc = 0;
  Nat den_acc = 1;
  Data *cur = as;

  while (cur != NULL && !is_nil(cur)) {
    Data *v = fst(cur);
    if (v == NULL) return NULL;

    if (v->tag == TNAT) {
      num_acc = num_acc + (v->nv * den_acc);
    } else if (v->tag == TRAT) {
      Nat v_num = fst(v)->nv;
      Nat v_den = snd(v)->nv;
      num_acc = (num_acc * v_den) + (v_num * den_acc);
      den_acc = den_acc * v_den;
    } else {
      return NULL;
    }
    cur = snd(cur);
  }
  return mkrat(num_acc, den_acc);
}

Data *bop_sub(Data *as) {
if (is_nil(as)) return NULL;

  Data *first = fst(as);
  if (first == NULL || (first->tag != TNAT && first->tag != TRAT)) return NULL;

  Data *rest = snd(as);
  
  if (is_nil(rest)) {
    if (first->tag == TNAT) return mknat(-(first->nv));
    return mkrat(-(fst(first)->nv), snd(first)->nv);
  }

  Nat num_acc = (first->tag == TNAT) ? first->nv : fst(first)->nv;
  Nat den_acc = (first->tag == TNAT) ? 1 : snd(first)->nv;

  Data *cur = rest;
  while (cur != NULL && !is_nil(cur)) {
    Data *v = fst(cur);
    if (v == NULL) return NULL;

    if (v->tag == TNAT) {
      num_acc = (num_acc) - (v->nv * den_acc);
    } else if (v->tag == TRAT) {
      Nat v_num = fst(v)->nv;
      Nat v_den = snd(v)->nv;
      num_acc = (num_acc * v_den) - (v_num * den_acc);
      den_acc = den_acc * v_den;
    } else {
      return NULL;
    }
    cur = snd(cur);
  }
  return mkrat(num_acc, den_acc); 
}

Data *bop_mul(Data *as) {
  if (is_nil(as)) return mknat(1);

  Nat num_acc = 1;
  Nat den_acc = 1;
  Data *cur = as;
  while (cur != NULL && !is_nil(cur)) {
    Data *v = fst(cur);
    if (v == NULL) return NULL;

    if (v->tag == TNAT) {
      num_acc *= v->nv;
    } else if (v->tag == TRAT) {
        num_acc *= fst(v)->nv;
        den_acc *= snd(v)->nv;
    } else {
      return NULL;
    }
    cur = snd(cur);
  }
  return mkrat(num_acc, den_acc);
}

Data *bop_div(Data *as) {
  if (is_nil(as)) return NULL;

  Data *first = fst(as);
  if (first == NULL || (first->tag != TNAT && first->tag != TRAT)) return NULL;

  Nat num_acc;
  Nat den_acc;

  if (first->tag == TNAT) {
    if (first->nv == 0) return NULL;
    num_acc = first->nv;
    den_acc = 1;
  } else {
    num_acc = fst(first)->nv;
    den_acc = snd(first)->nv;
    if (den_acc == 0) return NULL;
  }

  Data *rest = snd(as);

  if (rest == NULL || is_nil(rest)) {
    if (first->tag == TNAT) {
      if (first->nv == 0) return NULL;
      return mkrat(1, first->nv);
    } else {
      Nat a_num = fst(first)->nv;
      Nat a_den = snd(first)->nv;
      if (a_num == 0) return NULL;
      return mkrat(a_den, a_num);
    }
  }

  Data *cur = rest;
  while (cur != NULL && !is_nil(cur)) {
    Data *v = fst(cur);
    if (v == NULL || (v->tag != TNAT && v->tag != TRAT)) return NULL;

    Nat v_num, v_den;
    if (v->tag == TNAT) {
      v_num = v->nv;
      v_den = 1;
    } else {
      v_num = fst(v)->nv;
      v_den = snd(v)->nv;
    }

    if (v_num == 0) return NULL;

    num_acc = num_acc * v_den;
    den_acc = den_acc * v_num;

    cur = snd(cur);
  }

  return mkrat(num_acc, den_acc);
}

Data *bop_ge(Data *as) {
  if (is_nil(as) || !is_duo(as)) return NULL;

  Data *first = fst(as);
  Data *rest = snd(as);
  if (is_nil(rest)) return mkbool(1);

  if (rest == NULL || !is_duo(rest)) return NULL;
  Data *second = fst(rest);

  long long an, ad, bn, bd;

  if (first == NULL) return NULL;
  if (first->tag == TNAT) {
    an = (long long)first->nv; ad = 1;
  } else if (first->tag == TRAT) {
    Data *n = fst(first), *d = snd(first);
    if (n == NULL || d == NULL || n->tag != TNAT || d->tag != TNAT || d->nv == 0) return NULL;
    an = (long long)n->nv; ad = (long long)d->nv;
  } else return NULL;

  if (second == NULL) return NULL;
  if (second->tag == TNAT) {
    bn = (long long)second->nv; bd = 1;
  } else if (second->tag == TRAT) {
    Data *n = fst(second), *d = snd(second);
    if (n == NULL || d == NULL || n->tag != TNAT || d->tag != TNAT || d->nv == 0) return NULL;
    bn = (long long)n->nv; bd = (long long)d->nv;
  } else return NULL;

  return mkbool(an * bd >= bn * ad);
}

Data *bop_g(Data *as) {
  if (is_nil(as) || !is_duo(as)) return NULL;

  Data *first = fst(as);
  Data *rest = snd(as);
  if (is_nil(rest)) return mkbool(1);

  if (rest == NULL || !is_duo(rest)) return NULL;
  Data *second = fst(rest);

  long long an, ad, bn, bd;

  if (first == NULL) return NULL;
  if (first->tag == TNAT) {
    an = (long long)first->nv; ad = 1;
  } else if (first->tag == TRAT) {
    Data *n = fst(first), *d = snd(first);
    if (n == NULL || d == NULL || n->tag != TNAT || d->tag != TNAT || d->nv == 0) return NULL;
    an = (long long)n->nv; ad = (long long)d->nv;
  } else return NULL;

  if (second == NULL) return NULL;
  if (second->tag == TNAT) {
    bn = (long long)second->nv; bd = 1;
  } else if (second->tag == TRAT) {
    Data *n = fst(second), *d = snd(second);
    if (n == NULL || d == NULL || n->tag != TNAT || d->tag != TNAT || d->nv == 0) return NULL;
    bn = (long long)n->nv; bd = (long long)d->nv;
  } else return NULL;

  return mkbool(an * bd > bn * ad);
}

Data *bop_le(Data *as) {
  if (is_nil(as) || !is_duo(as)) return NULL;

  Data *first = fst(as);
  Data *rest = snd(as);
  if (is_nil(rest)) return mkbool(1);

  if (rest == NULL || !is_duo(rest)) return NULL;
  Data *second = fst(rest);

  long long an, ad, bn, bd;

  if (first == NULL) return NULL;
  if (first->tag == TNAT) {
    an = (long long)first->nv; ad = 1;
  } else if (first->tag == TRAT) {
    Data *n = fst(first), *d = snd(first);
    if (n == NULL || d == NULL || n->tag != TNAT || d->tag != TNAT || d->nv == 0) return NULL;
    an = (long long)n->nv; ad = (long long)d->nv;
  } else return NULL;

  if (second == NULL) return NULL;
  if (second->tag == TNAT) {
    bn = (long long)second->nv; bd = 1;
  } else if (second->tag == TRAT) {
    Data *n = fst(second), *d = snd(second);
    if (n == NULL || d == NULL || n->tag != TNAT || d->tag != TNAT || d->nv == 0) return NULL;
    bn = (long long)n->nv; bd = (long long)d->nv;
  } else return NULL;

  return mkbool(an * bd <= bn * ad);
}

Data *bop_l(Data *as) {
  if (is_nil(as) || !is_duo(as)) return NULL;

  Data *first = fst(as);
  Data *rest = snd(as);
  if (is_nil(rest)) return mkbool(1);

  if (rest == NULL || !is_duo(rest)) return NULL;
  Data *second = fst(rest);

  long long an, ad, bn, bd;

  if (first == NULL) return NULL;
  if (first->tag == TNAT) {
    an = (long long)first->nv; ad = 1;
  } else if (first->tag == TRAT) {
    Data *n = fst(first), *d = snd(first);
    if (n == NULL || d == NULL || n->tag != TNAT || d->tag != TNAT || d->nv == 0) return NULL;
    an = (long long)n->nv; ad = (long long)d->nv;
  } else return NULL;

  if (second == NULL) return NULL;
  if (second->tag == TNAT) {
    bn = (long long)second->nv; bd = 1;
  } else if (second->tag == TRAT) {
    Data *n = fst(second), *d = snd(second);
    if (n == NULL || d == NULL || n->tag != TNAT || d->tag != TNAT || d->nv == 0) return NULL;
    bn = (long long)n->nv; bd = (long long)d->nv;
  } else return NULL;

  return mkbool(an * bd < bn * ad);
}