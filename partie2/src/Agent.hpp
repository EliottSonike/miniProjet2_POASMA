#pragma once

#include <random>

#include "Strategie.hpp"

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
    bool tetu = false;         
    bool prefereRouge = false; 
};
