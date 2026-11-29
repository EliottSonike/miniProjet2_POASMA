#pragma once

#include <random>
#include <vector>

#include "Agent.hpp"

struct ResultatPartie {
    bool converge;          
    int nbTours;            
    Couleur gagnante;       
    int nbRougeDepart;     
};

struct Options {
    int nbTetus = 0;         
    int nbPrefereRouge = 0;   //
};

std::vector<Agent> creerPopulation(int taille, Strategie* strategie, std::mt19937& rng, const Options& options = Options());

void jouerTour(std::vector<Agent>& population, std::mt19937& rng);

bool tousPareils(const std::vector<Agent>& population);

ResultatPartie partie(int taille, int maxTours, Strategie* strategie, unsigned int graine, const Options& options = Options());
