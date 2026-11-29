// GraphDisplay.cpp — Implements the screen output declared in GraphDisplay.h.
// Only reads from a Graph, never changes it.
// Author: Michael Elsen

#include "../include/GraphDisplay.h"
#include "../include/Graph.h"
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

namespace {

    // RPT-2: print building names on one line, comma separated, or "None" if the list is empty
    void printNameList(const Graph& campus, const vector<int>& buildingIndices) {
        if (buildingIndices.empty()) {  // nothing to list
            cout << "None";
        }
        for (size_t i = 0; i < buildingIndices.size(); ++i) {  // in the order given
            if (i > 0) cout << ", ";  // comma before all but the first
            cout << campus.buildingName(buildingIndices[i]);
        }
        cout << '\n';
    }

}

namespace display {

    // GRAPH-3: print the graph
    void graph(const Graph& campus) {
        cout << "Campus Graph\n------------\n";

        // Empty graph message
        if (campus.buildingCount() == 0) {  // nothing to show
            cout << "No buildings have been loaded.\n";
            return;
        }

        // One line per building
        for (int i = 0; i < campus.buildingCount(); ++i) {  // index order = add order
            cout << campus.buildingName(i) << ": ";

            // Neighbors, or a no-connections note
            const vector<int>& neighbors = campus.neighborsOf(i);
            if (neighbors.empty()) {  // isolated building
                cout << "(no connections)";
            } else {
                for (size_t n = 0; n < neighbors.size(); ++n) {  // neighbor add order
                    if (n > 0) cout << ", ";  // comma before all but the first
                    cout << campus.buildingName(neighbors[n]);
                }
            }
            cout << '\n';
        }
    }

    // GRAPH-4: print statistics
    void statistics(const Graph& campus) {
        // Totals
        cout << "Campus Statistics\n-----------------\n";
        cout << "Total buildings:   " << campus.buildingCount() << '\n';
        cout << "Total connections: " << campus.connectionCount() << '\n';

        // Empty graph message
        if (campus.buildingCount() == 0) {  // no degrees to list
            cout << "No buildings have been loaded.\n";
            return;
        }

        // Degree per building
        cout << "\nDegree of each building:\n";
        for (int i = 0; i < campus.buildingCount(); ++i) {  // index order = add order
            cout << "  " << campus.buildingName(i) << ": " << campus.degree(i) << '\n';
        }
    }

    // BFS-1, BFS-2, BFS-3: print BFS results
    void bfs(const Graph& campus, const string& startName) {
        // BFS-3: unknown start, back to menu
        const int start = campus.findBuilding(startName);
        if (start == -1) {  // name not found
            cout << "Error: no building named \"" << startName << "\". Returning to menu.\n";
            return;
        }

        // Run BFS
        const vector<BfsVisit> visits = campus.bfs(start);

        // BFS-1: each visit with its distance
        cout << "BFS from " << campus.buildingName(start) << "\n";
        cout << "Dist  Building\n";
        for (const BfsVisit& visit : visits) {  // in visit order
            cout << setw(4) << visit.distance << "  "
                 << campus.buildingName(visit.building) << '\n';
        }

        // BFS-2: reachable out of total
        cout << "Reachable: " << visits.size() << " of "
             << campus.buildingCount() << " buildings\n";
    }

    // BFS-4, BFS-5: print the fewest-connection path
    void shortestPath(const Graph& campus, const string& startName, const string& destName) {
        // Look up both ends
        const int start = campus.findBuilding(startName);
        const int destination = campus.findBuilding(destName);

        // BFS-4: name every unknown building, not just the first
        if (start == -1) {  // start not found
            cout << "Error: no building named \"" << startName << "\".\n";
        }
        if (destination == -1) {  // destination not found
            cout << "Error: no building named \"" << destName << "\".\n";
        }
        if (start == -1 || destination == -1) {  // either unknown: back to menu
            cout << "Returning to menu.\n";
            return;
        }

        // Run the search
        const vector<int> path = campus.shortestPath(start, destination);

        // BFS-5: empty path means no route
        if (path.empty()) {  // destination unreachable
            cout << "No path from " << campus.buildingName(start) << " to "
                 << campus.buildingName(destination) << ".\n";
            return;
        }

        // BFS-5: one building per line, start first
        cout << "Shortest path from " << campus.buildingName(start) << " to "
             << campus.buildingName(destination) << "\n";
        for (int building : path) {  // in travel order
            cout << "  " << campus.buildingName(building) << '\n';
        }

        // BFS-5: connections = buildings on the path minus one (0 for same start and destination)
        cout << "Connections: " << path.size() - 1 << '\n';
    }

    // RPT-2: print the connectivity report
    void connectivityReport(const Graph& campus) {
        // Totals (both zero when nothing is loaded)
        cout << "Connectivity Report\n-------------------\n";
        cout << "Total buildings:      " << campus.buildingCount() << '\n';
        cout << "Total connections:    " << campus.connectionCount() << '\n';

        // Empty graph message
        if (campus.buildingCount() == 0) {  // nothing else to report
            cout << "No buildings have been loaded.\n";
            return;
        }

        // One pass: track the highest degree, who is tied for it, and who is isolated
        int highestDegree = 0;
        vector<int> highestDegreeBuildings;
        vector<int> isolatedBuildings;
        for (int i = 0; i < campus.buildingCount(); ++i) {  // index order = add order
            const int degree = campus.degree(i);
            if (degree == 0) isolatedBuildings.push_back(i);  // no neighbors: isolated
            if (degree > highestDegree) {  // new highest: earlier ties no longer count
                highestDegree = degree;
                highestDegreeBuildings.clear();
            }
            if (degree == highestDegree) highestDegreeBuildings.push_back(i);  // tied for highest
        }

        // Every building tied for highest degree
        cout << "Highest degree (" << highestDegree << "):   ";
        printNameList(campus, highestDegreeBuildings);

        // Isolated buildings, or None
        cout << "Isolated buildings:   ";
        printNameList(campus, isolatedBuildings);

        // Component count
        cout << "Connected components: " << campus.componentCount() << '\n';
    }

}