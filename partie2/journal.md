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

- Langage : C++ comme à la partie 1 (Makefile, src/, un fichier par règle).

- Le jeu :
  - chaque agent porte ROUGE ou BLEU tiré au hasard (50/50) au premier tour
  - à chaque tour la population est mélangée puis découpée en paires
  - chaque agent ne voit que la couleur de son partenaire
  - gain : +1 si même couleur que le partenaire et -1 sinon 
  - après le tour chaque agent garde ou change sa couleur selon sa règle

- Convergence : la partie s'arrête dès que tous les agents portent la même couleur. On note le nombre de tours et la couleur gagnante. Une partie qui atteint le maximum de tours est "non convergée".

- Graines : une graine par partie de 1 à 1000. Les mêmes graines servent pour toutes les règles -> une graine donne la même population de départ quelle que soit la règle.

### Paramètres

| Paramètre               | Valeur            | Raison                                                                                                  |
|-------------------------|-------------------|---------------------------------------------------------------------------------------------------------|
| Taille de la population | 100               | assez grand pour qu'une convention émerge et assez petit pour lancer 1000 parties vite. Pair -> tout le monde joue à chaque tour |
| Longueur de la mémoire  | tout l'historique | la plus forte récompense cumulée est définie sur tout l'historique                                      |
| Nombre maximal de tours | 10 000            | bien au-dessus des temps attendus -> une partie qui l'atteint est bloquée et non lente                  |
| Nombre de graines       | 1000              | une proportion est estimée à environ ±3 % près                                                          |
| Gains                   | +1 / -1           | le cours ne donne pas de valeurs. Avec 1/0 la plus forte récompense cumulée ne change jamais de couleur |

---

## 2. Règles de mise à jour

### Règles du cours

Le cours (diapo 49) propose quatre règles. On garde la majorité simple et la plus forte récompense cumulée.

**Plus forte récompense cumulée**
- Fonctionnement : pour chaque couleur l'agent additionne les gains obtenus en la portant et porte celle qui a le plus grand total.
- Devrait bien fonctionner : une couleur majoritaire rapporte plus souvent donc de plus en plus d'agents la gardent.
- Devrait mal fonctionner : au début à 50/50 les totaux sont proches donc la convergence peut être lente. Avec tout l'historique un agent met longtemps à changer.

**Majorité simple**
- Fonctionnement : l'agent porte la couleur qu'il a vue le plus souvent chez ses partenaires depuis le début.
- Devrait bien fonctionner : la mémoire de chaque agent est une estimation de la couleur majoritaire donc tout le monde suit la majorité.
- Devrait mal fonctionner : avec tout l'historique l'avis se fige vite. Si la population est presque à 50/50 les agents peuvent rester partagés longtemps.

**Égalité** : l'agent garde sa couleur. Changer sans raison ajouterait du bruit.

### Nouvelles règles (étape 2)

Au départ je voulais ajouter WSLS comme dans la partie 1 mais elle ne peut pas converger, alors je suis parti sur aurte chose.

**Majorité récente**
- Fonctionnement : l'agent porte la couleur qu'il a vue le plus souvent parmi ses 5 derniers partenaires. Égalité -> il garde sa couleur.
- Origine : la majorité simple du cours avec une mémoire limitée aux derniers partenaires au lieu de tout l'historique.
- Pourquoi 5 : impair -> pas d'égalité une fois la mémoire remplie. Assez petit pour oublier le début et assez grand pour ne pas suivre une seule rencontre.
- Devrait bien marcher : elle regarde la population telle qu'elle est maintenant -> elle suit plus vite la couleur qui gagne du terrain.
- Devrait mal marcher : 5 partenaires est un petit échantillon -> l'agent peut changer à tort et la convergence peut être moins sûre.

**Patient**
- Fonctionnement : l'agent change de couleur seulement s'il a perdu ses 2 dernières rencontres.
- Origine : WSLS de la partie 1 (perdu -> change) qui ne converge pas ici (voir Impasses). Comme Tit for Two Tats on attend 2 défaites au lieu d'une avant de réagir.
- Pourquoi 2 : c'est le plus petit nombre qui évite le blocage de WSLS. Plus de défaites -> la minorité changerait trop lentement.
- Devrait bien marcher : deux défaites de suite indiquent une couleur minoritaire. La minorité perd plus souvent donc change plus souvent -> la majorité grossit.
- Devrait mal marcher : elle ne regarde que 2 tours. À 50/50 beaucoup d'agents perdent et changent en même temps -> risque d'oscillations.

---

## 3. Étape 1 : le jeu de base

### Moteur et tests (29/11)

- Le moteur crée la population puis à chaque tour il forme les paires. Chaque agent enregistre sa rencontre puis tout le monde se met à jour en même temps.
- Premier test : une partie avec la graine 1 pour chaque règle du cours.

Commande : `cd partie2` puis `make` puis `.\teeshirt.exe test`

![Test partie, graine 1](captures/TestPartie.png)

- Les deux règles partent de la même population (47 ROUGE).
- La couleur minoritaire au départ perd.
- Les deux règles convergent en exactement 27 tours -> à vérifier sur 1000 graines.

### Mesure du temps de convergence (29/11)

1000 parties par règle (graines 1 à 1000).

Commande : `.\teeshirt.exe etape1`

![Étape 1, 1000 graines](captures/Etape1.png)

| Règle                         | Converge    | Tours moyen | Min | Max |
|-------------------------------|-------------|-------------|-----|-----|
| Plus forte récompense cumulée | 1000 / 1000 | 25,6        |  9  | 101 |
| Majorité simple               | 1000 / 1000 | 25,6        |  9  | 101 |

- Les deux règles convergent toujours en 25 tours en moyenne. Le maximum de 10 000 tours n'est jamais atteint.

**Les deux règles donnent exactement les mêmes chiffres.** Démonstration avec la différence (total ROUGE - total BLEU) de la récompense cumulée :
- je porte ROUGE et je vois ROUGE : +1 sur ROUGE -> différence +1
- je porte ROUGE et je vois BLEU  : -1 sur ROUGE -> différence -1
- je porte BLEU et je vois BLEU   : +1 sur BLEU  -> différence -1
- je porte BLEU et je vois ROUGE  : -1 sur BLEU  -> différence +1

Dans tous les cas la différence fait +1 quand je vois ROUGE et -1 quand je vois BLEU. Donc total ROUGE - total BLEU = ROUGE vus - BLEU vus. C'est le calcul de la majorité simple -> avec des gains +1/-1 les deux règles du cours sont la même règle.

### Question : quelle couleur l'emporte ? 

Même expérience (capture ci-dessus).

- ROUGE gagne 512 fois sur 1000 (51,2 %) -> aucune couleur n'est favorisée. L'écart à 50 % est dans les ±3 % de la mesure.
- Le jeu est symétrique : rien ne distingue ROUGE de BLEU.
- Ce qui décide est la majorité de départ. Quand une couleur est majoritaire au tour 1 elle gagne 870 fois sur 915 (95 %). Les 85 autres parties partent de 50/50.
- Explication : la couleur majoritaire est vue plus souvent donc de plus en plus d'agents la prennent.
- Hypothèse non mesurée pour les 5 % restants : avec un départ serré (51/49) le hasard des premières paires peut renverser la majorité.

---

## 4. Étape 2 : nouvelles règles

### Comparaison avec l'étape 1 (29/11)

Mêmes paramètres que l'étape 1.

Commande : `.\teeshirt.exe etape2`

![Étape 2, 1000 graines](captures/Etape2.png)

| Règle                         | Converge    | Tours moyen | Min | Max | Majorité de départ gagne |
|-------------------------------|-------------|-------------|-----|-----|--------------------------|
| Plus forte récompense cumulée | 1000 / 1000 | 25,6        |  9  | 101 |       870 / 915 (95,1 %) |
| Majorité simple               | 1000 / 1000 | 25,6        |  9  | 101 |       870 / 915 (95,1 %) |
| Majorité récente              | 1000 / 1000 | 17,7        |  9  |  41 |       865 / 915 (94,5 %) |
| Patient                       | 1000 / 1000 | 15,0        |  7  |  40 |       847 / 915 (92,6 %) |

**Laquelle converge le plus vite ?** Patient puis Majorité récente puis les règles du cours.
- Les nouvelles règles sont plus rapides et leur pire cas est plus court.
- Majorité du cours : ce que l'agent a vu au début à 50/50 compte encore -> il lui faut beaucoup de rencontres pour basculer.
- Majorité récente : elle oublie -> elle suit tout de suite la couleur qui monte.
- Patient : un agent minoritaire perd souvent donc perd vite 2 fois de suite et change.

**Laquelle converge le plus sûrement ?**
- Toutes convergent dans 100 % des parties.
- La différence est dans la couleur qui gagne. La majorité du cours suit le plus souvent la majorité de départ (95,1 %) et Patient le moins souvent (92,6 %).
- Moins une règle regarde de rencontres plus le hasard du début peut renverser la majorité de départ.

**Comparaison avec les prédictions (section 2)**
- Majorité récente "plus rapide" -> confirmé. "Moins sûre" -> pas sur la convergence et l'écart avec la majorité (94,5 % contre 95,1 %) reste dans le hasard de la mesure.
- Patient "la majorité grossit" -> confirmé. "Oscillations" -> aucune partie bloquée. L'effet se voit seulement dans les 92,6 %.

---

## 5. Étape 3 : modifier le jeu

### Choix des modifications

2 modifications : **Têtus** et **Gains asymétriques**.
- Mémoire : écartée car Majorité récente teste déjà une mémoire courte.
- Voisinage : écarté car il faut refaire toute la formation des paires.
- Têtus : une petite minorité qui ne change jamais peut-elle imposer sa couleur ou empêcher l'accord ?
- Gains asymétriques : une couleur qui rapporte plus à certains agents (cinéma / concert du cours 4) devient-elle plus souvent la convention ?

**Paramètres**
- Têtus : 5 agents sur 100 sont ROUGE et ne changent jamais. Tous de la même couleur sinon la convergence serait impossible par définition. 5 % -> "une petite part" comme le dit le sujet : assez peu pour que la majorité puisse les ignorer.
- Gains asymétriques : 20 agents sur 100 gagnent +2 au lieu de +1 quand ils gagnent en ROUGE. Perdre vaut toujours -1.
  - 20 agents : une minorité qui ne peut pas imposer ROUGE seule mais assez nombreuse pour qu'un effet se voie sur 1000 parties.
  - +2 : le double du gain normal comme dans cinéma / concert où chacun préfère nettement sa sortie. Gagner en BLEU vaut toujours +1 -> se mettre d'accord reste mieux que perdre (deux équilibres de Nash).
- Le reste ne change pas : 100 agents, 10 000 tours au maximum, graines 1 à 1000, les 4 règles.
- Après coup : le maximum est passé à 1000 tours pour les têtus seulement (voir Impasses).

### Prédictions

**Têtus**
- ROUGE majoritaire au départ : convergence vers ROUGE un peu plus vite.
- BLEU majoritaire au départ : les 95 autres finissent BLEU mais les têtus restent ROUGE -> partie non convergée.
- Donc environ la moitié des parties convergent.
- Patient pourrait faire changer quelques BLEU mais pas assez pour renverser la majorité.

**Gains asymétriques**
- Majorité, Majorité récente et Patient ne regardent pas la valeur des gains -> résultats identiques à l'étape 2.
- La récompense cumulée est la seule touchée. Elle n'est plus identique à la majorité. Les agents qui préfèrent ROUGE restent ROUGE plus longtemps -> ROUGE gagne plus souvent qu'à l'étape 1 et la convergence reste à 100 %.

Commandes : `.\teeshirt.exe tetus` et `.\teeshirt.exe gains`

![Étape 3 : tetus puis gains](captures/Etape3.png)

### Modification 1 : Têtus (29/11)

Commande : `.\teeshirt.exe tetus` (1000 tours au maximum, voir Impasses)

![Têtus, max 1000 tours](captures/Tetus.png)

| Règle                 | Converge    | Tours moyen | Min | Max | ROUGE gagne | Majorité de départ gagne |
|-----------------------|-------------|-------------|-----|-----|-------------|--------------------------|
| Récompense cumulée    | 890 / 1000  | 19,7        |  9  |  91 | 890 / 890   |                668 / 810 |
| Majorité simple       | 890 / 1000  | 19,7        |  9  |  91 | 890 / 890   |                668 / 810 |
| Majorité récente      | 933 / 1000  | 14,7        |  8  |  39 | 933 / 933   |                668 / 851 |
| Patient               | 834 / 1000  | 13,3        |  6  |  41 | 834 / 834   |                665 / 759 |

Sans têtus (étape 2) toutes les règles convergeaient dans 1000 parties sur 1000.

- La récompense cumulée donne les mêmes chiffres qu'au premier lancement à 10 000 tours (arrêté après cette règle) -> baisser le maximum à 1000 ne change pas les résultats.
- La majorité simple donne exactement les chiffres de la récompense cumulée. Les têtus ne changent pas les gains donc la démonstration de l'étape 1 tient toujours.

Comparaison avec la prédiction :
- "Un peu plus vite vers ROUGE" -> confirmé pour toutes les règles (19,7 tours contre 25,6 pour la majorité, 13,3 contre 15,0 pour Patient).
- "Environ la moitié convergent" -> **faux** : entre 834 et 933 parties sur 1000 convergent selon la règle et toutes vers ROUGE.
- "Patient pourrait faire changer quelques BLEU mais pas assez" -> faux dans l'autre sens. Patient est la règle qui converge le moins (83 %) et Majorité récente celle qui converge le plus (93 %).
- La majorité de départ ne gagne plus que 82 % du temps contre 95 % sans têtus (règles du cours) -> les têtus renversent souvent une majorité BLEU.

Explication de l'écart :
- Les 5 têtus sont forcés en ROUGE -> il y a en moyenne 2,5 ROUGE de plus au départ.
- Surtout tout se joue dans les premiers tours. Quand la population est proche de 50/50 les têtus ne lâchent jamais alors que les autres ROUGE peuvent changer. Ces quelques voix fixes font pencher la majorité vers ROUGE puis l'effet boule de neige fait le reste.
- La prédiction regardait la situation finale alors que tout se décide au début.
- Majorité récente ne regarde que ses 5 derniers partenaires -> une rencontre avec un têtu pèse plus lourd dans sa mémoire et elle bascule plus facilement vers ROUGE.
- Patient ne change qu'après 2 défaites. Un BLEU de la majorité perd rarement 2 fois de suite contre des têtus -> la majorité BLEU tient plus souvent et la partie ne converge pas.

### Modification 2 : Gains asymétriques (29/11)

Commande : `.\teeshirt.exe gains`

![Gains asymétriques](captures/Gains.png)

| Règle                                  | Converge    | Tours moyen | Min | Max | ROUGE gagne | Majorité de départ gagne |
|----------------------------------------|-------------|-------------|-----|-----|-------------|--------------------------|
| Récompense cumulée sans préférence     | 1000 / 1000 | 25,6        |  9  | 101 | 512 / 1000  |                870 / 915 |
| Récompense cumulée avec 20 préférences | 1000 / 1000 | 29,6        | 11  | 235 | 636 / 1000  |                818 / 915 |

Comparaison avec la prédiction :
- Majorité, Majorité récente et Patient donnent exactement les chiffres de l'étape 2 -> confirmé.
- Seule la récompense cumulée change -> confirmé.
- ROUGE gagne plus souvent -> confirmé : 63,6 % avec seulement 20 agents qui le préfèrent.
- Convergence 100 % -> confirmé.
- Non prévu : l'accord est plus lent (29,6 tours et jusqu'à 235). Quand BLEU est majoritaire les 20 agents qui préfèrent ROUGE résistent plus longtemps avant de passer en BLEU.

### Conclusion de l'étape 3

- 5 % de têtus suffisent presque toujours à imposer leur couleur car tout se joue au début. Une règle à mémoire courte (Majorité récente) leur cède le plus et une règle patiente (Patient) leur résiste le plus.
- Avec des gains asymétriques seule la règle qui regarde la valeur des gains est influencée. La couleur préférée gagne plus souvent mais l'accord est plus lent. Les règles qui regardent les couleurs ou les défaites ignorent les préférences.

---

## 6. Impasses

### Gains 1/0 : la plus forte récompense cumulée se bloque

- Premier choix : gain 1 si même couleur et 0 sinon.
- Un agent ne cumule des gains que sur la couleur qu'il porte. S'il porte ROUGE au départ son total BLEU reste à 0 et son total ROUGE ne descend jamais sous 0. BLEU ne dépasse donc jamais ROUGE -> l'agent garde ROUGE pour toujours même s'il perd à chaque tour.
- Choix : gains +1 / -1. Une défaite fait baisser le total de la couleur portée et l'agent finit par essayer l'autre.

### Étape 2 : WSLS ne peut pas converger 

- Première idée : WSLS (gagné -> garde, perdu -> change).
- Tout le monde se met à jour en même temps. Dans une paire ROUGE-BLEU les deux perdent et changent (WSLS).
- Exemple : R R R B avec les paires (R,R) et (R,B) donne R R B R -> toujours 3 ROUGE.
- Le nombre de ROUGE ne change donc jamais et la partie ne peut pas converger.
- En partie 1 WSLS marchait car on rejouait contre le même adversaire.
- Choix : la règle Patient qui attend 2 défaites de suite.

### Étape 3 : le mode `tetus` est trop long

- Le premier lancement de `.\teeshirt.exe tetus` avec 10 000 tours au maximum a tourné plusieurs minutes. Il a été arrêté après la première règle.
- Cause : avec les têtus certaines parties ne convergent jamais et vont jusqu'au maximum de tours. La récompense cumulée et la majorité relisent toute la mémoire à chaque tour -> au tour 10 000 chaque agent relit 10 000 cases. Cela fait environ 5 milliards de lectures par partie bloquée.
- Aux étapes 1 et 2 le problème ne se voyait pas car toutes les parties duraient moins de 101 tours.
- Choix : maximum à 1000 tours pour le mode `tetus` seulement (constante `MAX_TOURS_TETUS` dans `main.cpp`). C'est encore 10 fois plus que la pire partie observée (101 tours) -> une partie qui l'atteint est bien bloquée.
- Vérification : la récompense cumulée donne exactement les mêmes chiffres avec 1000 et avec 10 000 tours. Le lancement prend 7 secondes.

---

## 7. Utilisation de l'IA

- Ce journal a été restructuré à l'aide de Claude (mise en forme et organisation des sections).
