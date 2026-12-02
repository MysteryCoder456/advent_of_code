#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>

class Pair {
  public:
    int id;
    int count;
};

int main() {
    // Read numbers from input
    std::ifstream inputFile("day01.txt");
    std::vector<int> numbers;
    std::string line;
    while (std::getline(inputFile, line))
        numbers.push_back(std::stoi(line));
    inputFile.close();

    // Construct frequency map
    std::unordered_map<int, int> freqMap;
    for (const auto num : numbers)
        freqMap[num] = freqMap.contains(num) ? (freqMap[num] + 1) : 1;

    // Sort frequency map
    std::vector<Pair> pairs;
    for (const auto [k, v] : freqMap) {
        Pair pair;
        pair.id = k;
        pair.count = v;
        pairs.push_back(pair);
    }
    std::sort(pairs.begin(), pairs.end(),
              [](const Pair &a, const Pair &b) { return a.count < b.count; });

    // Get three most common IDs
    int first = pairs.rbegin()->id;
    int second = std::next(pairs.rbegin())->id;
    int third = std::next(std::next(pairs.rbegin()))->id;
    int mostCommonResult = first * second * third;
    std::cout << "Part 1: " << mostCommonResult << std::endl;

    // Get three least common IDs
    first = pairs.begin()->id;
    second = std::next(pairs.begin())->id;
    third = std::next(std::next(pairs.begin()))->id;
    int leastCommonResult = first * second * third;
    std::cout << "Part 2: " << leastCommonResult << std::endl;

    return 0;
}
