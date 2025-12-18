#ifndef EDGE_H
#define EDGE_H

#include "stdafx.h"

struct Edge {
    int u, v, weight;
    char uName[32];
    char vName[32];
    
    Edge() : u(0), v(0), weight(0) {
        uName[0] = vName[0] = '\0';
    }
    
    Edge(int uIdx, int vIdx, int w, const char* uStr, const char* vStr) 
        : u(uIdx), v(vIdx), weight(w) {
        strcpy(uName, uStr);
        strcpy(vName, vStr);
    }
    
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

#endif