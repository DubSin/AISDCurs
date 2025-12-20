#include "Graph.h"
#include <iostream>
#include <string>

using namespace std;

int main() {
    cout << "=== Graph Algorithms Implementation ===\n";
    cout << "=======================================\n";
    
    Graph graph;
    
    if (!graph.loadFromFile("graph.txt")) {
        cout << "\nPlease check the input file and run again." << endl;
        cout << "Press Enter to exit...";
        cin.get();
        return 0;
    }
    
    cout << "\n=== Graph Information ===" << endl;
    cout << "Vertices: " << graph.getVertexCount() << endl;
    cout << "Edges: " << graph.getEdgeCount() << endl;
    
    graph.printAdjacencyMatrix();
    graph.printAdjacencyLists();  
    graph.printIncidenceMatrix();
    graph.printAllEdgesSortedByWeight(); 
    
    cout << "\n=== Depth-First Search (DFS) ===" << endl;
    for (int i = 0; i < graph.getVertexCount(); i++) {
        graph.DFS(i);
    }
    
    cout << "\n=== Breadth-First Search (BFS) ===" << endl;
    for (int i = 0; i < graph.getVertexCount(); i++) {
        graph.BFS(i);
    }
    
    cout << "\n=== Kruskal's Minimum Spanning Tree ===" << endl;
    graph.kruskalMST();
    
    cout << "\n=== Program completed ===" << endl;
    cout << "Press Enter to exit...";
    cin.get();
    
    return 0;
}