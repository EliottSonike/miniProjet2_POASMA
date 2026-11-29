#pragma once

#include "../Strategie.hpp"

// Plus forte récompense cumulée (cours 5, diapo 49) :
// porte la couleur dont la somme des gains obtenus en la portant est la plus grande ; égalité -> garde sa couleur
class MeilleureRecompenseCumulee : public Strategie {
public:
    Couleur choisir(Couleur couleurActuelle, const Memoire& memoireAgent, std::mt19937& rng) override;
    std::string nom() const override;
};
