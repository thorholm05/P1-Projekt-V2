#include "fairness.h"
#include "schedule.h"

// Beregn medarbejderens bidrag til fairness-scoren.
double afvigelse(int oenskede, int tildelte) {
    if (oenskede == 0) {
        return tildelte;
    }

    double forskel = tildelte - oenskede;
    double relativAfvigelse = forskel / oenskede;

    return relativAfvigelse * relativAfvigelse;
}

double fairness(Projekt *p) {
    double sum = 0;

    for (int i = 0; i < p->antalMedarbejdere; i++) {
        Medarbejder m = p->medarbejdere[i];
        int timer = tildelteTimer(p, m.id);

        sum = sum + afvigelse(m.oenskedeTimer, timer);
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
