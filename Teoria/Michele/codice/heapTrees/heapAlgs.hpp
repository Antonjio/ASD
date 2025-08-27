#include "..\utils.hpp"

int parent(int i){ return (i-1)/2; }
int left(int i){ return 2*i+1; }
int right(int i){ return 2*i+2; }

void maxHeapify(int A[], int n, int i){
    int l = left(i);
    int r = right(i);
    int max;

    if(l<n && A[l]>A[i])
        max = l;
    else
        max = i;
    
    if(r<n && A[r]>A[max]){
        max = r;
    }

    if(max != i){
        swap(A[i],A[max]);
        maxHeapify(A,n,max);
    }
}

void buildMaxHeap(int A[], int n){
    int heapSize = n;      //non è necessario
    for(int i=(n/2)-1; i>=0; i--)
        maxHeapify(A,n,i);
}

