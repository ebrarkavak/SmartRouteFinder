
#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <queue>
#include <stack>
#include <limits>
#include <algorithm>

using namespace std;

struct Edge {
    string destination;
    int distance;
};

class Graph {
private:
    unordered_map<string, vector<Edge>> adjList;

public:
    void addLocation(const string& location);

    void addRoad(const string& from,
                 const string& to,
                 int distance);

    void displayGraph();

    vector<string> getLocations() const;

    vector<string> dijkstra(const string& start,
                            const string& end,
                            int& totalDistance);

    vector<string> bfs(const string& start,
                       const string& end);

    vector<string> dfs(const string& start,
                       const string& end);
};

#endif
