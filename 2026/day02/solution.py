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


def solve_p2(program: list[str]) -> int:
    possible_programs = []
    for char in dist_map.keys():
        possible_program = []
        while len(program) > 0:
            most_distant_char = max(program, key=lambda x: dist_map[char][x])
            possible_program.append(most_distant_char)
            program.remove(most_distant_char)
            char = most_distant_char
        possible_programs.append(possible_program)
    return max(map(solve_p1, possible_programs))


test_files = [
    "example",
    "demo1",
    "demo2",
    "demo3",
    "demo4",
    "demo5",
    "demo6",
    "input",
]

for test_file in test_files:
    with open(test_file, "r") as f:
        program = f.readline().strip()

        print("Program:", program)

        p1, p2 = solve_p1(program), solve_p2(list(program))
        print("\tp1:", p1)
        print("\tp2:", p2)
