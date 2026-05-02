/*
    Router.cpp

    Implements the Router class, including routing table construction,
    next-hop lookup, and table display for simulation.
*/

#include "Router.hpp"
#include <iostream>

// initializes the router with its ID
Router::Router(const std::string& routerId) {
    this->routerId = routerId;
}

// builds the routing table using shortest paths from this router
void Router::buildRoutingTable(const Graph& graph) {
    routingTable.clear();

    for (const std::string& dest : graph.getNodeIds()) {
        if (dest == routerId) continue;

        auto path = graph.shortestPath(routerId, dest);

        if (path.size() >= 2) {
            routingTable[dest] = path[1];
        }
    }
}

// returns the next hop toward a given destination
std::string Router::getNextHop(const std::string& destination) const {
    auto it = routingTable.find(destination);
    return (it != routingTable.end()) ? it->second : "";
}

// prints the routing table for this router
void Router::printRoutingTable() const {
    std::cout << "\nRouting Table for " << routerId << "\n";
    std::cout << "Destination -> Next\n";

    for (const auto& [dest, next] : routingTable) {
        std::cout << dest << " -> " << next << "\n";
    }
}
