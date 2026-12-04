#ifndef EMPLOYEE_H
#define EMPLOYEE_H
#include "types.h"
int tilfoejMedarbejder(Projekt *p, Medarbejder m);
int findMedarbejder(Projekt *p, int id);
void visMedarbejdere(Projekt *p);
char *rolleNavn(Rolle rolle);
int sletMedarbejder(Projekt *p, int id);
#endif
