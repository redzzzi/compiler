%{
#include <stdio.h>
#include <ctype.h>
#include "y.tab.h"
%}
digit [0-9]
alpha [ \ta-zA-Z]
%%
{digit}+         { yylval.ival = atoi(yytext); return NUM; }
\"{alpha}+\"     { 
  int l = yyleng - 2;
  yylval.sval = (char*)malloc(l+1);
  strncpy(yylval.sval, yytext+1, l);
  yylval.sval[l] = '\0';
  return STR; }
[ \t]  {}
\(           { return '('; }
\)           { return ')'; }
\+           { return '+'; }
\-           { return '-'; }  
\*           { return '*'; }
\/           { return '/'; }
\n             { return 0; }
.              { fprintf(stderr, "'%c': illegal character\n", yytext[0]); exit(-1); };
%%
int yywrap() { return 1; }
