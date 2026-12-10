#include <stdlib.h>
#include <stdio.h>
#include "skorowidz.h"
#include "lista.h"

void zainicjuj_skorowidz(int argc, char **argv, skorowidz *s);
int dodaj_pozycje_skorowidza(skorowidz *s, int i, int linia);
void wypisz_skorowidz(skorowidz *s);
void usun_skorowidz(skorowidz *s);
