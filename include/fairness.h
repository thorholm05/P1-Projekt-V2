#ifndef FAIRNESS_H
#define FAIRNESS_H
#include "types.h"
double afvigelse(int oenskede, int tildelte);
double fairness(const Projekt *p);
int ubesatteVagter(const Projekt *p);
#endif
