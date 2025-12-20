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
%token  <sval> VAR SYM STR
%token  <rval> RAT
%type   <pval> Line Expr Atom List Exprs
%%
Prog  : Lines
      ;
Lines :
      | Line { eval_print($1, Env); } Lines
      ;
Line  : Expr '\n' { $$ = $1; }
      | Expr      { $$ = $1; }
      ;
Expr  : Atom { $$ = $1; }
      | List { $$ = $1; }
      ;
Atom  : NUM  { $$ = mknat($1); }
      | RAT  { $$ = mkrat((Nat)$1.num, (Nat)$1.den); }
      | VAR  { $$ = mksym($1); }
      | SYM  { $$ = mksym($1); }
      | STR  { $$ = mkstr($1); }
      | BOOL { $$ = mkbool($1); }
      ;
List  : '(' Exprs ')' { $$ = $2; }
      ;
Exprs : { $$ = mknil(); }
      | Expr Exprs { $$ = mkduo($1, $2); }
      ;
%%
int eval_print(Data *exp, Data *env) {
  Data *res = eval(exp, env);
  if (res == NULL) puts("UNDEFINED");
  else if (res != env) {
    pr_data(res);
    puts("");
  }
  return 0;
}
int yyerror(const char *s) {
  printf("%s\n", s);
}
