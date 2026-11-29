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
    // TODO étape 3 (Gains asymétriques) : si prefereRouge, que les couleurs sont égales et que couleurActuelle est ROUGE
    //      -> ajouter +2 au lieu de +1 (garder les deux autres cas comme avant)
    if(couleurActuelle == couleurPartenaire){
        if(prefereRouge && couleurActuelle == Couleur::ROUGE){
            memoireAgent.gains.push_back(2);  
        }else{
            memoireAgent.gains.push_back(1);
        }
    }
    else{
        memoireAgent.gains.push_back(-1);
    }
}

void Agent::mettreAJour(std::mt19937& rng) {
    if (tetu){
        return;
    }
    couleurActuelle = strategieAgent->choisir(couleurActuelle,memoireAgent,rng);
}

void Agent::rendreTetu() {
    tetu = true;
}

void Agent::donnerPreferenceRouge() {
    prefereRouge = true;
}
