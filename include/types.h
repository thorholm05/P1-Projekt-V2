#ifndef TYPES_H
#define TYPES_H
#define MAX_MEDARBEJDERE 100
#define MAX_VAGTER 200
#define DAGE 7

typedef enum {
    KOK = 1,
    TJENER,
    OPVASKER
} Rolle;

typedef struct {
    int id;
    char navn[80];
    int alder;
    Rolle rolle;
    int oenskedeTimer;
    int maxTimer;
    int tilgaengelig[DAGE][24];
} Medarbejder;
typedef struct {
    int dag;
    int start;
    int slut;
    Rolle rolle;
    int minAlder;
    int medarbejderId; /* 0 betyder ubesat */
} Vagt;
typedef struct {
    Medarbejder medarbejdere[MAX_MEDARBEJDERE];
    int antalMedarbejdere;
    Vagt vagter[MAX_VAGTER];
    int antalVagter;
} Projekt;
#endif
