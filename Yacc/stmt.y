%{
#include <stdio.h>
#include <ctype.h>
int yylex();
void yyerror(const char *s);
%}
%token TRUE FALSE
%token IF THEN ELSE OTHER
%%
S : IF E THEN S        { puts("S: if E then S"); }
  | IF E THEN S ELSE S { puts("S: if E then S else S"); }
  | OTHER              { puts("S: other"); }
  ;
E : TRUE               { puts("E: true"); }
  | FALSE              { puts("E: false"); }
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
    (c == 'T')?TRUE: 
    (c == 'F')?FALSE: 
    (c == 'i')?IF: 
    (c == 't')?THEN: 
    (c == 'e')?ELSE: 
    OTHER;
}
