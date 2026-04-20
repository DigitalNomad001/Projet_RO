import gurobipy as gb
from gurobipy import Model, GRB, quicksum
from pathlib import Path


def read_instance(file_path: str):
    with open(file_path, "r", encoding="utf-8") as f:
        lines = [line.strip() for line in f if line.strip()]

    n = int(lines[0])
    items = []

    for i in range(1, n + 1):
        item_id, profit, weight = map(int, lines[i].split())
        items.append({
            "id": item_id,
            "profit": profit,
            "weight": weight
        })

    capacity = int(lines[n + 1])
    return n, items, capacity


def solve_knapsack_gurobi(file_path: str, time_limit=None):
    n, items, capacity = read_instance(file_path)

    model = Model("knapsack_01")

    if time_limit is not None:
        model.Params.TimeLimit = time_limit

    # x[i] = 1 表示选择第 i 个物品
    x = {}
    for i in range(n):
        x[i] = model.addVar(vtype=GRB.BINARY, name=f"x_{i}")

    # 目标函数：最大化总价值
    model.setObjective(
        quicksum(items[i]["profit"] * x[i] for i in range(n)),
        GRB.MAXIMIZE
    )

    # 容量约束
    model.addConstr(
        quicksum(items[i]["weight"] * x[i] for i in range(n)) <= capacity,
        name="capacity"
    )

    # 加入简单的 pairwise cover cuts
    # 如果两个物品的总重量已经超过容量，那么它们不能同时被选
    pair_cut_count = 0
    for i in range(n):
        for j in range(i + 1, n):
            if items[i]["weight"] + items[j]["weight"] > capacity:
                model.addConstr(
                    x[i] + x[j] <= 1,
                    name=f"pair_cut_{i}_{j}"
                )
                pair_cut_count += 1

    model.optimize()

    if model.Status == GRB.OPTIMAL or model.Status == GRB.TIME_LIMIT:
        chosen_items = []
        total_profit = 0
        total_weight = 0

        for i in range(n):
            if x[i].X > 0.5:
                chosen_items.append(items[i])
                total_profit += items[i]["profit"]
                total_weight += items[i]["weight"]

        return {
            "status": model.Status,
            "objective": model.ObjVal if model.SolCount > 0 else None,
            "total_profit": total_profit,
            "total_weight": total_weight,
            "chosen_count": len(chosen_items),
            "chosen_items": chosen_items,
            "capacity": capacity,
            "n": n,
            "runtime": model.Runtime,
            "node_count": model.NodeCount,
            "mip_gap": model.MIPGap if model.SolCount > 0 else None,
            "pair_cut_count": pair_cut_count
        }

    return {
    "status": model.Status,
    "objective": None,
    "total_profit": None,
    "total_weight": None,
    "chosen_count": 0,
    "chosen_items": [],
    "capacity": capacity,
    "n": n,
    "runtime": model.Runtime,
    "node_count": model.NodeCount,
    "mip_gap": None,
    "pair_cut_count": pair_cut_count
    }


if __name__ == "__main__":
    file_path = "../../data/problemInstances/n_400_c_1000000_g_6_f_0.1_eps_0.0001_s_300/test.in"

    result = solve_knapsack_gurobi(file_path, time_limit=60)

    print("Gurobi 求解完成")
    print("status =", result["status"])
    print("n =", result["n"])
    print("capacity =", result["capacity"])
    print("objective =", result["objective"])
    print("total_profit =", result["total_profit"])
    print("total_weight =", result["total_weight"])
    print("chosen_count =", result["chosen_count"])
    print("pair_cut_count =", result["pair_cut_count"])

    print("\n前 10 个被选中的物品：")
    for item in result["chosen_items"][:10]:
        print(
            f'id = {item["id"]}, '
            f'profit = {item["profit"]}, '
            f'weight = {item["weight"]}'
        )