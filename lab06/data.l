%{
#include <stdlib.h>
#include "y.tab.h"
%}
digit [0-9]
alpha [a-zA-Z]
%%
{digit}+ { yylval.ival = atoi(yytext); return NUM; }
{alpha}+ { yylval.sval = yytext; return STR; }
[ \t] {}
\+ { return ’+’; }
\n { return 0; }
. { fprintf(stderr, "’%c’ illegal\n", yytext[0]); exit(-1); }
%%
int yywrap() { return 1; }
