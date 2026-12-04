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

void linje(char *tekst,char *s,int n) {
    printf("%s",tekst); fflush(stdout);
    if(!fgets(s,n,stdin)) exit(0);
    if(!strchr(s,'\n')) { int c; while((c=getchar())!='\n' && c!=EOF) {} }
    s[strcspn(s,"\r\n")]=0;
}
int tal(char *tekst,int min,int max) {
    char s[100], ekstra; int n;
    for(;;) { linje(tekst,s,sizeof s); if(sscanf(s,"%d %c",&n,&ekstra)==1 && n>=min && n<=max) return n; printf("Vælg et tal fra %d til %d.\n",min,max); }
}
Rolle vaelgRolle(void) { return (Rolle)tal("1. Kok  2. Tjener  3. Opvasker: ",1,3); }
void indtastTilgaengelighed(Medarbejder *m) {
    for(int d=0;d<DAGE;d++) {
        printf("Dag %d (1=mandag, 7=søndag)\n",d+1);
        int start=tal("Tilgængelig fra (0-24, 24 = fri): ",0,24);
        int slut=start==24?24:tal("Tilgængelig til: ",start+1,24);
        for(int h=0;h<24;h++) m->tilgaengelig[d][h]=h>=start && h<slut;
    }
}

void oplysninger(Medarbejder *m) {
    do { linje("Navn: ",m->navn,sizeof m->navn); } while(!m->navn[0]);
    m->alder=tal("Alder: ",13,120); m->rolle=vaelgRolle();
    m->maxTimer=tal("Maksimale timer pr. uge: ",0,168);
    m->oenskedeTimer=tal("Ønskede timer: ",0,m->maxTimer);
    indtastTilgaengelighed(m);
}
void gemAktuel(Projekt *p) { if(!gemProjekt(p,"aktuel.txt")) printf("Kunne ikke gemme aktuel.txt\n"); }

void redigerInformation(Projekt *p, int index) {
    Medarbejder *m = &p->medarbejdere[index];
    int valg;
    do {
        printf("\nVælg information\n1. Navn\n2. Alder\n3. Rolle\n4. Ønskede timer\n5. Maksimale timer\n6. Tilgængelighed\n0. Tilbage\n");
        valg = tal("Indtast valg: ", 0, 6);
        switch (valg) {
            case 1:
                do { linje("Nyt navn: ", m->navn, sizeof m->navn); } while (!m->navn[0]);
                break;

            case 2:
                m->alder = tal("Ny alder: ", 13, 120);
                break;

            case 3:
                m->rolle = vaelgRolle();
                break;

            case 4:
                m->oenskedeTimer = tal("Ønskede timer: ", 0, m->maxTimer);
                break;

            case 5:
                m->maxTimer = tal("Maksimale timer: ", m->oenskedeTimer, 168);
                break;

            case 6:
                indtastTilgaengelighed(m);
                break;

            case 0:
                break;

            default:
                printf("Ugyldigt valg\n");
                break;
        }
        if (valg != 0) {
            for (int i = 0; i < p->antalVagter; i++) {
                if (p->vagter[i].medarbejderId == m->id && !kanTildeles(p, i, index)) {
                    p->vagter[i].medarbejderId = 0;
                    printf("Vagt %d er ikke længere tildelt.\n", i + 1);
                }
            }
            gemAktuel(p);
        }
    } while (valg != 0);
}

void redigerMedarbejderMenu(Projekt *p) {
    if (p->antalMedarbejdere == 0) { printf("Ingen medarbejdere.\n"); return; }
    visMedarbejdere(p);
    int id = tal("Medarbejder-ID (0 = tilbage): ", 0, 1000000);
    if (id == 0) return;
    int index = findMedarbejder(p, id);
    if (index < 0) { printf("Medarbejderen findes ikke.\n"); return; }
    printf("\n1. Rediger information\n2. Slet medarbejder\n0. Tilbage\n");
    int valg = tal("Indtast valg: ", 0, 2);
    if (valg == 1) redigerInformation(p, index);
    if (valg == 2 && tal("Bekræft sletning (1 = ja, 0 = nej): ", 0, 1)) {
        sletMedarbejder(p, id);
        gemAktuel(p);
        printf("Medarbejder slettet.\n");
    }
}

void medarbejderMenu(Projekt *p) {
    int valg;
    do {
        printf("\nMedarbejder\n1. Opret medarbejder\n2. Rediger medarbejder\n3. Information om medarbejdere\n0. Tilbage\n");
        valg = tal("Indtast valg: ", 0, 3);
        switch (valg) {
            case 1: {
                Medarbejder m = {0};
                m.id = tal("ID: ", 1, 1000000);
                if (findMedarbejder(p, m.id) >= 0 || p->antalMedarbejdere >= MAX_MEDARBEJDERE) {
                    printf("ID findes allerede, eller listen er fuld.\n");
                    break;
                }
                oplysninger(&m);
                if (tilfoejMedarbejder(p, m)) gemAktuel(p);
                else printf("Ugyldig medarbejder.\n");
                break;
            }

            case 2:
                redigerMedarbejderMenu(p);
                break;

            case 3:
                visMedarbejdere(p);
                break;

            case 0:
                break;

            default:
                printf("Ugyldigt valg\n");
                break;
        }
    } while (valg != 0);
}

void seGammelVagtplan(void) {
    Projekt gammel = {0};
    char fil[40];
    int uge = tal("Vælg ugenummer (1-53): ", 1, 53);
    sprintf(fil, "uge%02d.txt", uge);
    if (indlaesProjekt(&gammel, fil)) visVagtplan(&gammel);
    else printf("Ingen gemt vagtplan for denne uge.\n");
}

void offentliggoerVagtplan(Projekt *p) {
    if (!p->antalVagter || ubesatteVagter(p) || !gyldigVagtplan(p)) {
        printf("Vagtplanen er ikke komplet og gyldig.\n");
        return;
    }
    char fil[40];
    int uge = tal("Indtast ugenummer (1-53): ", 1, 53);
    sprintf(fil, "uge%02d.txt", uge);
    FILE *f = fopen(fil, "r");
    if (f != NULL) {
        fclose(f);
        if (!tal("Ugen findes allerede. Overskriv? (1 = ja, 0 = nej): ", 0, 1)) return;
    }
    if (gemProjekt(p, fil)) printf("Vagtplan offentliggjort lokalt i %s.\n", fil);
    else printf("Kunne ikke gemme vagtplanen.\n");
}

void redigerVagt(Projekt *p) {
    if (p->antalVagter == 0) return;
    int nummer = tal("Indtast vagtnummer (0 = tilbage): ", 0, p->antalVagter);
    if (nummer == 0) return;
    printf("\n1. Tildel til medarbejder\n2. Fjern medarbejder fra vagt\n0. Tilbage\n");
    int valg = tal("Indtast valg: ", 0, 2);
    if (valg == 1) {
        visMedarbejdere(p);
        int id = tal("Medarbejder-ID: ", 1, 1000000);
        if (tildelMedarbejder(p, nummer, id)) {
            gemAktuel(p);
            printf("Medarbejderen er tildelt.\n");
        } else printf("Tildeling ikke mulig. Kontrollér begrænsninger.\n");
    } else if (valg == 2) {
        fjernMedarbejderFraVagt(p, nummer);
        gemAktuel(p);
        printf("Medarbejderen er fjernet fra vagten.\n");
    }
}

void seAktuelVagtplan(Projekt *p) {
    int valg;
    do {
        visVagtplan(p);
        printf("Ubesatte vagter: %d\nFairness-score: %.4f\n", ubesatteVagter(p), fairness(p));
        printf("\n1. Rediger vagt\n0. Tilbage\n");
        valg = tal("Indtast valg: ", 0, 1);
        if (valg == 1) redigerVagt(p);
    } while (valg != 0);
}

void opretVagter(Projekt *p) {
    int antal = tal("Antal vagter, der skal tilføjes: ", 0, MAX_VAGTER - p->antalVagter);
    for (int i = 0; i < antal; i++) {
        Vagt v = {0};
        printf("\nNy vagt %d\n", i + 1);
        v.dag = tal("Dag (1-7): ", 1, 7) - 1;
        v.start = tal("Starttime: ", 0, 23);
        v.slut = tal("Sluttime: ", v.start + 1, 24);
        v.rolle = vaelgRolle();
        v.minAlder = tal("Minimumsalder (0 = ingen): ", 0, 120);
        tilfoejVagt(p, v);
    }
    gemAktuel(p);
}

void autogenererVagtplan(Projekt *p) {
    if (p->antalMedarbejdere == 0) {
        printf("Opret medarbejdere før generering.\n");
        return;
    }
    if (p->antalVagter == 0) {
        printf("Indtast arbejdspladsens vagter før generering.\n");
        opretVagter(p);
    } else if (tal("Tilføj flere vagter før generering? (1 = ja, 0 = nej): ", 0, 1)) {
        opretVagter(p);
    }
    if (p->antalVagter == 0) return;
    greedy(p);
    localSearch(p);
    gemAktuel(p);
    visVagtplan(p);
    printf("Ubesatte vagter: %d\nFairness-score: %.4f\n", ubesatteVagter(p), fairness(p));
    if (tal("Offentliggør vagtplan? (1 = ja, 0 = nej): ", 0, 1))
        offentliggoerVagtplan(p);
}

void vagtplanMenu(Projekt *p) {
    int valg;
    do {
        printf("\nVagtplan\n1. Se gammel vagtplan\n2. Se aktuel vagtplan\n3. Offentliggør vagtplan\n4. Autogenerer vagtplan\n0. Tilbage\n");
        valg = tal("Indtast valg: ", 0, 4);
        switch (valg) {
            case 1:
                seGammelVagtplan();
                break;

            case 2:
                seAktuelVagtplan(p);
                break;

            case 3:
                offentliggoerVagtplan(p);
                break;

            case 4:
                autogenererVagtplan(p);
                break;

            case 0:
                break;

            default:
                printf("Ugyldigt valg\n");
                break;
        }
    } while (valg != 0);
}

void hovedMenu(void) {
    Projekt p = {0};
    if (indlaesProjekt(&p, "aktuel.txt")) printf("Tidligere data indlæst.\n");
    int valg;
    do {
        printf("\n=======Menu=======\n1. Vagtplan\n2. Medarbejder\n0. Afslut program\n");
        valg = tal("Indtast valg: ", 0, 2);
        switch (valg) {
            case 1:
                vagtplanMenu(&p);
                break;

            case 2:
                medarbejderMenu(&p);
                break;

            case 0:
                break;

            default:
                printf("Ugyldigt valg\n");
                break;
        }
    } while (valg != 0);
}
