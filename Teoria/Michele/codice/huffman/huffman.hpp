#ifndef HUFFMAN_HPP_INCLUDED
#define HUFFMAN_HPP_INCLUDED
#include <map>
#include <queue>
#include <vector>
#include <iostream>
#include <string>

class Node{
public:
    char ch;
    int freq;
    Node* left;
    Node* right;
    Node(char ch, int freq):ch{ch},freq{freq}{
        left = right = nullptr;
    }
    Node():Node('\0',0){}
};


//HUFFMAN CODER

struct nodeCmp{
    bool operator()(const Node* u, const Node* v) const {
        return u->freq > v->freq;   // > for minQ, < for maxQ
    }
};

Node* huffmanCoder(std::map<char,int> C){
    int n = C.size();
    std::priority_queue<Node*, std::vector<Node*>, nodeCmp> Q;  //create minQ of nodes 
    for(auto& c:C) 
        Q.push(new Node(c.first,c.second));      //create nodes from map and push in Q
    
    for(int i=0; i<n-1; i++){
        Node* z = new Node;
        Node* x = z->left = Q.top(); Q.pop();
        Node* y = z->right = Q.top(); Q.pop();
        z->freq = x->freq + y->freq;
        Q.push(z);
    }
    return Q.top();
}







//PRINT HUFFMAN TREE - JUST FOR AESTHETIC!

void printSubtree(Node* root, const std::string& prefix);
void printTree(Node* root);

void printTree(Node* root)
{
        if (root == NULL)
        {
                return;
        }

        std::cout << "(" << root->ch <<":"<< root->freq << ")" << std::endl;
        printSubtree(root, "");
        std::cout << std::endl;
}

void printSubtree(Node* root, const std::string& prefix)
{
        if (root == NULL)
        {
                return;
        }

        bool hasLeft = (root->left != NULL);
        bool hasRight = (root->right != NULL);

        if (!hasLeft && !hasRight)
        {
                return;
        }

        std::cout << prefix;
        std::cout << ((hasLeft  && hasRight) ? "+-- " : "");
        std::cout << ((!hasLeft && hasRight) ? "L-- " : "");

        if (hasRight)
        {
                bool printStrand = (hasLeft && hasRight && (root->right->right != NULL || root->right->left != NULL));
                std::string newPrefix = prefix + (printStrand ? "|   " : "    ");
                std::cout << "(" << root->right->ch <<":"<< root->right->freq << ")" << std::endl;
                printSubtree(root->right, newPrefix);
        }

        if (hasLeft)
        {
                std::cout << (hasRight ? prefix : "") << "L-- " << "(" << root->left->ch <<":"<< root->left->freq << ")" << std::endl;
                printSubtree(root->left, prefix + "    ");
        }
}

#endif