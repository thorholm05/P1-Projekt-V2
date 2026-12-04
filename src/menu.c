#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "employee.h"
#include "schedule.h"
#include "constraints.h"
#include "fairness.h"
#include "greedy.h"
#include "local_search.h"
#include "file_handler.h"

static void linje(const char *tekst,char *s,int n) {
    printf("%s",tekst); fflush(stdout);
    if(!fgets(s,n,stdin)) exit(0);
    if(!strchr(s,'\n')) { int c; while((c=getchar())!='\n' && c!=EOF) {} }
    s[strcspn(s,"\r\n")]=0;
}
static int tal(const char *tekst,int min,int max) {
    char s[100], ekstra; int n;
    for(;;) { linje(tekst,s,sizeof s); if(sscanf(s,"%d %c",&n,&ekstra)==1 && n>=min && n<=max) return n; printf("Vælg et tal fra %d til %d.\n",min,max); }
}
static Rolle vaelgRolle(void) { return (Rolle)tal("1. Kok  2. Tjener  3. Opvasker: ",1,3); }
static void oplysninger(Medarbejder *m) {
    do { linje("Navn: ",m->navn,sizeof m->navn); } while(!m->navn[0]);
    m->alder=tal("Alder: ",13,120); m->rolle=vaelgRolle();
    m->maxTimer=tal("Maksimale timer pr. uge: ",0,168);
    m->oenskedeTimer=tal("Ønskede timer: ",0,m->maxTimer);
    for(int d=0;d<DAGE;d++) {
        printf("Dag %d (1=mandag, 7=søndag)\n",d+1);
        int start=tal("Tilgængelig fra (0-24, 24 = fri): ",0,24);
        int slut=start==24?24:tal("Tilgængelig til: ",start+1,24);
        for(int h=0;h<24;h++) m->tilgaengelig[d][h]=h>=start && h<slut;
    }
}
static void gemAktuel(const Projekt *p) { if(!gemProjekt(p,"aktuel.txt")) puts("Kunne ikke gemme aktuel.txt"); }
static void medarbejderMenu(Projekt *p) {
    for(;;) {
        puts("\nMedarbejder\n1. Opret medarbejder\n2. Rediger medarbejder\n3. Information om medarbejdere\n0. Tilbage");
        int valg=tal("Indtast valg: ",0,3);
        if(!valg) return;
        if(valg==1) {
            Medarbejder m={0}; m.id=tal("ID: ",1,1000000);
            if(findMedarbejder(p,m.id)>=0 || p->antalMedarbejdere>=MAX_MEDARBEJDERE) { puts("ID findes allerede, eller listen er fuld."); continue; }
            oplysninger(&m);
            if(tilfoejMedarbejder(p,m)) gemAktuel(p); else puts("Ugyldig medarbejder.");
        } else if(valg==2) {
            int i=findMedarbejder(p,tal("ID: ",1,1000000));
            if(i<0) { puts("Medarbejderen findes ikke."); continue; }
            Medarbejder m=p->medarbejdere[i]; oplysninger(&m); p->medarbejdere[i]=m;
            if(!gyldigVagtplan(p)) { nulstilVagtplan(p); puts("Tildelinger nulstillet, generer vagtplanen igen."); }
            gemAktuel(p);
        } else visMedarbejdere(p);
    }
}
static void vagtplanMenu(Projekt *p) {
    for(;;) {
        puts("\nVagtplan\n1. Se gammel vagtplan\n2. Se aktuel vagtplan\n3. Offentliggør vagtplan\n4. Autogenerer vagtplan\n5. Opret vagt\n6. Nulstil alle vagter\n0. Tilbage");
        int valg=tal("Indtast valg: ",0,6);
        if(!valg) return;
        if(valg==1) {
            Projekt gammel={0}; char fil[150]; linje("Filnavn: ",fil,sizeof fil);
            if(indlaesProjekt(&gammel,fil)) visVagtplan(&gammel); else puts("Kunne ikke indlæse filen.");
        } else if(valg==2) { visVagtplan(p); printf("Ubesatte vagter: %d\nFairness-score (lavere er bedre): %.4f\n",ubesatteVagter(p),fairness(p)); }
        else if(valg==3) {
            if(!p->antalVagter || ubesatteVagter(p) || !gyldigVagtplan(p)) { puts("Vagtplanen er ikke komplet og gyldig."); continue; }
            char fil[150]; linje("Arkivfil (fx uge49.txt): ",fil,sizeof fil);
            if(strcmp(fil,"aktuel.txt")==0) { puts("Vælg et andet filnavn."); continue; }
            FILE *eksisterende=fopen(fil,"r"); if(eksisterende) { fclose(eksisterende); puts("Filen findes allerede."); continue; }
            puts(gemProjekt(p,fil)?"Vagtplan offentliggjort lokalt.":"Kunne ikke gemme.");
        } else if(valg==4) {
            greedy(p); localSearch(p); gemAktuel(p); visVagtplan(p);
            printf("Ubesatte vagter: %d\nFairness-score: %.4f\n",ubesatteVagter(p),fairness(p));
        } else if(valg==5) {
            Vagt v={0}; v.dag=tal("Dag (1-7): ",1,7)-1; v.start=tal("Starttime: ",0,23); v.slut=tal("Sluttime: ",v.start+1,24); v.rolle=vaelgRolle(); v.minAlder=tal("Minimumsalder (0 = ingen): ",0,120);
            if(tilfoejVagt(p,v)) gemAktuel(p); else puts("Kunne ikke oprette vagt.");
        } else if(tal("Slet alle vagter? (1=ja, 0=nej): ",0,1)) { p->antalVagter=0; gemAktuel(p); }
    }
}
void hovedMenu(void) {
    Projekt p={0};
    if(indlaesProjekt(&p,"aktuel.txt")) puts("Tidligere data indlæst.");
    for(;;) {
        puts("\n=======Menu=======\n1. Vagtplan\n2. Medarbejder\n0. Afslut program");
        int valg=tal("Indtast valg: ",0,2);
        if(!valg) return;
        if(valg==1) vagtplanMenu(&p); else medarbejderMenu(&p);
    }
}
