#include <iostream>

using namespace std;

void printArray(int A[], int n){
    for(int i=0; i<n; i++) cout << A[i] << " ";
    cout << endl;
}

bool binarySearch(int A[], int x, int low, int high){
    int mid=(low+high)/2;
    if(A[mid] == x) return true;                            //1 base
    else if(high<=low) return false;                        //2 base
    else if(A[mid]>x) return binarySearch(A,x,low,mid-1);   //1 ric
    else return binarySearch(A,x,mid+1,high);               //2 ric
}

int main(int argc, char* argv[]){
    int x = atoi(argv[1]);
    int n = 10;
    int A[n] = {2,3,5,7,11,13,17,19,23,29};
    printArray(A,n);
    
    cout << (binarySearch(A,x,0,n) ? "true" : "false") << endl;

    return 0;
}