%{
#include <stdio.h>
#include "data.h"
#include "env.h"
#include "eval.h"

int yylex();
int yyerror(const char *);
int eval_print(Data *, Data *);
int pr_ast(Data *root);

Data *Root = NULL;
extern Data *Env;
%}
%union {
  char *sval;
  int ival;
  Data *pval;
  Rat rval;
}
%token  <ival> NUM BOOL
%token  <sval> VAR SYM STR KEY
%token  <rval> RAT
%type   <pval> Prog Expr Atom List ExprList
%%
Prog :
     | Prog Expr            { eval_print($2, Env); }
     ;

Expr
  : Atom                    { $$ = $1; }
  | List                    { $$ = $1; }
  ;

Atom
  : NUM                     { $$ = mkint($1); }
  | RAT                     { $$ = mkrat((Int)$1.num, (Int)$1.den); }
  | VAR                     { $$ = mksym($1); }
  | SYM                     { $$ = mksym($1); }
  | STR                     { $$ = mkstr($1); }
  | BOOL                    { $$ = mkbool($1); }
  | KEY                     { $$ = mksym($1); }
  ;

List
  : '(' ExprList ')'        { $$ = $2; }
  ;

ExprList
  :                         { $$ = mknil(); }
  | Expr ExprList           { $$ = mkduo($1, $2); }
  ;
%%

int eval_print(Data *exp, Data *env) {
  Data *res = eval(exp, env);
  if (res == NULL) puts(">> UNDEFINED");
  else if (res->tag != TUNDEF) {
    pr_data(res);
    puts("");
  }
  return 0;
}
int yyerror(const char *s) {
  printf("%s\n", s);
}
