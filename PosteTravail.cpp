#include "PosteTravail.h"
#include <iostream>
#include <stdexcept>
#include <cmath>
PosteTravail::PosteTravail(const std::string& sn, const std::string& marque, const std::string& modele, int annee, double prix, const std::string& os, int ram)
    : Equipement(sn, marque, modele, annee, prix), os(os), ramGo(ram), utilisateur("Non affecte") {
    if (ram <= 0) throw std::invalid_argument("Caracteristiques invalides");
}
std::string PosteTravail::getCategorie() const { return "Poste de travail"; }
double PosteTravail::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0;
    return 0.05 * getPrixAchat() + (ramGo > 32 ? 25 : 0);
}
void PosteTravail::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "OS: " << os << " | RAM: " << ramGo << " Go | Utilisateur: " << utilisateur << '\n';
}
void PosteTravail::affecterUtilisateur(const std::string& nom) { utilisateur = nom; }
