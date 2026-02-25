#include "Graph.hpp"

int main(){
    Graph* G = new Graph();
    string in;
    cout << "What action?" << endl;
    cout << "Add Vertex\t:\tav" << endl;
    cout << "remove Vertex\t:\trv" << endl;
    cout << "Add Edge\t:\tae" << endl;
    cout << "Remove Edge\t:\tre" << endl;
    cout << "Print Graph\t:\tpg" << endl;
    cout << "Shortest Path\t:\tsp"<< endl;
    cout << "Quit\t\t:\tq" << endl;
    cout << "Example \t:\tex" << endl;

    while (1){
	cout << endl;
	cout << "What action?" << endl;
        cin >> in;
	cout << endl;

        if(in == "av"){

            string lbl;
            cout << "Label: ";
            cin >> lbl;
            G->addVertex(lbl);

        } else if (in == "rv"){

            string lbl;
            cout << "Label: ";
            cin >> lbl;
            G->removeVertex(lbl);

        } else if (in == "ae"){

            string strt;
            cout << "Start: ";
            cin >> strt;

            string end;
            cout << "End: ";
            cin >> end;

            unsigned long wth;
            cout << "Weight: ";
            cin >> wth;

            G->addEdge(strt,end,wth);

        } else if (in == "re"){

            string strt;
            cout << "Start: ";
            cin >> strt;

            string end;
            cout << "End: ";
            cin >> end;

            G->removeEdge(strt,end);

        } else if (in == "pg"){
            G->printGraph();
        } else if (in == "sp"){

            vector<string> path;

            string strt;
            cout << "Start: ";
            cin >> strt;

            string end;
            cout << "End: ";
            cin >> end;

            G->shortestPath(strt,end,path);
            
        } else if (in == "q"){
            break;
        } else if (in == "ex"){
            G->addVertex("A");
            G->addVertex("B");
            G->addVertex("C");
            G->addVertex("D");
            G->addVertex("E");
            G->addVertex("F");
            G->addVertex("G");

            G->addVertex("H");

            G->addEdge("H","B",4);
            G->addEdge("H","A",3);

            G->removeVertex("H");

            G->addEdge("A","C",3);
            G->addEdge("A","E",4);
            G->addEdge("A","D",4);
            G->addEdge("D","E",2);
            G->addEdge("C","E",4);
            G->addEdge("E","G",5);
            G->addEdge("C","F",5);
            G->addEdge("C","B",2);
            G->addEdge("C","G",5);
            G->addEdge("B","F",2);
            G->addEdge("G","F",5);

            vector<string> path;
            //G->shortestPath("D","F",path);
            G->shortestPath("D","F",path);

            //G->shortestPath("D","B",path);
            G->shortestPath("D","B",path);

            G->printGraph();

        } else {
            cout << "invalid command" << endl;
        }
    }


}