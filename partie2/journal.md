# Journal de bord : le jeu du tee-shirt

Sommaire :
1. Protocole
2. Règles de mise à jour
3. Étape 1 : le jeu de base
4. Étape 2 : nouvelles règles
5. Étape 3 : modifier le jeu
6. Impasses
7. Utilisation de l'IA

---

## 1. Protocole

### Choix généraux (27/11)

- langage : C++, comme à la partie 1 (même organisation : Makefile, src/, un dossier par règle)

- Le jeu :
  - chaque agent porte ROUGE ou BLEU, tiré au hasard (50/50) au premier tour
  - à chaque tour, la population est mélangée puis découpée en paires (0-1, 2-3, ...)
  - chaque agent ne voit que la couleur de son partenaire
  - gain : +1 si même couleur que le partenaire, -1 sinon (voir Impasses : avec 1/0 la plus forte récompense cumulée se bloque)
  - après le tour, chaque agent garde ou change sa couleur selon sa règle de mise à jour

- Convergence : la partie s'arrête dès que tous les agents portent la même couleur.
  On note le nombre de tours et la couleur gagnante. Si le maximum de tours est atteint, la partie est comptée "non convergée".

- Graines : une graine par partie, graines 1 à 1000, pour que chaque partie puisse être relancée seule à l'identique.
  Les mêmes graines 1 à 1000 servent pour toutes les règles et toutes les expériences : la graine s donne la même répartition initiale des couleurs quelle que soit la règle -> on compare les règles sur les mêmes 1000 situations de départ.

### Récapitulatif des paramètres

| Paramètre                 | Valeur | Raison |
|---------------------------|--------|--------|
| Taille de la population N | 100    | assez grand pour qu'une convention "émerge" sans chef, assez petit pour lancer 1000 parties vite ; pair -> tout le monde joue à chaque tour |
| Longueur de la mémoire    | illimitée (cours), k derniers tours si une règle le demande | la plus forte récompense cumulée est définie sur tout l'historique ; une mémoire bornée sera comparée à l'étape 3 |
| Nombre maximal de tours  | 10 000 | largement au-dessus des temps de convergence attendus : si une partie l'atteint, c'est qu'elle est bloquée et non lente |
| Nombre de graines        | 1000   | assez pour estimer une proportion à environ ±3 % près |
| Répartition initiale     | 50 % ROUGE / 50 % BLEU en moyenne | jeu du cours |
| Gains                    | +1 / -1 | le cours dit seulement "on gagne si même couleur", sans valeurs sauf qu'avec 1/0 la plus forte récompense cumulée ne change jamais de couleur |

---

## 2. Règles de mise à jour

### Règles du cours

les quatre règles proposées dans le cours:

| Règle                         | Idée                                               | Retenue ? |
|-------------------------------|----------------------------------------------------|-----------|
| Majorité simple               | prendre la couleur vue le plus souvent             | oui       |
| Majorité par types            | mettre en commun sa mémoire avec ceux de son type  | non       |
| Communication sur succès      | partager son expérience quand une couleur a marché | non       |
| Plus forte récompense cumulée | prendre la couleur qui a le plus rapporté          | oui       |

On ne garde que des règles qui respectent l'énoncé qui est "Chacun ne voit que la couleur de son partenaire".

**Plus forte récompense cumulée**
- Fonctionnement : Pour chaque couleur, l'agent additionne les gains obtenus en la portant depuis le début, et porte la couleur dont le total est le plus grand.
- Le cours affirme qu'elle "converge presque sûrement, reste stable, et ne fait perdre personne" -> à mesurer
- Devrait bien fonctionner : dès qu'une couleur devient majoritaire, elle rapporte plus souvent, donc de plus en plus d'agents la gardent.
- Devrait mal fonctionner : au début, quand les couleurs sont à 50/50, les totaux sont proches et dépendent du hasard des paires, la convergence peut être lente. Avec une mémoire illimitée, un agent qui a accumulé beaucoup de gains sur une couleur met longtemps à changer.

**Majorité simple**
- Fonctionnement : l'agent compte les couleurs de tous les partenaires rencontrés depuis le début et porte celle qu'il a vue le plus souvent.
- Devrait bien fonctionner : chaque agent regarde la population, sa mémoire est une estimation de la couleur majoritaire, donc tout le monde suit la majorité.
- Devrait mal fonctionner : elle ne regarde pas ses propres gains, seulement ce que portent les autres. Avec une mémoire illimitée, l'avis se fige vite, et si la population est presque à 50/50 les estimations des agents peuvent rester partagées longtemps.

**Égalité** : l'agent garde sa couleur actuelle, changer sans raison ajouterait du bruit, garder est le choix le plus stable.

### Nouvelles règles (étape 2)

---

## 3. Étape 1 : le jeu de base

### Moteur et tests (29/11)

- Moteur (`Moteur.cpp`) : `creerPopulation` (couleurs de départ = premiers tirages de la graine), `jouerTour` (mélange, paires, chacun enregistre la rencontre PUIS chacun se met à jour), `tousPareils`, `partie`.
- Premier test : une partie, graine 1, N = 100, max 10 000 tours, pour chaque règle du cours.

Commande : `cd partie2`, `make`, puis `.\teeshirt.exe test`

![Test partie, graine 1](captures/TestPartie.png)

Observations :
- les deux règles partent bien de la même population (47 ROUGE / 53 BLEU) -> même graine = même départ, la comparaison est juste
- la couleur minoritaire au départ (ROUGE) perd -> premier indice pour "quelle couleur l'emporte ?", à vérifier sur 1000 graines
- les deux règles convergent en exactement 27 tours. Hypothèse : avec des gains +1/-1, tant qu'un agent n'a jamais changé de couleur, sa récompense cumulée = (partenaires de sa couleur) - (partenaires de l'autre couleur), c'est le même calcul que la majorité. Les deux règles ne peuvent décider différemment qu'après qu'un agent a changé de couleur. À vérifier sur 1000 graines : divergent-elles souvent ?

### Mesure du temps de convergence (29/11)

1000 parties par règle (graines 1 à 1000), N = 100, max 10 000 tours.

Commande : `cd partie2`, `make`, puis `.\teeshirt.exe etape1`

![Étape 1, 1000 graines](captures/Etape1.png)

| Règle | Converge | Tours moyen | Min | Max |
|---|---|---|---|---|
| Plus forte récompense cumulée | 1000 / 1000 | 25,6 | 9 | 101 |
| Majorité simple | 1000 / 1000 | 25,6 | 9 | 101 |

- Les deux règles convergent toujours, et vite : 25 tours en moyenne, jamais plus de 101 -> le maximum de 10 000 tours n'est jamais atteint.
- Le cours dit que la plus forte récompense cumulée "converge presque sûrement" -> mesuré : 100 % sur 1000 graines.

**Les deux règles donnent exactement les mêmes chiffres.** L'hypothèse du test (graine 1) est confirmée, et on peut la démontrer :
- pour la plus forte récompense cumulée, on regarde la différence (total ROUGE - total BLEU), tour par tour :
  - je porte ROUGE, je vois ROUGE : +1 sur ROUGE -> différence +1
  - je porte ROUGE, je vois BLEU : -1 sur ROUGE -> différence -1
  - je porte BLEU, je vois BLEU : +1 sur BLEU -> différence -1
  - je porte BLEU, je vois ROUGE : -1 sur BLEU -> différence +1
- dans tous les cas : +1 quand je vois ROUGE, -1 quand je vois BLEU, quelle que soit la couleur portée
- donc total ROUGE - total BLEU = (ROUGE vus) - (BLEU vus), c'est exactement le calcul de la majorité simple (et même règle en cas d'égalité)
- -> avec des gains +1/-1, les deux règles du cours sont la même règle. Avec des gains 1/0 elles seraient différentes, mais la récompense cumulée se bloque (voir Impasses).
- conséquence pour l'étape 2 : on n'a en fait qu'une seule règle de référence.

### Question : quelle couleur l'emporte ? (29/11)

Même expérience (capture ci-dessus).

- ROUGE gagne 512 fois sur 1000 (51,2 %) : aucune couleur n'est favorisée. Avec 1000 graines, l'incertitude est d'environ ±3 %, donc 51,2 % n'est pas différent de 50 %.
- C'est normal : le jeu est symétrique, rien dans les règles ne distingue ROUGE de BLEU.
- Ce qui décide, c'est la majorité de départ : quand une couleur est majoritaire au tour 1 (915 parties, les 85 autres partent de 50/50), elle gagne 870 fois sur 915 (95 %).
- Explication : chaque agent suit ce qu'il voit le plus souvent ; la couleur majoritaire est vue plus souvent, donc de plus en plus d'agents la prennent, et elle devient encore plus majoritaire (effet boule de neige).
- Les 5 % restants (hypothèse, non mesurée) : quand les deux couleurs sont presque à égalité au départ (par exemple 51/49), le hasard des premières paires peut renverser cette petite majorité.
- -> la convention n'est pas "choisie" : elle amplifie le petit déséquilibre du tirage initial.

---

## 4. Étape 2 : nouvelles règles

### Comparaison avec l'étape 1

---

## 5. Étape 3 : modifier le jeu

### Choix des modifications

### Prédictions (écrites avant de lancer)

### Modification 1 :

### Modification 2 :

### Conclusion de l'étape 3

---

## 6. Impasses

### Gains 1/0 : la plus forte récompense cumulée se bloque (27/11, repérée avant de coder)

- Premier choix : gain 1 si même couleur, 0 sinon.
- Problème : un agent ne cumule des gains que sur la couleur qu'il porte. Il porte ROUGE au départ -> total BLEU = 0, total ROUGE >= 0. BLEU ne dépasse jamais ROUGE, et en cas d'égalité l'agent garde sa couleur -> il garde ROUGE pour toujours, même s'il perd à chaque tour. Personne ne change jamais : aucune convergence possible.
- La majorité simple n'est pas concernée : elle n'utilise pas les gains, seulement les couleurs vues.

---

## 7. Utilisation de l'IA
