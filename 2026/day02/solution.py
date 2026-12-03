SEQUENCE = ["r", "o", "y", "g", "b", "v"]


test_files = ["example", "demo1", "demo2", "demo3"]


def solve(program: str) -> int:
    for instruction in program:
        pass
    return -1


for test_file in test_files:
    with open(test_file, "r") as f:
        program = f.readline().strip()

        print("Program:", program)

        ans = solve(program)
        print("\tans:", ans)
