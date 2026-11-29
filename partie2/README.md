# Partie 2 : le jeu du tee-shirt (sujet B)

Projet HAI716I (Projet 2, partie 2) : une population de 100 agents porte chacun un tee-shirt ROUGE ou BLEU. À chaque tour, les agents sont mis en paires au hasard, chacun ne voit que la couleur de son partenaire, puis change ou garde sa couleur selon sa règle de mise à jour. On mesure si la population finit d'une seule couleur, et en combien de tours.

Le journal de bord (protocole, règles, prédictions, résultats, impasses) est dans [journal.md](journal.md), et les captures d'écran sont dans [captures/](captures/).

## Prérequis

- un compilateur C++17 (`g++`)
- `make`

**Linux (Debian / Ubuntu)** :

```bash
sudo apt install g++ make
```

**Windows** : avec [MSYS2](https://www.msys2.org/), installer `g++` et `make` :

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc make
```

puis ajouter ces deux dossiers au `PATH` (variables d'environnement Windows) :

```
C:\msys64\ucrt64\bin
C:\msys64\usr\bin
```

## Compilation

Dans le dossier `partie2/` :

```bash
make         # compile l'executable (teeshirt sous Linux, teeshirt.exe sous Windows)
make clean   # supprime les fichiers compiles
```

## Lancer les simulations

Un argument choisit l'expérience. Sauf `test`, chaque expérience joue 1000 parties par règle (graines 1 à 1000), avec 100 agents et 10 000 tours au maximum.

| Commande Linux | Commande Windows | Expérience |
|---|---|---|
| `./teeshirt test` | `.\teeshirt.exe test` | Une partie (graine 1) avec chaque règle du cours |
| `./teeshirt etape1` | `.\teeshirt.exe etape1` | Étape 1 : les 2 règles du cours (plus forte récompense cumulée, majorité simple) |
| `./teeshirt etape2` | `.\teeshirt.exe etape2` | Étape 2 : règles du cours + Majorité récente et Patient |
| `./teeshirt tetus` | `.\teeshirt.exe tetus` | Étape 3 : les 4 règles avec 5 agents ROUGE têtus (ne changent jamais), 1000 tours au maximum |
| `./teeshirt gains` | `.\teeshirt.exe gains` | Étape 3 : les 4 règles avec 20 agents qui gagnent +2 au lieu de +1 en ROUGE |

Sans argument, le programme affiche la liste des modes.

Pour chaque règle, le programme affiche : le nombre de parties qui convergent, le nombre de tours (moyenne, min, max), combien de fois ROUGE gagne, et combien de fois la couleur majoritaire au départ gagne.

Pour `tetus` le maximum est de 1000 tours au lieu de 10 000 : certaines parties ne convergent jamais et 10 000 tours prenaient plusieurs minutes (voir le journal, section Impasses).

## Reproductibilité

Chaque partie a sa propre graine (`std::mt19937`), de 1 à 1000. Les couleurs de départ sont les premiers tirages de la graine : une même graine donne la même population de départ quelle que soit la règle, et une même commande redonne toujours exactement le même résultat.

## Organisation du code

```
src/
  main.cpp          choix de l'expérience (modes) et mesures
  Moteur.hpp/.cpp   population, un tour (paires), une partie, options de l'étape 3
  Agent.hpp/.cpp    un agent : couleur, mémoire, stratégie
  Strategie.hpp     classe de base des stratégies (règles de mise à jour) et mémoire
  Couleur.hpp       les couleurs ROUGE et BLEU
  Strategies.hpp    inclut toutes les stratégies
  strategies/       une classe par règle (MeilleureRecompenseCumulee, Majorite, MajoriteRecente, Patient)
captures/           captures d'ecran des resultats
journal.md          journal de bord
```

Pour ajouter une règle : créer `src/strategies/Nom.hpp` et `Nom.cpp` (une classe qui hérite de `Strategie` et définit `choisir()` et `nom()`), puis l'inclure dans `Strategies.hpp`. Le Makefile compile automatiquement tous les fichiers de `src/`.
