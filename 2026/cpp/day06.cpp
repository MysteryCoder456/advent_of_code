#include <climits>
#include <fstream>
#include <iostream>
#include <queue>
#include <ranges>
#include <set>
#include <unordered_set>

using namespace std;

typedef struct {
    size_t dist;
    int value;
} discovery_t;

int main() {
    // Collection of unordered edges, but 'src' and 'dst' vocab is used for
    // familiarity's sake. `unordered_set` would get better performance, but
    // it requires a custom hash function so I'm using a `set` for simplicity.
    set<set<int>> edges;
    set<int> nodes;

    // build light graph
    ifstream input("day06.txt");
    string line;
    while (getline(input, line)) {
        size_t delimIdx = line.find('-');
        int src = stoi(line.substr(0, delimIdx));
        nodes.insert(src);

        string dstList = line.substr(delimIdx + 1);
        for (const auto dstVal : views::split(dstList, ',')) {
            string dstStr{string_view(dstVal)};
            int dst = stoi(dstStr);
            edges.insert({src, dst});
            nodes.insert(dst);
        }
    }

    // Find sum of distances to every other node for all nodes
    long bestSum = INT_MAX;
    int bestNode = -1;
    for (const auto &start : nodes) {
        unordered_set<int> seen;
        queue<discovery_t> frontier;
        frontier.push({.dist = 0, .value = start});
        int sum = 0;

        while (!frontier.empty()) {
            discovery_t dis = frontier.front();
            frontier.pop();

            sum += dis.dist;

            // Find neighbors
            for (const auto &e : edges) {
                if (!e.contains(dis.value))
                    continue;

                // Get neighbor from this edge's node set
                auto copy = e;
                copy.erase(dis.value);
                int neighbor = *copy.begin();
                copy.insert(dis.value);

                if (seen.contains(neighbor))
                    continue;
                seen.insert(neighbor);
                frontier.push({.dist = dis.dist + 1, .value = neighbor});
            }
        }

        if (sum < bestSum) {
            bestSum = sum;
            bestNode = start;
        }
    }

    cout << "Part 1: " << bestNode << endl;

    return 0;
}
