%option noyywrap nodefault
%{
#include "y.tab.h"
#include <stdlib.h>
#include <string.h>
%}

D     [0-9]
WS    [ \t]
ESC   \\\"
STRCH ([^"\\]|\\.)

%%

{WS}+           ;
{D}+            { yylval.ival = atoi(yytext); return NUM; }
\"{STRCH}*\"    {
                  size_t n = yyleng - 2;
                  char* s = (char*)malloc(n+1);
                  memcpy(s, yytext+1, n);
                  s[n]='\0';
                  yylval.sval = s;
                  return STR;
                }

"("             return '(';
")"             return ')';
"+"             return '+';
"-"             return '-';
"*"             return '*';   /* ★ 꼭 있어야 함 */
"/"             return '/';   /* ★ 이것도 */

"\n"            return '\n';
.               ;             /* 기타 문자 무시 */
%%
