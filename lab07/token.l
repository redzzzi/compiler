%{
#include <stdio.h>
#include <string.h>
#include "ast.h"
#include "y.tab.h"
extern int ERR_FLAG;
%}
digit                            [0-9]
nat                              [1-9]
alphabet                         [a-zA-Z]
op                               [+\-*\/]
%%
{nat}{digit}*                    { yylval.ival = atoi(yytext); return NUM; }
{alphabet}+({alphabet}|{digit})* { yylval.sval = strdup(yytext); return VAR; }
{op}                             { yylval.sval = strdup(yytext); return SYM; }

[ \t]                            {}
"("                              { return '('; }
")"                              { return ')'; }
\n                               { return 0; }
.                                { ERR_FLAG = 1; return 0; }
%%
int yywrap() {
  return 1;
}
