%{
#include <stdio.h>
#include <ctype.h>
int yylex();
void yyerror(const char *s);
%}
%token NUM
%left '+'
%left '-' // 더 높은 우선 순위
%%
Exp : Exp '+' Exp { puts("E -> E + N"); }
    | Exp '-' Exp { puts("E -> E - N"); }
    | NUM         { puts("E -> N"); }
    ;
%%
int main() {
  yyparse();
  return 0;
}

void yyerror(const char *msg) {
  fputs(msg, stderr);
}

int yylex() {
  char c = getchar();
  return (c == '\n')?0:
    (c == ' ')?yylex():
    isdigit(c)?NUM:c;
}
