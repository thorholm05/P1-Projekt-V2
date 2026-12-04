#include <stdio.h>
#include "schedule.h"
#include "employee.h"
#include "constraints.h"
int tilfoejVagt(Projekt *p,Vagt v) {
    if(p->antalVagter>=MAX_VAGTER || v.dag<0 || v.dag>=DAGE || v.start<0 || v.slut>24 || v.start>=v.slut || v.rolle<KOK || v.rolle>OPVASKER || v.minAlder<0) return 0;
    v.medarbejderId=0;
    p->vagter[p->antalVagter++]=v; return 1;
}
int tildelteTimer(const Projekt *p,int id) {
    int timer=0;
    for(int i=0;i<p->antalVagter;i++) if(p->vagter[i].medarbejderId==id) timer+=p->vagter[i].slut-p->vagter[i].start;
    return timer;
}
void nulstilVagtplan(Projekt *p) { for(int i=0;i<p->antalVagter;i++) p->vagter[i].medarbejderId=0; }
void visVagtplan(const Projekt *p) {
    const char *dage[]={"Mandag","Tirsdag","Onsdag","Torsdag","Fredag","Lørdag","Søndag"};
    for(int d=0;d<DAGE;d++) for(int i=0;i<p->antalVagter;i++) {
        const Vagt *v=&p->vagter[i]; if(v->dag!=d) continue;
        int m=findMedarbejder(p,v->medarbejderId);
        printf("Vagt %d: %s %02d-%02d %s: %s\n",i+1,dage[d],v->start,v->slut,rolleNavn(v->rolle),m<0?"UBESAT":p->medarbejdere[m].navn);
    }
}

int tildelMedarbejder(Projekt *p, int nummer, int id) {
    int m = findMedarbejder(p, id);
    if (!kanTildeles(p, nummer - 1, m)) return 0;
    p->vagter[nummer - 1].medarbejderId = id;
    return 1;
}

int fjernMedarbejderFraVagt(Projekt *p, int nummer) {
    if (nummer < 1 || nummer > p->antalVagter) return 0;
    p->vagter[nummer - 1].medarbejderId = 0;
    return 1;
}
