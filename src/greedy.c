#include "greedy.h"
#include "constraints.h"
#include "fairness.h"
#include "schedule.h"
void greedy(Projekt *p) {
    nulstilVagtplan(p);
    int behandlet[MAX_VAGTER]={0};
    for(int k=0;k<p->antalVagter;k++) {
        int vi=-1, mindst=MAX_MEDARBEJDERE+1;
        /* Behandl først vagten med færrest mulige medarbejdere. */
        for(int i=0;i<p->antalVagter;i++) if(!behandlet[i]) {
            int antal=0; for(int m=0;m<p->antalMedarbejdere;m++) antal+=kanTildeles(p,i,m);
            if(antal<mindst) { mindst=antal; vi=i; }
        }
        behandlet[vi]=1;
        int bedst=0; double score=0;
        for(int m=0;m<p->antalMedarbejdere;m++) if(kanTildeles(p,vi,m)) {
            p->vagter[vi].medarbejderId=p->medarbejdere[m].id;
            double s=fairness(p);
            if(!bedst || s<score) { bedst=p->medarbejdere[m].id; score=s; }
            p->vagter[vi].medarbejderId=0;
        }
        p->vagter[vi].medarbejderId=bedst;
    }
}
