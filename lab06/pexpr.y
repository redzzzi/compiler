%{
#include <stdio.h>
#include <ctype.h>
int yylex();
void yyerror(const char *s);
%}
%left '+'
%union {
  char *sval;
  int ival;
}
%token  <ival> NUM
%token  <sval> STR
%type   <ival> iE
%type   <sval> sE
%%
Prg    : iE              { printf("%d\n", $1); }
       | sE              { printf("%s\n", $1); }
       ;
iE     : iE '+' NUM      { $$ = $1 + $3; }
       | NUM             { $$ = $1; }
       ;
sE     : sE '+' STR      { int l1=strlen($1), l2=strlen($3);
                          $$ = (char*)malloc(l1+l2+1);
                          strcpy($$, $1);
                          strcpy($$+l1, $3); }
       | STR            { int l1=strlen($1);
                          $$ = (char*)malloc(l1+1);
                          strcpy($$, $1);
       ;
%%
int main() {
  yyparse();
  return 0;
}

void yyerror(const char *msg) {
  fputs(msg, stderr);
}
