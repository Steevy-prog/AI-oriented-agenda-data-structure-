#include<memory>
#include "class.h"
#include "menu.h"
#include "../Agenda/agenda.cpp"
#include"../DBmanagment/prediction.h"
#include "../Data_structures/event.h"
#include "../Data_structures/Data_structureS.h"
#include"../DBmanagment/DataManager.h"

class statemanager {
private:
    int it; // Variable d'itération pour suivre l'état actuel
    State* state; // Pointeur vers l'état actuel
    Agenda agenda; // Objet Agenda pour gérer les événements
    menu men; // Objet menu pour l'état du menu
    adding add; // Objet adding pour l'état d'ajout d'événements
    displaying disp; // Objet displaying pour l'état de l'affichage des événements
    searching sear; // Objet searching pour l'état de recherche des événements
    shared_ptr<DataStructureS> datastruct; // Pointeur vers la structure de données

public:
    // Constructeur qui initialise les états et la structure de données
    statemanager(shared_ptr<DataStructureS>datastructe) : men(), add(), disp(), sear(),agenda() {
        it = 0; // Initialisation de l'itération
        state = &men;  // Définir l'état initial comme étant le menu
        datastruct = datastructe; // Assignation de la structure de données
    }

    // Change l'état actuel
    void setstate(State* s) {
        state = s;
    }

    // Appelle la méthode doit() de l'état actuel
    void doit() {
        state->doit(this);
    }

    // Récupère l'état actuel
    State* getstate() {
        return this->state;
    }

    // Récupère le menu
    menu* getMenu() {
        return &men;
    }

    // Récupère l'objet d'ajout
    adding* getAdding() {
        return &add;
    }

    // Récupère l'objet d'affichage
    displaying* getdisplaying() {
        return &disp;
    }

    // Récupère l'objet de recherche
    searching* getsearching() {
        return &sear;
    }

    // Change la valeur de l'itération
    void setit() {
        this->it = 1;
    }

    // Récupère l'itération
    int getsit() {
        return it;
    }

    // Récupère la structure de données
    DataStructureS* getDS() {
        return datastruct.get(); // Retourne un pointeur vers la structure de données sans la déplacer
    }
};

// Implémentations du comportement des états

// État du menu
void menu::doit(statemanager* state) {
    switch(navigate()) { // Navigation à travers les options du menu
        case 0:
            state->setstate(state->getAdding()); // Si option 0, aller à l'état d'ajout
            break;
        case 1:
            state->setstate(state->getsearching()); // Si option 1, aller à l'état de recherche
            break;
        case 2:
            state->setstate(state->getdisplaying()); // Si option 2, aller à l'état d'affichage
            break;
        case 3:
            // Si option 3, récupérer tous les événements et les exporter
            vector<shared_ptr<event>> all = state->getDS()->getAllEvents();     
            DataManager::inputinfo(all); // Sauvegarder les événements dans le fichier
            exportUserActivityToCSV(Agenda::getAddCount(), Agenda::getRemoveCount(), Agenda::getSearchCount()); // Export des données d'activité
            exit(0); // Quitter le programme
            break;
    }
}

// État d'ajout
void adding::doit(statemanager* state) {
    clearScreen(); // Effacer l'écran
    state->getDS()->add(move(addEvent())); // Ajouter un événement
    Agenda::addItem(); // Mettre à jour les compteurs d'items ajoutés

    state->setstate(state->getMenu()); // Retourner à l'état du menu
}

// État d'affichage
void displaying::doit(statemanager* state) {
    state->getDS()->display(); // Afficher les événements de la structure de données
    state->setstate(state->getMenu()); // Retourner à l'état du menu
}

// État de recherche
void searching::doit(statemanager* state) {
    vector<string> options = {"Search by Date", "Search by Type", "Search by keyword"}; // Options de recherche
    shared_ptr<event> ev = make_shared<event>(); // Créer un événement pour la recherche
    int i = navigateelemnt2(options.size(), options); // Sélectionner l'option de recherche
    switch(i) {
        case 0:
            // Recherche par date
            cout << "Enter date (YYYY-MM-DD): ";
            cin >> ev->date;
            cout << "Enter title: ";
            cin >> ev->title;
            break;
        case 1:
            // Recherche par type
            cout << "Enter type: ";
            cin >> ev->type;
            cout << "Enter title: ";
            cin >> ev->title;
            break;
        case 2:
            // Recherche par mot-clé
            cout << "Enter keyword: ";
            cin >> ev->keyword;
            cout << "Enter title: ";
            cin >> ev->title;
            break;
    }
    state->getDS()->search(ev); // Effectuer la recherche
    system("pause"); // Mettre en pause pour visualiser le résultat
    Agenda::searchItem(); // Mettre à jour le compteur de recherches
    state->setstate(state->getMenu()); // Retourner à l'état du menu
    system("pause"); // Mettre en pause à nouveau
}
