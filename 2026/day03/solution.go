package main

import (
	"fmt"
	"os"
	"strings"
)

type Grid struct {
	x, y  int
	chars [][]rune
}

func check(e error) {
	if e != nil {
		panic(e)
	}
}

func getGridFromInput(fileName string) Grid {
	dat, err := os.ReadFile(fileName)
	check(err)
	stringified := string(dat)
	fmt.Println(stringified)
	spl := strings.Split(stringified, "\n")
	fmt.Println(spl)
	charMatrix := make([][]rune, 0)
	for _, line := range spl {
		stripped := strings.TrimSuffix(line, "\n")
		stripped = strings.TrimSpace(stripped)
		arr := []rune(stripped)
		if len(arr) > 0 {
			charMatrix = append(charMatrix, arr)
		}

	}

	fmt.Println(charMatrix)
	return Grid{x: len(charMatrix), y: len(charMatrix[0]), chars: charMatrix}

}

func solve(grid Grid) int {
	return -1
}

func main() {
	println("2026 3")

	var fileNames = []string{"examples-1/example", "examples-1/example2"}

	for _, fileName := range fileNames {
		println("")
		println("---------- Løser " + fileName)
		grid := getGridFromInput(fileName)
		println("Grid:")
		fmt.Println(grid)
		ans := solve(grid)
		fmt.Println("Ans: ", ans)

	}
}
