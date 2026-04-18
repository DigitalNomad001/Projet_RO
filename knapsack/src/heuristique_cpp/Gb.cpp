#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <stdexcept>
#include "gurobi_c++.h"

using namespace std;

struct Item {
    int id;
    int profit;
    int weight;
};

struct Result {
    int status;
    double objective;
    int total_profit;
    int total_weight;
    int chosen_count;
    vector<Item> chosen_items;
    int capacity;
    int n;
};

void read_instance(const string& file_path, int& n, vector<Item>& items, int& capacity) {
    ifstream file(file_path);
    if (!file.is_open()) {
        throw runtime_error("无法打开文件: " + file_path);
    }

    file >> n;
    items.clear();

    for (int i = 0; i < n; i++) {
        Item item;
        file >> item.id >> item.profit >> item.weight;
        items.push_back(item);
    }

    file >> capacity;
    file.close();
}

Result solve_knapsack_gurobi(const string& file_path, double time_limit = -1) {
    int n, capacity;
    vector<Item> items;

    read_instance(file_path, n, items, capacity);

    Result result;
    result.status = -1;
    result.objective = -1;
    result.total_profit = 0;
    result.total_weight = 0;
    result.chosen_count = 0;
    result.capacity = capacity;
    result.n = n;

    try {
        GRBEnv env = GRBEnv(true);
        env.start();

        GRBModel model = GRBModel(env);
        model.set(GRB_StringAttr_ModelName, "knapsack_01");

        if (time_limit > 0) {
            model.set(GRB_DoubleParam_TimeLimit, time_limit);
        }

        // x[i] = 1 表示选择第 i 个物品
        vector<GRBVar> x(n);
        for (int i = 0; i < n; i++) {
            x[i] = model.addVar(0.0, 1.0, 0.0, GRB_BINARY, "x_" + to_string(i));
        }

        // 目标函数：最大化总价值
        GRBLinExpr objective = 0;
        for (int i = 0; i < n; i++) {
            objective += items[i].profit * x[i];
        }
        model.setObjective(objective, GRB_MAXIMIZE);

        // 容量约束
        GRBLinExpr weight_expr = 0;
        for (int i = 0; i < n; i++) {
            weight_expr += items[i].weight * x[i];
        }
        model.addConstr(weight_expr <= capacity, "capacity");

        model.optimize();

        int status = model.get(GRB_IntAttr_Status);
        result.status = status;

        if (status == GRB_OPTIMAL || status == GRB_TIME_LIMIT) {
            int solCount = model.get(GRB_IntAttr_SolCount);

            if (solCount > 0) {
                result.objective = model.get(GRB_DoubleAttr_ObjVal);

                for (int i = 0; i < n; i++) {
                    if (x[i].get(GRB_DoubleAttr_X) > 0.5) {
                        result.chosen_items.push_back(items[i]);
                        result.total_profit += items[i].profit;
                        result.total_weight += items[i].weight;
                    }
                }

                result.chosen_count = (int)result.chosen_items.size();
            }
        }
    }
    catch (GRBException& e) {
        cerr << "Gurobi error code = " << e.getErrorCode() << endl;
        cerr << e.getMessage() << endl;
    }
    catch (exception& e) {
        cerr << "Error: " << e.what() << endl;
    }

    return result;
}

int main() {
    string file_path = "../../data/problemInstances/n_400_c_1000000_g_6_f_0.1_eps_0.0001_s_300/test.in";

    Result result = solve_knapsack_gurobi(file_path, 60);

    cout << "Gurobi 求解完成" << endl;
    cout << "status = " << result.status << endl;
    cout << "n = " << result.n << endl;
    cout << "capacity = " << result.capacity << endl;
    cout << "objective = " << result.objective << endl;
    cout << "total_profit = " << result.total_profit << endl;
    cout << "total_weight = " << result.total_weight << endl;
    cout << "chosen_count = " << result.chosen_count << endl;

    cout << "\n前 10 个被选中的物品：" << endl;
    for (int i = 0; i < (int)result.chosen_items.size() && i < 10; i++) {
        const Item& item = result.chosen_items[i];
        cout << "id = " << item.id
             << ", profit = " << item.profit
             << ", weight = " << item.weight << endl;
    }

    return 0;
}