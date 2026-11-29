#pragma once
#include <string>

enum class Couleur {ROUGE, BLEU};

inline Couleur couleurOpposee(Couleur c){
    if (c == Couleur::BLEU){
        return Couleur::ROUGE;
    }
    return Couleur::BLEU;
}

inline std::string nomCouleur(Couleur c){
    if (c == Couleur::BLEU){
        return "BLEU";
    }
    return "ROUGE";
}