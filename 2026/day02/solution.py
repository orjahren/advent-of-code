SEQUENCE = ["r", "o", "y", "g", "b", "v"]

dist_map = {
    "r": {"r": 6, "o": 1, "y": 2, "g": 3, "b": 4, "v": 5},
    "o": {"r": 5, "o": 6, "y": 1, "g": 2, "b": 3, "v": 4},
    "y": {"r": 4, "o": 5, "y": 6, "g": 1, "b": 2, "v": 3},
    "g": {"r": 3, "o": 4, "y": 5, "g": 6, "b": 1, "v": 2},
    "b": {"r": 2, "o": 3, "y": 4, "g": 5, "b": 6, "v": 1},
    "v": {"r": 1, "o": 2, "y": 3, "g": 4, "b": 5, "v": 6},
}


def solve(program: str, sequence=SEQUENCE) -> int:
    result = 0
    current_char = "r"
    for instruction in program:
        result += dist_map[current_char][instruction]
        current_char = instruction
    return result


if __name__ == "__main__":

    test_files = ["example", "demo1", "demo2", "demo3", "input"]

    for test_file in test_files:
        with open(test_file, "r") as f:
            program = f.readline().strip()

            print("Program:", program)

            ans = solve(program)
            print("\tans:", ans)
