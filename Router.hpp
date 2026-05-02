/*
    Router.hpp

    Defines the Router class, which builds and stores routing tables.
    Each router determines the next hop for reaching any destination.
*/

#ifndef ROUTER_HPP
#define ROUTER_HPP

#include "Graph.hpp"
#include <unordered_map>
#include <string>

class Router {
private:
    std::string routerId;
    std::unordered_map<std::string, std::string> routingTable;

public:

    /**
    @param routerId ID of this router
    */
    Router(const std::string& routerId);

    /**
    @param graph Network graph used to build routing table
    */
    void buildRoutingTable(const Graph& graph);

    /**
    @param destination Destination node ID
    */
    std::string getNextHop(const std::string& destination) const;

    // prints the routing table
    void printRoutingTable() const;
};

#endif
