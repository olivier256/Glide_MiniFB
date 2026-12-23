Mini-Glide
==========
Petit bibliothèque de dessin en mode VGA 13h, inspirée de l'API Glide.
macOS, clang et MiniFB. Porte depuis Glide_DOS.

Le mode d'emploi des fonctions est dans `glide.h`. Ici : ce qui ne tient
dans aucun fichier en particulier.


Modules
=======
```
 demo.c ------> conio.h
     |             |
  glide.h          |
  /     \          |
glide.c -> mfb.c <-+
              |
           MiniFB
              |
   fenetre, clavier, horloge
```

* `demo.c` : programme d'exemple. N'inclut que `glide.h` et `conio.h`.
* `glide.c` : le dessin et le tampon. Utilise `video_buffer`, defini dans
  `mfb.c`, par une declaration `extern`.
* `mfb.c` : remplace `DOS.C`, `VIDEO.ASM` et la carte VGA. Contient la
  memoire video (`video_buffer`), la palette, le retour vertical, la
  fenetre et le clavier.
* `conio.h` : `kbhit` et `getch`, comme sous DOS. Definis dans `mfb.c`.


Regles
======
* Les dependances vont vers le materiel, pas dans l'autre sens.
* Un programme client n'inclut  que `glide.h`.
* Rien de MiniFB n'apparait en dehors de `mfb.c`.
* Prefixe `gr` : fonction publique. Sans prefixe : interne.


Conventions
===========
* Resolution : 320 x 200
* La palette de couleurs de VGA
* Le point d'origine est en **haut** à gauche de l'écran


Liens
=====
* https://en.wikipedia.org/wiki/Video_Graphics_Array#Color_palette
* https://github.com/emoon/minifb
