#include <iostream>
#include <cstdlib>
#include <time.h>
#include <map>
using namespace std;

void populateArray(int A[], int n, int max){
    srand(time(NULL));
    for(int i=0; i<n; i++) A[i] = rand() % max;
}

void printArray(int A[], int n){
    for(int i=0; i<n; i++) cout << A[i] << " ";
    cout << endl;
}

int kthBiggestNumber(int arr[], int n, int k){

    if(k>n){
        cout << "n can't bess less than k\n";
        return INT_MIN;
    }

    //copia dell'array per preservalo
    int A[n];
    for(int i=0; i<n; i++) A[i] = arr[i];

    int max;
    int itmax;
    for(int i=0; i<k; i++){
        max = A[0];
        itmax = 0;
        for(int j=1; j<n; j++){
            if(A[j] > max){
                max = A[j];
                itmax = j;
            }
        }

        //Mettiamo alla fine il max e consideriamo ora A fino a n-1
        swap(A[itmax],A[n-1]);
        n = n-1;
    }
    
    return max; //k-simo max calcolato
}

int lowestDifference(int A[], int n, int pair[2]){
    int lowestDiff = INT_MAX;
    int currDiff;
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            currDiff = abs(A[i] - A[j]);
            if((currDiff < lowestDiff) && (i != j)){
                pair[0] = A[i];
                pair[1] = A[j];
                lowestDiff = currDiff;
            }
        }
    }
    return lowestDiff;
}

int mostFrequentNumber(int A[], int n){
    map<int,int> numbers;
    for(int i=0; i<n; i++){
        numbers[ A[i] ]++;
    }

    map<int,int>::iterator it;
    int max = (numbers.begin())->first;
    int maxOcc = (numbers.begin())->second;
    for(it=next(numbers.begin(),1); it!=numbers.end(); it++){
        if( it->second > maxOcc){
            maxOcc = it->second;
            max = it->first;
        }
    }

    return max;
}

int removeDuplicates(int A[], int n){
    map<int,int> numbers;
    for(int i=0; i<n; i++){
        numbers[ A[i] ]++;
    }

    //tutti gli elementi della map saranno unici
    delete[] A;
    int newsize = numbers.size();
    A = new int[newsize];

    int i=0;
    map<int,int>::iterator it;
    for(it=numbers.begin(); it!=numbers.end(); it++)
        A[i++] = it->first;
    
    return newsize;
}

int main(int argc, char* argv[]){
    if(argc < 4){
        cout << "usage: <array size> <max num> <k-th bigger number to find>\n";
        return -1;
    }

    int n = atoi(argv[1]);
    int maxArray = atoi(argv[2]);
    int k = atoi(argv[3]);

    int *A = new int[n];
    populateArray(A,n,maxArray);
    cout << "Array iniziale: "; printArray(A,n); cout << "\n";

    cout << "k-simo numero piu\' grande: ";
    cout << kthBiggestNumber(A,n,k) << "\n";

    int pair[2];
    int ld = lowestDifference(A,n,pair);
    cout << "coppia con minor differenza fra di loro: ";
    cout << "(" << pair[0] << "," << pair[1] << ") = " << ld << "\n";

    int mfn = mostFrequentNumber(A,n);
    cout << "numero piu\' frequente: ";
    cout << mfn << "\n";

    int newN = removeDuplicates(A,n);
    cout << "Array senza duplicati: "; printArray(A,newN);

    ld = lowestDifference(A,newN,pair);
    cout << "coppia con minor differenza fra di loro (no dup): ";
    cout << "(" << pair[0] << "," << pair[1] << ") = " << ld << "\n\n";

    return 0;
}
