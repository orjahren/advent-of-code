from functools import cmp_to_key

dist_map = {
    "r": {"r": 6, "o": 1, "y": 2, "g": 3, "b": 4, "v": 5},
    "o": {"r": 5, "o": 6, "y": 1, "g": 2, "b": 3, "v": 4},
    "y": {"r": 4, "o": 5, "y": 6, "g": 1, "b": 2, "v": 3},
    "g": {"r": 3, "o": 4, "y": 5, "g": 6, "b": 1, "v": 2},
    "b": {"r": 2, "o": 3, "y": 4, "g": 5, "b": 6, "v": 1},
    "v": {"r": 1, "o": 2, "y": 3, "g": 4, "b": 5, "v": 6},
}


def solve_p1(program: str) -> int:
    result = 0
    current_char = "r"
    for instruction in program:
        result += dist_map[current_char][instruction]
        current_char = instruction
    return result


def my_sorter(x, y):
    print(x, y, dist_map[x][y])
    return dist_map[x][y]


def solve_p2(program: str) -> int:

    # TODO: Burde bruke en deque for å poppe i konstant tid?
    arr = list(program)
    # arr.sort(key=lambda x, y: dist_map[x][y])
    print("Unsorted:", arr)
    arr.sort(key=cmp_to_key(my_sorter))
    print("Sorted:", arr)

    return solve_p1(program)


def solve(program: str) -> (int, int):
    return solve_p1(program), solve_p2(program)


if __name__ == "__main__":

    test_files = ["example", "demo1", "demo2", "demo3", "demo4", "demo5"]  # , "input"]
    # test_files = ["example", "demo1", "demo2", "demo3", "input"]

    for test_file in test_files:
        with open(test_file, "r") as f:
            program = f.readline().strip()

            print("Program:", program)

            p1, p2 = solve(program)
            print("\tp1:", p1)
            print("\tp2:", p2)
