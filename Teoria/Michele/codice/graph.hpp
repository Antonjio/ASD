#ifndef GRAPH_HPP_INCLUDED
#define GRAPH_HPP_INCLUDED
#include <vector>
#include <string>
#include <map>
#include <iostream>

class Node;
class Edge;
class Graph;
class DirectedGraph;
class UndirectedGraph;

//NODES AND EDGES

enum vertixesColor{ WHITE, GRAY, BLACK };
enum edgeType{ NDEFINED, TREE_EDGE, BACK_EDGE, FORWARD_EDGE, CROSS_EDGE };

class Node{
public:
    int key;                //unique identifier
    int rank;               //used for some algs
    std::string label;      //node name
    short color;            //WHITE, GRAY, BLACK
    int d;                  //distance (or initial distance for some algs)
    int f;                  //final distance, used for some algs
    Node* p;                //predecessor, used for some algs
    std::vector<Edge*> adj; //set of edges linking to other nodes
    Node(int key, std::string label) : key{key}, label{label}{}
};

class Edge{
public:
    Node* u;        //node from which the edge start
    Node* v;        //neighbour reached from this edge
    int weight;     //used for some algs
    short type;     //NDEFINED, TREE_EDGE...
    Edge(Node* u, Node* v, int weight = 0, short type = NDEFINED)
        : u{u}, v{v}, weight{weight}, type{type}{}
};


//GRAPHS

//  -   ABSTRACT CLASS GRAPH

class Graph{
public:
    std::vector<Node*> V;                  //Vertixes, vector to Node pointers
    Node* addNode(std::string label = ""); //assign pre-defined label if not specified
    virtual void addEdge(int ukey, int vkey, int weight = 0) = 0;   //edges can be unidir or bidir
    void graphUnion(Edge* uv);
    std::vector<Edge*> getEdges();
    void printInfo();
    void printExtendedInfo();
};

//  --   GRAPH implementation

Node* Graph::addNode(std::string label){
    std::string newlabel(1,0);      //will contain 1 char from A onwards if label is not specified
    if(label == "")                 //if not specified...
        newlabel[0] = 97+V.size();  //label will be 1 char from A onwards (ASCII for reference)
    else
        newlabel = label;                       //else, assign specified label
    V.push_back(new Node(V.size(), newlabel));  //key is unique and assigned in graph
    return V.back();                            //return added node
}

void Graph::graphUnion(Edge* uv){
    Node *u, *v;

    bool found = false;
    for(auto& x:V)
        if(x->label == uv->u->label){
            found = true;
            u = x;
            break;
        }
    if(!found)
        u = addNode(uv->u->label);
    
    found = false;
    for(auto& x:V)
        if(x->label == uv->v->label){
            found = true;
            v = x;
            break;
        }
    if(!found)
        v = addNode(uv->v->label);
    
    addEdge(u->key,v->key,uv->weight);
}

std::vector<Edge*> Graph::getEdges(){
    std::vector<Edge*> edges;
    for(auto& u:V)
        for(auto& uedge:u->adj)
            edges.push_back(uedge);
    return edges;
}

void Graph::printInfo(){
    for(auto& u:V){
        std::cout<<"vertex{"<<u->key<<"} "<<u->label<<" -> ";
        for(auto& edge:u->adj)
            std::cout<<edge->v->label<<",";
        std::cout<<"\b\n";
    }
}

void Graph::printExtendedInfo(){    //Just for printing
    for(auto& u:V){
        std::cout<<"["<<u->key<<"|"<<u->label<<"] -> ";
        for(auto& edge:u->adj){
            std::cout<<"(["<<edge->v->key<<"|"<<edge->v->label<<"],";
            std::cout<<edge->weight<<","<<edge->type<<"); ";
        }
        std::cout<<"\n";
    }
}


//  -   DIRECTED GRAPH

class DirectedGraph : public Graph{
public:
    DirectedGraph(int n=0);                             //create random graph if n is specified
    void addEdge(int ukey, int vkey, int weight = 0);   //directed edge, u->v
    void getTransposed(DirectedGraph& dgt);             //same vertixes, inverted edges
    ~DirectedGraph();
};

//  --  DIRECTED GRAPH implementation

DirectedGraph::DirectedGraph(int n){    //create a graph with n predefined nodes
    for(int i=0; i<n; i++)
        addNode();
}

void DirectedGraph::addEdge(int ukey, int vkey, int weight){    //add unidir edge
    V[ukey]->adj.push_back(new Edge(V[ukey],V[vkey],weight));
}

void DirectedGraph::getTransposed(DirectedGraph& dgt){
    for(auto& u:V)
        dgt.addNode(u->label);

    for(auto& u:V)
        for(auto& uedge:u->adj){
            Node* v = uedge->v;
            dgt.addEdge(v->key, u->key, uedge->weight);
        }
}

DirectedGraph::~DirectedGraph(){    //free allocated memory
    for(auto& u:V){
        for(auto& edge:u->adj)
            delete edge;
        delete u;
    }
}


//  -   UNDIRECTED GRAPH

class UndirectedGraph : public Graph{
public:
    UndirectedGraph(int n=0);                           //create random graph if n is specified
    void addEdge(int ukey, int vkey, int weight = 0);   //undirected edge, u->v and v->u
    ~UndirectedGraph();
};

//  --  UNDIRECTED GRAPH implementation

UndirectedGraph::UndirectedGraph(int n){    //create a graph with n predefined nodes
    for(int i=0; i<n; i++)
        addNode();
}

void UndirectedGraph::addEdge(int ukey, int vkey, int weight){  //add bidir edge
    V[ukey]->adj.push_back(new Edge(V[ukey],V[vkey],weight));
    V[vkey]->adj.push_back(new Edge(V[vkey],V[ukey],weight));
}

UndirectedGraph::~UndirectedGraph(){    //free allocated memory
    for(auto& u:V){
        for(auto& edge:u->adj)
            delete edge;
        delete u;
    }
}


#endif