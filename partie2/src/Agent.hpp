#pragma once

#include <random>

#include "Strategie.hpp"

// Un agent : sa couleur actuelle, sa mémoire, sa stratégie (règle de mise à jour)
class Agent {
public:
    Agent(Couleur couleurDepart, Strategie* strategieDonnee);

    Couleur getCouleurActuelle() const;
    const Memoire& getMemoireAgent() const;

    // ajoute une case à la mémoire : ma couleur, celle du partenaire, le gain (+1 / -1)
    void enregistrer(Couleur couleurPartenaire);

    // demande la nouvelle couleur à la stratégie
    void mettreAJour(std::mt19937& rng);

private:
    Couleur couleurActuelle;    // couleur portée en ce moment
    Memoire memoireAgent;       // tout ce que l'agent a vécu
    Strategie* strategieAgent;  // non possédée : créée dans main et partagée, pas de delete ici
};
