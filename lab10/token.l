%{
#include <stdio.h>
#include <string.h>
#include "tab.h"
#include "y.tab.h"
%}
digit                            [0-9]
nat                              [1-9]
alphabet                         [a-zA-Z]
symbol                           [=*+/-]
%%
{nat}{digit}*                    { yylval.ival = atoi(yytext); return NUM; }
{alphabet}+({alphabet}|{digit})* { yylval.sval = strdup(yytext); return VAR; }
{symbol}                         { yylval.sval = strdup(yytext); return SYM; }

"("                              { return '('; }
")"                              { return ')'; }
[ \t]                            {}
\n                               { return '\n'; }
.                                { fprintf(stderr, "’%c’ illegal\n", yytext[0]); exit(-1); }
%%
int yywrap() {
  return 1;
}
