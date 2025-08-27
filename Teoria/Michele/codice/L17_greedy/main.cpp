#include "gas.hpp"
#include "huffman.hpp"

int main(){
    /*vector<Activity> A {
        Activity(5,7),  
        Activity(3,9),
        Activity(0,6),
        Activity(1,4),
        Activity(3,5)
    };
    printActivities(A);

    vector<Activity> S = GreedyActivitySelector(A);
    //printActivities(A);

    cout<< "attivita\' mutuamente compatibili" << endl;
    printActivities(S);*/

    /*map<char,int> C; //alphabet with frequencies
    C.insert(make_pair('a',45));
    C.insert(make_pair('b',13));
    C.insert(make_pair('c',12));
    C.insert(make_pair('d',16));
    C.insert(make_pair('e',9));
    C.insert(make_pair('f',5));*/

    map<char,int> C = charCount("plaintext.txt");
    Hnode* huffRoot = huffmanCoder(C);
    map<char,string> assignments = huffmanAssignments(huffRoot);

    //eeeeeeeefggggghhiiii

    //print

    cout << "original text:\n";
    char t;
    ifstream ino;
    ino.open("plaintext.txt");
    while(ino.get(t)){
        cout<<t;
    }
    cout<<endl<<endl;
    ino.close();

    map<char,int>::iterator it;
    for(it = C.begin(); it!=C.end(); it++)
        cout <<"["<<it->first<<":"<<it->second<<"]\t";
    cout<<endl<<endl;;
    
    printTree(huffRoot);

    map<char,string>::iterator itcs;
    for(itcs = assignments.begin(); itcs!=assignments.end(); itcs++)
        cout <<itcs->first<<": "<<itcs->second<<"\n";
    cout<<endl<<endl;

    cout<<"file sizes in bit:\n";
    spaceSavings(C,assignments,"plaintext.txt");

    cout<<endl;
    Hnode* root;
    int n; 
    tie(root,n) = huffmanCompression("plaintext.txt");

    cout << "compressed text:\n";
    char c;
    ifstream in;
    in.open("huffmanFile.bin", ios::binary);
    while(in.get(c)){
        cout<<c;
    }
    cout<<endl<<endl;
    in.close();

    string text = huffmanDecompression(huffRoot, "huffmanFile.bin", n);

    cout << "decompressed text:\n" << text;

    /*unsigned char c = 0b11101110;
    cout << (int)c <<endl;
    c >>= 7;
    cout << (int)c <<endl;*/

    return 0;
}