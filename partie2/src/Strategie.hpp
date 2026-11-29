#pragma once

#include <random>
#include <string>
#include <vector>

#include "Couleur.hpp"

struct Memoire {
    std::vector<Couleur> couleursPortees;    
    std::vector<Couleur> couleursPartenaires;
    std::vector<int> gains;
};

class Strategie {
public:
    virtual ~Strategie() = default;
    virtual Couleur choisir(Couleur couleurActuelle, const Memoire& memoireAgent, std::mt19937& rng) = 0;
    virtual std::string nom() const = 0;
};
