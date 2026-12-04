#include <stdio.h>
#include "schedule.h"
#include "employee.h"
#include "constraints.h"

int tilfoejVagt(Projekt *p, Vagt v) {
    if (p->antalVagter >= MAX_VAGTER) {
        return 0;
    }

    if (v.dag < 0 || v.dag >= DAGE) {
        return 0;
    }

    if (v.start < 0 || v.slut > 24 || v.start >= v.slut) {
        return 0;
    }

    if (v.rolle < KOK || v.rolle > OPVASKER || v.minAlder < 0) {
        return 0;
    }

    v.medarbejderId = 0;
    p->vagter[p->antalVagter] = v;
    p->antalVagter++;

    return 1;
}

int tildelteTimer(Projekt *p, int id) {
    int timer = 0;

    for (int i = 0; i < p->antalVagter; i++) {
        Vagt v = p->vagter[i];

        if (v.medarbejderId == id) {
            timer = timer + v.slut - v.start;
        }
    }

    return timer;
}

void nulstilVagtplan(Projekt *p) {
    for (int i = 0; i < p->antalVagter; i++) {
        p->vagter[i].medarbejderId = 0;
    }
}

void visVagtplan(Projekt *p) {
    char dage[7][10] = {"Mandag", "Tirsdag", "Onsdag", "Torsdag", "Fredag", "Lørdag", "Søndag"};

    for (int d = 0; d < DAGE; d++) {
        for (int i = 0; i < p->antalVagter; i++) {
            Vagt v = p->vagter[i];

            if (v.dag == d) {
                printf("Vagt %d: %s %02d-%02d %s: ",
                       i + 1, dage[d], v.start, v.slut, rolleNavn(v.rolle));

                int index = findMedarbejder(p, v.medarbejderId);

                if (index == -1) {
                    printf("UBESAT\n");
                } else {
                    printf("%s\n", p->medarbejdere[index].navn);
                }
            }
        }
    }
}

int tildelMedarbejder(Projekt *p, int nummer, int id) {
    int index = findMedarbejder(p, id);

    if (kanTildeles(p, nummer - 1, index) == 0) {
        return 0;
    }

    p->vagter[nummer - 1].medarbejderId = id;
    return 1;
}

int fjernMedarbejderFraVagt(Projekt *p, int nummer) {
    if (nummer < 1 || nummer > p->antalVagter) {
        return 0;
    }

    p->vagter[nummer - 1].medarbejderId = 0;
    return 1;
}
