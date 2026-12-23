#include <conio.h>
#include "glide.h"

#define ESC 27
#define BLACK 0
#define BLUE 1
#define GREEN 2
#define RED 4
#define WHITE 15


int main(void) {
	GrVertex a = {160, 10, RED};
	GrVertex b = {120, 100, RED};
	GrVertex c = {200, 150, RED};
	GrVertex o = {160, 100, BLACK};
	float theta = 0.01;
	int done = 0;
	
	grGlideInit();
	while (!done) {
		grBufferClear(BLACK);

		grDrawTriangle(&a, &b, &c);
		
		vertexRotate(&a, &o, theta);
		vertexRotate(&b, &o, theta);
		vertexRotate(&c, &o, theta);
		vertexPrint(&a);

		grBufferSwap(1);

		if (kbhit() && getch() == ESC) {
			done = 1;
		}
	}
	grGlideShutdown();
	return 0;
}
