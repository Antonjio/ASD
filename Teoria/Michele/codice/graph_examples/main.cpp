#include "graph_algs.hpp"
#include "graph_mst.hpp"

using namespace std;

int main(){
    UndirectedGraph g1;
    g1.addNode("r"); g1.addNode("s"); g1.addNode("t"); g1.addNode("u");
    g1.addNode("v"); g1.addNode("w"); g1.addNode("x"); g1.addNode("y");
    g1.addEdge(0,1);
    g1.addEdge(0,4);
    g1.addEdge(1,5);
    g1.addEdge(2,3);
    g1.addEdge(2,5);
    g1.addEdge(2,6);
    g1.addEdge(3,6);
    g1.addEdge(3,7);
    g1.addEdge(5,6);
    g1.addEdge(6,7);
    //g1.printInfo();
    BFS(&g1,1);

    DirectedGraph g2;
    g2.addNode("u"); g2.addNode("v"); g2.addNode("w");
    g2.addNode("x"); g2.addNode("y"); g2.addNode("z");
    g2.addEdge(0,1);
    g2.addEdge(0,3);
    g2.addEdge(1,4);
    g2.addEdge(2,4);
    g2.addEdge(2,5);
    g2.addEdge(3,1);
    g2.addEdge(4,3);
    //g2.printInfo();
    DFS(&g2);

    edgeClassification(&g2);
    //g2.printExtendedInfo();

    DirectedGraph g3;
    g3.addNode("undershorts");  //0
    g3.addNode("socks");        //1
    g3.addNode("watch");        //2
    g3.addNode("pants");        //3
    g3.addNode("shoes");        //4
    g3.addNode("belt");         //5
    g3.addNode("shirt");        //6
    g3.addNode("tie");          //7
    g3.addNode("jacket");       //8
    g3.addEdge(0,3);
    g3.addEdge(0,4);
    g3.addEdge(1,4);
    g3.addEdge(3,4);
    g3.addEdge(3,5);
    g3.addEdge(5,8);
    g3.addEdge(6,5);
    g3.addEdge(6,7);
    g3.addEdge(7,8);
    /*g3.printInfo();
    std::stack<Node*> S = tsDFS(&g3);
    while(!S.empty()){
        cout<<S.top()->label<<"("<<S.top()->f<<") -> ";
        S.pop();
    }
    cout<<"\n";*/

    DirectedGraph g4(9);
    g4.addEdge(0,1);
    g4.addEdge(1,2);
    g4.addEdge(2,3);
    g4.addEdge(2,4);
    g4.addEdge(3,0);
    g4.addEdge(4,5);
    g4.addEdge(5,6);
    g4.addEdge(6,4);
    g4.addEdge(7,6);
    g4.addEdge(7,8);
    //g4.printInfo();
    //cout<<"\n";

    DirectedGraph g4SCC;
    SCC(g4, g4SCC);
    //g4SCC.printInfo();


    //MST

    UndirectedGraph K(9);
    K.addEdge(0,1,4);
    K.addEdge(0,7,8);
    K.addEdge(1,2,8);
    K.addEdge(1,7,11);
    K.addEdge(2,3,7);
    K.addEdge(2,5,4);
    K.addEdge(2,8,2);
    K.addEdge(3,4,9);
    K.addEdge(3,5,14);
    K.addEdge(4,5,10);
    K.addEdge(5,6,2);
    K.addEdge(6,7,1);
    K.addEdge(6,8,6);
    K.addEdge(7,8,7);
    K.printInfo();
    cout<<"\n";

    UndirectedGraph A;
    kruskalMST(K,A);
    A.printInfo();

    return 0;
}