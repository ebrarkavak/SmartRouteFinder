#include "Graph.h"
#include "Trie.h"

int main(int argc, char* argv[]) {
    Graph cityMap;
    Trie cityTrie;

    vector<string> initialCities = {
        "Istanbul", "Ankara", "Bursa",
        "Eskisehir", "Izmir", "Kocaeli"
    };

    for (const auto& city : initialCities) {
        cityMap.addLocation(city);
        cityTrie.insert(city);
    }

    cityMap.addRoad("Istanbul", "Ankara", 450);
    cityMap.addRoad("Istanbul", "Bursa", 155);
    cityMap.addRoad("Istanbul", "Kocaeli", 95);
    cityMap.addRoad("Bursa", "Eskisehir", 150);
    cityMap.addRoad("Eskisehir", "Ankara", 230);
    cityMap.addRoad("Bursa", "Izmir", 330);
    cityMap.addRoad("Izmir", "Eskisehir", 420);
    cityMap.addRoad("Kocaeli", "Ankara", 350);

    // Argümansız çalıştırılırsa grafı yazdır
    if (argc == 1) {
        cityMap.displayGraph();
        return 0;
    }

    string command = argv[1];

    // 1) Trie ile Otomatik Tamamlama: ./SmartRouteFinder autocomplete Is
    if (command == "autocomplete" && argc == 3) {
        vector<string> matches = cityTrie.autocomplete(argv[2]);
        cout << "{\"matches\":[";
        for (size_t i = 0; i < matches.size(); ++i) {
            if (i > 0) cout << ",";
            cout << "\"" << matches[i] << "\"";
        }
        cout << "]}";
        return 0;
    }

    // 2) Merge Sort / Quick Sort: ./SmartRouteFinder sort merge  (veya quick)
    if (command == "sort" && argc == 3) {
        string method = argv[2];
        vector<string> sorted;
        if (method == "merge") sorted = cityMap.getLocationsMergeSort();
        else if (method == "quick") sorted = cityMap.getLocationsQuickSort();
        else return 1;

        cout << "{\"method\":\"" << method << "\",\"cities\":[";
        for (size_t i = 0; i < sorted.size(); ++i) {
            if (i > 0) cout << ",";
            cout << "\"" << sorted[i] << "\"";
        }
        cout << "]}";
        return 0;
    }

    // 3) Binary Search: ./SmartRouteFinder search Bursa
    if (command == "search" && argc == 3) {
        vector<string> sorted = cityMap.getLocationsMergeSort();
        int idx = cityMap.binarySearchLocation(sorted, argv[2]);
        cout << "{\"found\":" << (idx != -1 ? "true" : "false")
             << ",\"index\":" << idx << "}";
        return 0;
    }

    // 4) Rota Bulma (Dijkstra / BFS / DFS): ./SmartRouteFinder dijkstra Istanbul Ankara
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
    } else if (algorithm == "bfs") {
        path = cityMap.bfs(start, end, distance);
    } else if (algorithm == "dfs") {
        path = cityMap.dfs(start, end, distance);
    } else {
        return 1;
    }

    if (path.empty()) {
        cout << "{\"found\":false}";
        return 0;
    }

    cout << "{\"found\":true,\"distance\":" << distance
         << ",\"path\":[";

    for (size_t i = 0; i < path.size(); ++i) {
        if (i > 0) cout << ",";
        cout << "\"" << path[i] << "\"";
    }
    cout << "]}";

    return 0;
}