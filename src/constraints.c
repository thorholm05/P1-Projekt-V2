#include "constraints.h"
#include "employee.h"
#include "schedule.h"

// Returnerer 1 hvis medarbejderen må få vagten, ellers 0.
int kanTildeles(Projekt *p, int vagtIndex, int medarbejderIndex) {
    if (vagtIndex < 0 || vagtIndex >= p->antalVagter) {
        return 0;
    }

    if (medarbejderIndex < 0 || medarbejderIndex >= p->antalMedarbejdere) {
        return 0;
    }

    Vagt v = p->vagter[vagtIndex];
    Medarbejder m = p->medarbejdere[medarbejderIndex];

    // Rolle og alder.
    if (m.rolle != v.rolle) {
        return 0;
    }

    if (m.alder < v.minAlder) {
        return 0;
    }

    // Medarbejderen skal være tilgængelig i hele vagten.
    for (int h = v.start; h < v.slut; h++) {
        if (m.tilgaengelig[v.dag][h] == 0) {
            return 0;
        }
    }

    int timer = tildelteTimer(p, m.id);

    if (v.medarbejderId != m.id) {
        timer = timer + v.slut - v.start;
    }

    if (timer > m.maxTimer) {
        return 0;
    }

    // Sammenlign med medarbejderens øvrige vagter.
    for (int i = 0; i < p->antalVagter; i++) {
        Vagt anden = p->vagter[i];

        if (i != vagtIndex && anden.medarbejderId == m.id) {
            int start1 = v.dag * 24 + v.start;
            int slut1 = v.dag * 24 + v.slut;
            int start2 = anden.dag * 24 + anden.start;
            int slut2 = anden.dag * 24 + anden.slut;

            if (start1 < slut2 && start2 < slut1) {
                return 0;
            }

            // Forenklet hvilekontrol mellem forskellige dage.
            if (v.dag != anden.dag) {
                int hvile;

                if (start1 >= slut2) {
                    hvile = start1 - slut2;
                } else {
                    hvile = start2 - slut1;
                }

                if (hvile < 11) {
                    return 0;
                }
            }
        }
    }

    return 1;
}

int gyldigVagtplan(Projekt *p) {
    for (int i = 0; i < p->antalVagter; i++) {
        int id = p->vagter[i].medarbejderId;

        if (id != 0) {
            int index = findMedarbejder(p, id);

            if (kanTildeles(p, i, index) == 0) {
                return 0;
            }
        }
    }

    return 1;
}
