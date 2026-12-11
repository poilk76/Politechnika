#include <stdlib.h>
#include <stdio.h>
#include "lista.h"

int zainicjuj_liste(lista_d *l) {
	l->dane = malloc(sizeof(int));
	if (l->dane == NULL) {
		fprintf(stderr, "Nie udało się zainicjować tablicy.\n");
		return EXIT_FAILURE;
	}
	l->liczba_elementow = 0;
	l->pojemnosc = 1;
	return EXIT_SUCCESS;
}

int dodaj_element_do_listy(lista_d *l, int w) {
	if (l->liczba_elementow >= l->pojemnosc) {
		int nowa_pojemnosc = 2 * l->pojemnosc;
		int *tmp = realloc(l->dane, (size_t)nowa_pojemnosc * sizeof(int));
		if (tmp == NULL) {
			fprintf(stderr, "Nie udało się zrealokować pamięci.\n");
			return EXIT_FAILURE;
		}
		l->dane = tmp;
		l->pojemnosc = nowa_pojemnosc;
	}
	l->dane[l->liczba_elementow] = w;
	l->liczba_elementow++;
	return EXIT_SUCCESS;
}

void wypisz_liste(lista_d *l) {
	for (int i = 0; i < l->liczba_elementow; i++) {
		if (i > 0) {
			printf(", ");
		}
		printf("%d", l->dane[i]);
	}
}

void usun_liste(lista_d *l) {
	free(l->dane);
	l->dane = NULL;
	l->liczba_elementow = 0;
	l->pojemnosc = 0;
}
