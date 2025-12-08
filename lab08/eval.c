#include <stdio.h>
#include <string.h>

#include "eval.h"
#include "env.h"
#include "data.h"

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

  if (is_keyword(op)) return eval_kw(op, args, env);
  return NULL;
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
    return env;
  }
  return NULL;
}
