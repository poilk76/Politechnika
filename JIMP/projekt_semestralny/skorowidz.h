#ifndef SKOROWIDZ_H
#define SKOROWIDZ_H

#include "lista.h"

typedef struct {
	int ile_slow;
	char **slowa;
	lista_d *linie;
} skorowidz;

void zainicjuj_skorowidz(int argc, char **argv, skorowidz *s);
int dodaj_pozycje_skorowidza(skorowidz *s, int i, int linia);
void wypisz_skorowidz(skorowidz *s);
void usun_skorowidz(skorowidz *s);

#endif
