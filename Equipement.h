#pragma once
#include <string>
enum class EtatEquipement { EN_SERVICE, EN_MAINTENANCE, HORS_SERVICE };
std::string etatToString(EtatEquipement etat);
class Equipement {
private:
    static int prochainId, nbEquipementsActifs;
    const int id;
    const std::string numeroSerie;
    std::string marque, modele;
    int anneeAcquisition;
    double prixAchat;
    EtatEquipement etat;
public:
    Equipement(const std::string& sn, const std::string& marque, const std::string& modele, int annee, double prix);
    Equipement(const Equipement& autre);
    Equipement& operator=(const Equipement&) = delete;
    virtual ~Equipement();
    int getId() const;
    const std::string& getNumeroSerie() const;
    double getPrixAchat() const;
    EtatEquipement getEtat() const;
    void setPrixAchat(double prix);
    void changerEtat(EtatEquipement nouvelEtat);
    static int getNbEquipementsActifs();
    virtual void afficherInfos() const;
    virtual double calculerCoutMaintenance() const = 0;
    virtual std::string getCategorie() const = 0;
};
