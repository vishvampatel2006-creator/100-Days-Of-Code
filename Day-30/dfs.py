def dfs_recursive(graph: dict[int, list[int]], node: int, visited: set[int]) -> list[int]:
    visited.add(node)
    order = [node]

    for neighbor in graph.get(node, []):
        if neighbor not in visited:
            order.extend(dfs_recursive(graph, neighbor, visited))

    return order


def dfs_all_components(graph: dict[int, list[int]]) -> list[int]:
    visited: set[int] = set()
    traversal: list[int] = []

    for vertex in graph:
        if vertex not in visited:
            traversal.extend(dfs_recursive(graph, vertex, visited))

    return traversal


if __name__ == "__main__":
    sample_graph = {
        0: [1, 2],
        1: [0, 3, 4],
        2: [0, 5],
        3: [1],
        4: [1, 5],
        5: [2, 4],
    }
    print("DFS Traversal:", dfs_all_components(sample_graph))