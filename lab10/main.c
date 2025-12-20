#include <stdio.h>
#include "data.h"
#include "tab.h"
#include "code.h"

extern int yyparse(void);
Data *Tab=NULL;

int main() {
  Tab = mktab(mknil());
  // printf("ssp ~~\n");
  yyparse();
  return 0;
}
