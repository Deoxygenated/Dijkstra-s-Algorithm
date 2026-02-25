#include<bits/stdc++.h>
#include <vector>
#include <string>

#include "Graph.hpp"
#include "HeapQueue.hpp"

using namespace std;

//constructor
Vertex::Vertex(string l){
    label = l;
}

//constructor
Edge::Edge(Vertex* s, Vertex* e, unsigned long w){
    start = s;
    end = e;
    weight = w;
    s->incSeq.insert(this);
    e->incSeq.insert(this);
}

//constructor
Graph::Graph(){}

//destructor
Graph::~Graph(){
    // no need to remove edges as well because delete vertex will remove incident edges, which will be all edges for the destructor
    unordered_set<Vertex*> VerticesCpy = Vertices;
    for(auto v:VerticesCpy){
        deleteVertex(v);
    }
}

//create unique vertex, throw error of vertex already exists
void Graph::addVertex(string label)noexcept(false){
    for(auto v: Vertices){
        if(v->label == label){
            throw runtime_error("Vertex already exists");
        }
    }
    Vertex* new_vert = new Vertex(label);
    Vertices.insert(new_vert);
}

//remove vertex, throw error if no vertex found
void Graph::removeVertex(string label)noexcept(false){
    Vertex* targ = NULL;
    for(auto v: Vertices){
        if(v->label == label){
            targ = v;
            break;
        }
    }
    if(targ == NULL){
        throw runtime_error("Vertex not found");
    } else {
        deleteVertex(targ);        
    }
}

void Graph::deleteVertex(Vertex* targ)noexcept(false){
    //remove all incident edges
    unordered_set<Edge*> toDelete = targ->incSeq;
    for(auto e: toDelete){
        deleteEdge(e);
    }
    Vertices.erase(targ);
    delete(targ);
}

//create unique edge, throw error if edge already exists, the vertices given don't exist,or if trying to create self loop
void Graph::addEdge(string start, string end, unsigned long weight)noexcept(false){
    Vertex* s = NULL;
    Vertex* e = NULL;

    int numFound = 0;

    for(auto ed:Edges){
        if(ed->start->label == start && ed->end->label == end){
            throw runtime_error("Edge between vertices already exists");
        }
    }

    for(auto v:Vertices){
        if(v->label == start){
            s = v;
            numFound++;
        }
        if(v->label == end){
            e = v;
            numFound++;
        }
        if(numFound == 2){
            break;
        }
    }

    if(s == NULL || e == NULL){
        throw runtime_error("Vertex not found");
    }
    if(s == e){
        throw runtime_error("Loops are not allowed");
    }

    Edge* new_edge = new Edge(s,e,weight);
    Edges.insert(new_edge);

}

//remove edge
void Graph::removeEdge(string start, string end){
    Edge* targ = NULL;
    for(auto e: Edges){
        if((e->start->label == start && e->end->label == end )||( e->start->label == end && e->end->label == start)){
            targ = e;
            break;
        }
    }

    if(targ == NULL){
        throw runtime_error("Edge not found");
    } else {
        deleteEdge(targ);        
    }
}

void Graph::deleteEdge(Edge* targ)noexcept(false){
    //remove from incSeq for both vertex it points to
    targ->start->incSeq.erase(targ);

    targ->end->incSeq.erase(targ);

    Edges.erase(targ);
    delete(targ);
}

//print entire graph showing the incident edges for each vertex
void Graph::printGraph(){
    for(auto v:Vertices){
        cout << v->label << ":{";
        for(auto e:v->incSeq){
            cout << "[" << e->start->label << "-" << e->end->label << " : " << e->weight << "]";
        }
        cout << "}" << endl;
    }
}

//wPair object for the priority queue in djikstra
typedef pair<Vertex*,unsigned long> wPair;

struct wPairCmp {
    bool operator()(wPair a, wPair b){
        return a.second < b.second;
    }
};

//find shortest path between two vertices using djikstra, error if vertices don't exist
unsigned long Graph::shortestPath(string start, string end, vector<string> &path){
    //prique
    HeapQueue<wPair,wPairCmp> pq;

    Vertex* src = NULL;
    Vertex* dst = NULL;

    //shortest distnce to update
    map<Vertex*,unsigned long> shortest_dist;
    //used to find path from start to end
    map<Vertex*,Vertex*> backtrack;

    //find start and end vertices
    for(auto v:Vertices){
        shortest_dist[v] = ULONG_MAX;//unsigned long limit for infinite distance
        backtrack[v] = NULL;
        if(v->label == start){
            src = v;
        }
        if(v->label == end){
            dst = v;
        }
    }

    if(src == NULL || dst == NULL){
        throw runtime_error("Vertex not found");
    }


    pq.insert(make_pair(src,0));
    shortest_dist[src] = 0; //dist to self is 0

    //print header for table that shows shortest_dist as it updates
    for(auto x:shortest_dist){
        cout << x.first->label << "\t";
    }
    cout << endl;


    //loop until pq empty
    while(!pq.empty()){
        //get top, remove it
        Vertex* top = pq.min().first;
        pq.removeMin();

        //loop through adjacent vertices of top
        for(auto e:top->incSeq){
            Vertex* v = ((e->start == top) ? e->end : e->start);
            unsigned long w = e->weight;
            
            //if new path tested is smaller, update shortest_dist and backtrack, and insert that pair into pq
            if(shortest_dist[v] > shortest_dist[top] + w){

                shortest_dist[v] = shortest_dist[top] + w;
                backtrack[v] = top;
                pq.insert(make_pair(v,shortest_dist[v]));

                // show updated values of shortest_dist each update
                for(auto x:shortest_dist){
                    if(x.second == ULONG_MAX){
                        cout << "inf";
                    } else {
                        cout << x.second;
                    }

                    cout << "\t";
                }
                cout << endl;
            }
        }
    }

    cout << endl;

    //create path of form A->B->C that shows path from start to end
    path.clear();

    for(Vertex* v = dst; v != NULL; v = backtrack[v]){
        path.push_back(v->label);
    }

    reverse(path.begin(),path.end());


    for(auto s:path){
        cout << s;
        if(s != *(--path.end())){
            cout << "->";
        }
    }
    cout << "\n" << endl;

    //return distance between start and end
    return shortest_dist[dst];

}
