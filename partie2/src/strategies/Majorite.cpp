#include "Majorite.hpp"

Couleur Majorite::choisir(Couleur couleurActuelle, const Memoire& memoireAgent, std::mt19937&){
    int nbR = 0;
    int nbB = 0;
    for(std::size_t i = 0; i < memoireAgent.couleursPartenaires.size(); i++){
        if(memoireAgent.couleursPartenaires[i] == Couleur::ROUGE){
            nbR ++;
        }
        else{
            nbB ++;
        }
    }
    if(nbR > nbB){
        return Couleur::ROUGE;
    }
    else if (nbR < nbB){
        return Couleur::BLEU;
    }
    else{
        return couleurActuelle;
    }
}

std::string Majorite::nom() const{
    return "MAJORITE";
}
