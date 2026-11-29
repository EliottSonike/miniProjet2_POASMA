#pragma once

#include <random>
#include <vector>

#include "Agent.hpp"

// Ce qu'on mesure à la fin d'une partie
struct ResultatPartie {
    bool converge;          // tous de la même couleur avant maxTours ?
    int nbTours;            // tours joués (= maxTours si pas convergé)
    Couleur gagnante;       // couleur commune si converge (sans valeur sinon)
    int nbRougeDepart;      // nombre d'agents ROUGE au tour 1 (pour "quelle couleur l'emporte ?")
};

// Réglages des modifications de l'étape 3 (par défaut : jeu de base)
struct Options {
    int nbTetus = 0;          // les nbTetus premiers agents sont ROUGE et ne changent jamais
    int nbPrefereRouge = 0;   // les nbPrefereRouge premiers agents gagnent +2 en ROUGE
};

// Crée taille agents, chacun ROUGE ou BLEU au hasard (50/50), tous avec la même stratégie.
// Ce sont les premiers tirages du générateur -> même graine = même départ, quelle que soit la stratégie.
std::vector<Agent> creerPopulation(int taille, Strategie* strategie, std::mt19937& rng, const Options& options = Options());

// Un tour : mélange, paires (0-1, 2-3, ...), chacun enregistre la rencontre, PUIS chacun se met à jour.
void jouerTour(std::vector<Agent>& population, std::mt19937& rng);

// Vrai si tous les agents portent la même couleur.
bool tousPareils(const std::vector<Agent>& population);

// Une partie complète avec une graine : crée la population, joue jusqu'à convergence ou maxTours.
ResultatPartie partie(int taille, int maxTours, Strategie* strategie, unsigned int graine, const Options& options = Options());
