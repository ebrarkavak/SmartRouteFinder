#include "Graph.h"

vector<string> Graph::bfs(const string& start,
                          const string& end,
                          int& totalDistance) {
    totalDistance = -1;

    if (adjList.find(start) == adjList.end() ||
        adjList.find(end) == adjList.end()) {
        return {};
    }

    queue<string> q;
    unordered_map<string, string> previous;
    unordered_map<string, bool> visited;

    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        string current = q.front();
        q.pop();

        if (current == end) {
            break;
        }

        for (const auto& edge : adjList[current]) {
            string next = edge.destination;
            if (!visited[next]) {
                visited[next] = true;
                previous[next] = current;
                q.push(next);
            }
        }
    }

    if (!visited[end]) return {};

    vector<string> path;
    string current = end;

    while (current != start) {
        path.push_back(current);
        current = previous[current];
    }

    path.push_back(start);
    reverse(path.begin(), path.end());

    totalDistance = calculatePathDistance(path);
    return path;
}