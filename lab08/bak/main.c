#include <stdio.h>
#include "data.h"
#include "y.tab.h"

extern Data *Root;
extern int ERR_FLAG;

int main() {
  yyparse();
  if (!ERR_FLAG) print_ast(Root);
  else printf("%s\n", ERR_MSG);

  return 0;
}
