#include "constraints.h"
#include "employee.h"
#include "schedule.h"
int kanTildeles(const Projekt *p,int vi,int mi) {
    if(vi<0 || vi>=p->antalVagter || mi<0 || mi>=p->antalMedarbejdere) return 0;
    const Vagt *v=&p->vagter[vi]; const Medarbejder *m=&p->medarbejdere[mi];
    if(m->rolle!=v->rolle || m->alder<v->minAlder) return 0;
    for(int h=v->start;h<v->slut;h++) if(!m->tilgaengelig[v->dag][h]) return 0;
    int timer=tildelteTimer(p,m->id)+v->slut-v->start;
    if(v->medarbejderId==m->id) timer-=v->slut-v->start;
    if(timer>m->maxTimer) return 0;
    for(int i=0;i<p->antalVagter;i++) {
        const Vagt *a=&p->vagter[i]; if(i==vi || a->medarbejderId!=m->id) continue;
        int s1=v->dag*24+v->start,e1=v->dag*24+v->slut,s2=a->dag*24+a->start,e2=a->dag*24+a->slut;
        if(s1<e2 && s2<e1) return 0;
        /* Mindst 11 timers hvile mellem vagter på forskellige dage. */
        if(v->dag!=a->dag && (s1>=e2?s1-e2:s2-e1)<11) return 0;
    }
    return 1;
}
int gyldigVagtplan(const Projekt *p) {
    for(int i=0;i<p->antalVagter;i++) if(p->vagter[i].medarbejderId!=0 && !kanTildeles(p,i,findMedarbejder(p,p->vagter[i].medarbejderId))) return 0;
    return 1;
}
