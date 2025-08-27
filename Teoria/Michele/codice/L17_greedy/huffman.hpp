#ifndef HUFFMAN_HPP
#define HUFFMAN_HPP

#include <vector>
#include <iostream>
#include <fstream>
#include <map>
#include <tuple>
#include <math.h>

using namespace std;


//MINHEAP SPECIALE HUFFMAN

int parent(int i){ return (i-1)/2; }
int left(int i){ return 2*i+1; }
int right(int i){ return 2*i+2; }

class Hnode{    //Huffman Node
public:
    char ch;
    int freq;
    Hnode* left;
    Hnode* right;

    Hnode(char ch, int freq){
        this->ch = ch;
        this->freq = freq;
        left = right = nullptr;
    }

    Hnode(char ch, int freq, Hnode* left, Hnode* right){
        this->ch = ch;
        this->freq = freq;
        this->left = left;
        this->right = right;
    }

    Hnode():Hnode('\0',0.0){}
};

void swap(Hnode &a, Hnode &b){
    Hnode tmp = a;
    a = b;
    b = tmp;
}

class HuffMinHeap{
    vector<Hnode*> H;
    int n;

    void minHeapify(int i);
    void buildMinHeap();

public:
    HuffMinHeap(map<char,int> C, int heapsize);
    HuffMinHeap();

    Hnode* min();
    Hnode* extractMin();
    void decreasePriority(int i, int key);
    void insertNode(Hnode* node);

    void print();
};


//implementation
typedef HuffMinHeap hm;

hm::HuffMinHeap(map<char,int> C, int heapsize){
    n = heapsize;
    map<char,int>::iterator it;
    for(it = C.begin(); it!=C.end(); it++)
        H.push_back(new Hnode(it->first, it->second));
    buildMinHeap();
}

hm::HuffMinHeap(){
    n = 0;
}

void hm::minHeapify(int i){
    int l = left(i);
    int r = right(i);
    int min;

    min = (l<n && H[l]->freq < H[i]->freq) ? l : i;
    min = (r<n && H[r]->freq < H[min]->freq) ? r : min;

    if(min != i){
        swap(H[i],H[min]);
        minHeapify(min);
    }
}

void hm::buildMinHeap(){
    for(int i=(n/2)-1; i>=0; i--)
        minHeapify(i);
}

//devo restituirne una copia, quindi alloco nuovo nodo
Hnode* hm::min(){  
    return new Hnode(H[0]->ch, H[0]->freq, H[0]->left, H[0]->right);
}

//posso passargli direttamente il nodo da eliminare, e il nodo
//invece di eliminarlo diventerà solo inaccessibile da questo Heap
Hnode* hm::extractMin(){ 
    if(n<1){
        cout << "heap underflow";
        exit(1);
    }

    Hnode* min = H[0];
    H[0] = H[n-1];
    H.pop_back();
    n--;
    minHeapify(0);
    return min;
}

void hm::decreasePriority(int i, int key){
    if(key > H[i]->freq){
        cout << "freq must be smaller than current value";
        exit(1);
    }

    H[i]->freq = key;
    while(i>0 && H[parent(i)]->freq > H[i]->freq){
        swap(H[i],H[parent(i)]);
        i = parent(i);
    }
}

void hm::insertNode(Hnode* node){
    int key = node->freq;
    H.push_back(node);
    n++;
    H[n-1]->freq = INT_MAX;
    decreasePriority(n-1,key);
}



//Other
void hm::print(){
    for(auto x:H){
        cout << "(" << x->ch <<":"<< x->freq << ")  ";
    }
    cout<<endl;
}

//CONTA CARATTERI

map<char,int> charCount(string filename){
    ifstream in;
    in.open(filename);
    if(in.fail()){ cout<<"Errore apertura\n"; exit(1); }

    map<char,int> C;
    char ch;
    int size = 0;
    while(in.get(ch)){
        C[ch]++;
        size++;
    }

    in.close();
    return C;
}


//HUFFMAN CODER

Hnode* huffmanCoder(map<char,int> C){
    int n = C.size();
    HuffMinHeap Q(C,n);
    for(int i=0; i<n-1; i++){
        Hnode* z = new Hnode();
        Hnode* x = z->left = Q.extractMin();
        Hnode* y = z->right = Q.extractMin();
        z->freq = x->freq + y->freq;
        Q.insertNode(z);
    }
    return Q.extractMin();
}

//visita preorder dove individuiamo le foglie
void findAssignments(Hnode* root, map<char,string> &assignments, string &code){
    if(root!=nullptr){
        if(root->ch != '\0'){
            assignments[root->ch] = code;
        }
        else{
            code.push_back('0');
            findAssignments(root->left,assignments,code);
            code.pop_back();

            code.push_back('1');
            findAssignments(root->right,assignments,code);
            code.pop_back();
        }
    }
}

map<char,string> huffmanAssignments(Hnode* root){
    map<char,string> assignments;
    string code;
    findAssignments(root,assignments,code);
    return assignments;
}

int fileSize(string);

tuple<Hnode*,int> huffmanCompression(string plaintext){
    map<char,int> C = charCount(plaintext);
    Hnode* huffRoot = huffmanCoder(C);
    map<char,string> assignments = huffmanAssignments(huffRoot);
    

    ifstream in;    //plaintext
    in.open(plaintext);
    if(in.fail()){ cout<<"Errore apertura file in chiaro\n"; exit(1); }

    ofstream out;   //huffman compressed text
    out.open("huffmanFile.bin", ios::binary);
    if(out.fail()){ cout<<"Errore creazione file di Huffman\n"; exit(2); }

    char buffer = 0;    //in binario: 0000 0000
    int buffPos = 7;    //partiamo dall'ultimo bit di buffer
    char c;             //carattere di appoggio
    string code;        //stringa di appoggio
    while(in.get(c)){
        code = assignments[c];
        for(int i=0; i<code.size(); i++){
            if(code[i] == '1')
                buffer |= 1UL << buffPos;
            buffPos--;
            if(buffPos < 0){    //Buffer pieno
                out.put(buffer);
                buffer = 0;
                buffPos = 7;
            }
        }
    }
    out.put(buffer);    //alla fine, il buffer potrebbe non essere pieno ma avere comunque del contenuto. Nella decodifica, eventuali 0 finali saranno ignorati
    in.close();
    out.close();

    return make_tuple(huffRoot,fileSize(plaintext));
}

string huffmanDecompression(Hnode* huffRoot, string filename, int n){
    string text;
    Hnode* pnode = huffRoot;
    char byte;  //buffer
    char bit;   //conterrà gli 0 e 1

    ifstream in;
    in.open(filename, ios::binary);
    if(in.fail()){ cout<<"Errore creazione file di Huffman\n"; exit(2); }

    while(in.get(byte)){
        for(int nshifts = 7; nshifts>=0; nshifts--){
            if(n==0)    //abbiamo letto tutti i caratteri, ignoriamo eventuale overhead
                break;
            
            bit = (byte >> nshifts) & 1; //estraggo un bit da byte ad ogni iterazione
            if(bit == 0)
                pnode = pnode->left;
            else
                pnode = pnode->right;
            
            if(pnode->left == nullptr && pnode->right == nullptr){  //nodo foglia
                text.push_back(pnode->ch);
                pnode = huffRoot;
                n--;
            }
        }
    }

    in.close();
    return text;
}





//OTHER

void spaceSavings(map<char,int> C, map<char,string> assignments, string filename){
    int nFileSize = fileSize(filename);
    int huffmanSize = 0;
    int fixedSize = 0;
    int nUniqueChars = assignments.size();

    //calcolo size file Huffman
    map<char,int>::iterator it;
    for(it=C.begin(); it!=C.end(); it++){
        huffmanSize += it->second * assignments[it->first].size();
    }

    //calcolo fixed size
    int binLenght = log2(nUniqueChars)+1;
    fixedSize = binLenght * nFileSize;
    
    cout << "Original File:\t\t" << nFileSize*8 << endl;
    cout << "Fixed compression:\t" << fixedSize << endl;
    cout << "Huffman compression:\t" << huffmanSize << endl;
}

int fileSize(string filename){
    ifstream in_file(filename, ios::binary);
    in_file.seekg(0, ios::end);
    int file_size = in_file.tellg();
    in_file.close();
    return file_size;
}




//PRINT HUFFMAN TREE
void printTree(Hnode* root);
void printSubtree(Hnode* root, const string& prefix);

void printTree(Hnode* root)
{
        if (root == NULL)
        {
                return;
        }

        cout << "(" << root->ch <<":"<< root->freq << ")" << endl;
        printSubtree(root, "");
        cout << endl;
}

void printSubtree(Hnode* root, const string& prefix)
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

        cout << prefix;
        cout << ((hasLeft  && hasRight) ? "+-- " : "");
        cout << ((!hasLeft && hasRight) ? "L-- " : "");

        if (hasRight)
        {
                bool printStrand = (hasLeft && hasRight && (root->right->right != NULL || root->right->left != NULL));
                string newPrefix = prefix + (printStrand ? "|   " : "    ");
                cout << "(" << root->right->ch <<":"<< root->right->freq << ")" << endl;
                printSubtree(root->right, newPrefix);
        }

        if (hasLeft)
        {
                cout << (hasRight ? prefix : "") << "L-- " << "(" << root->left->ch <<":"<< root->left->freq << ")" << endl;
                printSubtree(root->left, prefix + "    ");
        }
}

#endif