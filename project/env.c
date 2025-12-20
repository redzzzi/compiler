#include "env.h"
#include <string.h>

Data *mkenv(Data *up) {
  Data *binding = mknil();
  return mkduo(up, binding);
}

Data *envget(Data *env, Data *name) {
  Data *bindings = snd(env);
  while (!is_nil(bindings)) {
    Data *binding = fst(bindings);
    if (binding != NULL && is_duo(binding)) {
      Data *bname = fst(binding);
      Data *bvalue = snd(binding);
      if (is_symbol(bname) && bname->sv != NULL && strcmp(bname->sv , name->sv) == 0) {
        return bvalue;
      }
    }
    bindings = snd(bindings);
  }
  Data *up = fst(env);
  if (is_nil(up)) return NULL;

  return envget(up, name);
}

Data *envset(Data *env, Data *name, Data *value) {
  Data *binding = mkduo(name, value);
  Data *bindings = snd(env);
  Data *bindings_new = mkduo(binding, bindings);
  Data **bindings_pointer = psnd(env);
  if (bindings_pointer != NULL) *bindings_pointer = bindings_new;
  return env;
}
