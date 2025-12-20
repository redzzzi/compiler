// tab.c - env.c와 거의 변수명만 다름
#include <string.h>
#include "data.h"
#include "tab.h"

Data *mktab(Data *up) {
  Data *bindings = mknil();
  return mkduo(up, mknil());
}

Data *tabget(Data *tab, Data *name) {
  if (tab == NULL || is_nil(tab)) return NULL;
  Data *bindings = snd(tab);
  while (!is_nil(bindings)) {
    Data *binding = fst(bindings);
    if (binding != NULL && is_duo(binding)) {
      Data *bname = fst(binding);
      Data *boffset = snd(binding);
      if (is_symbol(bname) && bname->sv != NULL && strcmp(bname->sv, name->sv) == 0) {
        return boffset;
      }
    }
    bindings = snd(bindings);
  }

  Data *up = fst(tab);
  if (is_nil(up)) return NULL;
  return tabget(up, name);
}

Data *tabset(Data *tab, Data *name, Data *offset) {
  Data *binding = mkduo(name, offset);
  Data *bindings = snd(tab);
  Data *bindings_new = mkduo(binding, bindings);
  Data **bindings_pointer = psnd(tab);
  if (bindings_pointer != NULL) *bindings_pointer = bindings_new;
  return tab;
}