#include "greedy.h"
#include "constraints.h"
#include "fairness.h"
#include "schedule.h"

// Find den ubehandlede vagt med færrest mulige medarbejdere.
int findNaesteVagt(Projekt *p, int behandlet[]) {
    int valgt = -1;
    int mindst = MAX_MEDARBEJDERE + 1;

    for (int i = 0; i < p->antalVagter; i++) {
        if (behandlet[i] == 0) {
            int antal = 0;

            for (int j = 0; j < p->antalMedarbejdere; j++) {
                if (kanTildeles(p, i, j) == 1) {
                    antal++;
                }
            }

            if (antal < mindst) {
                mindst = antal;
                valgt = i;
            }
        }
    }

    return valgt;
}

// Prøv hver mulig medarbejder og vælg den laveste score.
int findBedsteMedarbejder(Projekt *p, int vagtIndex) {
    int bedsteId = 0;
    double bedsteScore = 0;

    for (int i = 0; i < p->antalMedarbejdere; i++) {
        if (kanTildeles(p, vagtIndex, i) == 1) {
            int id = p->medarbejdere[i].id;

            p->vagter[vagtIndex].medarbejderId = id;
            double score = fairness(p);

            if (bedsteId == 0 || score < bedsteScore) {
                bedsteId = id;
                bedsteScore = score;
            }

            // Fjern prøvetildelingen før næste medarbejder.
            p->vagter[vagtIndex].medarbejderId = 0;
        }
    }

    return bedsteId;
}

void greedy(Projekt *p) {
    nulstilVagtplan(p);
    int behandlet[MAX_VAGTER] = {0};

    for (int i = 0; i < p->antalVagter; i++) {
        int vagtIndex = findNaesteVagt(p, behandlet);
        int id = findBedsteMedarbejder(p, vagtIndex);

        p->vagter[vagtIndex].medarbejderId = id;
        behandlet[vagtIndex] = 1;
    }
}
