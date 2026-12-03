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
	spl := strings.Split(stringified, "\n")
	charMatrix := make([][]rune, 0)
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

func allCharsMatch(chars ...rune) bool {
	isGood := true
	for _, char := range chars {
		isGood = isGood && char == '#'
	}
	return isGood
}

func isValidAndHash(grid Grid, x, y int) bool {
	if x < 0 || x >= grid.x || y < 0 || y >= grid.y {
		return false
	}
	return grid.chars[x][y] == '#'
}

func solve(grid Grid) (int, int) {

	p1 := 0
	p2 := 0

	for x := range grid.x {
		for y := range grid.y {
			char := grid.chars[x][y]
			if char == '#' {

				for dist := range grid.x { // TODO: Bør sjekke max av x/y? Kan man anata de alltid er like?

					dist++ // TODO: HACK: Vi kan ikke bruke 0 som dist

					var a, b, c, d rune

					wouldCrashByBounds := x+dist >= grid.x || y+dist >= grid.y
					if !wouldCrashByBounds {

						a = grid.chars[x][y] // char
						b = grid.chars[x+dist][y]
						c = grid.chars[x][y+dist]
						d = grid.chars[x+dist][y+dist]

						// if !slices.Contains([]rune{a, b, c, d}, '.') {
						if allCharsMatch(a, b, c, d) {
							p1++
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
							p2++
						}
					}
				}
			}
		}
	}
	return p1, p2
}

func main() {
	var fileNames = []string{"input"}
	for _, fileName := range fileNames {
		println("---------- Løser " + fileName)
		grid := getGridFromInput(fileName)
		p1, p2 := solve(grid)
		fmt.Println("p1: ", p1)
		fmt.Println("p2: ", p2)
	}
}
