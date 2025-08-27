#include <iostream>
#include "mergesort_ex1.hpp"
#include "mergesort_ex2.hpp"

using namespace std;

int main(){
    vector<int> A = {5,7,2,6,4,1};
    mergesort(A);
    for(auto& x:A)
        cout<<x<<" ";
    return 0;
}

https://codereview.stackexchange.com/questions/49459/merge-sort-algorithm-implementation-using-c