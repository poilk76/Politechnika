#include <stdlib.h>
#include "lista.h"

void zainicjuj_liste(lista_d *l) {
	l->dane = NULL;
	l->liczba_elementow = 0;
	l->pojemnosc = 0;
}

void dodaj_element_do_listy(lista_d *l, int w);
void usun_liste(lista_d *l);
