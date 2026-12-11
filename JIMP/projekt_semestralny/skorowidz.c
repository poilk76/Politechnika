#include <stdlib.h>
#include <stdio.h>
#include "skorowidz.h"
#include "lista.h"

int zainicjuj_skorowidz(int argc, char **argv, skorowidz *s) {
	if (argc <= 2) {
		fprintf(stderr, "Nie podano słów do wyszukania.\n");
		return EXIT_FAILURE;
	}

	s->ile_slow = argc - 2;
	s->slowa = malloc((size_t)s->ile_slow * sizeof(*s->slowa));
	s->linie = malloc((size_t)s->ile_slow * sizeof(*s->linie));

	if (s->slowa == NULL || s->linie == NULL) {
		fprintf(stderr, "Nie udało się zainicjować pamięci.\n");
		free(s->slowa);
		free(s->linie);
		s->slowa = NULL;
		s->linie = NULL;
		s->ile_slow = 0;
		return EXIT_FAILURE;
	}

	for (int i = 0; i < s->ile_slow; i++) {
		s->slowa[i] = argv[i + 2];
		if (zainicjuj_liste(&s->linie[i]) == EXIT_FAILURE) {
			for (int j = 0; j < i; j++) {
				usun_liste(&s->linie[j]);
			}
			free(s->linie);
			free(s->slowa);
			s->linie = NULL;
			s->slowa = NULL;
			s->ile_slow = 0;
			return EXIT_FAILURE;
		}
	}

	return EXIT_SUCCESS;
}

int dodaj_pozycje_skorowidza(skorowidz *s, int i, int linia) {
	if (i < 0 || s->ile_slow <= i) {
		fprintf(stderr, "Skorowidz nie posiada indexu: %i", i);
		return EXIT_FAILURE;
	}
	return dodaj_element_do_listy(&s->linie[i], linia);
}

void wypisz_skorowidz(skorowidz *s) {
	for (int i = 0; i < s->ile_slow; i++) {
		if (s->linie[i].liczba_elementow > 0) {
			printf("słowo \"%s\" wystąpiło w liniach: ", s->slowa[i]);
			wypisz_liste(&s->linie[i]);
			printf("\n");
		} else {
			printf("nie napotkano słowa \"%s\"\n", s->slowa[i]);
		}
	}
}

void usun_skorowidz(skorowidz *s) {
	for (int i = 0; i < s->ile_slow; i++) {
		usun_liste(&s->linie[i]);
	}
	free(s->linie);
	free(s->slowa);
	s->linie = NULL;
	s->slowa = NULL;
	s->ile_slow = 0;
}