/*
 * mfb.c - Le « matériel » : carte VGA en mode 13h et clavier, avec MiniFB.
 * Remplace DOS.C et VIDEO.ASM.
 */
#include <stdio.h>
#include <stdlib.h>
#include <MiniFB.h>
#ifdef __APPLE__
#include <CoreGraphics/CoreGraphics.h>
#endif
#include "conio.h"
#include "glide.h"

#define SCALE 3		/* taille d'un pixel VGA dans la fenêtre */
#define ESC 27
#define KEYS 16		/* touches en attente, comme le BIOS */

/* La mémoire vidéo : un octet par pixel, comme en A000h. */
static unsigned char vga_memory[WIDTH * HEIGHT];
unsigned char * const video_buffer = vga_memory;

extern void setOpaqueTitleBar(void);	/* Defini dans window.m */

static struct mfb_window *window;	/* NULL : pas de fenêtre, ou fermée */
static uint32_t palette[256];
static uint32_t pixels[WIDTH * HEIGHT];

/* ----------------------------------------------------------- Palette */

/* La VGA code chaque composante sur 6 bits (0 à 63). */
static void setColor(int i, int r, int g, int b) {
	palette[i] = MFB_RGB(r * 255 / 63, g * 255 / 63, b * 255 / 63);
}

/* La palette par défaut du mode 13h, telle que le BIOS la charge. */
static void initPalette(void) {
	static const int gray[16] = {
		0, 5, 8, 11, 14, 17, 20, 24, 28, 32, 36, 40, 45, 50, 56, 63
	};
	/* 3 luminosités x 3 saturations, du composant le plus faible au plus fort */
	static const int level[9][5] = {
		{ 0, 16, 31, 47, 63}, {31, 39, 47, 55, 63}, {45, 49, 54, 58, 63},
		{ 0,  7, 14, 21, 28}, {14, 17, 21, 24, 28}, {20, 22, 24, 26, 28},
		{ 0,  4,  8, 12, 16}, { 8, 10, 12, 14, 16}, {11, 12, 13, 15, 16}
	};
	int i, j, k, low, high;

	/* 0 à 15 : les couleurs du mode texte */
	for (i = 0; i < 16; i++) {
		low = (i & 8) ? 21 : 0;
		high = low + 42;
		setColor(i, (i & 4) ? high : low, (i & 2) ? high : low, (i & 1) ? high : low);
	}
	setColor(6, 42, 21, 0);		/* le brun, pas un jaune sombre */

	/* 16 à 31 : les gris */
	for (i = 0; i < 16; i++) {
		setColor(16 + i, gray[i], gray[i], gray[i]);
	}

	/* 32 à 247 : 9 tours du cercle des couleurs, en 24 teintes, depuis le bleu */
	for (i = 0; i < 9; i++) {
		const int *v = level[i];
		for (j = 0; j < 24; j++) {
			int up, down;
			k = j % 4;
			up = v[k];
			down = v[4 - k];
			switch (j / 4) {
			case 0: setColor(32 + 24 * i + j, up, v[0], v[4]); break;
			case 1: setColor(32 + 24 * i + j, v[4], v[0], down); break;
			case 2: setColor(32 + 24 * i + j, v[4], up, v[0]); break;
			case 3: setColor(32 + 24 * i + j, down, v[4], v[0]); break;
			case 4: setColor(32 + 24 * i + j, v[0], v[4], up); break;
			case 5: setColor(32 + 24 * i + j, v[0], down, v[4]); break;
			}
		}
	}

	/* 248 à 255 : noir */
	for (i = 248; i < 256; i++) {
		setColor(i, 0, 0, 0);
	}
}

/* ----------------------------------------------------------- Clavier */

static int keys[KEYS];
static int keyCount;

static void pushKey(int c) {
	if (keyCount < KEYS) {
		keys[keyCount++] = c;
	}
}

/* Les touches qui ne produisent pas de caractère affichable */
static void onKey(struct mfb_window *w, mfb_key key, mfb_key_mod mod, bool isPressed) {
	(void) w;
	(void) mod;
	if (!isPressed) return;
	switch (key) {
	case MFB_KB_KEY_ESCAPE:		pushKey(ESC); break;
	case MFB_KB_KEY_ENTER:
	case MFB_KB_KEY_KP_ENTER:	pushKey('\r'); break;
	case MFB_KB_KEY_TAB:		pushKey('\t'); break;
	case MFB_KB_KEY_BACKSPACE:	pushKey('\b'); break;
	default: break;
	}
}

static void onChar(struct mfb_window *w, unsigned int code) {
	(void) w;
	if (code >= 32 && code < 127) {
		pushKey((int) code);
	}
}

/* Fermer la fenêtre revient à appuyer sur Échap : kbhit et getch le disent. */
int kbhit(void) {
	if (keyCount == 0 && window != NULL && mfb_update_events(window) < 0) {
		window = NULL;
	}
	return keyCount > 0 || window == NULL;
}

int getch(void) {
	int c, i;

	while (!kbhit()) {
		if (!mfb_wait_sync(window)) {
			window = NULL;
		}
	}
	if (keyCount == 0) {
		return ESC;
	}
	c = keys[0];
	keyCount--;
	for (i = 0; i < keyCount; i++) {
		keys[i] = keys[i + 1];
	}
	return c;
}

/* ------------------------------------------------------------- Écran */

/* Fréquence de l'écran principal, en Hz */
static unsigned int screenRate(void) {
	double rate = 0;
#ifdef __APPLE__
	CGDisplayModeRef mode = CGDisplayCopyDisplayMode(CGMainDisplayID());
	if (mode != NULL) {
		rate = CGDisplayModeGetRefreshRate(mode);
		CGDisplayModeRelease(mode);
	}
#endif
	return rate > 0 ? (unsigned int) (rate + 0.5) : 60;	/* 0 : inconnue */
}

void grGlideInit_hook(void) {
	initPalette();
	window = mfb_open("Glide", WIDTH * SCALE, HEIGHT * SCALE);
	if (window == NULL) {
		printf("Could not open window\n");
		exit(1);
	}
	setOpaqueTitleBar();
	mfb_set_keyboard_callback(window, onKey);
	mfb_set_char_input_callback(window, onChar);
	mfb_set_target_fps(screenRate());
}

void grGlideShutdown(void) {
	if (window != NULL) {
		mfb_close(window);
		mfb_update_events(window);
		window = NULL;
	}
}

/*
 * Vaut 1 pendant le retour vertical, 0 sinon, en alternance à chaque appel.
 * Le passage de 0 à 1 dort jusqu'à l'image suivante : la boucle d'attente
 * de grBufferSwap reste celle du DOS, sans occuper le processeur.
 */
int grSstVRetraceOn(void) {
	static int on = 0;

	if (on) {
		on = 0;
	} else {
		if (window != NULL && !mfb_wait_sync(window)) {
			window = NULL;
		}
		on = 1;
	}
	return on;
}

/* Le travail de la carte VGA : traduire la mémoire vidéo et l'afficher */
void grBufferSwap_hook(void) {
	int i;

	if (window == NULL) return;
	for (i = 0; i < WIDTH * HEIGHT; i++) {
		pixels[i] = palette[video_buffer[i]];
	}
	if (mfb_update_ex(window, pixels, WIDTH, HEIGHT) < 0) {
		window = NULL;
	}
}
