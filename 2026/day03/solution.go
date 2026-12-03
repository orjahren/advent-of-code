package main

import (
	"fmt"
	"os"
	"slices"
	"strings"
)

type Grid struct {
	x, y  int
	chars [][]rune
}

func getGridFromInput(fileName string) Grid {
	dat, _ := os.ReadFile(fileName)
	spl, charMatrix := strings.Split(string(dat), "\n"), make([][]rune, 0)
	for _, line := range spl {
		stripped := strings.TrimSuffix(line, "\n")
		stripped = strings.TrimSpace(stripped)
		arr := []rune(stripped)
		if len(arr) > 0 {
			charMatrix = append(charMatrix, arr)
		}
	}
	return Grid{x: len(charMatrix), y: len(charMatrix[0]), chars: charMatrix}
}

func isValidAndHash(grid Grid, x, y int) bool {
	if x < 0 || x >= grid.x || y < 0 || y >= grid.y {
		return false
	}
	return grid.chars[x][y] == '#'
}

func solve(grid Grid) (int, int) {
	p1Ch, p2Ch, nExpectedNumbers := make(chan int), make(chan int), 0

	for x := range grid.x {
		for y := range grid.y {
			char := grid.chars[x][y]
			if char == '#' {
				nExpectedNumbers++
				go (func() {
					localP1, localP2 := 0, 0
					for dist := 1; dist < grid.x; dist++ {
						wouldCrashByBounds := x+dist >= grid.x || y+dist >= grid.y
						if !wouldCrashByBounds {
							if !slices.Contains([]rune{
								grid.chars[x][y], // char
								grid.chars[x+dist][y],
								grid.chars[x][y+dist],
								grid.chars[x+dist][y+dist],
							}, '.') {
								localP1++
							}
						}
					}

					// p2: Se etter squares med rotasjon
					// p2: All squares (both non-rotated when dy == 0, and rotated when dy > 0)
					// Restricting dx > 0 and dy >= 0 ensures each square is counted from its
					// unique top-left-most corner, preventing duplicates.
					for dx := 1; x+dx < grid.x; dx++ {
						for dy := 0; y+dy < grid.y; dy++ {
							// Corner B: (x + dx, y + dy)
							if grid.chars[x+dx][y+dy] != '#' {
								continue
							}

							// Rotate vector (dx, dy) 90° clockwise -> (dy, -dx)
							// Corner C = B + (dy, -dx)
							// Corner D = A + (dy, -dx)
							cx, cy := x+dx+dy, y+dy-dx
							dx2, dy2 := x+dy, y-dx

							if isValidAndHash(grid, cx, cy) && isValidAndHash(grid, dx2, dy2) {
								localP2++
							}
						}
					}

					p1Ch <- localP1
					p2Ch <- localP2
				})()
			}
		}
	}

	p1, p2 := 0, 0
	for range nExpectedNumbers {
		p1 += <-p1Ch
		p2 += <-p2Ch

	}
	return p1, p2
}

func main() {
	var fileNames = []string{"input"}
	for _, fileName := range fileNames {
		grid := getGridFromInput(fileName)
		p1, p2 := solve(grid)
		fmt.Println("p1: ", p1)
		fmt.Println("p2: ", p2)
	}
}
