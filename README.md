# P1 - Vagtplanlægning
Eksempel på et samlet C17-projekt til AAU P1. Åbn mappen i CLion eller byg med `cmake -S . -B build` og `cmake --build build`.

## Brug
Opret medarbejdere med rolle, ønskede og maksimale timer samt tilgængelighed. Opret en vagt pr. nødvendig medarbejder og rolle. Vælg Autogenerer vagtplan. Aktuelle data gemmes i aktuel.txt i programmets arbejdsmappe. Offentliggørelse gemmer en separat arkivfil lokalt.

## Moduler
- main: start og Windows UTF-8
- menu: input og brugergrænseflade
- employee: medarbejdere og roller
- schedule: vagter og tildelte timer
- constraints: rolle, alder, tilgængelighed, maksimumtimer, overlap og en forenklet hvilekontrol
- fairness: sum af kvadrerede relative afvigelser, absolut afvigelse ved nul ønskede timer
- greedy: vælg først vagten med færrest mulige medarbejdere, derefter medarbejderen med laveste samlede score
- local_search: forbedrer ved flytninger og bytninger, prioriterer færre ubesatte vagter
- file_handler: læsning og skrivning af tekstfiler
- types.h: fælles structs

## Afgrænsninger
Én uge, hele timer, ingen nattevagter over midnat, én rolle pr. medarbejder og ét tilgængelighedsinterval pr. dag i menuen. Ingen historiske fairnesspoint eller weekendfordeling. Hvilekontrollen er en forenkling og ikke en fuldstændig kontrol af dansk lovgivning, herunder regler for unge. Greedy og local search garanterer ikke et globalt optimum eller en komplet plan. Fairness-formlen skal sammenholdes med den endelige rapport. Offentliggørelse er lokal arkivering, ikke udsendelse til medarbejdere. Windows-konsolinput med UTF-8 afhænger af terminalen.
