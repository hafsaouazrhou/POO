#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <sstream>

using namespace std;

class MapExample {
private:
    map<int, string> data;

public:
    // Lire les données depuis un fichier (format: clé valeur)
    bool readFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Erreur: Impossible d'ouvrir le fichier " << filename << endl;
            return false;
        }

        string line;
        int key;
        string value;
        
        while (getline(file, line)) {
            istringstream iss(line);
            if (iss >> key) {
                // Lire le reste de la ligne comme valeur
                getline(iss >> ws, value);
                data[key] = value;
            }
        }

        file.close();
        cout << "Données chargées: " << data.size() << " paires clé-valeur" << endl;
        return true;
    }

    // Insérer un élément
    void insert(int key, const string& value) {
        data[key] = value;
    }

    // Rechercher un élément par clé
    bool search(int key) {
        return data.find(key) != data.end();
    }

    // Obtenir la valeur associée à une clé
    string getValue(int key) {
        auto it = data.find(key);
        if (it != data.end()) {
            return it->second;
        }
        return "Clé non trouvée";
    }

    // Supprimer un élément
    void remove(int key) {
        data.erase(key);
    }

    // Afficher tous les éléments
    void display() {
        cout << "Éléments dans map (triés par clé):" << endl;
        for (const auto& pair : data) {
            cout << "  " << pair.first << " -> " << pair.second << endl;
        }
    }

    // Obtenir la taille
    size_t size() {
        return data.size();
    }

    // Vérifier si vide
    bool empty() {
        return data.empty();
    }

    // Obtenir toutes les clés
    void displayKeys() {
        cout << "Clés: ";
        for (const auto& pair : data) {
            cout << pair.first << " ";
        }
        cout << endl;
    }

    // Obtenir toutes les valeurs
    void displayValues() {
        cout << "Valeurs: ";
        for (const auto& pair : data) {
            cout << pair.second << " ";
        }
        cout << endl;
    }

    // Trouver la première clé
    int firstKey() {
        if (data.empty()) {
            throw runtime_error("Map est vide");
        }
        return data.begin()->first;
    }

    // Trouver la dernière clé
    int lastKey() {
        if (data.empty()) {
            throw runtime_error("Map est vide");
        }
        return data.rbegin()->first;
    }
};

int main() {
    MapExample m;

    // Lire depuis le fichier
    if (m.readFromFile("map_data.txt")) {
        m.display();

        // Opérations de test
        cout << "\n=== Test des opérations ===" << endl;
        
        cout << "Taille: " << m.size() << endl;
        
        if (!m.empty()) {
            cout << "Première clé: " << m.firstKey() << endl;
            cout << "Dernière clé: " << m.lastKey() << endl;
        }
        
        m.displayKeys();
        m.displayValues();
        
        int searchKey = 1;
        if (m.search(searchKey)) {
            cout << "Valeur pour clé " << searchKey << ": " << m.getValue(searchKey) << endl;
        }
        
        m.insert(100, "Nouvelle valeur");
        cout << "\nAprès insertion de (100, 'Nouvelle valeur'):" << endl;
        m.display();
        
        m.remove(1);
        cout << "\nAprès suppression de la clé 1:" << endl;
        m.display();
    }

    return 0;
}