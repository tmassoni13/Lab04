/*
    Node.hpp

    Defines the Node class representing a router/node in the network graph.
    Each node stores an ID, a descriptive name, and a list of links to neighboring nodes with associated costs.
*/

#ifndef NODE_HPP
#define NODE_HPP

#include <string>
#include <vector>

class Node {
private:
    std::string id;
    std::string name;
    std::vector<std::pair<Node*, int>> links;

public:
    /**
    @param id Node ID
    @param name Descriptive node name
    */
    Node(const std::string& id, const std::string& name);

    // returns the node ID
    std::string getId() const;

    // returns the node name
    std::string getName() const;

    /**
    @param neighbor Pointer to neighboring node
    @param cost Weight of the connection
    */
    void addLink(Node* neighbor, int cost);

    // returns all links (neighbors and costs)
    const std::vector<std::pair<Node*, int>>& getLinks() const;
};

#endif
