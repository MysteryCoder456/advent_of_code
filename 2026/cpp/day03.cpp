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

    size_t squares = 0;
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
                squares++;
            }
        }
    }
    cout << "Part 1: " << squares << endl;

    return 0;
}
