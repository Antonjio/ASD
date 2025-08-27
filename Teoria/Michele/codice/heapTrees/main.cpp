#include <iostream>
#include "heapAlgs.hpp"

using namespace std;

int main(int argc, char* argv[]){
    if(argc < 3){
        cout<<"usage: <number elements> <max number>";
        return -1;
    }
    int n = atoi(argv[1]);
    int max = atoi(argv[2]);
    cout << endl;
    
    int *A = new int[n];
    populateArrayUnique(A,n,max);
    printArray(A,n);
    
    buildMaxHeap(A,n);

    printArray(A,n);
    delete A;
    return 0;
}