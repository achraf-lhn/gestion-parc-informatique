# TP4 — Gestion d'un parc informatique
**Module : Programmation C avancée et complexité | CI1 | 2026–2027**

Nom et groupe : à compléter.

## Partie 1 — Analyse et modélisation
**1.1 a)** En C, une structure avec un champ type et une union peut représenter les catégories. Il faut vérifier le type avant de lire le membre de l'union. Des structures séparées évitent cette union mais peuvent dupliquer les champs. Une mauvaise manipulation des pointeurs peut provoquer des erreurs mémoire.

**1.1 b)** En C, une fonction de maintenance utiliserait un switch sur le type. Ajouter un onduleur oblige à modifier ce switch. En C++, une nouvelle classe peut définir son propre calcul.

**1.1 c)** Une struct C exposée permet de modifier directement l'état. En C++, l'état privé et changerEtat() empêchent la réactivation d'un matériel réformé.

**1.2 — Classes et responsabilités**
- Equipement : ID, série, marque, modèle, année, prix, état ; accès, validation, affichage et interface de maintenance.
- PosteTravail : OS, RAM, utilisateur ; affectation et maintenance.
- Serveur : cœurs, stockage, virtualisation ; maintenance et affichage.
- EquipementReseau : ports, débit, IP ; maintenance et affichage.
- ParcInformatique : collection ; ajout, recherche, suppression, inventaire et totaux.

**1.3 — Schéma** : voir conception.txt. Le parc possède les équipements par unique_ptr ; les trois catégories héritent d'Equipement.

## Partie 2 — Encapsulation
**2.1** enum class définit trois états. etatToString transforme un état en texte lisible.

**2.2** Les attributs sont privés. Les getters et les méthodes d'affichage et de calcul sont const car ils ne modifient pas l'objet. Le prix doit être positif, la série non vide et l'année au moins 1990. La série est fixée à la construction pour protéger son unicité dans le parc. changerEtat lance logic_error si l'état est déjà HORS_SERVICE. Les valeurs invalides lancent invalid_argument.

**2.3** Aucun setId : un ID ne doit jamais changer. C'est un invariant, une règle qui reste vraie pendant la vie de l'objet. L'affectation par copie est interdite pour protéger l'identité.

## Partie 3 — Cycle de vie
**3.1–3.3** prochainId est partagé par tous les objets et commence à 1. nbEquipementsActifs augmente après construction réussie et diminue à la destruction. Une copie reçoit un nouvel ID. Les objets temporaires et les objets refusés peuvent consommer un ID : les IDs restent uniques mais peuvent présenter des trous.

**3.4** La liste d'initialisation construit directement les membres avant le corps du constructeur. Une affectation dans le corps intervient après leur initialisation. La liste est obligatoire pour un membre const et un membre référence (également pour une classe mère sans constructeur par défaut).

## Partie 4 — Héritage
**4.1–4.3** Les trois classes héritent publiquement d'Equipement. Leurs constructeurs appellent celui de la classe mère. afficherInfos appelle la version commune puis ajoute les détails spécifiques.

Formules : poste = 5 % du prix + 25 si RAM > 32 ; serveur = 10 % du prix + 15 × max(0, cœurs − 16) ; réseau = 7 % du prix + 5 × ports si débit ≥ 10. Hors service : zéro. Exemple : serveur de 5 000 EUR, 32 cœurs : 500 + 240 = 740 EUR.

**4.4** protected permet l'accès depuis les classes dérivées. Les attributs private sont préférables pour éviter qu'une classe fille contourne les validations ; elle utilise les getters publics.

## Partie 5 — Polymorphisme
**5.1** Equipement est abstraite dans la version finale : calculerCoutMaintenance et getCategorie sont virtuelles pures. override vérifie la redéfinition. Une collection de unique_ptr<Equipement> contient les trois catégories et appelle automatiquement la bonne méthode virtuelle.

**5.2** Supprimer un Serveur via Equipement* sans destructeur virtuel produit un comportement indéfini. La destruction de la partie dérivée n'est pas garantie, avec risque de fuite de ressources.

**5.3** Le parc possède ses objets grâce à unique_ptr. Les recherches retournent des pointeurs non propriétaires ou nullptr. Un pointeur retourné ne doit plus être utilisé après suppression de l'objet. L'ajout refuse les doublons et la suppression libère automatiquement la mémoire.

**5.4** Pour une imprimante réseau, on ajoute une classe dérivée et ses méthodes virtuelles. Le gestionnaire n'a pas besoin de changer : principe ouvert/fermé. Le code qui crée les objets doit cependant connaître la nouvelle classe.

## Partie 6 — Tests et complexité
**6.1** main.cpp contient une démonstration automatisée : six équipements, doublon, affectation, changement d'état, inventaires, coûts et suppression. Les traces sont dans traces_execution.txt. Les tests des parties initiales utilisent des classes concrètes car Equipement est devenue abstraite dans la version finale.

**6.2 a)** Avec n équipements, ajout O(n) à cause du contrôle de série (et réallocation possible), recherche O(n), suppression O(n) à cause de la recherche et du décalage, total maintenance O(n). Ces opérations utilisent O(1) d'espace auxiliaire hors stockage et réallocation.

**6.2 b)** unordered_map<int, unique_ptr<Equipement>> permet une recherche par ID en O(1) en moyenne, O(n) au pire. Un index supplémentaire par série serait utile pour les doublons.

**6.2 c)** Un appel virtuel via la vtable coûte O(1) dans le modèle usuel. Le parcours de n objets coûte O(n), même avec des appels virtuels.

**6.3 — Synthèse finale (16 lignes)**
1. En C modulaire, les structures regroupent les données.
2. En C++, les classes regroupent données et méthodes.
3. Les attributs privés protègent les informations.
4. Les méthodes contrôlent les changements d'état.
5. Les invariants sont plus faciles à maintenir.
6. Les classes rendent les responsabilités plus lisibles.
7. L'héritage évite de répéter les champs communs.
8. Le polymorphisme évite les switch sur les catégories.
9. En C, la mémoire dynamique est souvent libérée manuellement.
10. En C++, les destructeurs gèrent la fin de vie des objets.
11. unique_ptr simplifie la gestion de la propriété.
12. Le destructeur virtuel sécurise la destruction polymorphe.
13. Les fichiers séparés facilitent la maintenance.
14. Une nouvelle catégorie peut étendre la hiérarchie.
15. Le gestionnaire reste indépendant des types concrets.
16. La POO facilite donc l'évolution du parc informatique.

## Choix et limites
Les montants sont en EUR selon les formules de la section 5, et non en DH comme dans l'exemple incohérent du sujet. Le programme utilise une démonstration automatisée plutôt qu'un menu, comme autorisé. La version finale ne conserve pas les versions intermédiaires instanciables d'Equipement. Les données sont en mémoire uniquement.
