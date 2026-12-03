#include <fstream>
#include <iostream>

const std::string PATH = "roygbv";

int main() {
    // Read program
    std::ifstream input("day02.txt");
    std::string program;
    std::getline(input, program);
    input.close();

    // Advance based on program
    size_t pos = 0;
    for (const auto &chk : program) {
        do {
            pos++;
        } while (PATH[pos % PATH.size()] != chk);
    }

    std::cout << "Part 1: " << pos << std::endl;

    return 0;
}
