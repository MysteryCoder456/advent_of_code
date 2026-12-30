#include <deque>
#include <fstream>
#include <iostream>
#include <ranges>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

typedef struct {
    size_t dist;
    int value;
} discovery_t;

unordered_set<int>
lightsAtDistance(size_t targetDist, int start,
                 const unordered_map<int, vector<int>> &adj) {
    deque<discovery_t> frontier;
    unordered_set<int> seen;
    unordered_set<int> result;

    frontier.push_back({0, start});
    seen.insert(start);

    while (!frontier.empty()) {
        discovery_t dis = frontier.front();
        frontier.pop_front();

        if (dis.dist == targetDist)
            result.insert(dis.value);

        for (int neighbor : adj.at(dis.value)) {
            if (seen.contains(neighbor))
                continue;
            seen.insert(neighbor);
            frontier.push_back({dis.dist + 1, neighbor});
        }
    }

    return result;
}

int main() {
    // Graph represented as an adjacency list
    unordered_map<int, vector<int>> adj;

    // build light graph
    ifstream input("day06.txt");
    string line;
    while (getline(input, line)) {
        size_t delimIdx = line.find('-');
        int src = stoi(line.substr(0, delimIdx));
        if (!adj.contains(src))
            adj[src] = {};

        string dstList = line.substr(delimIdx + 1);
        for (const auto dstVal : views::split(dstList, ',')) {
            string dstStr{string_view(dstVal)};
            int dst = stoi(dstStr);

            if (!adj.contains(dst))
                adj[dst] = {};

            adj[src].push_back(dst);
            adj[dst].push_back(src);
        }
    }

    const size_t n = sqrt(adj.size());

    // Find two adjacent corners
    int corner1;
    for (const auto &i : adj) {
        if (i.second.size() == 2) {
            corner1 = i.first;
            break;
        }
    }
    auto corner1Diagonal = lightsAtDistance(n - 1, corner1, adj);

    int corner2;
    for (int l : corner1Diagonal) {
        if (adj[l].size() == 2) {
            corner2 = l;
            break;
        }
    }
    auto corner2Diagonal = lightsAtDistance(n - 1, corner2, adj);

    // Find the intersection of the diagonals
    int intersection;
    for (int l : corner1Diagonal) {
        if (corner2Diagonal.contains(l)) {
            intersection = l;
            break;
        }
    }

    cout << "Part 1: " << intersection << endl;

    return 0;
}
