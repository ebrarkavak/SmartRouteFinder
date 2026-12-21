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
    return locations;
}

int Graph::calculatePathDistance(const vector<string>& path) const {
    if (path.size() < 2) return 0;

    int total = 0;
    for (size_t i = 0; i + 1 < path.size(); ++i) {
        auto it = adjList.find(path[i]);
        if (it == adjList.end()) return -1;

        bool edgeFound = false;
        for (const auto& edge : it->second) {
            if (edge.destination == path[i + 1]) {
                total += edge.distance;
                edgeFound = true;
                break;
            }
        }
        if (!edgeFound) return -1;
    }
    return total;
}

// --- MERGE SORT ---
void Graph::merge(vector<string>& arr, int left, int mid, int right) const {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<string> L(n1), R(n2);
    for (int i = 0; i < n1; ++i) L[i] = arr[left + i];
    for (int j = 0; j < n2; ++j) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void Graph::mergeSortHelper(vector<string>& arr, int left, int right) const {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSortHelper(arr, left, mid);
    mergeSortHelper(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

vector<string> Graph::getLocationsMergeSort() const {
    vector<string> arr = getLocations();
    if (!arr.empty()) {
        mergeSortHelper(arr, 0, static_cast<int>(arr.size()) - 1);
    }
    return arr;
}

// --- QUICK SORT ---
int Graph::partition(vector<string>& arr, int low, int high) const {
    string pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; ++j) {
        if (arr[j] <= pivot) {
            ++i;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void Graph::quickSortHelper(vector<string>& arr, int low, int high) const {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortHelper(arr, low, pi - 1);
        quickSortHelper(arr, pi + 1, high);
    }
}

vector<string> Graph::getLocationsQuickSort() const {
    vector<string> arr = getLocations();
    if (!arr.empty()) {
        quickSortHelper(arr, 0, static_cast<int>(arr.size()) - 1);
    }
    return arr;
}

// --- BINARY SEARCH ---
int Graph::binarySearchLocation(const vector<string>& sortedArr, const string& target) const {
    int left = 0;
    int right = static_cast<int>(sortedArr.size()) - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (sortedArr[mid] == target) return mid;
        if (sortedArr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}