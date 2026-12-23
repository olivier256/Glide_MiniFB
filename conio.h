/*
 * conio.h - Le clavier façon Turbo C, lu dans la fenêtre MiniFB.
 * Défini dans mfb.c.
 */

#ifndef CONIO_H
#define CONIO_H

int kbhit(void);	/* 1 si une touche attend, 0 sinon. Ne bloque pas. */
int getch(void);	/* Lit une touche, en l'attendant s'il le faut. */

#endif
