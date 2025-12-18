#ifndef GRAPH_H
#define GRAPH_H

#include "DynamicArray.h"
#include "LinkedList.h"
#include "Stack.h"
#include "Queue.h"

class Graph {
private:
    static const int MAX_V = 100;
    static const int MAX_NAME = 32;
    
    char vertices[MAX_V][MAX_NAME];
    int adjMatrix[MAX_V][MAX_V];
    int vertexCount;
    DynamicArray edges;
    
    int findVertexIndex(const char* name);
    bool isVertexUnique(const char* name);
    void buildEdges();
    
public:
    Graph();
    bool loadFromFile(const char* filename);
    void printAdjacencyMatrix();
    void printAdjacencyLists();  
    void printIncidenceMatrix();
    void printAllEdgesSortedByWeight();
    void DFS(int start);
    void BFS(int start);
    void kruskalMST();
    
    int getVertexCount() const;
    int getEdgeCount() const; 
    const char* getVertexName(int i) const;
};

#endif