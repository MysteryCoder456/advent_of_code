#include <fstream>
#include <iostream>
#include <ranges>
#include <vector>

size_t findSmallestPatternLength(const std::string &code) {
    size_t patLen;

    for (patLen = 1; patLen < code.size(); patLen++) {
        bool works = true;
        std::string pattern(patLen, '?');

        for (size_t i = 0; i < code.size(); i++) {
            if (code[i] == '?')
                continue;
            if (pattern[i % patLen] == '?') {
                pattern[i % patLen] = code[i];
                continue;
            }
            if (pattern[i % patLen] != code[i]) {
                works = false;
                break;
            }
        }

        if (works)
            break;
    }

    return patLen;
}

int main() {
    std::ifstream input("day04.txt");
    std::string line;
    std::vector<std::string> codes;
    while (std::getline(input, line))
        codes.emplace_back(line);
    input.close();

    size_t partOneResult = 0;
    for (const auto &code : codes) {
        size_t patLen = findSmallestPatternLength(code);
        partOneResult += patLen;
    }
    std::cout << "Part 1: " << partOneResult << std::endl;

    const std::string joinedCode = codes |
                                   std::views::join_with(std::string("")) |
                                   std::ranges::to<std::string>();
    size_t partTwoResult = findSmallestPatternLength(joinedCode);
    std::cout << "Part 2: " << partTwoResult << std::endl;

    return 0;
}
