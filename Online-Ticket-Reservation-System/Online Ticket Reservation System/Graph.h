#pragma once

#include <iostream>
#include <vector>
#include <map>
#include <queue>
#include <limits>
#include "Buses.h" 
#include "Graph.h"

using namespace std;

template <class T>
class g_node {
public:
    T data;
};

template <class T>
class graph {
private:
    vector<g_node<T>> nodes;
    vector<vector<int>> adj_matrix;
    map<T, int> node_index_map;
    vector<Bus> buses; 

public:
    graph() {
        adj_matrix = vector<vector<int>>();
    }

    ~graph() {
        nodes.clear();
        adj_matrix.clear();
    }

    void add_node(g_node<T> n) {
        int node_idx = nodes.size();
        nodes.push_back(n);
        node_index_map[n.data] = node_idx;
        for (int i = 0; i < adj_matrix.size(); i++) {
            adj_matrix[i].push_back(0);
        }
        adj_matrix.push_back(vector<int>(nodes.size(), 0));
    }

    void add_edge(g_node<T> n1, g_node<T> n2, int weight) {
        int index1 = node_index_map[n1.data];
        int index2 = node_index_map[n2.data];

        if (index1 != -1 && index2 != -1) {
            adj_matrix[index1][index2] = weight;
            adj_matrix[index2][index1] = weight;
        }
    }

    void add_edge_by_id(int id1, int id2, int weight) {
        if (id1 >= 0 && id1 < nodes.size() && id2 >= 0 && id2 < nodes.size()) {
            adj_matrix[id1][id2] = weight;
            adj_matrix[id2][id1] = weight;
        }
    }

    void add_bus(const Bus& bus) {
        buses.push_back(bus);
    }

    void display_graph() {
        for (int i = 0; i < nodes.size(); i++) {
            cout << nodes[i].data << " -> ";
            for (int j = 0; j < nodes.size(); j++) {
                if (adj_matrix[i][j] != 0) {
                    cout << nodes[j].data << " (" << adj_matrix[i][j] << ") ";
                }
            }
            cout << endl;
        }
    }

    vector<int> dijkstra(int src, int dest) {
        vector<int> dist(nodes.size(), (std::numeric_limits<int>::max)());
        vector<int> prev(nodes.size(), -1);
        vector<bool> visited(nodes.size(), false);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        dist[src] = 0;
        pq.push({ 0, src });

        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();

            if (visited[u]) continue;
            visited[u] = true;

            for (int v = 0; v < nodes.size(); v++) {
                if (adj_matrix[u][v] && !visited[v] && dist[u] + adj_matrix[u][v] < dist[v]) {
                    dist[v] = dist[u] + adj_matrix[u][v];
                    prev[v] = u;
                    pq.push({ dist[v], v });
                }
            }
        }

        vector<int> path;
        for (int at = dest; at != -1; at = prev[at]) {
            path.push_back(at);
        }
        reverse(path.begin(), path.end());

        if (path.size() == 1 && path[0] != src) {
            return {}; 
        }

        return path;
    }

    void display_shortest_path_buses(const T& src, const T& dest) {
        int src_idx = node_index_map[src];
        int dest_idx = node_index_map[dest];
        vector<int> path = dijkstra(src_idx, dest_idx);

        if (path.empty()) {
            cout << "No path found from " << src << " to " << dest << endl;
            return;
        }

        cout << "Shortest path from " << src << " to " << dest << ": ";
        for (int i = 0; i < path.size(); i++) {
            cout << nodes[path[i]].data;
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << endl;

        cout << "Buses following the shortest path:" << endl;
        int count = 0;
        for (const auto& bus : buses) {
            vector<string> bus_route = bus.getRoute();
            bool follows_path = true;
            for (int i = 0; i < path.size(); i++) {
                if (find(bus_route.begin(), bus_route.end(), nodes[path[i]].data) == bus_route.end()) {
                    follows_path = false;
                    break;
                }
            }
            if (follows_path) {
                bus.displayBusInfo();
                count++;
                if (count >= 5) break;
            }
        }
        if (count == 0) {
            cout << "No buses found following the shortest path." << endl;
        }
    }
};
