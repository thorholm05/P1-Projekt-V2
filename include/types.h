#ifndef TYPES_H
#define TYPES_H
#define MAX_MEDARBEJDERE 100
#define MAX_VAGTER 200
#define DAGE 7

// Arbejdsroller
#define KOK 1
#define TJENER 2
#define OPVASKER 3

typedef struct {
    int id;
    char navn[80];
    int alder;
    int rolle;
    int oenskedeTimer;
    int maxTimer;
    int tilgaengelig[DAGE][24];
} Medarbejder;
typedef struct {
    int dag;
    int start;
    int slut;
    int rolle;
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
