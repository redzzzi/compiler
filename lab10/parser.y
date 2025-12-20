%{
#include <stdio.h>
#include "data.h"
#include "tab.h"
#include "code.h"

int yylex();
int yyerror(const char *);
int pr_ast(Data *root);

Data *Root = NULL;
extern Data *Tab;
%}
%union {
  char *sval;
  int ival;
  Data *pval;
}
%token  <ival> NUM
%token  <sval> VAR SYM
%type   <pval> Line Expr Atom List Exprs
%%
Prog  : Lines
      ;
Lines :
      | Line { code_gen($1, Tab); } Lines
      ;
Line  : Expr '\n' { $$ = $1; }
      ;
Expr  : Atom { $$ = $1; }
      | List { $$ = $1; }
      ;
Atom  : NUM { $$ = mknat($1); }
      | VAR { $$ = mksym($1); }
      | SYM { $$ = mksym($1); }
      ;
List  : '(' Exprs ')' { $$ = $2; }
      ;
Exprs : { $$ = mknil(); }
      | Expr Exprs { $$ = mkduo($1, $2); }
      ;
%%
int yyerror(const char *s) {
  printf("%s\n", s);
}
