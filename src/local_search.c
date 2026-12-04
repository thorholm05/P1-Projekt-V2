#include "local_search.h"
#include "constraints.h"
#include "fairness.h"
static int bedre(const Projekt *p,int ubesat,double score) {
    int n=ubesatteVagter(p);
    return gyldigVagtplan(p) && (n<ubesat || (n==ubesat && fairness(p)<score-0.00000001));
}
void localSearch(Projekt *p) {
    for(int r=0;r<100;r++) {
        int forbedret=0;
        for(int i=0;i<p->antalVagter && !forbedret;i++) {
            int gammel=p->vagter[i].medarbejderId,n=ubesatteVagter(p); double score=fairness(p);
            for(int m=0;m<p->antalMedarbejdere;m++) {
                p->vagter[i].medarbejderId=p->medarbejdere[m].id;
                if(bedre(p,n,score)) { forbedret=1; break; }
                p->vagter[i].medarbejderId=gammel;
            }
        }
        for(int i=0;i<p->antalVagter && !forbedret;i++) for(int j=i+1;j<p->antalVagter && !forbedret;j++) {
            int a=p->vagter[i].medarbejderId,b=p->vagter[j].medarbejderId,n=ubesatteVagter(p); double score=fairness(p);
            if(a==b) continue;
            p->vagter[i].medarbejderId=b; p->vagter[j].medarbejderId=a;
            if(bedre(p,n,score)) forbedret=1;
            else { p->vagter[i].medarbejderId=a; p->vagter[j].medarbejderId=b; }
        }
        if(!forbedret) break;
    }
}
