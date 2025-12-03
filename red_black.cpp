#include <iostream>
#include <memory>
#include <functional>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

enum Color { RED, BLACK };

template <typename T>
struct Node {
    T data;
    Color color;
    std::shared_ptr<Node> left;
    std::shared_ptr<Node> right;
    std::shared_ptr<Node> parent;

    bool leftThread;
    bool rightThread;

    Node(T val) : data(val), color(RED), leftThread(false),
        rightThread(false), parent(nullptr) {}
};

template <typename T>
class ThreadedRBT {
private:
    std::shared_ptr<Node<T>> root;

    void rotateLeft(std::shared_ptr<Node<T>>& node) {
        auto temp = node->right;
        node->right = temp->left;

        if (temp->left && !temp->leftThread) {
            temp->left->parent = node;
        }

        temp->parent = node->parent;
        node->parent = temp;
        temp->left = node;

        if (!temp->leftThread) {
            temp->leftThread = false;
        }
        node->rightThread = false;
    }

    void rotateRight(std::shared_ptr<Node<T>>& node) {
        auto temp = node->left;
        node->left = temp->right;

        if (temp->right && !temp->rightThread) {
            temp->right->parent = node;
        }

        temp->parent = node->parent;
        node->parent = temp;
        temp->right = node;

        if (!temp->rightThread) {
            temp->rightThread = false;
        }
        node->leftThread = false;
    }

    void fixInsert(std::shared_ptr<Node<T>>& node) {
        while (node->parent && node->parent->color == RED) {
            if (node->parent == node->parent->parent->left) {
                auto uncle = node->parent->parent->right;

                if (uncle && uncle->color == RED) {
                    node->parent->color = BLACK;
                    uncle->color = BLACK;
                    node->parent->parent->color = RED;
                    node = node->parent->parent;
                }
                else {
                    if (node == node->parent->right) {
                        node = node->parent;
                        rotateLeft(node);
                    }
                    node->parent->color = BLACK;
                    node->parent->parent->color = RED;
                    rotateRight(node->parent->parent);
                }
            }
            else {
                auto uncle = node->parent->parent->left;

                if (uncle && uncle->color == RED) {
                    node->parent->color = BLACK;
                    uncle->color = BLACK;
                    node->parent->parent->color = RED;
                    node = node->parent->parent;
                }
                else {
                    if (node == node->parent->left) {
                        node = node->parent;
                        rotateRight(node);
                    }
                    node->parent->color = BLACK;
                    node->parent->parent->color = RED;
                    rotateLeft(node->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }

    void fixDelete(std::shared_ptr<Node<T>>& node) {
        while (node != root && getColor(node) == BLACK) {
            if (node == node->parent->left) {
                auto sibling = node->parent->right;

                if (getColor(sibling) == RED) {
                    sibling->color = BLACK;
                    node->parent->color = RED;
                    rotateLeft(node->parent);
                    sibling = node->parent->right;
                }

                if (getColor(sibling->left) == BLACK &&
                    getColor(sibling->right) == BLACK) {
                    sibling->color = RED;
                    node = node->parent;
                }
                else if (getColor(sibling->right) == BLACK) {
                    if (sibling->left && !sibling->leftThread) {
                        sibling->left->color = BLACK;
                    }
                    sibling->color = RED;
                    rotateRight(sibling);
                    sibling = node->parent->right;
                }

                sibling->color = node->parent->color;
                node->parent->color = BLACK;
                if (sibling->right && !sibling->rightThread) {
                    sibling->right->color = BLACK;
                }
                rotateLeft(node->parent);
                node = root;
            }
            else {
                auto sibling = node->parent->left;

                if (getColor(sibling) == RED) {
                    sibling->color = BLACK;
                    node->parent->color = RED;
                    rotateRight(node->parent);
                    sibling = node->parent->left;
                }

                if (getColor(sibling->right) == BLACK &&
                    getColor(sibling->left) == BLACK) {
                    sibling->color = RED;
                    node = node->parent;
                }
                else if (getColor(sibling->left) == BLACK) {
                    if (sibling->right && !sibling->rightThread) {
                        sibling->right->color = BLACK;
                    }
                    sibling->color = RED;
                    rotateLeft(sibling);
                    sibling = node->parent->left;
                }

                sibling->color = node->parent->color;
                node->parent->color = BLACK;
                if (sibling->left && !sibling->leftThread) {
                    sibling->left->color = BLACK;
                }
                rotateRight(node->parent);
                node = root;
            }
        }
        if (node) node->color = BLACK;
    }

    Color getColor(std::shared_ptr<Node<T>> node) {
        return node ? node->color : BLACK;
    }

    std::shared_ptr<Node<T>> findMin(std::shared_ptr<Node<T>> node) const {
        while (node->left && !node->leftThread) {
            node = node->left;
        }
        return node;
    }

    std::shared_ptr<Node<T>> findMax(std::shared_ptr<Node<T>> node) const {
        while (node->right && !node->rightThread) {
            node = node->right;
        }
        return node;
    }

    void displayNodeDetails(std::shared_ptr<Node<T>> node) const {
        if (!node) return;

        // Afficher les détails du nœud actuel
        std::cout << "Nœud: " << node->data
            << " [" << (node->color == RED ? "ROUGE" : "NOIR") << "]";

        // Fils gauche
        std::cout << " | Gauche: ";
        if (node->leftThread) {
            std::cout << "(thread)";
        }
        else if (node->left) {
            std::cout << node->left->data;
        }
        else {
            std::cout << "NULL";
        }

        // Fils droit
        std::cout << " | Droit: ";
        if (node->rightThread) {
            std::cout << "(thread)";
        }
        else if (node->right) {
            std::cout << node->right->data;
        }
        else {
            std::cout << "NULL";
        }

        std::cout << std::endl;

        // Parcours récursif
        if (node->left && !node->leftThread) {
            displayNodeDetails(node->left);
        }
        if (node->right && !node->rightThread) {
            displayNodeDetails(node->right);
        }
    }

public:
    ThreadedRBT() : root(nullptr) {}

    void insert(T value) {
        if (!root) {
            root = std::make_shared<Node<T>>(value);
            root->color = BLACK;
            root->leftThread = true;
            root->rightThread = true;
            return;
        }

        auto current = root;
        std::shared_ptr<Node<T>> parent = nullptr;

        while (current) {
            parent = current;
            if (value < current->data) {
                if (current->left && !current->leftThread) {
                    current = current->left;
                }
                else {
                    break;
                }
            }
            else if (value > current->data) {
                if (current->right && !current->rightThread) {
                    current = current->right;
                }
                else {
                    break;
                }
            }
            else {
                return;
            }
        }

        auto newNode = std::make_shared<Node<T>>(value);
        newNode->parent = parent;
        newNode->leftThread = true;
        newNode->rightThread = true;

        if (value < parent->data) {
            newNode->left = parent->left;
            newNode->right = parent;
            parent->left = newNode;
            parent->leftThread = false;
        }
        else {
            newNode->left = parent;
            newNode->right = parent->right;
            parent->right = newNode;
            parent->rightThread = false;
        }

        fixInsert(newNode);
    }

    bool search(T value) const {
        auto current = root;
        while (current) {
            if (value == current->data) {
                return true;
            }
            else if (value < current->data) {
                if (current->left && !current->leftThread) {
                    current = current->left;
                }
                else {
                    break;
                }
            }
            else {
                if (current->right && !current->rightThread) {
                    current = current->right;
                }
                else {
                    break;
                }
            }
        }
        return false;
    }

    void remove(T value) {
        auto node = root;
        std::shared_ptr<Node<T>> toDelete = nullptr;

        while (node) {
            if (value == node->data) {
                toDelete = node;
                break;
            }
            if (value < node->data) {
                if (node->left && !node->leftThread) {
                    node = node->left;
                }
                else {
                    return;
                }
            }
            else {
                if (node->right && !node->rightThread) {
                    node = node->right;
                }
                else {
                    return;
                }
            }
        }

        if (!toDelete) return;

        auto nodeToFix = std::shared_ptr<Node<T>>();
        auto parent = std::shared_ptr<Node<T>>();

        if ((toDelete->left && !toDelete->leftThread) &&
            (toDelete->right && !toDelete->rightThread)) {
            auto successor = findMin(toDelete->right);
            toDelete->data = successor->data;
            toDelete = successor;
        }

        auto child = (toDelete->left && !toDelete->leftThread) ?
            toDelete->left : toDelete->right;
        parent = toDelete->parent;

        if (child && !((toDelete->left && !toDelete->leftThread) ?
            toDelete->leftThread : toDelete->rightThread)) {
            child->parent = parent;
        }

        if (parent) {
            if (toDelete == parent->left) {
                if (!child || ((toDelete->left && !toDelete->leftThread) ?
                    toDelete->leftThread : toDelete->rightThread)) {
                    parent->left = toDelete->left;
                    parent->leftThread = true;
                }
                else {
                    parent->left = child;
                }
            }
            else {
                if (!child || ((toDelete->left && !toDelete->leftThread) ?
                    toDelete->leftThread : toDelete->rightThread)) {
                    parent->right = toDelete->right;
                    parent->rightThread = true;
                }
                else {
                    parent->right = child;
                }
            }
            nodeToFix = parent;
        }
        else {
            root = child;
            if (root) nodeToFix = root;
        }

        if (toDelete->color == BLACK && nodeToFix) {
            fixDelete(nodeToFix);
        }
    }

    void inOrder(std::function<void(T)> visit) const {
        if (!root) return;

        auto current = findMin(root);
        while (current) {
            visit(current->data);
            if (current->rightThread) {
                current = current->right;
                if (current && current->rightThread) {
                    break;
                }
            }
            else {
                current = findMin(current->right);
            }
        }
    }

    void displayTree() const {
        if (!root) {
            std::cout << "L'arbre est vide.\n";
            return;
        }
        std::cout << "\n=== Structure de l'arbre ===\n";
        displayNodeDetails(root);
        std::cout << "===========================\n";
    }

    bool isEmpty() const {
        return root == nullptr;
    }
};

std::vector<int> loadFromFile(const std::string& filename) {
    std::vector<int> values;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Erreur: Impossible d'ouvrir le fichier '" << filename << "'\n";
        return values;
    }

    int value;
    while (file >> value) {
        values.push_back(value);
    }

    file.close();
    std::cout << values.size() << " valeurs chargées.\n\n";
    return values;
}

void displayMenu() {
    std::cout << "\n=== Menu ===" << std::endl;
    std::cout << "1. Afficher tous les éléments (triés)\n";
    std::cout << "2. Afficher la structure de l'arbre (nœuds avec fils et couleurs)\n";
    std::cout << "3. Rechercher un élément\n";
    std::cout << "4. Insérer un élément\n";
    std::cout << "5. Supprimer un élément\n";
    std::cout << "6. Quitter\n";
    std::cout << "Choisir une option: ";
}

int main() {
    std::string filename = "donnees.txt";

    std::cout << "Chargement des données depuis '" << filename << "'...\n";
    auto values = loadFromFile(filename);

    if (values.empty()) {
        std::cerr << "Aucune donnée disponible. Assurez-vous que le fichier existe.\n";
        return 1;
    }

    ThreadedRBT<int> tree;

    std::cout << "Insertion des données dans l'arbre rouge-noir threadé...\n";
    for (int value : values) {
        tree.insert(value);
    }
    std::cout << "Arbre construit avec succès.\n";

    int choice;
    while (true) {
        displayMenu();
        std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
        case 1: {
            std::cout << "\n=== Éléments (triés) ===\n";
            tree.inOrder([](int val) {
                std::cout << val << " ";
                });
            std::cout << "\n";
            break;
        }

        case 2: {
            tree.displayTree();
            break;
        }

        case 3: {
            std::cout << "Entrer la valeur à rechercher: ";
            int searchVal;
            std::cin >> searchVal;
            std::cin.ignore();

            if (tree.search(searchVal)) {
                std::cout << "Valeur " << searchVal << " trouvée.\n";
            }
            else {
                std::cout << "Valeur " << searchVal << " non trouvée.\n";
            }
            break;
        }

        case 4: {
            std::cout << "Entrer la valeur à insérer: ";
            int insertVal;
            std::cin >> insertVal;
            std::cin.ignore();

            tree.insert(insertVal);
            std::cout << "Valeur insérée avec succès.\n";
            break;
        }

        case 5: {
            std::cout << "Entrer la valeur à supprimer: ";
            int deleteVal;
            std::cin >> deleteVal;
            std::cin.ignore();

            tree.remove(deleteVal);
            std::cout << "Valeur supprimée (si elle existait).\n";
            break;
        }

        case 6: {
            std::cout << "Fin du programme.\n";
            return 0;
        }

        default:
            std::cout << "Option invalide.\n";
        }
    }

    return 0;
}