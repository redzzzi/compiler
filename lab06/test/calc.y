%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int yylex(void);
void yyerror(const char *s){ fputs(s, stderr); fputc('\n', stderr); }
%}

/* GLR로 괄호 모호성 해결 */
%glr-parser

%union { int ival; char* sval; }
%token <ival> NUM
%token <sval> STR
%type  <ival> iExp iTerm iFact
%type  <sval> sExp sTerm

%left '+' '-'
%left '*' '/'

%%
Input
  : /* empty */
  | Input Exp '\n'
  | Input '\n'
  ;

Exp
  : iExp { printf("%d\n", $1); }
  | sExp { printf("\"%s\"\n", $1); free($1); }
  ;

iExp
  : iExp '+' iTerm { $$ = $1 + $3; }
  | iExp '-' iTerm { $$ = $1 - $3; }
  | iTerm          { $$ = $1; }
  ;

iTerm
  : iTerm '*' iFact { $$ = $1 * $3; }
  | iTerm '/' iFact { if ($3==0){ yyerror("division by zero"); YYERROR; } $$ = $1 / $3; }
  | iFact           { $$ = $1; }
  ;

iFact
  : '(' iExp ')' { $$ = $2; }
  | NUM          { $$ = $1; }
  ;

sExp
  : sExp '+' sTerm {
      int l1 = (int)strlen($1), l2 = (int)strlen($3);
      $$ = (char*)malloc(l1 + 1 + l2 + 1);
      memcpy($$, $1, l1); $$[l1] = ' ';
      memcpy($$+l1+1, $3, l2+1);
      free($1); free($3);
    }
  | sTerm { $$ = $1; }
  ;

sTerm
  : '(' sExp ')' { $$ = $2; }
  | STR          { $$ = strdup($1); }
  ;
%%
int main(void){ return yyparse(); }
