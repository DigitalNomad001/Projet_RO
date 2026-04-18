#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>

using namespace std;

struct Item {
    long long id;
    long long profit;
    long long weight;
};

struct Solution {
    long long totalProfit;
    long long totalWeight;
    vector<Item> chosenItems;
};

struct Node {
    int level;                    // le nombre d'objet choisi actuellement
    long long currentProfit;      // le valeur total actuel
    long long currentWeight;      // le poids total actuel
    double bound;                 // la bornage supérieure actuelle
    vector<int> taken;            // noter si l'objet ordonné est choisi
};

bool compareByRatio(const Item& a, const Item& b) {
    double ratioA = (double)a.profit / a.weight;
    double ratioB = (double)b.profit / b.weight;
    return ratioA > ratioB;
}

bool readInstance(const string& filename, vector<Item>& items, long long& capacity) {
    ifstream fin(filename);

    if (!fin) {
        return false;
    }

    long long n;
    fin >> n;

    items.clear();
    items.reserve(n);

    for (long long i = 0; i < n; i++) {
        Item item;
        fin >> item.id >> item.profit >> item.weight;
        items.push_back(item);
    }

    fin >> capacity;
    fin.close();

    return true;
}

Solution greedySolve(vector<Item> items, long long capacity) {
    sort(items.begin(), items.end(), compareByRatio);
    /*用标准库排序函数
把 items 全部排序
排序规则由 compareByRatio 决定*/

    Solution sol;
    sol.totalProfit = 0;
    sol.totalWeight = 0;

    for (long long i = 0; i < (long long)items.size(); i++) {
        if (sol.totalWeight + items[i].weight <= capacity) {
            sol.chosenItems.push_back(items[i]);
            sol.totalWeight += items[i].weight;
            sol.totalProfit += items[i].profit;
        }
    }

    return sol;
}
// ceci est le code pour B&B
double computeBound(const vector<Item>& items,
                    int level,
                    long long currentWeight,
                    long long currentProfit,
                    long long capacity) {
    if (currentWeight >= capacity) {
        return (double)currentProfit;
    }

    double bound = (double)currentProfit;
    long long totalWeight = currentWeight;
    int n = (int)items.size();

    for (int i = level; i < n; i++) {
        if (totalWeight + items[i].weight <= capacity) {
            totalWeight += items[i].weight;
            bound += items[i].profit;
        } else {
            long long remain = capacity - totalWeight;
            bound += (double)items[i].profit * remain / items[i].weight;//si l'objet ne peut pas etre choisi entièrement
            // on prends la proportion de poids  donc (remain/poids reel)* valeur pour augmenter le bound
            //si best_solution=150, bound sans remain=140,boudn avec remain =160, 
            //alors le bound avec remain a plus de chance à retouver la soution optimale 
            break;
        }
    }

    return bound;
}

Solution branchAndBoundSolve(vector<Item> items, long long capacity,long long& nodes_visited) {
    sort(items.begin(), items.end(), compareByRatio);

    Solution bestSol = greedySolve(items, capacity);

    Node root;
    root.level = 0;
    root.currentProfit = 0;
    root.currentWeight = 0;
    root.taken = vector<int>(items.size(), 0);
    root.bound = computeBound(items, 0, 0, 0, capacity);
    nodes_visited = 0;//pour compter le nombre de node visité
    vector<Node> stack;
    stack.push_back(root);

    while (!stack.empty()) {
        Node u = stack.back();
        stack.pop_back();
        nodes_visited += 1;

        if (u.level >= (int)items.size()) {
            continue;
        }

        if (u.bound <= bestSol.totalProfit) {
            continue;
        }

        int idx = u.level;

        // 分支1：选当前物品
        Node withItem = u;
        withItem.level = idx + 1;
        withItem.currentWeight += items[idx].weight;
        withItem.currentProfit += items[idx].profit;
        withItem.taken[idx] = 1;

        if (withItem.currentWeight <= capacity) {
            if (withItem.currentProfit > bestSol.totalProfit) {
                bestSol.totalProfit = withItem.currentProfit;
                bestSol.totalWeight = withItem.currentWeight;
                bestSol.chosenItems.clear();

                for (int i = 0; i < (int)items.size(); i++) {
                    if (withItem.taken[i] == 1) {
                        bestSol.chosenItems.push_back(items[i]);
                    }
                }
            }

            withItem.bound = computeBound(items,
                                          withItem.level,
                                          withItem.currentWeight,
                                          withItem.currentProfit,
                                          capacity);

            if (withItem.bound > bestSol.totalProfit) {
                stack.push_back(withItem);
            }
        }

        // 分支2：不选当前物品
        Node withoutItem = u;
        withoutItem.level = idx + 1;
        withoutItem.bound = computeBound(items,
                                         withoutItem.level,
                                         withoutItem.currentWeight,
                                         withoutItem.currentProfit,
                                         capacity);

        if (withoutItem.bound > bestSol.totalProfit) {
            stack.push_back(withoutItem);
        }
    }

    return bestSol;
}

void printSolution(const Solution& sol) {
    cout << "solver fini" << endl;
    cout << "nombre d'objet choisi = " << sol.chosenItems.size() << endl;
    cout << "poids total = " << sol.totalWeight << endl;
    cout << "valeur total = " << sol.totalProfit << endl;

    cout << endl;
    cout << "les 20 premiers objets choisis sont :" << endl;

    for (long long i = 0; i < 20 && i < (long long)sol.chosenItems.size(); i++) {
        cout << "id = " << sol.chosenItems[i].id
             << ", profit = " << sol.chosenItems[i].profit
             << ", weight = " << sol.chosenItems[i].weight << endl;
    }
}

int main() {
    string filename = "../../data/problemInstances/test_small/test_n_60_c_1000.in";

    vector<Item> items;
    long long capacity;
    


    if (!readInstance(filename, items, capacity)) {
        cout << "impossible  'ouvrir le fichier: " << filename << endl;
        return 1;
    }

    long long nodes_visited = 0;//paramètre de sol2

    cout << "reussir à lire l'instance" << endl;
    cout << "nombred'objet dans cette instance n = " << items.size() << endl;
    cout << "capacité total: capacity = " << capacity << endl;
    cout << endl;

    
    cout<<"on commence à trouver les soulution pour la branch and bound "<<endl;

    Solution sol2=branchAndBoundSolve(items,capacity,nodes_visited);
    printSolution(sol2);

    return 0;
}