/*
    Graph.hpp

    Defines the Graph class which represents the full network topology.
    Responsible for storing nodes, creating connections, and computing
    shortest paths using Dijkstra’s algorithm.
*/

#ifndef GRAPH_HPP
#define GRAPH_HPP

#include "Node.hpp"
#include <string>
#include <unordered_map>
#include <vector>

class Graph {
private:
    std::unordered_map<std::string, Node*> nodes;

public:
    // destructor cleans up dynamically allocated nodes
    ~Graph();

    /**
    @param id Node ID
    @param name Descriptive node name
    */
    void addNode(const std::string& id, const std::string& name);

    /**
    @param from Starting node ID
    @param to Ending node ID
    @param cost Weight of the edge
    */
    void addEdge(const std::string& from, const std::string& to, int cost);

    /**
    @param id Node ID to retrieve
    */
    Node* getNode(const std::string& id) const;

    // returns all node IDs in the graph
    std::vector<std::string> getNodeIds() const;

    /**
    @param start Starting node ID
    @param destination Destination node ID
    */
    std::vector<std::string> shortestPath(
        const std::string& start,
        const std::string& destination
    ) const;
};

#endif
