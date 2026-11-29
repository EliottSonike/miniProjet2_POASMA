#include "Moteur.hpp"
#include "Strategies.hpp"

#include <iostream>
#include <string>

const int TAILLE = 100;
const int MAX_TOURS = 10000;
const int MAX_TOURS_TETUS = 1000;   // voir journal, Impasses : 10 000 tours trop long avec les têtus
const int NB_GRAINES = 1000;

void afficherUsage() {
    std::cout << "Usage : teeshirt.exe <mode>" << std::endl;
    std::cout << "  test   : une partie (graine 1) pour chaque strategie du cours" << std::endl;
    std::cout << "  etape1 : 1000 parties (graines 1 a 1000) pour chaque strategie du cours" << std::endl;
    std::cout << "  etape2 : 1000 parties pour les strategies du cours + MAJORITE_RECENTE et PATIENT" << std::endl;
    std::cout << "  tetus  : etape2 avec 5 agents ROUGE tetus (ne changent jamais), max 1000 tours" << std::endl;
    std::cout << "  gains  : etape2 avec 20 agents qui gagnent +2 en ROUGE" << std::endl;
}

void afficherPartie(const std::string& nomStrategie, unsigned int graine, const ResultatPartie& r) {
    std::cout << nomStrategie
              << "  graine " << graine
              << "  rouges depart " << r.nbRougeDepart
              << "  converge " << (r.converge ? "oui" : "non")
              << "  tours " << r.nbTours;
    if (r.converge) {
        std::cout << "  gagnante " << nomCouleur(r.gagnante);
    }
    std::cout << std::endl;
}

// Joue les graines 1 à NB_GRAINES avec une stratégie et affiche les mesures
void mesurer(Strategie* strategie, const Options& options = Options(), int maxToursPartie = MAX_TOURS) {
    int nbConverge = 0;
    int sommeTours = 0;
    int minTours = maxToursPartie;
    int maxTours = 0;
    int nbRougeGagne = 0;
    int nbAvecMajorite = 0;    // parties où une couleur est majoritaire au départ (pas 50/50)
    int nbMajoriteGagne = 0;   // ... et où c'est elle qui gagne

    for (int graine = 1; graine <= NB_GRAINES; graine++) {
        ResultatPartie r = partie(TAILLE, maxToursPartie, strategie, graine, options);
        if (r.converge) {
            nbConverge++;
            sommeTours += r.nbTours;
            if (r.nbTours < minTours) {
                minTours = r.nbTours;
            }
            if (r.nbTours > maxTours) {
                maxTours = r.nbTours;
            }
            if (r.gagnante == Couleur::ROUGE) {
                nbRougeGagne++;
            }
            if (r.nbRougeDepart != TAILLE / 2) {
                nbAvecMajorite++;
                bool rougeMajoritaire = r.nbRougeDepart > TAILLE / 2;
                bool rougeGagne = r.gagnante == Couleur::ROUGE;
                if (rougeMajoritaire == rougeGagne) {
                    nbMajoriteGagne++;
                }
            }
        }
    }

    std::cout << "=== " << strategie->nom() << " ===" << std::endl;
    std::cout << "  converge : " << nbConverge << " / " << NB_GRAINES << std::endl;
    if (nbConverge > 0) {
        std::cout << "  tours : moyenne " << (double)sommeTours / nbConverge
                  << "  min " << minTours << "  max " << maxTours << std::endl;
        std::cout << "  ROUGE gagne : " << nbRougeGagne << " / " << nbConverge << std::endl;
        std::cout << "  majorite de depart gagne : " << nbMajoriteGagne << " / " << nbAvecMajorite
                  << " (hors departs 50/50)" << std::endl;
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        afficherUsage();
        return 1;
    }
    std::string mode = argv[1];

    MeilleureRecompenseCumulee mrc;
    Majorite majorite;
    MajoriteRecente majoriteRecente;
    Patient patient;

    if (mode == "test") {
        afficherPartie(mrc.nom(), 1, partie(TAILLE, MAX_TOURS, &mrc, 1));
        afficherPartie(majorite.nom(), 1, partie(TAILLE, MAX_TOURS, &majorite, 1));
    } else if (mode == "etape1") {
        mesurer(&mrc);
        mesurer(&majorite);
    } else if (mode == "etape2") {
        mesurer(&mrc);
        mesurer(&majorite);
        mesurer(&majoriteRecente);
        mesurer(&patient);
    } else if (mode == "tetus") {
        Options options;
        options.nbTetus = 5;
        mesurer(&mrc, options, MAX_TOURS_TETUS);
        mesurer(&majorite, options, MAX_TOURS_TETUS);
        mesurer(&majoriteRecente, options, MAX_TOURS_TETUS);
        mesurer(&patient, options, MAX_TOURS_TETUS);
    } else if (mode == "gains") {
        Options options;
        options.nbPrefereRouge = 20;
        mesurer(&mrc, options);
        mesurer(&majorite, options);
        mesurer(&majoriteRecente, options);
        mesurer(&patient, options);
    } else {
        afficherUsage();
        return 1;
    }

    return 0;
}
