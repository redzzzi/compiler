%{
#include <stdio.h>
#include <string.h>
#include "data.h"
#include "env.h"
#include "y.tab.h"
%}
 
DIGIT                            [0-9]
LETTER                           [a-zA-Z]
ID                               {LETTER}({LETTER}|{DIGIT}|[-_?])*
SYMBOL                           [-=+*/<>]
STRING                           \"[^"\n]*\"
TRUE                             "#t"
FALSE                            "#f"
KEYWORD                         (
  "quote"|"="|"if"|"cond"|"lambda"|"and"|"or"|"not"|"print"|"type-of" \
           |"int?"|"rat?"|"bool?"|"str?"|"symbol?"|"pair?"|"nil?"|"lambda?"|"assert"
)   

%%
{DIGIT}+\/{DIGIT}+               {
  int num = 0, den = 1;
  if (sscanf(yytext, "%d/%d", &num, &den) != 2 || den == 0) return 0;
  yylval.rval.num = num;
  yylval.rval.den = den;
  return RAT;
}
{DIGIT}+                         { yylval.ival = atoi(yytext); return NUM; }
{KEYWORD}                        { yylval.sval = strdup(yytext); return KEY; }
{ID}                             { yylval.sval = strdup(yytext); return VAR; }
{SYMBOL}+                        { yylval.sval = strdup(yytext); return SYM; }
{STRING}                         {
  int len = yyleng - 2;
  yylval.sval = (char*)malloc(len+1);
  strncpy(yylval.sval, yytext+1, len);
  yylval.sval[len] = '\0';
  return STR;
}
{TRUE}                           { yylval.ival = 1; return BOOL; }
{FALSE}                          { yylval.ival = 0; return BOOL; }

"("                              { return '('; }
")"                              { return ')'; }
[ \t]+                           {}
";"[^\n]*                        {}
\n                               {}
.                                { return yytext[0]; }
%%

int yywrap() { return 1; }
