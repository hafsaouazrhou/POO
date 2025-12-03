#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <fstream>
#include <chrono> 
using namespace std;

template <typename T>
class TreeNode {
private:
    T value;
    TreeNode<T>* left;
    TreeNode<T>* right;

public:
    TreeNode(const T& val) {
        value = val;
        left = nullptr;
        right = nullptr;
    }

    T getValue() const {
        return value;
    }

    void setValue(const T& val) {
        value = val;
    }

    TreeNode<T>* getLeft() const {
        return left;
    }

    TreeNode<T>* getRight() const {
        return right;
    }

    void setLeft(TreeNode<T>* l) {
        left = l;
    }

    void setRight(TreeNode<T>* r) {
        right = r;
    }

    void insert(const T& val) {
        if (val < value) {
            if (left == nullptr) {
                left = new TreeNode<T>(val);
            }
            else {
                left->insert(val);
            }
        }
        else {
            if (right == nullptr) {
                right = new TreeNode<T>(val);
            }
            else {
                right->insert(val);
            }
        }
    }

    void parcours_largeur() {
        queue<TreeNode<T>*> q;
        q.push(this);

        cout << "Parcours en largeur : ";
        while (!q.empty()) {
            TreeNode<T>* node = q.front();
            q.pop();
            cout << node->getValue() << " ";
            if (node->getLeft()) q.push(node->getLeft());
            if (node->getRight()) q.push(node->getRight());
        }
        cout << endl;
    }
};

template <typename T>
class tree {
private:
    TreeNode<T>* root;

public:
    tree() : root(nullptr) {}

    ~tree() {
        // TODO: implémenter la destruction récursive de l'arbre
    }

    void insert(const T& val) {
        if (root == nullptr) {
            root = new TreeNode<T>(val);
        }
        else {
            root->insert(val);
        }
    }

    void parcours_largeur() {
        if (root) {
            // Début du chrono
            auto start = chrono::high_resolution_clock::now();

            root->parcours_largeur();

            // Fin du chrono
            auto end = chrono::high_resolution_clock::now();

            // Calcul de la durée en microsecondes
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);

            cout << "\n Temps d'exécution du parcours : "
                << duration.count() << " microsecondes" << endl;
        }
        else {
            cout << "L'arbre est vide." << endl;
        }
    }
};

int main() {
    tree<string> stringTree;

    ifstream fichier("test.txt");
    if (!fichier) {
        cerr << "Erreur : impossible d'ouvrir le fichier test.txt" << endl;
        return 1;
    }

    string mot;



    auto start = chrono::high_resolution_clock::now();



    cout << "Lecture des mots depuis le fichier :" << endl;
    while (getline(fichier, mot)) {
       // cout << "Ajout du mot : " << mot << endl;
        stringTree.insert(mot);
    }



    
    auto end = chrono::high_resolution_clock::now();

    // Calcul de la durée en microsecondes
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);

    cout << "\n Temps d'exécution du parcours : "
        << duration.count() << " de fichier microsecondes" << endl;

    fichier.close();

    cout << "\nContenu de l'arbre en parcours en largeur :" << endl;
    stringTree.parcours_largeur();

    return 0;
}
