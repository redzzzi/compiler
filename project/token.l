%{
#include <stdio.h>
#include <string.h>
#include "data.h"
#include "env.h"
#include "y.tab.h"
%}
 
digit                             [0-9]
letter                            [a-zA-Z]
id                                {letter}({letter}|{digit}|[-_?])*
symbol                            [-=+*/<>]
sign                              [-+]
string                            \"[^"\n]*\"
true                              "#t"
false                             "#f"
keywords                          ("quote"|"="|"if"|"cond"|"lambda"|"and"|"or"|"not"|"print"|"type-of"|"int?"|"rat?"|"bool?"|"str?"|"symbol?"|"pair?"|"nil?"|"lambda?"|"assert")

%%
{sign}?{digit}+\/{digit}+               {
  int num = 0, den = 1;
  if (sscanf(yytext, "%d/%d", &num, &den) != 2 || den == 0) return 0;
  yylval.rval.num = num;
  yylval.rval.den = den;
  return RAT;
}
{sign}?{digit}+                         { yylval.ival = atoi(yytext); return NUM; }
{keywords}                       { yylval.sval = strdup(yytext); return KEY; }
{id}                             { yylval.sval = strdup(yytext); return VAR; }
{symbol}+                        { yylval.sval = strdup(yytext); return SYM; }
{string}                         {
  int len = yyleng - 2;
  yylval.sval = (char*)malloc(len+1);
  strncpy(yylval.sval, yytext+1, len);
  yylval.sval[len] = '\0';
  return STR;
}
{true}                           { yylval.ival = 1; return BOOL; }
{false}                          { yylval.ival = 0; return BOOL; }

"("                              { return '('; }
")"                              { return ')'; }
[ \t]+                           {}
";"[^\n]*                        {}
\n                               {}
.                                { return yytext[0]; }
%%

int yywrap() { return 1; }
