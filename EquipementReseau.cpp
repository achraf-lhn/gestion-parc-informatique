#include "EquipementReseau.h"
#include <iostream>
#include <stdexcept>
#include <cmath>
EquipementReseau::EquipementReseau(const std::string& sn, const std::string& marque, const std::string& modele, int annee, double prix, int ports, double debit, const std::string& ip)
    : Equipement(sn, marque, modele, annee, prix), nbPorts(ports), debitGbps(debit), adresseIP(ip) {
    if (ports <= 0 || !(debit > 0) || !std::isfinite(debit)) throw std::invalid_argument("Caracteristiques invalides");
}
std::string EquipementReseau::getCategorie() const { return "Equipement reseau"; }
double EquipementReseau::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0;
    return 0.07 * getPrixAchat() + (debitGbps >= 10 ? 5.0 * nbPorts : 0);
}
void EquipementReseau::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Ports: " << nbPorts << " | Debit: " << debitGbps << " Gbps | IP: " << adresseIP << '\n';
}

