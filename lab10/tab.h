#ifndef __TAB_H__
#define __TAB_H__

#include "data.h"

Data *mktab(Data *up);
Data *tabget(Data *tab, Data *name);
Data *tabset(Data *tab, Data *name, Data *value);

#endif