#ifndef __CODE_H__
#define __CODE_H__

#include "data.h"

int code_gen(Data *pgm, Data *tab);
int code_l(Data *var, Data *tab);
int code_r(Data *exp, Data *tab);

#endif