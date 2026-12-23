#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "glide.h"

extern unsigned char * const video_buffer; /* Defini dans mfb.c */
static unsigned char * frameBuffer;

float GR_MIN_X, GR_MIN_Y, GR_MAX_X, GR_MAX_Y;

/**
 * @brief	initialize the Glide library
 *
 * `grGlideInit` initializes the Glide library, performing tasks such as
 * finding any installed Voodoo Graphics subsystems, allocating memory,
 * and initializing state variables. `grGlideInit` must be called
 * before any other Glide routines are called.
 */
void grGlideInit(void) {
	frameBuffer = malloc((unsigned int) WIDTH*HEIGHT);
	if (frameBuffer == NULL) {
		printf("Could not allocate frameBuffer\n");
		return;
	}
	GR_MIN_X = 0.0;
	GR_MAX_X = (float) WIDTH;
	GR_MIN_Y = 0.0;
	GR_MAX_Y = (float) HEIGHT;
	grGlideInit_hook();
}

/**
 * @brief	draw a point
 *
 * Renders a single point. All current Glide attribute will affect the
 * appearance of the point. If many points need to be rendered to the
 * screen, e.g. a sprite, use linear frame buffer writes instead.
 */
void grDrawPoint(const GrVertex *a) {
	unsigned int x = (unsigned int) a->x;
	unsigned int y = (unsigned int) a->y;
	frameBuffer[WIDTH * y + x] = a->color;
}

/**
 * @brief	clear the current frame buffer to the specified value
 */
void grBufferClear(unsigned char color) {
	memset(frameBuffer, color, (unsigned int) WIDTH*HEIGHT);
}

/**
 * @brief	exchange front and back buffers
 *
 * `grBufferSwap` exchanges the front and back buffers in the graphics
 * subsystem after *swap_interval* vertical retraces. If the
 * *swap_interval* is 0, then the buffer swap does not wait for vertical
 * retrace. Otherwise, the buffers are swapped after *swap_interval*
 * vertical retraces. For example, if the monitor frequency is 60Hz,
 * a *swap_interval* of 3 results in a maximum frame rate of 20 Hz.
 *
 * @param swap_interval	The number of vertical retraces to wait before
 						swapping the front and back buffers.
 */
void grBufferSwap(int swap_interval) {
	int i;
	for (i = 0 ; i < swap_interval ; i++) {
		/* Wait for VRetrace */
		while (grSstVRetraceOn()) ;
		while (!grSstVRetraceOn()) ;
	}

	memcpy(video_buffer, frameBuffer, (unsigned int) WIDTH * HEIGHT);
	grBufferSwap_hook();
}

/**
 * copy vertex into *dst from *src
 */
void vertexCopy(GrVertex *dst, const GrVertex *src) {
		dst->x = src->x;
		dst->y = src->y;
		dst->color = src->color;
}

void vertexRotate(GrVertex *v, GrVertex *o, float theta) {
	float cosT = cos(theta);
	float sinT = sin(theta);

	float dx = v->x - o->x;
	float dy = v->y - o->y;
	
	v->x = o->x + (dx * cosT) - (dy * sinT);
	v->y = o->y + (dx * sinT) + (dy * cosT);
}

void vertexPrint(const GrVertex *v) {
	printf("%f %f %u\n", v->x, v->y, v->color);
}

float clamp(float v, float lo, float hi) {
	if (v < lo)	return lo;
	if (v > hi) return hi;
	return v;
}

/**
 * clips the `*v0` vertex into `*v1`
 */
void vertexClamp(const GrVertex *src, GrVertex *dst) {
	dst->x = clamp(src->x, GR_MIN_X, GR_MAX_X);
	dst->y = clamp(src->y, GR_MIN_Y, GR_MAX_Y);
}

/* Dessine un triangle dont la base est en bas */
static void drawUpperTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c) {
	GrVertex wAB, wAC, nAB, nAC;
	float stepAB = (b->x - a->x) / (b->y - a->y);
	float stepAC = (c->x - a->x) / (c->y - a->y);
	unsigned int result[2];
	unsigned int n, offset;

	vertexCopy(&wAB, a);
	vertexCopy(&wAC, a);
	do {
#ifdef DEBUG
	vertexPrint(&wAB);
	vertexPrint(&wAC);
	printf("\n");
#endif
		vertexClamp(&wAB, &nAB);
		vertexClamp(&wAC, &nAC);
		n = (unsigned int) nAC.x -(unsigned int) nAB.x;
		offset = (unsigned int) (nAB.y*WIDTH+nAB.x);
		if (offset < 0 || offset > WIDTH*HEIGHT || n < 0 || n >= WIDTH) {
			break;
		}
		memset(frameBuffer + offset, wAB.color, n);
		wAB.x += stepAB;
		wAB.y++;
		wAC.x += stepAC;
		wAC.y++;
	} while (wAB.y < b->y && wAC.y < c->y);
	
#ifdef DEBUG
	printf("Partie basse\n");
#endif
	
	if (b->y > c->y) {
		stepAC = (c->x - b->x) / (c->y - b->y);
	} else {
		stepAB = (b->x - c->x) / (b->y - c->y);
	}
	do {
#ifdef DEBUG
	vertexPrint(&wAB);
	vertexPrint(&wAC);
	printf("\n");
#endif
		vertexClamp(&wAB, &nAB);
		vertexClamp(&wAC, &nAC);
		n = (unsigned int) nAC.x -(unsigned int) nAB.x;
		offset = (unsigned int) (nAB.y*WIDTH+nAB.x);
		if (offset < 0 || offset >= 64000u || n < 0 || n >= WIDTH) {
			break;
		}
		memset(frameBuffer + offset, 1, n);
		wAB.x += stepAB;
		wAB.y++;
		wAC.x += stepAC;
		wAC.y++;
	} while (wAB.y < c->y || wAC.y < b->y);
}

/**
 * @brief	draw a triangle
 */
void grDrawTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c) {
	if (b->y < a->y) {
		if (c->y < b->y) {
			if (b->x < a->x) {
				drawUpperTriangle(c, b, a);	
			} else {
				drawUpperTriangle(c, a, b);
			}
		} else {
			if (a->x < c->x) {
				drawUpperTriangle(b, a, c);	
			} else {
				drawUpperTriangle(b, c, a);
			}
		}
	} else {
		if (c->y < a->y) {
			if (b->x < a->x) {
				drawUpperTriangle(c, b, a);	
			} else {
				drawUpperTriangle(c, a, b);
			}
		} else {
			if (b->x < c->x) {
				drawUpperTriangle(a, b, c);			
			} else {
				drawUpperTriangle(a, c, b);
			}
		}
	}
}
