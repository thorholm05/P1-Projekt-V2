#include <stdio.h>
#include <string.h>
#include "file_handler.h"
#include "employee.h"
#include "schedule.h"
#include "constraints.h"

int gemProjekt(Projekt *p, char *filnavn) {
    FILE *fil = fopen(filnavn, "w");

    if (fil == NULL) {
        return 0;
    }

    fprintf(fil, "P1V1\n");
    fprintf(fil, "%d %d\n", p->antalMedarbejdere, p->antalVagter);

    // Gem alle medarbejdere.
    for (int i = 0; i < p->antalMedarbejdere; i++) {
        Medarbejder m = p->medarbejdere[i];
        fprintf(fil, "%d %d %d %d %d\n", m.id, m.alder, m.rolle,
                m.oenskedeTimer, m.maxTimer);
        fprintf(fil, "%s\n", m.navn);

        for (int d = 0; d < DAGE; d++) {
            for (int h = 0; h < 24; h++) {
                fprintf(fil, "%d", m.tilgaengelig[d][h]);
            }
            fprintf(fil, "\n");
        }
    }

    // Gem alle vagter.
    for (int i = 0; i < p->antalVagter; i++) {
        Vagt v = p->vagter[i];
        fprintf(fil, "%d %d %d %d %d %d\n", v.dag, v.start, v.slut,
                v.rolle, v.minAlder, v.medarbejderId);
    }

    int fejl = ferror(fil);
    int lukket = fclose(fil);

    if (fejl != 0 || lukket != 0) {
        return 0;
    }

    return 1;
}

int laesMedarbejdere(FILE *fil, Projekt *p, int antal) {
    for (int i = 0; i < antal; i++) {
        Medarbejder m = {0};
        int rolle;

        if (fscanf(fil, "%d%d%d%d%d", &m.id, &m.alder, &rolle,
                   &m.oenskedeTimer, &m.maxTimer) != 5) {
            return 0;
        }

        if (fscanf(fil, " %79[^\n]", m.navn) != 1) {
            return 0;
        }

        m.rolle = (Rolle)rolle;

        for (int d = 0; d < DAGE; d++) {
            for (int h = 0; h < 24; h++) {
                int a;

                if (fscanf(fil, "%1d", &a) != 1 || a < 0 || a > 1) {
                    return 0;
                }

                m.tilgaengelig[d][h] = a;
            }
        }

        if (tilfoejMedarbejder(p, m) == 0) {
            return 0;
        }
    }

    return 1;
}

int laesVagter(FILE *fil, Projekt *p, int antal) {
    for (int i = 0; i < antal; i++) {
        Vagt v = {0};
        int rolle;
        int id;

        if (fscanf(fil, "%d%d%d%d%d%d", &v.dag, &v.start, &v.slut,
                   &rolle, &v.minAlder, &id) != 6) {
            return 0;
        }

        v.rolle = (Rolle)rolle;

        if (tilfoejVagt(p, v) == 0) {
            return 0;
        }

        p->vagter[i].medarbejderId = id;
    }

    return 1;
}

int indlaesProjekt(Projekt *p, char *filnavn) {
    FILE *fil = fopen(filnavn, "r");

    if (fil == NULL) {
        return 0;
    }

    Projekt temp = {0};
    char format[6];
    int antalMedarbejdere;
    int antalVagter;

    if (fscanf(fil, "%5s%d%d", format, &antalMedarbejdere, &antalVagter) != 3) {
        fclose(fil);
        return 0;
    }

    if (strcmp(format, "P1V1") != 0 ||
        antalMedarbejdere < 0 || antalMedarbejdere > MAX_MEDARBEJDERE ||
        antalVagter < 0 || antalVagter > MAX_VAGTER) {
        fclose(fil);
        return 0;
    }

    if (laesMedarbejdere(fil, &temp, antalMedarbejdere) == 0 ||
        laesVagter(fil, &temp, antalVagter) == 0) {
        fclose(fil);
        return 0;
    }

    fclose(fil);

    if (gyldigVagtplan(&temp) == 0) {
        return 0;
    }

    // Først når hele filen er læst korrekt, erstattes projektet.
    *p = temp;
    return 1;
}
