#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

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

    cout << "reussir à lire l'instance" << endl;
    cout << "nombred'objet dans cette instance n = " << items.size() << endl;
    cout << "capacité total: capacity = " << capacity << endl;
    cout << endl;

    Solution sol = greedySolve(items, capacity);

    printSolution(sol);

   
    return 0;
}