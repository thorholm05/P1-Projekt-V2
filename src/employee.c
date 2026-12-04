#include <stdio.h>
#include "employee.h"
#include "schedule.h"
int findMedarbejder(const Projekt *p, int id) {
    for (int i=0; i<p->antalMedarbejdere; i++)
        if (p->medarbejdere[i].id==id) return i;
    return -1;
}
int tilfoejMedarbejder(Projekt *p, Medarbejder m) {
    if (p->antalMedarbejdere>=MAX_MEDARBEJDERE || m.id<=0 || findMedarbejder(p,m.id)>=0 || m.alder<13 || m.rolle<KOK || m.rolle>OPVASKER || m.oenskedeTimer<0 || m.maxTimer<m.oenskedeTimer || m.maxTimer>168) return 0;
    p->medarbejdere[p->antalMedarbejdere++]=m;
    return 1;
}
const char *rolleNavn(Rolle rolle) {
    switch (rolle) { case KOK:return "Kok"; case TJENER:return "Tjener"; case OPVASKER:return "Opvasker"; default:return "Ukendt"; }
}
void visMedarbejdere(const Projekt *p) {
    for(int i=0;i<p->antalMedarbejdere;i++) {
        const Medarbejder *m=&p->medarbejdere[i];
        printf("%d: %s, %d år, %s, ønsket %d, maks %d, tildelt %d timer\n",m->id,m->navn,m->alder,rolleNavn(m->rolle),m->oenskedeTimer,m->maxTimer,tildelteTimer(p,m->id));
    }
}
