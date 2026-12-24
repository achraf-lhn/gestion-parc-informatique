#include "Serveur.h"
#include <iostream>
#include <stdexcept>
#include <cmath>
Serveur::Serveur(const std::string& sn, const std::string& marque, const std::string& modele, int annee, double prix, int coeurs, double stockage, bool virtualise)
    : Equipement(sn, marque, modele, annee, prix), nbCoeurs(coeurs), stockageTo(stockage), estVirtualise(virtualise) {
    if (coeurs <= 0 || !(stockage > 0) || !std::isfinite(stockage)) throw std::invalid_argument("Caracteristiques invalides");
}
std::string Serveur::getCategorie() const { return "Serveur"; }
double Serveur::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0;
    return 0.10 * getPrixAchat() + 15 * (nbCoeurs > 16 ? nbCoeurs - 16 : 0);
}
void Serveur::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "CPU: " << nbCoeurs << " | Stockage: " << stockageTo << " To | Virtualise: " << (estVirtualise ? "Oui" : "Non") << '\n';
}

