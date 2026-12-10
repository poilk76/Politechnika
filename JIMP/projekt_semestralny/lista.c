#include <stdlib.h>
#include <stdio.h>
#include "lista.h"

int zainicjuj_liste(lista_d *l) {
	l->dane = malloc(sizeof(int));
	if (l->dane == NULL) {
		fprintf(stderr,"Nie udało się zainicjować tablicy.");
		return EXIT_FAILURE;
	}
	l->liczba_elementow = 0;
	l->pojemnosc = 1;
	return EXIT_SUCCESS;
}

void dodaj_element_do_listy(lista_d *l, int w);

void usun_liste(lista_d *l) {
	free(l->dane);
	f->dane = NULL;
	l->liczba_elementow = 0;
	l->pojemnosc = 0;
}
