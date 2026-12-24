#include "Equipement.h"
#include <iostream>
#include <stdexcept>
#include <cmath>
int Equipement::prochainId = 1;
int Equipement::nbEquipementsActifs = 0;
std::string etatToString(EtatEquipement e) {
    switch(e) {
        case EtatEquipement::EN_SERVICE: return "En service";
        case EtatEquipement::EN_MAINTENANCE: return "En maintenance";
        case EtatEquipement::HORS_SERVICE: return "Hors service";
    }
    return "Inconnu";
}
Equipement::Equipement(const std::string& sn, const std::string& m, const std::string& mod, int annee, double prix)
    : id(prochainId++), numeroSerie(sn), marque(m), modele(mod), anneeAcquisition(annee), prixAchat(prix), etat(EtatEquipement::EN_SERVICE) {
    if(sn.empty() || annee < 1990) throw std::invalid_argument("Serie ou annee invalide");
    setPrixAchat(prix);
    ++nbEquipementsActifs;
}
Equipement::Equipement(const Equipement& a)
    : id(prochainId++), numeroSerie(a.numeroSerie), marque(a.marque), modele(a.modele), anneeAcquisition(a.anneeAcquisition), prixAchat(a.prixAchat), etat(a.etat) { ++nbEquipementsActifs; }
Equipement::~Equipement() { --nbEquipementsActifs; }
int Equipement::getId() const { return id; }
const std::string& Equipement::getNumeroSerie() const { return numeroSerie; }
double Equipement::getPrixAchat() const { return prixAchat; }
EtatEquipement Equipement::getEtat() const { return etat; }
int Equipement::getNbEquipementsActifs() { return nbEquipementsActifs; }
void Equipement::setPrixAchat(double prix) {
    if(!std::isfinite(prix) || prix <= 0) throw std::invalid_argument("Prix invalide");
    prixAchat = prix;
}
void Equipement::changerEtat(EtatEquipement e) {
    if(etat == EtatEquipement::HORS_SERVICE) throw std::logic_error("Equipement definitivement hors service");
    etat = e;
}
void Equipement::afficherInfos() const {
    std::cout << "[ID #" << id << "] " << getCategorie() << " | SN: " << numeroSerie << " | " << marque << ' ' << modele << " (" << anneeAcquisition << ")\nEtat: " << etatToString(etat) << " | Achat: " << prixAchat << " EUR | Maintenance/an: " << calculerCoutMaintenance() << " EUR\n";
}
