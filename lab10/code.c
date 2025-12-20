#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "data.h"
#include "tab.h"
#include "code.h"

int offset_cnt = 3;

int code_gen(Data *pgm, Data *tab) { // 프로그램 전체에 대한 의미함수
  if (pgm == NULL || is_nil(pgm)) return 0;
  if (is_duo(pgm) && is_symbol(fst(pgm)) && strcmp(fst(pgm)->sv, "=") == 0) {
    Data *args = snd(pgm); // (var val)
    Data *var = fst(args);
    Data *val_list = snd(args);
    Data *val = fst(val_list);
          
    code_r(val, tab);

    Data *addr = tabget(tab, var);
    int offset;
    if (addr == NULL) {
      offset = offset_cnt++;
      tabset(tab, var, mknat(offset));
    } else {
      offset = addr->nv;
    }
    printf("str %d\n", offset);
  } else {
    code_r(pgm, tab);
    printf("out\n");
    printf("stp\n");
  }
  return 0;
}

int code_l(Data *var, Data *tab) { // 변수의 주소에 관한 의미함수 - left
  Data *addr = tabget(tab, var);
  if (addr == NULL) {
    fprintf(stderr, "UNDEFINED\n");
    exit(1);
  };
  printf("lod %d\n", addr->nv);
  return 0;
}

int code_r(Data *exp, Data *tab) { // 수식 값에 관한 의미함수 - right
  if (exp == NULL || is_nil(exp)) return 0;

  if (is_nat(exp)) printf("ldc %d\n", exp->nv);
  else if (is_symbol(exp)) {
    // Data *addr = tabget(tab, exp);
    // if (addr == NULL) {
    //   fprintf(stderr, "UNDEFINED\n");
    //   exit(1);
    // };
    // printf("lod %d\n", addr->nv);
    code_l(exp, tab);
    printf("ind\n");
  } else if (is_duo(exp)) {
    Data *op = fst(exp);
    Data *args = snd(exp);
    if (strcmp(op->sv, "+") == 0) {
      code_r(fst(args), tab);
      code_r(fst(snd(args)), tab);
      printf("add\n");
    } else if (strcmp(op->sv, "-") == 0) {
      code_r(fst(args), tab);
      code_r(fst(snd(args)), tab);
      printf("sub\n");
    } else if (strcmp(op->sv, "*") == 0) {
      code_r(fst(args), tab);
      code_r(fst(snd(args)), tab);
      printf("mul\n");
    } else if (strcmp(op->sv, "/") == 0) {
      code_r(fst(args), tab);
      code_r(fst(snd(args)), tab);
      printf("div\n");
    }
  }
  return 0;
}
