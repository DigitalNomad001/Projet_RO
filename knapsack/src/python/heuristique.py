from dataclasses import dataclass, field
from typing import List, Tuple


@dataclass
class Item:
    id: int
    profit: int
    weight: int


@dataclass
class Solution:
    total_profit: int = 0
    total_weight: int = 0
    chosen_items: List[Item] = field(default_factory=list)


@dataclass
class Node:
    level: int
    current_profit: int
    current_weight: int
    bound: float
    taken: List[int]


def compare_by_ratio(item: Item) -> float:
    return item.profit / item.weight


def read_instance(filename: str) -> Tuple[List[Item], int]:
    with open(filename, "r", encoding="utf-8") as f:
        lines = [line.strip() for line in f if line.strip()]

    n = int(lines[0])
    items = []

    for i in range(1, n + 1):
        item_id, profit, weight = map(int, lines[i].split())
        items.append(Item(item_id, profit, weight))

    capacity = int(lines[n + 1])
    return items, capacity


def greedy_solve(items: List[Item], capacity: int) -> Solution:
    items = sorted(items, key=compare_by_ratio, reverse=True)

    sol = Solution()

    for item in items:
        if sol.total_weight + item.weight <= capacity:
            sol.chosen_items.append(item)
            sol.total_weight += item.weight
            sol.total_profit += item.profit

    return sol


def compute_bound(items: List[Item],
                  level: int,
                  current_weight: int,
                  current_profit: int,
                  capacity: int) -> float:
    if current_weight >= capacity:
        return float(current_profit)

    bound = float(current_profit)
    total_weight = current_weight
    n = len(items)

    for i in range(level, n):
        if total_weight + items[i].weight <= capacity:
            total_weight += items[i].weight
            bound += items[i].profit
        else:
            remain = capacity - total_weight
            bound += items[i].profit * remain / items[i].weight
            break

    return bound


def branch_and_bound_solve(items: List[Item], capacity: int):
    items = sorted(items, key=compare_by_ratio, reverse=True)

    best_sol = greedy_solve(items, capacity)
    nodes_visited = 0

    root = Node(
        level=0,
        current_profit=0,
        current_weight=0,
        bound=compute_bound(items, 0, 0, 0, capacity),
        taken=[0] * len(items)
    )

    stack = [root]

    while stack:
        u = stack.pop()
        nodes_visited += 1

        if u.level >= len(items):
            continue

        if u.bound <= best_sol.total_profit:
            continue

        idx = u.level

        # 分支1：选当前物品
        with_item = Node(
            level=idx + 1,
            current_profit=u.current_profit + items[idx].profit,
            current_weight=u.current_weight + items[idx].weight,
            bound=0.0,
            taken=u.taken.copy()
        )
        with_item.taken[idx] = 1

        if with_item.current_weight <= capacity:
            if with_item.current_profit > best_sol.total_profit:
                best_sol.total_profit = with_item.current_profit
                best_sol.total_weight = with_item.current_weight
                best_sol.chosen_items = [
                    items[i] for i in range(len(items)) if with_item.taken[i] == 1
                ]

            with_item.bound = compute_bound(
                items,
                with_item.level,
                with_item.current_weight,
                with_item.current_profit,
                capacity
            )

            if with_item.bound > best_sol.total_profit:
                stack.append(with_item)

        # 分支2：不选当前物品
        without_item = Node(
            level=idx + 1,
            current_profit=u.current_profit,
            current_weight=u.current_weight,
            bound=0.0,
            taken=u.taken.copy()
        )

        without_item.bound = compute_bound(
            items,
            without_item.level,
            without_item.current_weight,
            without_item.current_profit,
            capacity
        )

        if without_item.bound > best_sol.total_profit:
            stack.append(without_item)

    return best_sol, nodes_visited


def print_solution(sol: Solution):
    print("solver fini")
    print("nombre d'objet choisi =", len(sol.chosen_items))
    print("poids total =", sol.total_weight)
    print("valeur total =", sol.total_profit)

    print()
    print("les 20 premiers objets choisis sont :")

    for item in sol.chosen_items[:20]:
        print(
            f"id = {item.id}, profit = {item.profit}, weight = {item.weight}"
        )


def main():
    filename = "../../data/problemInstances/test_small/test_n_60_c_1000.in"#n_400_c_1000000_g_6_f_0.1_eps_0.0001_s_300/test.in || test_small/test_n_60_c_1000.in

    try:
        items, capacity = read_instance(filename)
    except FileNotFoundError:
        print(f"impossible d'ouvrir le fichier: {filename}")
        return

    print("reussir à lire l'instance")
    print("nombre d'objet dans cette instance n =", len(items))
    print("capacité total: capacity =", capacity)
    print()

    print("on commence à trouver les solutions pour la branch and bound")

    sol, nodes_visited = branch_and_bound_solve(items, capacity)
    print_solution(sol)
    print()
    print("nodes visited =", nodes_visited)


if __name__ == "__main__":
    main()