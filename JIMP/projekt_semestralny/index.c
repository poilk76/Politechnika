#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "skorowidz.h"

#define BUFSIZE 8192

int przeszukaj(char *slowo, char *linia) {
	int dlugosc = (int)strlen(slowo);
	if (dlugosc == 0) {
		return EXIT_FAILURE;
	}

	char *p = strstr(linia, slowo);

	while (p != NULL) {
		int test_przed = p == linia || !isalpha((unsigned char)*(p - 1));
		char *za_slowem = p + dlugosc;
		int test_za = *za_slowem == '\0' || !isalpha((unsigned char)*za_slowem);

		if (test_przed && test_za) {
			return EXIT_SUCCESS;
		}

		p = strstr(p + dlugosc, slowo);
	}

	return EXIT_FAILURE;
}

int main(int argc, char **argv) {
	char buf[BUFSIZE];
	int numer_linii;

	FILE *p = argc > 1 ? fopen(argv[1], "r") : stdin;

	skorowidz s;

	if (zainicjuj_skorowidz(argc, argv, &s) == EXIT_FAILURE) {
		return EXIT_FAILURE;
	}

	if (p == NULL) {
		fprintf(stderr, "Nie udało się otworzyć pliku %s", argv[1]);
		usun_skorowidz(&s);
		return EXIT_FAILURE;
	}

	numer_linii = 0;
	while (fgets(buf, BUFSIZE, p) != NULL) {
		numer_linii++;
		for (int i = 0; i < s.ile_slow; i++) {
			if (przeszukaj(s.slowa[i], buf) == EXIT_SUCCESS) {
				dodaj_pozycje_skorowidza(&s, i, numer_linii);
			}
		}
	}

	wypisz_skorowidz(&s);

	if (p != stdin) {
		fclose(p);
	}
	usun_skorowidz(&s);
	return EXIT_SUCCESS;
}
