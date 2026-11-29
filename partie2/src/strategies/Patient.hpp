#pragma once

#include "../Strategie.hpp"

// Patient (étape 2) :
// change de couleur seulement s'il a perdu ses 2 dernières rencontres ; sinon garde sa couleur
class Patient : public Strategie {
public:
    Couleur choisir(Couleur couleurActuelle, const Memoire& memoireAgent, std::mt19937& rng) override;
    std::string nom() const override;
};
