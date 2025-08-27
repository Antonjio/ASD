#include "bst.hpp"
#include <iostream>
#include <string>

using namespace std;

int main(int,char**){
    BST<int> bst;
    bst.insert(15);
    bst.insert(6);
    bst.insert(3);
    bst.insert(2);
    bst.insert(4);
    bst.insert(7);
    bst.insert(13);
    bst.insert(9);
    bst.insert(18);
    bst.insert(17);
    bst.insert(20);
    bst.preorder();
    cout<<endl;
    
    BST<string> bst2;
    bst2.insert("dado");
    bst2.insert("birra");
    bst2.insert("alba");
    bst2.insert("fiume");
    bst2.insert("cinta");
    bst2.insert("dente");
    bst2.deletion("alba");
    bst2.preorder();
    return 0;
}