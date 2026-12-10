#ifndef LISTA_H
#define LISTA_H
typedef struct {
	int *dane;
	int liczba_elementow;
	int pojemnosc;
} lista_d;

int zainicjuj_liste(lista_d *l);
int dodaj_element_do_listy(lista_d *l, int w);
void usun_liste(lista_d *l);

#endif
