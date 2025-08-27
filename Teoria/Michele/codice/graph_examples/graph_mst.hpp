#ifndef GRAPH_MST_HPP_INCLUDED
#define GRAPH_MST_HPP_INCLUDED
#include "..\graph.hpp"
#include <algorithm>

void makeset(Node* x){
    x->p = x;
}

Node* findset(Node* x){
    if(x != x->p)
        x->p = findset(x->p);
    return x->p;
}

void unionsets(Node* x, Node* y){
    Node* rx = findset(x);
    Node* ry = findset(y);
    if(rx->rank > ry->rank)
        ry->p = rx;
    else
        rx->p = ry;
    if(rx->rank == ry->rank)
        ry->rank++;
}


//Kruskal

bool edgeWeightComparison(Edge* uv, Edge* xy){
    return (uv->weight < xy->weight);
}

void kruskalMST(UndirectedGraph G, UndirectedGraph &A){
    for(auto& u:G.V)
        makeset(u);
    std::vector<Edge*> edges = G.getEdges();
    std::sort(edges.begin(), edges.end(), edgeWeightComparison); //order by weight
    for(auto& uv:edges)
        if(findset(uv->u) != findset(uv->v)){
            A.graphUnion(uv);
            unionsets(uv->u, uv->v);
        }
}



#endif