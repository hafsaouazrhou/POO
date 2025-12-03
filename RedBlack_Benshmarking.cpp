#include <iostream>
#include <memory>
#include <functional>
#include <map>
#include <set>
#include <unordered_set>
#include <vector>
#include <chrono>
#include <random>
#include <iomanip>
#include <algorithm>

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

    Color getColor(std::shared_ptr<Node<T>> node) {
        return node ? node->color : BLACK;
    }

    std::shared_ptr<Node<T>> findMin(std::shared_ptr<Node<T>> node) const {
        while (node->left && !node->leftThread) {
            node = node->left;
        }
        return node;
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

    bool isEmpty() const {
        return root == nullptr;
    }
};

// Structure pour stocker les résultats
struct BenchmarkResult {
    std::string name;
    double insertTime;
    double searchTime;
    double memoryMB;
};

// Fonction utilitaire pour mesurer le temps
template <typename Func>
double measureTime(Func func) {
    auto start = std::chrono::high_resolution_clock::now();
    func();
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double>(end - start).count();
}

int main() {
    const int DATA_SIZE = 1000000;

    std::cout << "════════════════════════════════════════════════════════════════════\n";
    std::cout << "       BENCHMARK: Threaded RBT vs STL Structures (1,000,000 items)\n";
    std::cout << "════════════════════════════════════════════════════════════════════\n\n";

    // Générer les données de test
    std::cout << "Génération de " << DATA_SIZE << " nombres aléatoires...\n";
    std::mt19937 gen(42);
    std::uniform_int_distribution<> dis(1, DATA_SIZE * 10);

    std::vector<int> insertData(DATA_SIZE);
    std::vector<int> searchData;

    for (int i = 0; i < DATA_SIZE; i++) {
        insertData[i] = dis(gen);
    }

    // Sélectionner 10000 éléments pour les tests de recherche
    std::sample(insertData.begin(), insertData.end(),
        std::back_inserter(searchData), 10000, gen);

    std::cout << "✓ Données générées\n\n";

    std::vector<BenchmarkResult> results;

    // ==================== TEST 1: Threaded RBT ====================
    std::cout << "1️⃣  Test Threaded RBT...\n";
    ThreadedRBT<int> rbtTree;

    double rbtInsertTime = measureTime([&]() {
        for (int val : insertData) {
            rbtTree.insert(val);
        }
        });
    std::cout << "   ✓ Insertion: " << std::fixed << std::setprecision(3)
        << rbtInsertTime << "s\n";

    double rbtSearchTime = measureTime([&]() {
        int found = 0;
        for (int val : searchData) {
            if (rbtTree.search(val)) found++;
        }
        });
    std::cout << "   ✓ Recherche: " << rbtSearchTime << "s\n\n";

    results.push_back({ "Threaded RBT", rbtInsertTime, rbtSearchTime, 0 });

    // ==================== TEST 2: std::map ====================
    std::cout << "2️⃣  Test std::map (Red-Black Tree)...\n";
    std::map<int, int> mapTree;

    double mapInsertTime = measureTime([&]() {
        for (int val : insertData) {
            mapTree[val] = val;
        }
        });
    std::cout << "   ✓ Insertion: " << mapInsertTime << "s\n";

    double mapSearchTime = measureTime([&]() {
        int found = 0;
        for (int val : searchData) {
            if (mapTree.find(val) != mapTree.end()) found++;
        }
        });
    std::cout << "   ✓ Recherche: " << mapSearchTime << "s\n\n";

    results.push_back({ "std::map", mapInsertTime, mapSearchTime, 0 });

    // ==================== TEST 3: std::set ====================
    std::cout << "3️⃣  Test std::set (Red-Black Tree)...\n";
    std::set<int> setTree;

    double setInsertTime = measureTime([&]() {
        for (int val : insertData) {
            setTree.insert(val);
        }
        });
    std::cout << "   ✓ Insertion: " << setInsertTime << "s\n";

    double setSearchTime = measureTime([&]() {
        int found = 0;
        for (int val : searchData) {
            if (setTree.find(val) != setTree.end()) found++;
        }
        });
    std::cout << "   ✓ Recherche: " << setSearchTime << "s\n\n";

    results.push_back({ "std::set", setInsertTime, setSearchTime, 0 });

    // ==================== TEST 4: std::unordered_set ====================
    std::cout << "4️⃣  Test std::unordered_set (Hash Table)...\n";
    std::unordered_set<int> unorderedSetTree;

    double ushSetInsertTime = measureTime([&]() {
        for (int val : insertData) {
            unorderedSetTree.insert(val);
        }
        });
    std::cout << "   ✓ Insertion: " << ushSetInsertTime << "s\n";

    double ushSetSearchTime = measureTime([&]() {
        int found = 0;
        for (int val : searchData) {
            if (unorderedSetTree.find(val) != unorderedSetTree.end()) found++;
        }
        });
    std::cout << "   ✓ Recherche: " << ushSetSearchTime << "s\n\n";

    results.push_back({ "std::unordered_set", ushSetInsertTime, ushSetSearchTime, 0 });

    // ==================== RÉSULTATS ====================
    std::cout << "\n════════════════════════════════════════════════════════════════════\n";
    std::cout << "                           RÉSULTATS FINAUX\n";
    std::cout << "════════════════════════════════════════════════════════════════════\n\n";

    std::cout << std::left << std::setw(25) << "Structure"
        << std::setw(20) << "Insertion (s)"
        << std::setw(20) << "Recherche (s)"
        << std::setw(15) << "Total (s)\n";
    std::cout << std::string(80, '─') << "\n";

    for (const auto& result : results) {
        std::cout << std::left << std::setw(25) << result.name
            << std::setw(20) << std::fixed << std::setprecision(4) << result.insertTime
            << std::setw(20) << result.searchTime
            << std::setw(15) << (result.insertTime + result.searchTime) << "\n";
    }

    std::cout << "\n════════════════════════════════════════════════════════════════════\n";
    std::cout << "                      ANALYSE COMPARATIVE\n";
    std::cout << "════════════════════════════════════════════════════════════════════\n\n";

    double rbtTotal = results[0].insertTime + results[0].searchTime;

    std::cout << "Ratio par rapport à Threaded RBT (× fois):\n\n";
    for (size_t i = 1; i < results.size(); i++) {
        double totalTime = results[i].insertTime + results[i].searchTime;
        double ratio = totalTime / rbtTotal;
        std::cout << results[i].name << ":\n";
        std::cout << "  Insertion: " << std::fixed << std::setprecision(2)
            << (results[i].insertTime / results[0].insertTime) << "×\n";
        std::cout << "  Recherche: "
            << (results[i].searchTime / results[0].searchTime) << "×\n";
        std::cout << "  Total:     " << ratio << "×\n\n";
    }

    std::cout << "════════════════════════════════════════════════════════════════════\n";
    std::cout << "Performance Winner by Operation:\n";
    std::cout << "════════════════════════════════════════════════════════════════════\n\n";

    // Meilleure insertion
    auto minInsert = std::min_element(results.begin(), results.end(),
        [](const auto& a, const auto& b) { return a.insertTime < b.insertTime; });
    std::cout << "✓ Insertion la plus rapide: " << minInsert->name
        << " (" << minInsert->insertTime << "s)\n";

    // Meilleure recherche
    auto minSearch = std::min_element(results.begin(), results.end(),
        [](const auto& a, const auto& b) { return a.searchTime < b.searchTime; });
    std::cout << "✓ Recherche la plus rapide: " << minSearch->name
        << " (" << minSearch->searchTime << "s)\n";

    std::cout << "\n════════════════════════════════════════════════════════════════════\n";

    return 0;
}