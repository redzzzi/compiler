#include <stdio.h>
#include <string.h>
#include "eval.h"
#include "env.h"
#include "data.h"

static int is_false(Data *v) {
  return (v != NULL && v->tag == TBOOL && v->nv == 0);
}

static int all_symbols(Data *params) {
  Data *cur = params;
  while (cur != NULL && !is_nil(cur)) {
    if (!is_duo(cur)) return 0;
    Data *p = fst(cur);
    if (p == NULL || p->tag != TSYM) return 0;
    cur = snd(cur);
  }
  return 1;
}

static Data *bind_params(Data *callEnv, Data *params, Data *args) {
  Data *p = params;
  Data *a = args;

  while (p != NULL && !is_nil(p)) {
    if (!is_duo(p)) return NULL;                
    if (a == NULL || is_nil(a) || !is_duo(a)) return NULL; 

    Data *name = fst(p);
    if (name == NULL || name->tag != TSYM || name->sv == NULL) return NULL;

    Data *val = fst(a);
    envset(callEnv, name, val);

    p = snd(p);
    a = snd(a);
  }

  if (a != NULL && !is_nil(a)) return NULL;

  return callEnv;
}


Data *eval(Data *exp, Data *env) {
  if (exp == NULL) return NULL; 
  if (is_atom(exp)) {
    switch (exp->tag) {
      case TNIL: return exp;
      case TINT: return exp;
      case TCHR: return exp;
      case TRAT: return exp;
      case TSTR: return exp;
      case TBOOL: return exp;
      case TBOP: return exp;
      case TLAMB: return exp;
      case TSYM: {
        Data *val = envget(env, exp);
        return val;
      }
    }
  }
  if (!is_duo(exp)) return NULL;
  
  Data *op = fst(exp);
  Data *args = snd(exp);

  if (is_symbol(op) && is_keyword(op)) return eval_kw(op, args, env);
  
  Data *fn = eval(op, env);
  if (fn == NULL) return NULL;

  Data *vals = eval_list(args, env);
  if (vals == NULL) return NULL;

  return apply(fn, vals, env);
}

Data *eval_kw(Data *keyword, Data *args, Data *env) {
  if (!is_symbol(keyword)) return NULL;
  const char *kw = keyword->sv;
  if (strcmp(kw, "quote") == 0) {
    if (args == NULL || is_nil(args)) return mknil();
    Data *expr = fst(args);
    return expr;
  }
  
  if (strcmp(kw, "=") == 0) {
    if (args == NULL || is_nil(args) || !is_duo(args)) return NULL;
    Data *name = fst(args);
    Data *value = snd(args);
    if (name == NULL || name->tag != TSYM || name->sv == NULL) return NULL;
    if (value == NULL || is_nil(value) || !is_duo(value)) return NULL;

    Data *exp_value = fst(value);
    Data *value_exp_value = eval(exp_value, env);
    if (value_exp_value == NULL) return NULL;
    envset(env, name, value_exp_value);
    return value_exp_value;
  }
  
  if (strcmp(kw, "if") == 0) {
    if (args == NULL || is_nil(args) || !is_duo(args)) return NULL;

    Data *condExp = fst(args);
    Data *rest1 = snd(args);
    if (rest1 == NULL || is_nil(rest1) || !is_duo(rest1)) return NULL;

    Data *thenExp = fst(rest1);
    Data *rest2 = snd(rest1);
    if (rest2 == NULL || is_nil(rest2) || !is_duo(rest2)) return NULL;

    Data *elseExp = fst(rest2);

    Data *condVal = eval(condExp, env);
    if (condVal == NULL) return NULL;

    return is_false(condVal) ? eval(elseExp, env) : eval(thenExp, env);
  } 
  
  if (strcmp(kw, "not") == 0) {
    if (args == NULL || is_nil(args) || !is_duo(args)) return NULL;
    Data *v = eval(fst(args), env);
    if (v == NULL) return NULL;
    return mkbool(is_false(v) ? 1 : 0);
  }
  
  if (strcmp(kw, "and") == 0) {
    Data *cur = args;
    if (cur == NULL || is_nil(cur)) return mkbool(1);

    Data *last = mkbool(1);
    while (cur != NULL && !is_nil(cur)) {
      if (!is_duo(cur)) return NULL;
      Data *v = eval(fst(cur), env);
      if (v == NULL) return NULL;
      if (is_false(v)) return mkbool(0);
      last = v;
      cur = snd(cur);
    }
    return last;
  }
  
  if (strcmp(kw, "or") == 0) {
    Data *cur = args;
    if (cur == NULL || is_nil(cur)) return mkbool(0);

    while (cur != NULL && !is_nil(cur)) {
      if (!is_duo(cur)) return NULL;
      Data *v = eval(fst(cur), env);
      if (v == NULL) return NULL;
      if (!is_false(v)) return v;
      cur = snd(cur);
    }
    return mkbool(0);
  }
  
  if (strcmp(kw, "cond") == 0) {
    Data *clauses = args;
    while (clauses != NULL && !is_nil(clauses)) {
      if (!is_duo(clauses)) return NULL;
      Data *clause = fst(clauses);
      if (clause == NULL || !is_duo(clause)) return NULL;

      Data *testExp = fst(clause);
      Data *rest = snd(clause);
      if (rest == NULL || is_nil(rest) || !is_duo(rest)) return NULL;
      Data *exprExp = fst(rest);

      int isElse = (is_symbol(testExp) && testExp->sv && strcmp(testExp->sv, "else") == 0);
      if (isElse) return eval(exprExp, env);

      Data *condVal = eval(testExp, env);
      if (condVal == NULL) return NULL;
      int isFalse = (condVal->tag == TBOOL && condVal->nv == 0);
      if (!isFalse) return eval(exprExp, env);

      clauses = snd(clauses);
    }
    return mknil();
  }
  
  if (strcmp(kw, "print") == 0) {
    if (args == NULL || is_nil(args) || !is_duo(args)) return NULL;
    Data *v = eval(fst(args), env);
    if (v == NULL) return NULL;
    pr_data(v);
    puts("");
    return env;
  }

  if (strcmp(kw, "lambda") == 0) {
    if (args == NULL || is_nil(args) || !is_duo(args)) return NULL;

    Data *params = fst(args);
    Data *rest = snd(args);
    if (rest == NULL || is_nil(rest) || !is_duo(rest)) return NULL;

    Data *body = fst(rest);

    if (!is_list(params)) return NULL;
    if (!all_symbols(params)) return NULL;

    return mklambda(params, body, env);
  }

  if (strcmp(kw, "type-of") == 0) {
    if (args == NULL || is_nil(args) || !is_duo(args)) return NULL;
    Data *v = eval(fst(args), env);
    if (v == NULL) return NULL;
    return mkstr((char*)type_name(v));
  }

  if (strcmp(kw, "int?") == 0) {
    if (args == NULL || is_nil(args) || !is_duo(args)) return NULL;
    Data *v = eval(fst(args), env);
    if (v == NULL) return NULL;
    return mkbool(is_int(v));
  }

  if (strcmp(kw, "rat?") == 0) {
    if (args == NULL || is_nil(args) || !is_duo(args)) return NULL;
    Data *v = eval(fst(args), env);
    if (v == NULL) return NULL;
    return mkbool(is_rat(v));
  }

  if (strcmp(kw, "bool?") == 0) { 
    if (args == NULL || is_nil(args) || !is_duo(args)) return NULL;
    Data *v = eval(fst(args), env);
    if (v == NULL) return NULL;
    return mkbool(is_bool(v)); 
  }

  if (strcmp(kw, "str?") == 0) {
    if (args == NULL || is_nil(args) || !is_duo(args)) return NULL;
    Data *v = eval(fst(args), env);
    if (v == NULL) return NULL;
    return mkbool(is_str(v)); 
  }

  if (strcmp(kw, "symbol?") == 0) { 
    if (args == NULL || is_nil(args) || !is_duo(args)) return NULL;
    Data *v = eval(fst(args), env);
    if (v == NULL) return NULL;
    return mkbool(is_symbol(v)); 
  }

  if (strcmp(kw, "pair?") == 0) { 
    if (args == NULL || is_nil(args) || !is_duo(args)) return NULL;
    Data *v = eval(fst(args), env);
    if (v == NULL) return NULL;
    return mkbool(is_pair(v)); 
  }

  if (strcmp(kw, "nil?") == 0) {
    if (args == NULL || is_nil(args) || !is_duo(args)) return NULL;
    Data *v = eval(fst(args), env);
    if (v == NULL) return NULL;
     return mkbool(is_nil(v)); 
  }
  
  if (strcmp(kw, "lambda?") == 0) {
    if (args == NULL || is_nil(args) || !is_duo(args)) return NULL;
    Data *v = eval(fst(args), env);
    if (v == NULL) return NULL;
    return mkbool(is_lambda(v));
  }

  if (strcmp(kw, "assert") == 0) {
    if (args == NULL || is_nil(args) || !is_duo(args)) return NULL;
    Data *e = fst(args);

    Data *rest = snd(args);
    if (rest == NULL || is_nil(rest) || !is_duo(rest)) return NULL;
    Data *t = fst(rest);

    Data *v = eval(e, env);
    if (v == NULL) return NULL;

    if (t == NULL || t->tag != TSTR || t->sv == NULL) return NULL;

    Tag expected = tag_of_name(t->sv);
    if (expected == (Tag)-1) return NULL;

    if (!is_type(v, expected)) {
      printf(">> TYPE ERROR: expected %s, but this is %s\n!", t->sv, type_name(v));
      return NULL;
    }
    return v;
  }

  return NULL;
}

static Data *eval_list(Data *exps, Data *env) {
  if (exps == NULL || is_nil(exps)) return mknil();
  if (!is_duo(exps)) return NULL;

  Data *fst_value = eval(fst(exps), env);
  if (fst_value == NULL) return NULL;
  Data *rst_value = eval_list(snd(exps), env);
  if (rst_value == NULL) return NULL;

  return mkduo(fst_value, rst_value);
}

static Data *apply(Data *fn, Data *args, Data *env) {
  if (fn == NULL) return NULL;

  if (fn->tag == TBOP && fn->fv != NULL) return fn->fv(args);

  if (fn->tag == TLAMB) {
    Data *params = fst(fn);
    Data *body = fst(snd(fn));
    Data *defenv = snd(snd(fn));

    Data *callEnv = mkenv(defenv); 
    if (bind_params(callEnv, params, args) == NULL) return NULL;
    return eval(body, callEnv); 
  }

  return NULL;
}
