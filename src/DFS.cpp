#include "Graph.h"

vector<string> Graph::dfs(const string& start,
                          const string& end,
                          int& totalDistance) {
    totalDistance = -1;

    if (adjList.find(start) == adjList.end() ||
        adjList.find(end) == adjList.end()) {
        return {};
    }

    stack<string> st;
    unordered_map<string, string> previous;
    unordered_map<string, bool> visited;

    st.push(start);
    visited[start] = true;

    while (!st.empty()) {
        string current = st.top();
        st.pop();

        if (current == end) {
            break;
        }

        const auto& edges = adjList[current];
        for (auto it = edges.rbegin(); it != edges.rend(); ++it) {
            string next = it->destination;
            if (!visited[next]) {
                visited[next] = true;
                previous[next] = current;
                st.push(next);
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