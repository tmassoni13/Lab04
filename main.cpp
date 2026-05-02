/*
    main.cpp

    Entry point for the network routing simulation.
    Builds the network, constructs routing tables, and allows the user
    to simulate step-by-step packet forwarding from Cleveland (C)
    to a chosen destination.
*/

#include <iostream>
#include <unordered_map>
#include "Graph.hpp"
#include "Router.hpp"

using namespace std;

// builds the network by adding nodes and weighted edges
void buildNetwork(Graph& g) {
    g.addNode("N", "Norcal");
    g.addNode("S", "Socal");
    g.addNode("C", "Cleveland");
    g.addNode("B", "Boston");
    g.addNode("D", "DC");

    g.addEdge("C","S",2);
    g.addEdge("C","B",4);
    g.addEdge("S","N",2);
    g.addEdge("S","D",3);
    g.addEdge("B","D",1);
    g.addEdge("N","D",5);
}

int main() {
    Graph g;
    buildNetwork(g);

    unordered_map<string, Router*> routers;

    for (auto& id : g.getNodeIds()) {
        routers[id] = new Router(id);
        routers[id]->buildRoutingTable(g);
    }

    string dest;
    cout << "Enter destination (N,S,B,D): ";
    cin >> dest;

    string current = "C";

    while (current != dest) {
        auto* r = routers[current];

        r->printRoutingTable();

        string next = r->getNextHop(dest);

        if (next == "") {
            cout << "No route available\n";
            break;
        }

        cout << "Current: " << current << " -> " << next << endl;
        cin.ignore();
        cin.get();

        current = next;
    }

    if (current == dest) {
        cout << "\nDatagram arrived at destination " << dest << ".\n";
    }

    for (auto& p : routers) delete p.second;
}
