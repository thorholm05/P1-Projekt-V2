#include "fairness.h"
#include "schedule.h"
double afvigelse(int oenskede,int tildelte) {
    if(oenskede==0) return tildelte; /* absolut afvigelse ved nul ønskede timer */
    double a=(double)(tildelte-oenskede)/oenskede;
    return a<0?-a:a;
}
double fairness(const Projekt *p) {
    double sum=0;
    for(int i=0;i<p->antalMedarbejdere;i++) {
        const Medarbejder *m=&p->medarbejdere[i];
        double a=afvigelse(m->oenskedeTimer,tildelteTimer(p,m->id));
        sum+=m->oenskedeTimer==0?a:a*a;
    }
    return sum;
}
int ubesatteVagter(const Projekt *p) { int n=0; for(int i=0;i<p->antalVagter;i++) if(!p->vagter[i].medarbejderId) n++; return n; }
