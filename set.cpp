#include <iostream>
#include <fstream>
#include <set>
#include <string>

using namespace std;

class SetExample {
private:
    set<int> data;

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

    // Afficher tous les éléments (triés)
    void display() {
        cout << "Éléments dans set (triés): ";
        for (const auto& elem : data) {
            cout << elem << " ";
        }
        cout << endl;
    }

    // Trouver le minimum
    int findMin() {
        if (data.empty()) {
            throw runtime_error("Set est vide");
        }
        return *data.begin();
    }

    // Trouver le maximum
    int findMax() {
        if (data.empty()) {
            throw runtime_error("Set est vide");
        }
        return *data.rbegin();
    }

    // Obtenir la taille
    size_t size() {
        return data.size();
    }

    // Vérifier si vide
    bool empty() {
        return data.empty();
    }

    // Afficher en ordre inverse
    void displayReverse() {
        cout << "Éléments en ordre inverse: ";
        for (auto it = data.rbegin(); it != data.rend(); ++it) {
            cout << *it << " ";
        }
        cout << endl;
    }
};

int main() {
    SetExample s;

    // Lire depuis le fichier
    if (s.readFromFile("test.txt")) {
        s.display();

        // Opérations de test
        cout << "\n=== Test des opérations ===" << endl;

        cout << "Taille: " << s.size() << endl;

        if (!s.empty()) {
            cout << "Minimum: " << s.findMin() << endl;
            cout << "Maximum: " << s.findMax() << endl;
        }

        cout << "Recherche de 20: " << (s.search(20) ? "Trouvé" : "Non trouvé") << endl;

        s.insert(150);
        cout << "Après insertion de 150:" << endl;
        s.display();

        s.remove(20);
        cout << "Après suppression de 20:" << endl;
        s.display();

        s.displayReverse();
    }

    return 0;
}