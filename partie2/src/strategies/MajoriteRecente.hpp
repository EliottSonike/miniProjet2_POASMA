#pragma once

#include "../Strategie.hpp"

// Majorité récente (étape 2) :
// porte la couleur vue le plus souvent parmi les 5 derniers partenaires ; égalité -> garde sa couleur
class MajoriteRecente : public Strategie {
public:
    Couleur choisir(Couleur couleurActuelle, const Memoire& memoireAgent, std::mt19937& rng) override;
    std::string nom() const override;
};
