#ifndef GRAPH_ALGS_HPP_INCLUDED
#define GRAPH_ALGS_HPP_INCLUDED
#include "..\graph.hpp"
#include <queue>
#include <stack>

void BFS(Graph* G, int source);
void DFS(Graph* G);
void DFSvisit(Node* u);
void edgeClassification(DirectedGraph* G);
void ECvisit(Node* u);
std::stack<Node*> tsDFS(DirectedGraph *G);
void tsDFSvisit(Node* u, std::stack<Node*>& S);
void SCC(DirectedGraph G, DirectedGraph& GSCC);
void sccDFSvisit(Node* u, std::string& sccLabel, std::queue<std::string>& Q);


//Breadth First Search

void BFS(Graph* G, int source){
    Node* s = G->V[source];
    for(auto u:G->V){
        u->color = WHITE;
        u->p = nullptr;
        u->d = INT_MAX;
    }
    s->color = GRAY;
    s->d = 0;
    s->p = nullptr;
    std::queue<Node*> Q;
    Q.push(s);
    while(!Q.empty()){
        Node* u = Q.front(); Q.pop();   //dequeue
        for(auto& uedge:u->adj){        //for each edge (u,v) of u
            Node* v = uedge->v;         //consider the node v of the edge
            if(v->color == WHITE){
                v->color = GRAY;
                v->p = u;
                v->d = u->d + 1;
                Q.push(v);
            }
        }
        u->color = BLACK;
        //std::cout << "label: " <<u->label<<"\td = "<<u->d<<"\n";
    }
}


//Depth First search

int t; //global variable time

void DFS(Graph* G){
    for(auto& u:G->V){
        u->color = WHITE;
        u->p = nullptr;
    }
    t = 0;
    for(auto u:G->V)
        if(u->color == WHITE)
            DFSvisit(u);
}

void DFSvisit(Node* u){
    u->color = GRAY;
    u->d = ++t;
    for(auto& uedge:u->adj){       //for each edge (u,v) of u
        Node* v = uedge->v;        //consider the node v of the edge
        if(v->color == WHITE){
            v->p = u;
            DFSvisit(v);
        }
    }
    u->color = BLACK;
    u->f = ++t;
    //std::cout << "label: " <<u->label<<"\td = "<<u->d<<"\tf = "<<u->f<<"\n";
}


//Edge Classification (Tree Edge, Back Edge, Forward Edge, Cross Edge)

void edgeClassification(DirectedGraph* G){
    for(auto& u:G->V)
        u->color = WHITE;
    for(auto u:G->V)
        if(u->color == WHITE)
            ECvisit(u);
}

void ECvisit(Node* u){
    u->color = GRAY;
    for(auto& uedge:u->adj){
        Node* v = uedge->v;
        if(v->color == WHITE){
            uedge->type = TREE_EDGE;
            ECvisit(v);
        }
        else if(v->color == GRAY)
            uedge->type = BACK_EDGE;
        else
            uedge->type = (u->d < v->d)? FORWARD_EDGE : CROSS_EDGE;
    }
    u->color = BLACK;
}


//Top Sort

std::stack<Node*> tsDFS(DirectedGraph *G){
    std::stack<Node*> S;
    for(auto& u:G->V){
        u->color = WHITE;
        u->p = nullptr;
    }
    t=0;
    for(auto& u:G->V)
        if(u->color == WHITE)
            tsDFSvisit(u,S);
    return S;
}

void tsDFSvisit(Node* u, std::stack<Node*>& S){
    u->color = GRAY;
    u->d = ++t;
    for(auto& uedge:u->adj){
        Node* v = uedge->v;
        if(v->color == WHITE){
            v->p = u;
            tsDFSvisit(v,S);
        }
    }
    u->color = BLACK;
    u->f = ++t;
    S.push(u);
}


//Strongly Connected Components

void SCC(DirectedGraph G, DirectedGraph& GSCC){
    DirectedGraph GT; 
    std::string sccLabel = "";
    std::queue<std::string> Q;

    std::stack<Node*> S = tsDFS(&G);        //top sort
    G.getTransposed(GT);                    //create G transposed
    while(!S.empty()){
        Node* v = S.top(); S.pop(); //extract
        Node* gtv = GT.V[v->key];   //v by GT
        if( gtv->color == WHITE ){
            sccLabel += "(" + gtv->label + ","; //first node + aesthetic
            sccDFSvisit(gtv,sccLabel,Q);//find SSC, add edges with other SCC to Q
            sccLabel += "\b)";          //aesthetic
            GSCC.addNode(sccLabel);     //subgraph represented ad node
            sccLabel = "";              //reset string

            while(!Q.empty()){
                for(int i=0; i<GSCC.V.size()-1; i++){
                    if( (GSCC.V[i]->label).find(Q.front()) != std::string::npos){
                        GSCC.addEdge(i, GSCC.V.back()->key);
                        break;
                    }
                }
                Q.pop();
            }

        }
    }
}

void sccDFSvisit(Node* u, std::string& sccLabel, std::queue<std::string>& Q){
    u->color = GRAY;
    u->d = ++t;
    for(auto uedge:u->adj){
        Node* v = uedge->v;
        if(v->color == WHITE){
            sccLabel += v->label + ",";
            v->p = u;
            sccDFSvisit(v,sccLabel,Q);
        }
        else if(v->color == BLACK){ //node is reaching another subgraph
            Q.push(v->label);
        }
    }
    u->color = BLACK;
    u->f = ++t;
}


#endif