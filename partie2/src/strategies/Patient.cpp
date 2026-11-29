#include "Patient.hpp"

Couleur Patient::choisir(Couleur couleurActuelle, const Memoire& memoireAgent, std::mt19937&) {
    int n = memoireAgent.gains.size();

    if(n < 2){
        return couleurActuelle;
    }
    if (memoireAgent.gains[n-1] == -1 && memoireAgent.gains[n-2] == -1){
        return couleurOpposee(couleurActuelle);
    }
    else{
        return couleurActuelle;
    }
}

std::string Patient::nom() const {
    return "PATIENT";
}
