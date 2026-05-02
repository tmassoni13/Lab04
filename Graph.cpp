/*
    Graph.cpp

    Implements the Graph class. Handles node and edge creation,
    memory cleanup, and shortest path calculations for routing.
*/

#include "Graph.hpp"
#include <queue>
#include <limits>
#include <algorithm>

// deletes all dynamically allocated nodes to prevent memory leaks
Graph::~Graph() {
    for (auto& pair : nodes) {
        delete pair.second;
    }
}

// adds a node to the graph if it does not already exist
void Graph::addNode(const std::string& id, const std::string& name) {
    if (nodes.find(id) == nodes.end()) {
        nodes[id] = new Node(id, name);
    }
}

// creates a bidirectional edge between two nodes with a given cost
void Graph::addEdge(const std::string& from, const std::string& to, int cost) {
    Node* a = getNode(from);
    Node* b = getNode(to);

    if (a && b) {
        a->addLink(b, cost);
        b->addLink(a, cost);
    }
}

// returns a pointer to the node with the given ID, or nullptr if not found
Node* Graph::getNode(const std::string& id) const {
    auto it = nodes.find(id);
    return (it != nodes.end()) ? it->second : nullptr;
}

// returns a sorted list of all node IDs in the graph
std::vector<std::string> Graph::getNodeIds() const {
    std::vector<std::string> ids;
    for (const auto& pair : nodes) {
        ids.push_back(pair.first);
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}

// computes the shortest path between two nodes using Dijkstra’s algorithm
std::vector<std::string> Graph::shortestPath(
    const std::string& start,
    const std::string& destination
) const {
    const int INF = std::numeric_limits<int>::max();

    std::unordered_map<std::string, int> dist;
    std::unordered_map<std::string, std::string> prev;

    for (const auto& pair : nodes) {
        dist[pair.first] = INF;
    }

    dist[start] = 0;

    using PQ = std::pair<int, std::string>;
    std::priority_queue<PQ, std::vector<PQ>, std::greater<PQ>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
        auto [d, id] = pq.top();
        pq.pop();

        if (d > dist[id]) continue;
        if (id == destination) break;

        Node* node = getNode(id);

        for (auto& [neighbor, cost] : node->getLinks()) {
            int newDist = d + cost;

            if (newDist < dist[neighbor->getId()]) {
                dist[neighbor->getId()] = newDist;
                prev[neighbor->getId()] = id;
                pq.push({newDist, neighbor->getId()});
            }
        }
    }

    std::vector<std::string> path;
    if (dist[destination] == INF) return path;

    for (std::string at = destination; at != start; at = prev[at]) {
        path.push_back(at);
    }

    path.push_back(start);
    std::reverse(path.begin(), path.end());
    return path;
}
