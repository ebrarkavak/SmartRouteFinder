
#include "Graph.h"

void Graph::addLocation(const string& location) {
    adjList[location];
}

void Graph::addRoad(const string& from,
                    const string& to,
                    int distance) {

    if (distance <= 0) return;

    adjList[from].push_back({to, distance});
    adjList[to].push_back({from, distance});
}

void Graph::displayGraph() {
    for (const auto& location : adjList) {
        cout << location.first << " -> ";

        for (const auto& edge : location.second) {
            cout << edge.destination
                 << " (" << edge.distance << " km), ";
        }

        cout << endl;
    }
}

vector<string> Graph::getLocations() const {
    vector<string> locations;

    for (const auto& item : adjList) {
        locations.push_back(item.first);
    }

    sort(locations.begin(), locations.end());

    return locations;
}
