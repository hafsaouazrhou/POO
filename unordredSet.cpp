#include <iostream>
#include <fstream>
#include <unordered_set>
#include <string>

using namespace std;

class UnorderedSetExample {
private:
    unordered_set<int> data;

public:
    // Lire les données depuis un fichier
    bool readFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Erreur: Impossible d'ouvrir le fichier " << filename << endl;
            return false;
        }

        int value;
        while (file >> value) {
            data.insert(value);
        }

        file.close();
        cout << "Données chargées: " << data.size() << " éléments" << endl;
        return true;
    }

    // Insérer un élément
    void insert(int value) {
        data.insert(value);
    }

    // Rechercher un élément
    bool search(int value) {
        return data.find(value) != data.end();
    }

    // Supprimer un élément
    void remove(int value) {
        data.erase(value);
    }

    // Afficher tous les éléments
    void display() {
        cout << "Éléments dans unordered_set: ";
        for (const auto& elem : data) {
            cout << elem << " ";
        }
        cout << endl;
    }

    // Obtenir la taille
    size_t size() {
        return data.size();
    }

    // Vérifier si vide
    bool empty() {
        return data.empty();
    }
};

int main() {
    UnorderedSetExample uset;

    // Lire depuis le fichier
    if (uset.readFromFile("test.txt")) {
        uset.display();

        // Opérations de test
        cout << "\n=== Test des opérations ===" << endl;

        cout << "Taille: " << uset.size() << endl;

        cout << "Recherche de 10: " << (uset.search(10) ? "Trouvé" : "Non trouvé") << endl;
        cout << "Recherche de 999: " << (uset.search(999) ? "Trouvé" : "Non trouvé") << endl;

        uset.insert(100);
        cout << "Après insertion de 100:" << endl;
        uset.display();

        uset.remove(10);
        cout << "Après suppression de 10:" << endl;
        uset.display();
    }

    return 0;
}