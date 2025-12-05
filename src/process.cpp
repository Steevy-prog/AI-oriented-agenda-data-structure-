#include <iostream>
#include "Utils/states.cpp"
#include "Utils/check.h"
#include <chrono>
#include "Data_structures/Data_structure.h"
#include <thread>
#include <atomic>
#include <fstream>
#include <windows.h>

using namespace std;
json j;

std::atomic<bool> predictionRunning(true); // Flag for spinner


void enableUnicode() {
    std::atomic<bool> encodingDone(false);

    // Spinner in a separate thread
    thread spinner([&encodingDone]() {
        const char spinnerChars[] = {'|', '/', '-', '\\'};
        int i = 0;
        while (!encodingDone) {
            cout << "\r🔧 Initialisation de l'encodage UTF-8... " << spinnerChars[i++ % 4] << flush;
            this_thread::sleep_for(chrono::milliseconds(150));
        }
        cout << "\r✅ Encodage UTF-8 activé !                     \n";
    });

    // Simulate work (or just do the real work)
    SetConsoleOutputCP(CP_UTF8);

    encodingDone = true;
    spinner.join();
}


// Spinner loader
void showSpinner() {
    const char spinner[] = {'|', '/', '-', '\\'};
    int index = 0;

    while (predictionRunning) {
        std::cout << "\r🔍 Prédiction de la meilleure structure... " <<spinner[index % 4] << std::flush;
        index++;
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }
    std::cout<<"\n\ns";
    std::cout << "\r✅ Prédiction terminée !                      \n";
}

// Exécute le script Python pour prédire la meilleure structure à utiliser
void executePythonScript() {
    int result = std::system("python ./DBmanagment/predictstructure.py");
    if (result != 0) {
        std::cerr << "❌ Échec de l'exécution du script Python.\n";
    }

    predictionRunning = false; // Stop the spinner once done
}

int readStructureChoice(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "❌ Échec de l'ouverture du fichier : " << filename << endl;
        return -1;
    }
    int choice;
    file >> choice;
    if (file.fail()) {
        cerr << "❌ Format invalide dans le fichier." << endl;
        return -1;
    }

    file.close();
    return choice;
}

void process() {
    enableUnicode();

    // Étape 1 : Lancer la prédiction avec spinner
    thread pythonThread(executePythonScript);
    thread spinnerThread(showSpinner);
    pythonThread.join();
    spinnerThread.join();

    // Étape 2 : Lire le résultat de la prédiction
    int index = readStructureChoice("prediction_index.txt");

    // Étape 3 : Créer la bonne structure de données selon la prédiction
    shared_ptr<DataStructureS> ag;
    if (index == 0) {
        cout << "🔧 Utilisation de HybridAgenda\n";
        ag = DataStructure::createEntry(5);
    } else if (index == 1) {
        cout << "🔧 Utilisation de LiteHybridAgenda\n";
        ag = DataStructure::createEntry(4);
    } else {
        cerr << "⚠️ Index invalide. Utilisation par défaut de HybridAgenda.\n";
        ag = DataStructure::createEntry(4);
    }

    system("pause");

    // Étape 4 : Récupération des événements depuis la base de données
    DataManager::retreiveEvents(ag);

    // Étape 5 : Démarrer le thread de notification (favoris)
    thread notifThread(checkFavoriteNotifications, ag);
    notifThread.detach();

    // Étape 6 : Boucle principale avec le gestionnaire d'états
    statemanager manager(ag);
    while (true) {
        manager.doit();
    }
}
