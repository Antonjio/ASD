#include <iostream>
#include <map>
#include <fstream>
#include "huffman.hpp"

using namespace std;

int main(){

    //simple example

    map<char,int> C;
    C['E'] = 40;
    C['F'] = 5;
    C['G'] = 25;
    C['H'] = 10;
    C['I'] = 20;

    Node* huffroot = huffmanCoder(C);
    printTree(huffroot);

    return 0;
}

