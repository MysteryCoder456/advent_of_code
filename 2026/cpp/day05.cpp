#include <fstream>
#include <iostream>
#include <numeric>
#include <ranges>
#include <regex>
#include <sstream>
#include <unordered_set>
#include <vector>

int perform(int initial, std::string button) {
    static std::regex pattern(
        R"((\[\d\])|(\[\*\d\])|(\[/\d\])|(\[\d->\d\])|(\[oct\])|(\[bksp\]))");

    std::smatch matches;
    if (!std::regex_match(button, matches, pattern))
        return initial;

    for (size_t i = 1; i <= 6; i++) {
        if (!matches[i].matched)
            continue;

        std::string initialStr = std::to_string(initial);

        switch (i) {
        case 1: {
            int num = button[1] - 48;
            return initial * 10 + num;
        }
        case 2: {
            int num = button[2] - 48;
            return initial * num;
        }
        case 3: {
            int num = button[2] - 48;
            return initial / num;
        }
        case 4: {
            size_t idx = 0;
            while ((idx = initialStr.find(button[1], idx)) != std::string::npos)
                initialStr[idx] = button[4];
            return std::stoi(initialStr);
        }
        case 5: {
            int newNum = 0;
            int i = 0;
            while (initial > 0) {
                newNum += (initial % 8) * std::pow(10, i);
                initial = (initial / 8);
                i++;
            }
            return newNum;
        }
        case 6:
            return initial / 10;
        }
    }

    // only possible if found an unrecognized button
    return initial;
}

int perform2(int initial, std::string button) {
    static std::regex pattern(
        R"((\[\d\])|(\[\*\d\])|(\[/\d\])|(\[\d->\d\])|(\[oct\])|(\[bksp\]))");

    std::smatch matches;
    if (!std::regex_match(button, matches, pattern))
        return initial;

    int result = initial;

    for (size_t i = 1; i <= 6; i++) {
        if (!matches[i].matched)
            continue;

        std::string initialStr = std::to_string(initial);

        switch (i) {
        case 1: {
            int num = button[1] - 48;
            result = initial * 10 + num;
            break;
        }
        case 2: {
            int num = button[2] - 48;
            result = initial * num;
            break;
        }
        case 3: {
            int num = button[2] - 48;
            result = initial / num;
            break;
        }
        case 4: {
            size_t idx = 0;
            while ((idx = initialStr.find(button[1], idx)) != std::string::npos)
                initialStr[idx] = button[4];
            result = std::stoi(initialStr);
            break;
        }
        case 5: {
            int newNum = 0;
            int i = 0;
            while (initial > 0) {
                newNum += (initial % 8) * std::pow(10, i);
                initial = (initial / 8);
                i++;
            }
            result = newNum;
            break;
        }
        case 6:
            result = initial / 10;
            break;
        }
    }

    if (result > 9999)
        return initial;
    return result;
}

void traverse(int initial, std::unordered_set<int> &seen,
              const std::vector<std::string> &options) {
    for (auto &btn : options) {
        int res = perform2(initial, btn);
        if (seen.contains(res))
            continue;
        seen.insert(res);
        traverse(res, seen, options);
    }
}

int main() {
    // Read input
    std::ifstream input("day05.txt");
    std::string buttonsStr;
    std::getline(input, buttonsStr);

    // Parse buttons and store buttons
    std::stringstream buttonStream(buttonsStr);
    std::vector<std::string> buttons =
        std::views::istream<std::string>(buttonStream) |
        std::ranges::to<std::vector>();

    std::unordered_set<int> partOneResults;
    for (const auto &btn1 : buttons) {
        for (const auto &btn2 : buttons) {
            for (const auto &btn3 : buttons) {
                int result = perform(perform(perform(0, btn1), btn2), btn3);
                partOneResults.insert(result);
            }
        }
    }
    int partOneSum =
        std::accumulate(partOneResults.begin(), partOneResults.end(), 0);
    std::cout << "Part 1: " << partOneSum << std::endl;

    std::unordered_set<int> partTwoResults;
    traverse(0, partTwoResults, buttons);
    int partTwoSum =
        std::accumulate(partTwoResults.begin(), partTwoResults.end(), 0);
    std::cout << "Part 2: " << partTwoSum << std::endl;

    return 0;
}
