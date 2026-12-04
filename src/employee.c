#include <stdio.h>
#include "employee.h"
#include "schedule.h"

// Find medarbejderens placering i arrayet.
int findMedarbejder(Projekt *p, int id) {
    for (int i = 0; i < p->antalMedarbejdere; i++) {
        if (p->medarbejdere[i].id == id) {
            return i;
        }
    }

    return -1;
}

int tilfoejMedarbejder(Projekt *p, Medarbejder m) {
    if (p->antalMedarbejdere >= MAX_MEDARBEJDERE) {
        return 0;
    }

    if (m.id <= 0 || findMedarbejder(p, m.id) != -1) {
        return 0;
    }

    if (m.alder < 13 || m.rolle < KOK || m.rolle > OPVASKER) {
        return 0;
    }

    if (m.oenskedeTimer < 0 || m.maxTimer < m.oenskedeTimer || m.maxTimer > 168) {
        return 0;
    }

    p->medarbejdere[p->antalMedarbejdere] = m;
    p->antalMedarbejdere++;

    return 1;
}

char *rolleNavn(int rolle) {
    switch (rolle) {
        case KOK:
            return "Kok";

        case TJENER:
            return "Tjener";

        case OPVASKER:
            return "Opvasker";

        default:
            return "Ukendt";
    }
}

void visMedarbejdere(Projekt *p) {
    for (int i = 0; i < p->antalMedarbejdere; i++) {
        Medarbejder m = p->medarbejdere[i];

        printf("\nID: %d\n", m.id);
        printf("Navn: %s\n", m.navn);
        printf("Alder: %d\n", m.alder);
        printf("Rolle: %s\n", rolleNavn(m.rolle));
        printf("Ønskede timer: %d\n", m.oenskedeTimer);
        printf("Maksimale timer: %d\n", m.maxTimer);
        printf("Tildelte timer: %d\n", tildelteTimer(p, m.id));
    }
}

int sletMedarbejder(Projekt *p, int id) {
    int index = findMedarbejder(p, id);

    if (index == -1) {
        return 0;
    }

    // Fjern medarbejderen fra alle vagter.
    for (int i = 0; i < p->antalVagter; i++) {
        if (p->vagter[i].medarbejderId == id) {
            p->vagter[i].medarbejderId = 0;
        }
    }

    // Flyt de efterfølgende medarbejdere en plads tilbage.
    for (int i = index; i < p->antalMedarbejdere - 1; i++) {
        p->medarbejdere[i] = p->medarbejdere[i + 1];
    }

    p->antalMedarbejdere--;

    return 1;
}
