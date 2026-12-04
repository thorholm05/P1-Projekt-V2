#include <stdio.h>
#include "file_handler.h"
#include "employee.h"
#include "schedule.h"
#include "constraints.h"
int gemProjekt(const Projekt *p,const char *filnavn) {
    FILE *f=fopen(filnavn,"w"); if(!f) return 0;
    fprintf(f,"P1V1\n%d %d\n",p->antalMedarbejdere,p->antalVagter);
    for(int i=0;i<p->antalMedarbejdere;i++) {
        const Medarbejder *m=&p->medarbejdere[i];
        fprintf(f,"%d %d %d %d %d\n%s\n",m->id,m->alder,m->rolle,m->oenskedeTimer,m->maxTimer,m->navn);
        for(int d=0;d<DAGE;d++) { for(int h=0;h<24;h++) fprintf(f,"%d",m->tilgaengelig[d][h]); fputc('\n',f); }
    }
    for(int i=0;i<p->antalVagter;i++) { const Vagt *v=&p->vagter[i]; fprintf(f,"%d %d %d %d %d %d\n",v->dag,v->start,v->slut,v->rolle,v->minAlder,v->medarbejderId); }
    int ok=!ferror(f); return fclose(f)==0 && ok;
}
int indlaesProjekt(Projekt *p,const char *filnavn) {
    FILE *f=fopen(filnavn,"r"); if(!f) return 0;
    Projekt temp={0}; int nm,nv,rolle; char magic[6];
    if(fscanf(f,"%5s%d%d",magic,&nm,&nv)!=3 || magic[0]!='P' || magic[1]!='1' || magic[2]!='V' || magic[3]!='1' || magic[4]!=0 || nm<0 || nm>MAX_MEDARBEJDERE || nv<0 || nv>MAX_VAGTER) goto fejl;
    for(int i=0;i<nm;i++) {
        Medarbejder m={0};
        if(fscanf(f,"%d%d%d%d%d",&m.id,&m.alder,&rolle,&m.oenskedeTimer,&m.maxTimer)!=5 || fscanf(f," %79[^\n]",m.navn)!=1) goto fejl;
        m.rolle=(Rolle)rolle;
        for(int d=0;d<DAGE;d++) for(int h=0;h<24;h++) { int a; if(fscanf(f,"%1d",&a)!=1 || a>1 || a<0) goto fejl; m.tilgaengelig[d][h]=a; }
        if(!tilfoejMedarbejder(&temp,m)) goto fejl;
    }
    for(int i=0;i<nv;i++) {
        Vagt v={0}; int id;
        if(fscanf(f,"%d%d%d%d%d%d",&v.dag,&v.start,&v.slut,&rolle,&v.minAlder,&id)!=6) goto fejl;
        v.rolle=(Rolle)rolle; if(!tilfoejVagt(&temp,v)) goto fejl;
        temp.vagter[i].medarbejderId=id;
    }
    if(!gyldigVagtplan(&temp)) goto fejl;
    fclose(f); *p=temp; return 1;
fejl: fclose(f); return 0;
}
