#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    // Read grid
    ifstream input("day03.txt");
    vector<string> grid;
    string line;
    while (getline(input, line))
        grid.emplace_back(line);
    const size_t width = grid[0].size();
    const size_t height = grid.size();

    size_t partOneSquares = 0;
    for (size_t y = 0; y < height - 1; y++) {
        for (size_t x = 0; x < width - 1; x++) {
            // subtract 1 since top-left corners cannot exist at right or bottom
            // edges

            if (grid[y][x] != '#') // not a tree
                continue;

            // found potential top-left corner
            // find potential top-right corners
            const size_t maxSideLen = min(width - x, height - y) - 1;
            for (size_t currLen = 1; currLen <= maxSideLen; currLen++) {
                if (grid[y][x + currLen] != '#') // not a tree
                    continue;

                // found potential top-right corner
                // check for bottom corners
                if (grid[y + currLen][x] != '#')
                    continue;
                if (grid[y + currLen][x + currLen] != '#')
                    continue;

                // verified that this is a square
                partOneSquares++;
            }
        }
    }
    cout << "Part 1: " << partOneSquares << endl;

    size_t partTwoSquares = 0;
    for (size_t y = 0; y < height - 1; y++) {
        for (size_t x = 0; x < width - 1; x++) {
            // subtract 1 since top-left corners cannot exist at right or bottom
            // edges

            if (grid[y][x] != '#') // not a tree
                continue;

            // found potential top-left corner
            // find potential top-right corners
            for (size_t otherY = y; otherY < height; otherY++) {
                for (size_t otherX = x + 1; otherX < width; otherX++) {
                    if (grid[otherY][otherX] != '#') // not a tree
                        continue;

                    // found potential top-right corner
                    // check other corners
                    int dx = otherX - x;
                    int dy = otherY - y;

                    int blCornerX = x - dy;
                    int blCornerY = y + dx;
                    if (blCornerX < 0 || blCornerY > (int)height)
                        continue;

                    int brCornerX = otherX - dy;
                    int brCornerY = otherY + dx;
                    if (brCornerX < 0 || brCornerY > (int)height)
                        continue;

                    if (grid[blCornerY][blCornerX] != '#')
                        continue;
                    if (grid[brCornerY][brCornerX] != '#')
                        continue;

                    // verified that this is a square
                    partTwoSquares++;
                }
            }
        }
    }
    cout << "Part 2: " << partTwoSquares << endl;

    return 0;
}
