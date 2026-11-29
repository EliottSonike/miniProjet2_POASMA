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

Choix (29/11) : deux règles simples, absentes du cours, qui ne regardent que ce que l'agent a observé lui-même.
Les deux premières idées (WSLS et imitation du dernier partenaire) ne peuvent pas converger dans ce jeu : voir Impasses.
Avant de les retenir, un essai rapide (hors du projet) a vérifié qu'elles peuvent converger ; les mesures ci-dessous viennent du programme.

**Majorité récente**
- Fonctionnement : l'agent porte la couleur qu'il a vue le plus souvent parmi ses 5 derniers partenaires (égalité ou mémoire vide -> il garde sa couleur).
- Origine : variante de la majorité simple du cours (diapo 49), avec une mémoire courte au lieu de tout l'historique.
- Devrait bien fonctionner : elle se fie à ce qu'il a vu récemment, donc à la population telle qu'elle est maintenant, pas telle qu'elle était il y a 50 tours -> elle suit plus vite la couleur qui gagne du terrain, convergence peut-être plus rapide que la majorité simple.
- Devrait mal fonctionner : 5 partenaires, c'est un petit échantillon -> une série de partenaires de la couleur minoritaire peut faire changer l'agent "à tort" ; au départ à 50/50, les agents peuvent changer d'avis souvent -> convergence peut-être moins sûre.

**Patient**
- Fonctionnement : l'agent change de couleur seulement s'il a perdu ses 2 dernières rencontres ; sinon il garde sa couleur.
- Origine : variante de Win-Stay Lose-Shift (Nowak et Sigmund, 1993), déjà codée en partie 1 (WSLS), rendue "patiente" : une défaite ne suffit plus pour changer.
- Devrait bien fonctionner : une défaite peut être de la malchance (un mauvais partenaire), deux de suite indiquent que sa couleur est probablement minoritaire ; les agents de la couleur minoritaire perdent plus souvent, donc changent plus souvent -> la majorité grossit.
- Devrait mal fonctionner : elle ne regarde que les 2 derniers tours, sans rien savoir de la population ; quand les couleurs sont à 50/50, tout le monde perd souvent et beaucoup d'agents changent en même temps -> risque d'oscillations.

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

Règles ajoutées : Majorité récente et Patient (description et prédictions : section 2, Impasses pour les règles écartées).

### Comparaison avec l'étape 1 (29/11)

Mêmes paramètres que l'étape 1 : 1000 parties par règle (graines 1 à 1000), N = 100, max 10 000 tours.

Commande : `cd partie2`, `make`, puis `.\teeshirt.exe etape2`

![Étape 2, 1000 graines](captures/Etape2.png)

| Règle | Converge | Tours moyen | Min | Max | Majorité de départ gagne |
|---|---|---|---|---|---|
| Plus forte récompense cumulée | 1000 / 1000 | 25,6 | 9 | 101 | 870 / 915 (95,1 %) |
| Majorité simple | 1000 / 1000 | 25,6 | 9 | 101 | 870 / 915 (95,1 %) |
| Majorité récente | 1000 / 1000 | 17,7 | 9 | 41 | 865 / 915 (94,5 %) |
| Patient | 1000 / 1000 | 15,0 | 7 | 40 | 847 / 915 (92,6 %) |

**Laquelle converge le plus vite ?** Patient, puis Majorité récente, puis les règles du cours.
- Les deux nouvelles règles sont environ 40 % plus rapides, et leur pire cas est 2,5 fois plus court (40 tours au lieu de 101).
- Pourquoi la majorité du cours est lente : mémoire illimitée -> ce que l'agent a vu au début (quand c'était 50/50) continue de compter ; il faut beaucoup de nouvelles rencontres pour faire basculer son compte (l'inertie prévue en section 2).
- Majorité récente : elle oublie, elle ne regarde que les 5 derniers partenaires -> elle suit tout de suite la couleur qui gagne du terrain.
- Patient : pas besoin d'historique. Un agent de la couleur minoritaire perd souvent, donc perd vite 2 fois de suite et change ; plus la minorité est petite, plus ses agents changent vite.

**Laquelle converge le plus sûrement ?**
- Toutes convergent dans 100 % des parties : elles sont aussi sûres pour atteindre une convention.
- La différence est dans la couleur qui gagne : la majorité du cours suit le plus souvent la majorité de départ (95,1 %), Patient le moins souvent (92,6 %).
- Pourquoi : Patient décide sur 2 rencontres seulement, la majorité récente sur 5, la majorité du cours sur tout l'historique -> moins on regarde de rencontres, plus le hasard des premières paires peut renverser une petite majorité de départ.
- Quelle couleur l'emporte : toujours pas de couleur favorisée (ROUGE gagne 51 à 52 % du temps pour les 4 règles).

**Comparaison avec les prédictions (section 2)** :
- Majorité récente : "convergence peut-être plus rapide" -> confirmé (17,7 tours contre 25,6). "Peut-être moins sûre" -> pas sur la convergence (100 %), mais un peu plus souvent contre la majorité de départ (94,5 % contre 95,1 %, écart faible).
- Patient : "la majorité grossit" -> confirmé, c'est la plus rapide. "Risque d'oscillations à 50/50" -> pas d'oscillations qui bloquent (100 % de convergence, max 40 tours) ; l'effet se voit seulement dans les 92,6 %.

---

## 5. Étape 3 : modifier le jeu

### Choix des modifications (29/11)

Travail seul -> 2 modifications. Retenues : **Têtus** et **Gains asymétriques**.
- Mémoire : écartée, la règle Majorité récente (étape 2) teste déjà une mémoire courte.
- Voisinage : écartée, il faudrait changer toute la formation des paires (grille, voisins libres), trop long pour le temps restant.
- Têtus : question "une petite minorité qui ne change jamais peut-elle imposer sa couleur, ou empêcher l'accord ?"
- Gains asymétriques : question "si une couleur rapporte plus à certains agents (cinéma / concert du cours 4), devient-elle la convention plus souvent ?"
- Les deux sont simples à ajouter : un réglage en plus dans `partie`, un attribut en plus dans `Agent`.

**Paramètres**
- Têtus : 5 agents sur 100 (5 %, "une petite part"), tous ROUGE, ils ne changent jamais de couleur. Les 95 autres tirent leur couleur au hasard comme avant.
  Tous de la même couleur : avec des têtus des deux couleurs, la convergence (tous pareils) serait impossible par définition, il n'y aurait rien à mesurer.
- Gains asymétriques : 20 agents sur 100 préfèrent ROUGE : gagner en ROUGE leur rapporte +2 au lieu de +1 (gagner en BLEU : +1, perdre : -1 comme avant). Les 80 autres gardent les gains normaux.
  Comme cinéma / concert (cours 4, diapo 43) : se coordonner reste mieux que perdre, mais une des deux conventions vaut plus pour certains.
- Le reste ne change pas : N = 100, max 10 000 tours, graines 1 à 1000, les 4 règles.

### Prédictions (écrites avant de lancer, 29/11)

**Têtus (5 ROUGE qui ne changent jamais)**
- Quand ROUGE est majoritaire au départ : convergence vers ROUGE comme avant, peut-être un peu plus vite (les têtus poussent dans le même sens).
- Quand BLEU est majoritaire au départ : les 95 autres devraient quand même finir BLEU (les 5 têtus sont trop peu nombreux pour renverser la majorité), mais les têtus restent ROUGE -> jamais "tous pareils" -> partie non convergée à 10 000 tours.
- Donc : environ la moitié des parties convergent (celles où ROUGE l'emporte), un peu plus de 50 % peut-être car les têtus aident ROUGE quand le départ est serré.
- Différence entre règles : Patient pourrait faire changer quelques BLEU de temps en temps (2 défaites de suite contre des têtus), mais pas assez pour renverser la majorité.

**Gains asymétriques (20 agents préfèrent ROUGE)**
- Majorité, Majorité récente : elles ne regardent pas les gains -> résultats exactement identiques à l'étape 2.
- Patient : elle ne regarde que les défaites (-1), qui ne changent pas -> résultats exactement identiques à l'étape 2.
- Plus forte récompense cumulée : c'est la seule règle touchée. Elle n'est plus identique à la majorité (la démonstration de l'étape 1 suppose des gains +1/-1). Les agents qui préfèrent ROUGE comptent leurs victoires en ROUGE double -> ils restent ROUGE plus longtemps -> ROUGE devrait gagner plus souvent qu'à l'étape 1 (plus de 51 %), et la majorité de départ un peu moins souvent quand elle est BLEU. Convergence toujours 100 %.

### Modification 1 : Têtus

### Modification 2 : Gains asymétriques

### Conclusion de l'étape 3

---

## 6. Impasses

### Gains 1/0 : la plus forte récompense cumulée se bloque (27/11, repérée avant de coder)

- Premier choix : gain 1 si même couleur, 0 sinon.
- Problème : un agent ne cumule des gains que sur la couleur qu'il porte. Il porte ROUGE au départ -> total BLEU = 0, total ROUGE >= 0. BLEU ne dépasse jamais ROUGE, et en cas d'égalité l'agent garde sa couleur -> il garde ROUGE pour toujours, même s'il perd à chaque tour. Personne ne change jamais : aucune convergence possible.
- La majorité simple n'est pas concernée : elle n'utilise pas les gains, seulement les couleurs vues.

### Étape 2 : WSLS et imitation du dernier partenaire ne peuvent pas converger (29/11, repéré avant de coder)

- Premières idées de nouvelles règles :
  - WSLS (Win-Stay Lose-Shift, comme en partie 1) : gagné -> garde sa couleur, perdu -> change
  - imitation : porter la couleur de son dernier partenaire
- Problème : tout le monde se met à jour en même temps.
  - paire de même couleur : les deux gagnent / copient la même couleur -> personne ne change
  - paire ROUGE-BLEU : les deux perdent -> les deux changent (WSLS), ou chacun copie l'autre (imitation) -> ils échangent leurs couleurs
  - exemple : R R R B, paires (R,R) (R,B) -> R R B R : toujours 3 ROUGE
- -> le nombre de ROUGE ne change jamais d'un tour à l'autre : on part avec 47 ROUGE, on reste à 47 pour toujours, la partie ne peut jamais converger (sauf si tout le monde a la même couleur dès le départ).
- Pourquoi WSLS marchait en partie 1 : on rejouait contre le même adversaire, alors qu'ici le partenaire change à chaque tour et les deux perdants changent au même moment.
- Pistes : ajouter du hasard (changer avec probabilité 1/2), ou rendre la règle "patiente" (changer après 2 défaites de suite) -> choix : règle Patient, plus simple et sans hasard.

---

## 7. Utilisation de l'IA
