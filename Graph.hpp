#ifndef GRAPH_H
#define GRAPH_H

#include "GraphBase.hpp"

#include<bits/stdc++.h>
#include <vector>
#include <string>

#include "HeapQueue.hpp"

using namespace std;

class Edge;
class Vertex;
class Graph;

//vertex object
class Vertex{
public:
    Vertex(string l);
    friend class Graph;
    friend class Edge;
private:
    string label;
    unordered_set<Edge*> incSeq;
};

//edge object
class Edge{
public:
    Edge(Vertex* s, Vertex* e, unsigned long w);
    friend class Graph;
    friend class Vertex;
private:
    Vertex* start;
    Vertex* end;
    unsigned long weight;
};

//graph object
class Graph{
public:
    Graph();
    ~Graph();
    void addVertex(string label);
    void removeVertex(string label);
    void addEdge(string start, string end, unsigned long weight);
    void removeEdge(string start, string end);
    unsigned long shortestPath(string start, string end, vector<string> &path);
    void printGraph();
private:
    void deleteVertex(Vertex* targ);
    void deleteEdge(Edge* targ);
    unordered_set<Vertex*> Vertices;
    unordered_set<Edge*> Edges;
};

#endif