#include "local_search.h"
#include "constraints.h"
#include "fairness.h"

// En ændring skal være gyldig og forbedre planen.
int bedre(Projekt *p, int gamleUbesatte, double gammelScore) {
    if (gyldigVagtplan(p) == 0) {
        return 0;
    }

    int nyeUbesatte = ubesatteVagter(p);
    double nyScore = fairness(p);

    if (nyeUbesatte < gamleUbesatte) {
        return 1;
    }

    if (nyeUbesatte == gamleUbesatte && nyScore < gammelScore - 0.00000001) {
        return 1;
    }

    return 0;
}

// Prøv at give en vagt til en anden medarbejder.
int flytVagt(Projekt *p) {
    int gamleUbesatte = ubesatteVagter(p);
    double gammelScore = fairness(p);

    for (int i = 0; i < p->antalVagter; i++) {
        int gammeltId = p->vagter[i].medarbejderId;

        for (int j = 0; j < p->antalMedarbejdere; j++) {
            p->vagter[i].medarbejderId = p->medarbejdere[j].id;

            if (bedre(p, gamleUbesatte, gammelScore) == 1) {
                return 1;
            }

            p->vagter[i].medarbejderId = gammeltId;
        }
    }

    return 0;
}

// Prøv at bytte medarbejderne på to vagter.
int bytVagter(Projekt *p) {
    int gamleUbesatte = ubesatteVagter(p);
    double gammelScore = fairness(p);

    for (int i = 0; i < p->antalVagter; i++) {
        for (int j = i + 1; j < p->antalVagter; j++) {
            int id1 = p->vagter[i].medarbejderId;
            int id2 = p->vagter[j].medarbejderId;

            if (id1 != id2) {
                p->vagter[i].medarbejderId = id2;
                p->vagter[j].medarbejderId = id1;

                if (bedre(p, gamleUbesatte, gammelScore) == 1) {
                    return 1;
                }

                // Fortryd byttet, hvis det ikke forbedrer planen.
                p->vagter[i].medarbejderId = id1;
                p->vagter[j].medarbejderId = id2;
            }
        }
    }

    return 0;
}

void localSearch(Projekt *p) {
    for (int i = 0; i < 100; i++) {
        int forbedret = flytVagt(p);

        if (forbedret == 0) {
            forbedret = bytVagter(p);
        }

        if (forbedret == 0) {
            break;
        }
    }
}
