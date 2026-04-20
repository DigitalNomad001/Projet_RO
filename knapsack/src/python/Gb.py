import gurobipy as gb
from gurobipy import Model, GRB, quicksum
from pathlib import Path


def read_instance(file_path: str):
    with open(file_path, "r", encoding="utf-8") as f:
        lines = [line.strip() for line in f if line.strip()] #strip() 的作用是去掉字符串首尾的空格、换行符、制表符。
                                                             #由于空字符 "" 在if的判断下为false，所以 “if line.strip()“ 可以有效删除所有的空行如果存在一行line为 ""
    n = int(lines[0])##on récupère le nombre de objet dans les donnée de instance
    items = []

    for i in range(1, n + 1):
        item_id, profit, weight = map(int, lines[i].split())
        #第一步：lines[i]取出当前这一行的字符串。比如：lines[i] = "2 7 2"    第二步：.split()把字符串按空格切开。"2 7 2".split() 
        # 第三步：map(int, ...)把这 3 个字符串都转成整数。map(int, ["2", "7", "2"])相当于得到：2, 7, 2 第四步：赋值再分别赋值给： item_id = 2  profit = 7 weight = 2
        items.append({
            "id": item_id,
            "profit": profit,
            "weight": weight
        })

    capacity = int(lines[n + 1])# la derniere  ligne de donnée est la capacité
    return n, items, capacity


def solve_knapsack_gurobi(file_path: str, time_limit=None):
    n, items, capacity = read_instance(file_path)

    model = Model("knapsack_01")

    if time_limit is not None:
        model.Params.TimeLimit = time_limit#如果用户传了时间上限，就设置给 Gurobi如果没有传，就不设限制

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
        "pair_cut_count": 0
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
    "pair_cut_count": 0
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

    print("\n前 10 个被选中的物品：")
    for item in result["chosen_items"][:10]:
        print(
            f'id = {item["id"]}, '
            f'profit = {item["profit"]}, '
            f'weight = {item["weight"]}'
        )