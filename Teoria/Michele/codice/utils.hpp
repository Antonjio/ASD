#ifndef UTILS_HPP
#define UTILS_HPP

#include <iostream>
#include <cstdlib>
#include <time.h>
#include <vector>
using namespace std;

void populateArray(int A[], int n, int max){
    srand(time(NULL));
    for(int i=0; i<n; i++) A[i] = rand() % max;
}

void populateArrayUnique(int A[], int n, int max){
    srand(time(NULL));
    int *B = new int[max];
    for(int i=0; i<max; i++) B[i] = i;

    int rnd;
    for(int i=0; i<n; i++){
        rnd = rand()%(max-i);
        A[i] = B[rnd];
        swap(B[rnd],B[max-1-i]);
    }

    delete[] B;
}

void printArray(int A[], int n){
    for(int i=0; i<n; i++) cout << A[i] << " ";
    cout << endl;
}

void swap(int &a, int &b){
    int tmp=a; a=b; b=tmp;
}

int max(int a, int b){
    return (a > b) ? a : b;
}

int max(int a, int b, int c){
    return max(a,max(b,c));
}

int max(int A[], int n){
    int max = A[0];
    for(int i=1; i<n; i++)
        if(A[i]>max) max = A[i];
    return max;
}




#endif