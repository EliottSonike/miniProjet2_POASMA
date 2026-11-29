#include "MajoriteRecente.hpp"

Couleur MajoriteRecente::choisir(Couleur couleurActuelle, const Memoire& memoireAgent, std::mt19937&) {
    int taille = memoireAgent.couleursPartenaires.size();
    int debut = taille - 5 ; 
    if(debut < 0){
        debut = 0;
    }

    int nbR = 0;
    int nbB = 0;
    for(int i = debut; i < taille; i++){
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

std::string MajoriteRecente::nom() const {
    return "MAJORITE_RECENTE";
}
