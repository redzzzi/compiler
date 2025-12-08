%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int yylex();
void yyerror(const char *s);
%}
%union {
  char *sval;
  int ival;
}
%token <ival> NUM
%token <sval> STR
%type <ival> iExp iTerm iFact
%type <sval> sExp sTerm
%left '+' '-'
%left '*' '/'
%%
Exp      : iExp { printf("%d\n", $1); }
         | sExp { printf("\"%s\"\n", $1); free($1); }
         ;
iExp     : iExp '+' iTerm { $$ = $1 + $3; }
         | iExp '-' iTerm { $$ = $1 - $3; }
         | iTerm {$$ = $1;}
         ;
iTerm    : iTerm '*' iFact  { $$ = $1 * $3; }
         | iTerm '/' iFact { if ($3 == 0) { yyerror("formula error"); YYERROR; } $$ = $1 / $3; }
         | iFact { $$ = $1; }
         ;
iFact    : '(' iExp ')' { $$ = $2; }
         | NUM { $$ = $1;}
         ;
sExp     : sExp '+' sTerm {
         int l1 = strlen($1), l2 = strlen($3);
         $$ = (char*)malloc(l1 + l2 + 1);
         strcpy($$, $1);
         strcpy($$ + l1, $3);
         free($1);
         free($3);
         }
         | sTerm  { $$ = $1; }
         ;
sTerm    : '(' sExp ')'  { $$ = $2; }
         | STR         {
         int l=strlen($1);
         $$ =(char*)malloc(l+1);
         strcpy($$, $1);}
         ;
%%
int main() {
  yyparse();
  return 0;
}

void yyerror(const char *msg) {
  fputs(msg, stderr);
}
