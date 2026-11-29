#include "MeilleureRecompenseCumulee.hpp"

#include <cstddef>

Couleur MeilleureRecompenseCumulee::choisir(Couleur couleurActuelle, const Memoire& memoireAgent, std::mt19937&) {
    int totalR = 0;
    int totalB = 0;

    for(std::size_t i = 0; i < memoireAgent.couleursPartenaires.size(); i++){
        if(memoireAgent.couleursPortees[i] == Couleur::ROUGE){
            totalR += memoireAgent.gains[i];
        }
        else{
            totalB += memoireAgent.gains[i];
        }
    }
    // 3. totalR > totalB -> ROUGE ; totalB > totalR -> BLEU ; égalité -> couleurActuelle
    if (totalR > totalB){
        return Couleur::ROUGE;
    }
    else if (totalR < totalB){
        return Couleur::BLEU;
    }
    else{
        return couleurActuelle;
    }
}

std::string MeilleureRecompenseCumulee::nom() const {
    return "RECOMPENSE_CUMULE";
}
