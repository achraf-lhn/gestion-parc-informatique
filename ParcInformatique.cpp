#include "ParcInformatique.h"
#include <iostream>
#include <utility>
bool ParcInformatique::ajouterEquipement(std::unique_ptr<Equipement> e) {
    if (!e || rechercherParNumeroSerie(e->getNumeroSerie())) return false;
    equipements.push_back(std::move(e));
    return true;
}
Equipement* ParcInformatique::rechercherParId(int id) const {
    for (const auto& e : equipements) if(e->getId() == id) return e.get();
    return nullptr;
}
Equipement* ParcInformatique::rechercherParNumeroSerie(const std::string& sn) const {
    for (const auto& e : equipements) if(e->getNumeroSerie() == sn) return e.get();
    return nullptr;
}
bool ParcInformatique::supprimerEquipement(int id) {
    for(auto it = equipements.begin(); it != equipements.end(); ++it) {
        if((*it)->getId() == id) { equipements.erase(it); return true; }
    }
    return false;
}
void ParcInformatique::afficherInventaire() const {
    for(const auto& e : equipements) { e->afficherInfos(); std::cout << "--------------------\n"; }
}
void ParcInformatique::afficherParEtat(EtatEquipement etat) const {
    for(const auto& e : equipements) if(e->getEtat() == etat) e->afficherInfos();
}
double ParcInformatique::calculerCoutTotalAcquisition() const {
    double total = 0; for(const auto& e : equipements) total += e->getPrixAchat(); return total;
}
double ParcInformatique::calculerCoutTotalMaintenance() const {
    double total = 0; for(const auto& e : equipements) total += e->calculerCoutMaintenance(); return total;
}
