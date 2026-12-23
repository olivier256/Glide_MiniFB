/*
 * bench.c - Mesure la duree de grBufferClear
 */
#include <stdio.h>
#include <time.h>
#include "glide.h"

#define TOURS 10000

int main(void) {
	clock_t debut, duree;
	int n;

	grGlideInit();
	debut = clock();
	for (n = 0 ; n < TOURS ; n++) {
		grBufferClear(0);
	}
	duree = clock() - debut;
	grGlideShutdown();
	
	printf("%.4f ms par effacement\n", duree * 1000.0 / CLOCKS_PER_SEC / TOURS);
	return 0;
}
