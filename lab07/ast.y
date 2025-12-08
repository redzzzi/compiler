%{
#include <stdio.h>
#include "ast.h"
int ERR_FLAG = 0;
int yylex();
void yyerror(const char *);
Data* Root;
%}
%union {
  char *sval;
  int ival;
  Data *pval;
}
%token  <ival> NUM
%token  <sval> VAR SYM
%type   <pval> Exp Atom List Exps
%%
Exp  : Atom         { Root = $1; }
     | List         { Root = $1; }
     ;
Atom : NUM          { $$ = mknat($1); }
     | VAR          { $$ = mkvar($1); }
     | SYM          { $$ = mkvar($1); }
     ;
List : '(' Exps ')' { $$= $2; }
     ;
Exps :              { $$ = mknil(); }
     | Exp Exps     { $$ = mkcons($1, $2); }
     ;
%%

void yyerror(const char *msg) {
  (void)msg;
  ERR_FLAG = 1;
}

