#include <iostream>
#include "priorityQueue.hpp"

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
    cout<<endl;

    /*
    priorityQueue pq(A,n);
    pq.print();

    pq.extractMax();
    pq.extractMax();
    pq.extractMax();
    pq.insert(15);
    pq.insert(12);
    pq.insert(13);
    pq.print();*/

    priorityQueue pq2;
    pq2.print();

    pq2.insert(4);
    pq2.insert(2);
    pq2.insert(5);
    pq2.insert(3);
    pq2.print();

    delete[] A;
    return 0;
}