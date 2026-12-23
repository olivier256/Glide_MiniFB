# Glide_MiniFB

Le portage sous macOS de [Glide_DOS](https://github.com/olivier256/Glide_DOS), une petite bibliothèque de dessin inspirée de l'API Glide des cartes 3dfx. La carte VGA y est remplacée par une fenêtre [MiniFB](https://github.com/emoon/minifb).

L'écran reste celui du mode 13h : 320 × 200, 256 couleurs, avec la palette par défaut de la VGA. La fenêtre l'agrandit 3 fois.

## Compiler et lancer

Il faut les outils de développement d'Apple (`xcode-select --install`).

```
git clone --recursive https://github.com/olivier256/Glide_MiniFB.git
cd Glide_MiniFB
make
./demo
```

| Commande | Effet |
|---|---|
| `make` | La démo |
| `make bench` | Mesure `grBufferClear` |
| `make all` | Les deux |
| `make clean` | Efface ce qui a été compilé |

Échap, ou la fermeture de la fenêtre, quitte la démo. Les touches se tapent dans la fenêtre, pas dans le Terminal. Les `printf`, eux, s'affichent dans le Terminal.

## Fichiers

| Fichier | Contenu |
|---|---|
| `glide.h` | L'interface |
| `glide.c` | Le dessin et le tampon |
| `mfb.c` | La fenêtre, la palette, le retour vertical, le clavier. Remplace `DOS.C` et `VIDEO.ASM` |
| `conio.h` | `kbhit` et `getch`, comme sous Turbo C |
| `demo.c` | La démo |
| `bench.c` | La mesure de vitesse |
| `minifb/` | MiniFB, en sous-module git (licence MIT) |

L'organisation des modules et les règles du projet sont dans [DOC.MD](DOC.MD).

## Différences avec la version DOS

- `grBufferSwap(1)` suit la fréquence de l'écran du Mac, et non les 70 Hz de la VGA.
- Un `int` fait 32 bits, au lieu de 16.
- Une écriture hors de la mémoire du programme provoque un `segmentation fault`, au lieu de planter la machine.
