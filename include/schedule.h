#ifndef SCHEDULE_H
#define SCHEDULE_H
#include "types.h"
int tilfoejVagt(Projekt *p, Vagt v);
int tildelteTimer(const Projekt *p, int id);
void nulstilVagtplan(Projekt *p);
void visVagtplan(const Projekt *p);
#endif
