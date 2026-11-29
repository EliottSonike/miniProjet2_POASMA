#include "Agent.hpp"

Agent::Agent(Couleur couleurDepart, Strategie* strategieDonnee)
{
    couleurActuelle = couleurDepart;
    strategieAgent = strategieDonnee;
}

Couleur Agent::getCouleurActuelle() const {
    return couleurActuelle;
}

const Memoire& Agent::getMemoireAgent() const {
    return memoireAgent;
}

void Agent::enregistrer(Couleur couleurPartenaire) {
    //enregistre la couleur portée
    memoireAgent.couleursPortees.push_back(couleurActuelle);
    //enregistre la couleur portée par le partenaire
    memoireAgent.couleursPartenaires.push_back(couleurPartenaire);
    //les compares
    if(couleurActuelle == couleurPartenaire){
        memoireAgent.gains.push_back(1);
    }
    else{
        memoireAgent.gains.push_back(-1);
    }
}

void Agent::mettreAJour(std::mt19937& rng) {
    couleurActuelle = strategieAgent->choisir(couleurActuelle,memoireAgent,rng);
}
