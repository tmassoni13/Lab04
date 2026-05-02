/*
    Node.cpp

    Implements the Node class, including construction, accessors,
    and management of links to neighboring nodes.
*/

#include "Node.hpp"

// initializes a node with an ID and descriptive name
Node::Node(const std::string& id, const std::string& name) {
    this->id = id;
    this->name = name;
}

// returns the node's ID
std::string Node::getId() const {
    return id;
}

// returns the node's descriptive name
std::string Node::getName() const {
    return name;
}

// adds a connection to a neighboring node with a given cost
void Node::addLink(Node* neighbor, int cost) {
    links.push_back({neighbor, cost});
}

// returns all neighboring links and their associated costs
const std::vector<std::pair<Node*, int>>& Node::getLinks() const {
    return links;
}
