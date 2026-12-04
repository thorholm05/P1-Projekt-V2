#include <stdio.h>
#include "employee.h"
#include "schedule.h"
int findMedarbejder(Projekt *p, int id) {
    for (int i=0; i<p->antalMedarbejdere; i++)
        if (p->medarbejdere[i].id==id) return i;
    return -1;
}
int tilfoejMedarbejder(Projekt *p, Medarbejder m) {
    if (p->antalMedarbejdere>=MAX_MEDARBEJDERE || m.id<=0 || findMedarbejder(p,m.id)>=0 || m.alder<13 || m.rolle<KOK || m.rolle>OPVASKER || m.oenskedeTimer<0 || m.maxTimer<m.oenskedeTimer || m.maxTimer>168) return 0;
    p->medarbejdere[p->antalMedarbejdere++]=m;
    return 1;
}
char *rolleNavn(Rolle rolle) {
    switch (rolle) {
        case KOK:
            return "Kok";

        case TJENER:
            return "Tjener";

        case OPVASKER:
            return "Opvasker";

        default:
            return "Ukendt";
    }
}
void visMedarbejdere(Projekt *p) {
    for(int i=0;i<p->antalMedarbejdere;i++) {
        Medarbejder *m=&p->medarbejdere[i];
        printf("%d: %s, %d år, %s, ønsket %d, maks %d, tildelt %d timer\n",m->id,m->navn,m->alder,rolleNavn(m->rolle),m->oenskedeTimer,m->maxTimer,tildelteTimer(p,m->id));
    }
}

int sletMedarbejder(Projekt *p, int id) {
    int index = findMedarbejder(p, id);
    if (index < 0) return 0;
    for (int i = 0; i < p->antalVagter; i++) {
        if (p->vagter[i].medarbejderId == id)
            p->vagter[i].medarbejderId = 0;
    }
    for (int i = index; i < p->antalMedarbejdere - 1; i++)
        p->medarbejdere[i] = p->medarbejdere[i + 1];
    p->antalMedarbejdere--;
    return 1;
}
