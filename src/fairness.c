#include "fairness.h"
#include "schedule.h"

// Beregner den enkelte medarbejders afvigelse.
double afvigelse(int oenskede, int tildelte) {
    if (oenskede == 0) {
        return tildelte;
    }

    double a = (double)(tildelte - oenskede) / oenskede;

    if (a < 0) {
        a = -a;
    }

    return a;
}

// Samlet score for alle medarbejdere.
double fairness(Projekt *p) {
    double sum = 0;

    for (int i = 0; i < p->antalMedarbejdere; i++) {
        Medarbejder m = p->medarbejdere[i];
        int timer = tildelteTimer(p, m.id);
        double a = afvigelse(m.oenskedeTimer, timer);

        if (m.oenskedeTimer == 0) {
            sum = sum + a;
        } else {
            sum = sum + a * a;
        }
    }

    return sum;
}

int ubesatteVagter(Projekt *p) {
    int antal = 0;

    for (int i = 0; i < p->antalVagter; i++) {
        if (p->vagter[i].medarbejderId == 0) {
            antal++;
        }
    }

    return antal;
}
