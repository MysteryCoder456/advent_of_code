#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>

const std::string PATH = "roygbv";
const std::unordered_map<char, int> ORDER = {
    {'r', 0}, {'o', 5}, {'y', 4}, {'g', 3}, {'b', 2}, {'v', 1},
};

size_t getDistance(const std::string &program) {
    size_t pos = 0;
    for (const auto &chk : program) {
        do {
            pos++;
        } while (PATH[pos % PATH.size()] != chk);
    }
    return pos;
}

int main() {
    // Read program
    std::ifstream input("day02.txt");
    std::string program;
    std::getline(input, program);
    input.close();

    // Advance based on program
    size_t partOneDistance = getDistance(program);
    std::cout << "Part 1: " << partOneDistance << std::endl;

    // Sort program
    std::sort(program.begin(), program.end(), [](const char &a, const char &b) {
        return ORDER.at(a) < ORDER.at(b);
    });
    size_t partTwoDistance = getDistance(program);
    std::cout << "Part 2: " << partTwoDistance << std::endl;

    return 0;
}
