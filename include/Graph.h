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

    // Merge Sort yardımcıları
    void merge(vector<string>& arr, int left, int mid, int right) const;
    void mergeSortHelper(vector<string>& arr, int left, int right) const;

    // Quick Sort yardımcıları
    int partition(vector<string>& arr, int low, int high) const;
    void quickSortHelper(vector<string>& arr, int low, int high) const;

public:
    void addLocation(const string& location);

    void addRoad(const string& from,
                 const string& to,
                 int distance);

    void displayGraph();

    vector<string> getLocations() const;

    // Yeni: Rota üzerindeki gerçek toplam mesafeyi hesaplar (BFS/DFS için)
    int calculatePathDistance(const vector<string>& path) const;

    // Yeni: Sıralama ve Arama algoritmaları
    vector<string> getLocationsMergeSort() const;
    vector<string> getLocationsQuickSort() const;
    int binarySearchLocation(const vector<string>& sortedArr, const string& target) const;

    vector<string> dijkstra(const string& start,
                            const string& end,
                            int& totalDistance);

    vector<string> bfs(const string& start,
                       const string& end,
                       int& totalDistance);

    vector<string> dfs(const string& start,
                       const string& end,
                       int& totalDistance);
};

#endif