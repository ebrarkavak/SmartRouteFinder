
#include "Graph.h"

int main(int argc, char* argv[]) {

    Graph cityMap;

    cityMap.addLocation("Istanbul");
    cityMap.addLocation("Ankara");
    cityMap.addLocation("Bursa");
    cityMap.addLocation("Eskisehir");
    cityMap.addLocation("Izmir");
    cityMap.addLocation("Kocaeli");

    cityMap.addRoad("Istanbul", "Ankara", 450);
    cityMap.addRoad("Istanbul", "Bursa", 155);
    cityMap.addRoad("Istanbul", "Kocaeli", 95);
    cityMap.addRoad("Bursa", "Eskisehir", 150);
    cityMap.addRoad("Eskisehir", "Ankara", 230);
    cityMap.addRoad("Bursa", "Izmir", 330);
    cityMap.addRoad("Izmir", "Eskisehir", 420);
    cityMap.addRoad("Kocaeli", "Ankara", 350);

    if (argc == 1) {
        cityMap.displayGraph();
        return 0;
    }

    if (argc != 4) {
        return 1;
    }

    string algorithm = argv[1];
    string start = argv[2];
    string end = argv[3];

    int distance = -1;
    vector<string> path;

    if (algorithm == "dijkstra") {
        path = cityMap.dijkstra(start, end, distance);
    }
    else if (algorithm == "bfs") {
        path = cityMap.bfs(start, end);
    }
    else if (algorithm == "dfs") {
        path = cityMap.dfs(start, end);
    }
    else {
        return 1;
    }

    if (path.empty()) {
        cout << "{\"found\":false}";
        return 0;
    }

    cout << "{\"found\":true,\"distance\":" << distance
         << ",\"path\":[";

    for (size_t i = 0; i < path.size(); i++) {
        if (i > 0) cout << ",";
        cout << "\"" << path[i] << "\"";
    }

    cout << "]}";

    return 0;
}
