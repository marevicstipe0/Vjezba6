#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Cvor {
    int broj;
    struct Cvor* sljedeci;
} Cvor;

Cvor* vrh = NULL;
Cvor* pocetak = NULL;
Cvor* kraj = NULL;

void push() {
    Cvor* novi = (Cvor*)malloc(sizeof(Cvor));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return;
    }

    novi->broj = rand() % 91 + 10;
    novi->sljedeci = vrh;
    vrh = novi;

    printf("Dodani broj na stog: %d\n", novi->broj);
}

void pop() {
    if (vrh == NULL) {
        printf("Stog je prazan!\n");
        return;
    }

    Cvor* pomocni = vrh;
    printf("Uklonjeni broj sa stoga: %d\n", vrh->broj);

    vrh = vrh->sljedeci;
    free(pomocni);
}

void prikaziStog() {
    Cvor* pomocni = vrh;

    if (pomocni == NULL) {
        printf("Stog je prazan!\n");
        return;
    }

    printf("Stog: ");

    while (pomocni != NULL) {
        printf("%d ", pomocni->broj);
        pomocni = pomocni->sljedeci;
    }

    printf("\n");
}

void enqueue() {
    Cvor* novi = (Cvor*)malloc(sizeof(Cvor));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return;
    }

    novi->broj = rand() % 91 + 10;
    novi->sljedeci = NULL;

    if (pocetak == NULL) {
        pocetak = novi;
        kraj = novi;
    }
    else {
        kraj->sljedeci = novi;
        kraj = novi;
    }

    printf("Dodani broj u red: %d\n", novi->broj);
}

void dequeue() {
    if (pocetak == NULL) {
        printf("Red je prazan!\n");
        return;
    }

    Cvor* pomocni = pocetak;

    printf("Uklonjeni broj iz reda: %d\n", pocetak->broj);

    pocetak = pocetak->sljedeci;

    if (pocetak == NULL) {
        kraj = NULL;
    }

    free(pomocni);
}

void prikaziRed() {
    Cvor* pomocni = pocetak;

    if (pomocni == NULL) {
        printf("Red je prazan!\n");
        return;
    }

    printf("Red: ");

    while (pomocni != NULL) {
        printf("%d ", pomocni->broj);
        pomocni = pomocni->sljedeci;
    }

    printf("\n");
}

void oslobodiStog() {
    while (vrh != NULL) {
        Cvor* pomocni = vrh;
        vrh = vrh->sljedeci;
        free(pomocni);
    }
}

void oslobodiRed() {
    while (pocetak != NULL) {
        Cvor* pomocni = pocetak;
        pocetak = pocetak->sljedeci;
        free(pomocni);
    }

    kraj = NULL;
}

int main() {
    int izbor;

    srand((unsigned int)time(NULL));

    do {
        printf("\n========== IZBORNIK ==========\n");
        printf("1. Push - dodavanje na stog\n");
        printf("2. Pop - uklanjanje sa stoga\n");
        printf("3. Prikaz stoga\n");
        printf("4. Enqueue - dodavanje u red\n");
        printf("5. Dequeue - uklanjanje iz reda\n");
        printf("6. Prikaz reda\n");
        printf("0. Izlaz\n");
        printf("Odabir: ");

        scanf_s("%d", &izbor);

        switch (izbor) {
        case 1:
            push();
            break;

        case 2:
            pop();
            break;

        case 3:
            prikaziStog();
            break;

        case 4:
            enqueue();
            break;

        case 5:
            dequeue();
            break;

        case 6:
            prikaziRed();
            break;

        case 0:
            printf("Kraj programa.\n");
            break;

        default:
            printf("Neispravan odabir!\n");
        }

    } while (izbor != 0);

    oslobodiStog();
    oslobodiRed();

    return 0;
}
