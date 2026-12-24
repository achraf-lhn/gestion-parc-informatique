#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"
#include "EquipementReseau.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <cassert>
#include <cmath>
#include <utility>
void test(bool ok, const char* nom) {
    if(!ok) throw std::runtime_error(nom);
    std::cout << "[OK] " << nom << '\n';
}
int main() {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Avant bloc: " << Equipement::getNbEquipementsActifs() << '\n';
    {
        PosteTravail a("TEST", "Dell", "PC", 2024, 1000, "Linux", 32);
        PosteTravail b(a);
        auto c = std::make_unique<Serveur>("T2", "HP", "S", 2024, 2000, 8, 2, false);
        test(a.getId() != b.getId(), "Copie: ID different");
        test(Equipement::getNbEquipementsActifs() == 3, "Dans bloc: 3 objets");
        test(a.calculerCoutMaintenance() == 50 && c->calculerCoutMaintenance() == 200, "RAM 32 et CPU 8");
    }
    test(Equipement::getNbEquipementsActifs() == 0, "Apres bloc: 0 objet");
    try { PosteTravail p("", "Dell", "PC", 2024, 1000, "Linux", 8); test(false, "Serie vide"); }
    catch(const std::invalid_argument&) { test(true, "Serie vide rejetee"); }
    try { PosteTravail p("T3", "Dell", "PC", 2024, 0, "Linux", 8); test(false, "Prix nul"); }
    catch(const std::invalid_argument&) { test(true, "Prix nul rejete"); }
    {
        ParcInformatique parc;
        auto pc = std::make_unique<PosteTravail>("PC1", "Dell", "Latitude", 2024, 1000, "Linux", 64);
        int idPC = pc->getId();
        parc.ajouterEquipement(std::move(pc));
        parc.ajouterEquipement(std::make_unique<PosteTravail>("PC2", "Lenovo", "ThinkPad", 2025, 800, "Windows", 16));
        parc.ajouterEquipement(std::make_unique<Serveur>("S1", "HP", "ProLiant", 2023, 5000, 32, 8, true));
        parc.ajouterEquipement(std::make_unique<Serveur>("S2", "Dell", "PowerEdge", 2024, 3000, 8, 4, false));
        parc.ajouterEquipement(std::make_unique<EquipementReseau>("R1", "Cisco", "Switch", 2022, 2000, 48, 10, "192.168.1.1"));
        parc.ajouterEquipement(std::make_unique<EquipementReseau>("R2", "Cisco", "Routeur", 2025, 1000, 8, 10, "192.168.1.2"));
        test(!parc.ajouterEquipement(std::make_unique<PosteTravail>("PC1", "Dell", "PC", 2024, 100, "Linux", 8)), "Doublon refuse");
        auto* poste = dynamic_cast<PosteTravail*>(parc.rechercherParId(idPC));
        test(poste != nullptr, "Recherche par ID");
        poste->affecterUtilisateur("Ahmed");
        auto* serveur = parc.rechercherParNumeroSerie("S1");
        serveur->changerEtat(EtatEquipement::EN_MAINTENANCE);
        serveur->changerEtat(EtatEquipement::EN_SERVICE);
        serveur->changerEtat(EtatEquipement::EN_MAINTENANCE);
        auto* reseau = parc.rechercherParNumeroSerie("R1");
        reseau->changerEtat(EtatEquipement::HORS_SERVICE);
        test(reseau->calculerCoutMaintenance() == 0, "Maintenance hors service nulle");
        try { reseau->changerEtat(EtatEquipement::EN_SERVICE); test(false, "Reactivation"); }
        catch(const std::logic_error&) { test(true, "Reactivation refusee"); }
        test(serveur->calculerCoutMaintenance() == 740, "Serveur 32 coeurs");
        test(std::abs(parc.calculerCoutTotalMaintenance()-1265) < 0.001, "Total maintenance");
        std::cout << "\n=== INVENTAIRE ===\n"; parc.afficherInventaire();
        std::cout << "\n=== EN SERVICE ===\n"; parc.afficherParEtat(EtatEquipement::EN_SERVICE);
        std::cout << "Acquisition: " << parc.calculerCoutTotalAcquisition() << " EUR\nMaintenance: " << parc.calculerCoutTotalMaintenance() << " EUR\nObjets actifs: " << Equipement::getNbEquipementsActifs() << '\n';
        test(parc.supprimerEquipement(idPC), "Suppression");
        test(!parc.rechercherParId(idPC) && !parc.supprimerEquipement(idPC), "ID absent");
        test(Equipement::getNbEquipementsActifs() == 5, "Compteur apres suppression");
        std::cout << "Nouveau total achat: " << parc.calculerCoutTotalAcquisition() << " EUR\nNouvelle maintenance: " << parc.calculerCoutTotalMaintenance() << " EUR\n";
    }
    test(Equipement::getNbEquipementsActifs() == 0, "Liberation complete");
}
