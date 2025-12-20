#ifndef __EVAL_H__
#define __EVAL_H__

#include "data.h"

Data *eval(Data *exp, Data *env);
Data *eval_kw(Data *keyword, Data *args, Data *env);
static Data *eval_list(Data *exps, Data *env);
static Data *apply(Data *fn, Data *args, Data *env);

#endif
