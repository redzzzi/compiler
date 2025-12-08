#include <stdio.h>
#include <string.h>

#include "eval.h"
#include "env.h"
#include "data.h"

// eval - apply 구조로 변경

Data *eval(Data *exp, Data *env) {
  if (exp == NULL) return NULL; 
  if (is_atom(exp)) {
    switch (exp->tag) {
      case TNIL: return exp;
      case TNAT: return exp;
      case TCHR: return exp;
      case TSTR: return exp;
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
    if (args == NULL || is_nil(args)) {
      return mknil();
    }
    Data *expr = fst(args);
    return expr;
  } else if (strcmp(kw, "cons") == 0) {
    // 내장 함수 추가하기
    printf("THIS IS CONS OPERATION.\n");
  } else if (strcmp(kw, "=") == 0) {
    if (args == NULL || is_nil(args) || !is_duo(args)) return NULL;
    Data *name = fst(args);
    Data *value = snd(args);
    if (name == NULL || name->tag != TSYM || name->sv == NULL) return NULL;
    if (value == NULL || is_nil(value) || !is_duo(value)) return NULL;

    Data *exp_value = fst(value);
    Data *value_exp_value = eval(exp_value, env);
    if (value_exp_value == NULL) return NULL;
    envset(env, name, value_exp_value);
    return env;
  } else if (strcmp(kw, "+") == 0) {
    // 내장 함수 추가하기
    printf("THIS IS + OPERATION.\n");
  } else if (strcmp(kw, "*") == 0) {
    // 내장 함수 추가하기
    printf("THIS IS * OPERATION.\n");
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
  return NULL;
}
