#pragma once
#include "Equipement.h"
class Serveur : public Equipement {
private:
    int nbCoeurs; double stockageTo; bool estVirtualise;
public:
    Serveur(const std::string& sn, const std::string& marque, const std::string& modele, int annee, double prix, int coeurs, double stockage, bool virtualise);
    void afficherInfos() const override;
    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;
    
};
