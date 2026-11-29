#pragma once

#include <random>

#include "Strategie.hpp"

// Un agent : sa couleur actuelle, sa mémoire, sa stratégie (règle de mise à jour)
class Agent {
public:
    Agent(Couleur couleurDepart, Strategie* strategieDonnee);

    Couleur getCouleurActuelle() const;
    const Memoire& getMemoireAgent() const;

    void enregistrer(Couleur couleurPartenaire);

    void mettreAJour(std::mt19937& rng);

    // étape 3
    void rendreTetu();
    void donnerPreferenceRouge();

private:
    Couleur couleurActuelle;
    Memoire memoireAgent;
    Strategie* strategieAgent;
    bool tetu = false;          // Têtus : ne change jamais de couleur
    bool prefereRouge = false;  // Gains asymétriques : gagner en ROUGE rapporte +2
};
