#ifndef EMPLOYEE_H
#define EMPLOYEE_H
#include "types.h"
int tilfoejMedarbejder(Projekt *p, Medarbejder m);
int findMedarbejder(const Projekt *p, int id);
void visMedarbejdere(const Projekt *p);
const char *rolleNavn(Rolle rolle);
int sletMedarbejder(Projekt *p, int id);
#endif
