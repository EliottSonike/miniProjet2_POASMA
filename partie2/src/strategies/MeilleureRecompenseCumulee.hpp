#pragma once

#include "../Strategie.hpp"

class MeilleureRecompenseCumulee : public Strategie {
public:
    Couleur choisir(Couleur couleurActuelle, const Memoire& memoireAgent, std::mt19937& rng) override;
    std::string nom() const override;
};
