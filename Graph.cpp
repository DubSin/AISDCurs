#include "Graph.h"
#include "DSU.h"
#include "Stack.h"
#include "Queue.h"
#include <cstring>
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

Graph::Graph() : vertexCount(0) {
    for (int i = 0; i < MAX_V; i++) {
        for (int j = 0; j < MAX_V; j++) {
            adjMatrix[i][j] = 0;
        }
    }
}

int Graph::findVertexIndex(const char* name) {
    for (int i = 0; i < vertexCount; i++) {
        if (strcmp(vertices[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

bool Graph::isVertexUnique(const char* name) {
    return findVertexIndex(name) == -1;
}

void Graph::buildEdges() {
    for (int i = 0; i < vertexCount; i++) {
        for (int j = i + 1; j < vertexCount; j++) {
            if (adjMatrix[i][j] > 0) {
                Edge edge(i, j, adjMatrix[i][j], vertices[i], vertices[j]);
                edges.push_back(edge);
            }
        }
    }
}

bool Graph::loadFromFile(const char* filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Cannot open file " << filename << endl;
        
        cout << "Creating example file: " << filename << endl;
        ofstream out(filename);
        if (out.is_open()) {
            out << "A B C D\n";
            out << "0 5 1 0\n";
            out << "5 0 3 2\n";
            out << "1 3 0 4\n";
            out << "0 2 4 0\n";
            out.close();
            cout << "Example file created. Please run again." << endl;
        }
        return false;
    }
    
    char line[512];
    file.getline(line, 512);
    
    char* token = strtok(line, " \t");
    vertexCount = 0;
    
    while (token && vertexCount < MAX_V) {
        if (strlen(token) >= MAX_NAME) {
            cout << "Error: Vertex name too long: " << token << endl;
            file.close();
            return false;
        }
        
        if (!isVertexUnique(token)) {
            cout << "Error: Duplicate vertex: " << token << endl;
            file.close();
            return false;
        }
        
        strcpy(vertices[vertexCount], token);
        vertexCount++;
        token = strtok(nullptr, " \t");
    }
    
    if (vertexCount == 0) {
        cout << "Error: No vertices found" << endl;
        file.close();
        return false;
    }
    
    for (int i = 0; i < vertexCount; i++) {
        for (int j = 0; j < vertexCount; j++) {
            if (!(file >> adjMatrix[i][j])) {
                cout << "Error: Invalid matrix data" << endl;
                file.close();
                return false;
            }
            
            if (adjMatrix[i][j] < 0) {
                cout << "Error: Negative weight at [" << i << "," << j << "]" << endl;
                file.close();
                return false;
            }
        }
    }
    
    file.close();
    
    for (int i = 0; i < vertexCount; i++) {
        for (int j = i + 1; j < vertexCount; j++) {
            if (adjMatrix[i][j] != adjMatrix[j][i]) {
                cout << "Warning: Matrix not symmetric at [" 
                     << vertices[i] << "," << vertices[j] << "]" << endl;
            }
        }
    }
    
    buildEdges();
    cout << "Graph loaded: " << vertexCount << " vertices, " 
         << edges.getSize() << " edges" << endl;
    
    return true;
}

void Graph::printAdjacencyMatrix() {
    cout << "\nAdjacency Matrix:\n";
    cout << "    ";
    for (int i = 0; i < vertexCount; i++) {
        cout << vertices[i] << "  ";
    }
    cout << endl;
    
    for (int i = 0; i < vertexCount; i++) {
        cout << vertices[i] << ": ";
        for (int j = 0; j < vertexCount; j++) {
            cout << adjMatrix[i][j];
            if (j < vertexCount - 1) cout << "  ";
        }
        cout << endl;
    }
}

void Graph::printAdjacencyLists() {
    cout << "\nAdjacency Lists:\n";
    
    for (int i = 0; i < vertexCount; i++) {
        cout << vertices[i] << ": ";
        bool hasNeighbors = false;
        
        for (int j = 0; j < vertexCount; j++) {
            if (adjMatrix[i][j] > 0) { 
                if (hasNeighbors) {
                    cout << ", ";
                }
                cout << vertices[j] << "(" << adjMatrix[i][j] << ")";
                hasNeighbors = true;
            }
        }
        
        if (!hasNeighbors) {
            cout << "No neighbors (isolated vertex)";
        }
        cout << endl;
    }
}

void Graph::printIncidenceMatrix() {
    int edgeCount = edges.getSize();
    if (edgeCount == 0) {
        cout << "Graph has no edges." << endl;
        return;
    }
    
    cout << "\nIncidence Matrix (" << vertexCount << "x" << edgeCount << "):\n";
    cout << "   ";
    for (int j = 0; j < edgeCount; j++) {
        cout << "e" << j << " ";
    }
    cout << endl;
    
    for (int i = 0; i < vertexCount; i++) {
        cout << vertices[i] << ": ";
        for (int j = 0; j < edgeCount; j++) {
            if (edges[j].u == i || edges[j].v == i) {
                cout << "1  ";
            } else {
                cout << "0  ";
            }
        }
        cout << endl;
    }
}

void Graph::printAllEdgesSortedByWeight() {
    if (edges.isEmpty()) {
        cout << "Graph has no edges." << endl;
        return;
    }
    
    DynamicArray tempEdges;
    for (int i = 0; i < edges.getSize(); i++) {
        tempEdges.push_back(edges[i]);
    }
    
    tempEdges.sort();
    
    cout << "\nAll edges sorted by weight:" << endl;
    for (int i = 0; i < tempEdges.getSize(); i++) {
        cout << "  " << tempEdges[i].uName << " - " 
             << tempEdges[i].vName << " (weight: " 
             << tempEdges[i].weight << ")" << endl;
    }
}

void Graph::DFS(int start) {
    if (start < 0 || start >= vertexCount) {
        return;
    }
    
    bool visited[MAX_V] = {false};
    Stack<int> stack;
    
    stack.push(start);
    visited[start] = true;
    
    cout << "DFS from " << vertices[start] << ": ";
    
    while (!stack.empty()) {
        int current = stack.top();
        stack.pop();
        cout << vertices[current] << " ";
        
        for (int i = vertexCount - 1; i >= 0; i--) {
            if (adjMatrix[current][i] > 0 && !visited[i]) {
                visited[i] = true;
                stack.push(i);
            }
        }
    }
    cout << endl;
}

void Graph::BFS(int start) {
    if (start < 0 || start >= vertexCount) {
        return;
    }
    
    bool visited[MAX_V] = {false};
    Queue<int> queue;
    
    queue.push(start);
    visited[start] = true;
    
    cout << "BFS from " << vertices[start] << ": ";
    
    while (!queue.empty()) {
        int current = queue.front();
        queue.pop();
        cout << vertices[current] << " ";
        
        for (int i = 0; i < vertexCount; i++) {
            if (adjMatrix[current][i] > 0 && !visited[i]) {
                visited[i] = true;
                queue.push(i);
            }
        }
    }
    cout << endl;
}

void Graph::kruskalMST() {
    if (vertexCount <= 1) {
        cout << "Graph has only " << vertexCount << " vertex. No MST needed." << endl;
        return;
    }
    
    if (edges.isEmpty()) {
        cout << "Graph has no edges." << endl;
        return;
    }
    
    edges.sort();
    
    DSU dsu(vertexCount);
    DynamicArray mstEdges;
    int totalWeight = 0;
    int edgesAdded = 0;
    
    for (int i = 0; i < edges.getSize(); i++) {
        if (edgesAdded == vertexCount - 1) break;
        
        Edge& edge = edges[i];
        if (dsu.unite(edge.u, edge.v)) {
            mstEdges.push_back(edge);
            totalWeight += edge.weight;
            edgesAdded++;
        }
    }
    
    if (edgesAdded != vertexCount - 1) {
        cout << "Graph is disconnected. Cannot build full MST." << endl;
        return;
    }
    
    for (int i = 0; i < mstEdges.getSize() - 1; i++) {
        for (int j = 0; j < mstEdges.getSize() - i - 1; j++) {
            Edge& a = mstEdges[j];
            Edge& b = mstEdges[j + 1];
            
            int cmp = strcmp(a.uName, b.uName);
            if (cmp > 0 || (cmp == 0 && strcmp(a.vName, b.vName) > 0)) {
                Edge temp = a;
                a = b;
                b = temp;
            }
        }
    }
    
    cout << "\nMinimum Spanning Tree (Kruskal):\n";
    cout << "Edges:\n";
    for (int i = 0; i < mstEdges.getSize(); i++) {
        cout << "  " << mstEdges[i].uName << " - " 
             << mstEdges[i].vName << " (weight: " 
             << mstEdges[i].weight << ")\n";
    }
    cout << "Total weight: " << totalWeight << endl;
}

int Graph::getVertexCount() const { 
    return vertexCount; 
}

int Graph::getEdgeCount() const {
    return edges.getSize();
}

const char* Graph::getVertexName(int i) const { 
    return (i >= 0 && i < vertexCount) ? vertices[i] : nullptr; 
}