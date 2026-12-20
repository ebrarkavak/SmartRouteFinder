
#include "Graph.h"

vector<string> Graph::dijkstra(const string& start,
                               const string& end,
                               int& totalDistance) {

    totalDistance = -1;

    if (adjList.find(start) == adjList.end() ||
        adjList.find(end) == adjList.end()) {
        return {};
    }

    unordered_map<string, int> distances;
    unordered_map<string, string> previous;

    for (const auto& item : adjList) {
        distances[item.first] = numeric_limits<int>::max();
    }

    using Node = pair<int, string>;

    priority_queue<Node, vector<Node>, greater<Node>> pq;

    distances[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {

        auto current = pq.top();
        pq.pop();

        int currentDistance = current.first;
        string currentLocation = current.second;

        if (currentDistance > distances[currentLocation]) {
            continue;
        }

        if (currentLocation == end) {
            break;
        }

        for (const auto& edge : adjList[currentLocation]) {

            int newDistance = currentDistance + edge.distance;

            if (newDistance < distances[edge.destination]) {

                distances[edge.destination] = newDistance;
                previous[edge.destination] = currentLocation;

                pq.push({newDistance, edge.destination});
            }
        }
    }

    if (distances[end] == numeric_limits<int>::max()) {
        return {};
    }

    totalDistance = distances[end];

    vector<string> path;

    string current = end;

    while (current != start) {
        path.push_back(current);
        current = previous[current];
    }

    path.push_back(start);

    reverse(path.begin(), path.end());

    return path;
}
