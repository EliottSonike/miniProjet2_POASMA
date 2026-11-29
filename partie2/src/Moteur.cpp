#include "Moteur.hpp"

#include <algorithm>
#include <cstddef>
#include <numeric>

std::vector<Agent> creerPopulation(int taille, Strategie* strategie, std::mt19937& rng, const Options& options) {
    std::vector<Agent> population;
    population.reserve(taille);
    std::uniform_int_distribution<int> tirage(0,1);
    for (int i = 0; i < taille; i++){
        // on tire pour tous les agents, même les têtus : même suite de tirages qu'à l'étape 1 et 2
        int tire = tirage(rng);
        Couleur couleur = Couleur::BLEU;
        if (tire == 1){
            couleur = Couleur::ROUGE;
        }
        if (i < options.nbTetus){
            couleur = Couleur::ROUGE;
        }

        Agent a(couleur, strategie);
        if (i < options.nbTetus){
            a.rendreTetu();
        }
        if (i < options.nbPrefereRouge){
            a.donnerPreferenceRouge();
        }
        population.push_back(a);
    }
    return population;
}

void jouerTour(std::vector<Agent>& population, std::mt19937& rng) {
    std::vector<int> indices(population.size());
    std::iota(indices.begin(), indices.end(), 0);

    std::shuffle(indices.begin(),indices.end(),rng);
 
    for (size_t i = 0; i + 1 < indices.size(); i += 2){
        Agent& a1 = population[indices[i]];
        Agent& a2 = population[indices[i + 1]];
        a1.enregistrer(a2.getCouleurActuelle());
        a2.enregistrer(a1.getCouleurActuelle());

    }

    for (size_t i = 0; i < population.size(); i++){
        population[i].mettreAJour(rng);
    }
}

bool tousPareils(const std::vector<Agent>& population) {
    Couleur couleurRef = population[0].getCouleurActuelle();
    for(size_t i = 1; i < population.size(); i++){
        if (couleurRef != population[i].getCouleurActuelle()){
            return false;
        }
    }
    return true;
}

ResultatPartie partie(int taille, int maxTours, Strategie* strategie, unsigned int graine, const Options& options) {
    std::mt19937 rng(graine);
    std::vector<Agent> population = creerPopulation(taille, strategie, rng, options);

    int nbR = 0;
    for(size_t i = 0; i < population.size(); i++){
        if(population[i].getCouleurActuelle() == Couleur::ROUGE){
            nbR ++;
        }
    }
    int tour = 0;
    while(!tousPareils(population) && tour < maxTours){
        jouerTour(population, rng);
        tour++;
    }
    ResultatPartie resultat;
    resultat.converge = tousPareils(population);
    resultat.nbTours = tour;
    resultat.gagnante = population[0].getCouleurActuelle();
    resultat.nbRougeDepart = nbR;
    return resultat;
}
