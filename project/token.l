%{
#include <stdio.h>
#include <string.h>
#include "env.h"
#include "y.tab.h"
%}

DIGIT                            [0-9]
LETTER                           [a-zA-Z]
SYMBOL                           [-=+*/<>]
ID                               {LETTER}({LETTER}|{DIGIT})*
STRING                           \"[^"\n]*\"
TRUE                             "#t"
FALSE                            "#f"

%%
{DIGIT}*                         { yylval.ival = atoi(yytext); return NUM; }
{ID}                             { yylval.sval = strdup(yytext); return VAR; }
{SYMBOL}+                        { yylval.sval = strdup(yytext); return SYM; }
{STRING}                         {
  int len = yyleng - 2;
  yylval.sval = (char*)malloc(len+1);
  strncpy(yylval.sval, yytext+1, len);
  yylval.sval[len] = '\0';
  return STR;
}

"("                              { return '('; }
")"                              { return ')'; }
[ \t]+                           {}
\n                               { return '\n'; }
.                                { return yytext[0]; }
%%

int yywrap() { return 1; }
