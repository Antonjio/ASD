#define INF INT_MAX
#include "..\utils.hpp"
#include "..\heapTrees\heapAlgs.hpp"
using namespace std;

//Bubblesort

void bubblesort(int A[], int n){
    for(int i=0; i<n-1; i++)
        for(int j=0; j<n-1-i; j++) //last i elements are already sorted
            if(A[j]>A[j+1])
                swap(A[j],A[j+1]);
}


//Insertion Sort

void insertionsort(int A[], int n){
    int i,j,key;
    for(i=1; i<n; i++){
        key = A[i];
        for(j=i-1; j>=0 && A[j]>key; j--)
            A[j+1] = A[j];
        A[j+1] = key;
    }
}


//Mergesort Cormen

void mergesort(int A[], int n);
void mergesort(int A[], int p, int r);
void merge(int A[], int p, int q, int r);

void mergesort(int A[], int n){
    mergesort(A,0,n-1);
}

void mergesort(int A[], int p, int r){
    int q;  //mid
    if(p<r){
        q = (p+r)/2;
        mergesort(A,p,q);
        mergesort(A,q+1,r);
        merge(A,p,q,r);
    }
}

void merge(int A[], int p, int q, int r){
    int n = q-p+1;
    int m = r-q;
    int* L = new int[n+1];    //sovradimensionato di 1
    int* R = new int[m+1];    //sovradimensionato di 1

    int i, j;
    for(i=0; i<n; i++)
        L[i] = A[p+i];
    for(j=0; j<m; j++)
        R[j] = A[q+j+1];
    L[n] = +INF;
    R[m] = +INF;

    int k; i=0; j=0;
    for(k=p; k<=r; k++)
        if(L[i] <= R[j])
            A[k] = L[i++];
        else
            A[k] = R[j++];
    
    delete[] L; delete[] R;
}


//Mergesort Ferone

void mergesortTwoWays(int A[], int n);
void mergeSort(int A[], int left, int right);
void merge(int c[], int a[], int n, int b[], int m);

void mergesortTwoWays(int A[], int n){
    mergeSort(A,0,n-1);
}

void mergeSort(int A[], int left, int right){
    if(left<right){
        int mid = (left+right)/2;
        mergeSort(A,left,mid);
        mergeSort(A,mid+1,right);

        //alloco vettore di appoggio
        int n = right-left+1;   //size output
        int *out = new int[n];

        //richiamo merge
        int n1 = mid-left+1;    //size left
        int n2 = right-mid;     //size right
        merge(out, A+left, n1, A+(mid+1), n2);

        //ricopio vettore di appoggio
        for(int i=0; i<n; i++)
            A[left+i] = out[i];
        delete[] out;
    }
}

void merge(int c[], int a[], int n, int b[], int m){
    for(int i=0, j=0, k=0; k<n+m; k++){
        if(i==n) { c[k] = b[j++]; continue; }
        if(j==m) { c[k] = a[i++]; continue; }
        c[k] = (a[i]<b[j]) ? a[i++] : b[j++];
    }
}


//Quicksort

void quicksort(int A[], int n);
void quicksort(int A[], int p, int r);
int partition(int A[], int p, int r);

void quicksort(int A[], int n){
    quicksort(A,0,n-1);
}

void quicksort(int A[], int p, int r){
    if(p<r){
        int q = partition(A,p,r);
        quicksort(A,p,q-1);
        quicksort(A,q+1,r);
    }
}

int partition(int A[], int p, int r){
    int q = A[r];               //Il pivot è l'ultimo elemento dell'array
    int i = p-1;                //Usiamo i e j per spostarci nell'array
    for(int j=p; j<r; j++){
        if(A[j] <= q){          //Se A[j] è minore del pivot
            i++;
            swap(A[i],A[j]);
        }
    }
    swap(A[i+1],A[r]);          //Il pivot viene inserito fra le due partizioni
    return i+1;                 //posizione aggiornata del pivot
}

//Prima dell'ultimo scambio, i valori da 'p' a 'i' sono tutti <= di q.
//mentre i valori da 'i+1' a 'j-1' sono tutti > di q.


//Randomized Quicksort

int randPartition(int A[], int p, int r){
    srand(time(NULL));

    int range = r-p+1;
    int i = rand()%range+p;
    swap(A[r],A[i]);
    return partition(A,p,r);
}

//int in un certo range ->Num = Minimo + rand() % (Massimo – Minimo + 1)


//Hybrid Sort

void hybridsort(int A[],int n);
void hybridsort(int A[],int p, int r);
int partitionHS(int A[],int p, int r);
int MOT(int A[], int p, int r);

void hybridsort(int A[], int n){
    hybridsort(A,0,n-1);
}

void hybridsort(int A[], int p, int r){

    if(r-p < 5){
        insertionsort(&A[p],r-p+1); //r-p+1 è il size di A, che parte da p
    } else {
        int q = partitionHS(A,p,r);
        hybridsort(A,p,q-1);
        hybridsort(A,q+1,r);
    }
}

int partitionHS(int A[], int p, int r){

    int q = MOT(A,p,r);       //pivot selezionato col Metodo della mediana dei 3 elem
    int i = p-1;              //Usiamo i e j per spostarci nell'array
    for(int j=p; j<r; j++){
        if(A[j]<=q){                //Se A[j] è minore del pivot...
            i++;                    //Incremenento i
            swap(A[i],A[j]);     //Scambio A[i] con A[j]
        }
    }
    swap(A[i+1],A[r]);   //Il pivot viene inserito fra le due partizioni
    return i+1;             //Posizione aggiornata del pivot
}

int MOT(int A[], int p, int r){
    //Ordino i 3 elementi, e restituisco quello nel mezzo
    //Trovo innanzitutto l'elemento più grande. Il secondo più grande
    //sarà il mediano. Lo scambieremo con l'elemento alla fine.

    int mid = (p+r)/2;

    int x = max(A[p],A[mid],A[r]);

    if(x==A[p]){                //se A[p] è il 1 più grande
        x = max(A[r],A[mid]);
        if(x == A[mid])         //...e se A[mid] è il 2 più grande
            swap(A[mid],A[r]);  //lo scambiamo con A[r].
    }
    else if(x == A[mid]){       //se A[mid] è il 1 più grande
        x = max(A[r],A[p]);
        if(x == A[p])           //...e se A[p] è il 2 più grande
            swap(A[p],A[r]);    //lo scambiamo con A[r].
    }
    else{ //x == A[r]           //se A[r] p il 1 più grande
        x = max(A[p],A[mid]);
        if(x==A[p])             //...e se A[p] è il 2 più grande
            swap(A[p],A[r]);    //lo scambiamo con A[r]
        else                    //altrimenti A[mid] è il 2 più grande
            swap(A[mid],A[r]);  //lo scambiamo con A[r]
    }

    return A[r];
}

void heapsort(int A[], int n){
    buildMaxHeap(A,n);
    for(int i=n-1; i>=1; i--){
        swap(A[0],A[i]);
        n--;
        maxHeapify(A,n,0);
    }
}


//Counting Sort

void countingsort(int A[], int n){
    
    //trovo min e max
    int max = A[0]; int min = A[0];
    for(int i=0; i<n; i++){
        if(A[i]>max) max = A[i];
        else if(A[i]<min) min = A[i];
    }

    //inizializzo a 0 un vettore di appoggio C
    int sizeC = max-min+1;
    int *C = new int[sizeC]{}; //inizializzo a 0

    //conto le ricorrenze
    for(int i=0; i<n; i++)
        C[A[i]-min]++;

    //il for scrive C[i] volte il valore i+min in A
    //il while inserisce il giusto valore in A[k], e decrementa C[i]
    int k=0;
    for(int i=0; i<sizeC; i++){
        while(C[i]>0){
            A[k] = i+min;
            C[i]--;
            k++;
        }
    }

    delete[] C;
}


//Radix Sort

void countingsortRadix(int array[], int size, int place) {
  const int MAX = 10;
  int output[size];
  int count[MAX];

  for (int i = 0; i < MAX; ++i)
    count[i] = 0;

  // Calculate count of elements
  for (int i = 0; i < size; i++)
    count[(array[i] / place) % 10]++;

  // Calculate cumulative count
  for (int i = 1; i < MAX; i++)
    count[i] += count[i - 1];

  // Place the elements in sorted order
  for (int i = size - 1; i >= 0; i--) {
    output[count[(array[i] / place) % 10] - 1] = array[i];
    count[(array[i] / place) % 10]--;
  }

  for (int i = 0; i < size; i++)
    array[i] = output[i];
}

void radixsort(int A[], int n){
    int m = max(A,n);
    for(int exp=1; m/exp > 0; exp*=10)
        countingsortRadix(A,n,exp);
}


//Bucket Sort

void bucketsort(int A[], int n){
    vector<int> bucket[n];          //crea n bucket vuoti

    //inseriamo gli elementi nei bucket
    int maxp1 = max(A,n)+1;
    for(int i=0; i<n; i++)
        bucket[n*(A[i]/maxp1)].push_back(A[i]);
    
    //ordiniamo i bucket con l'insertion sort, ma per usarlo
    //ho bisogno di un array, quindi ne uso uno di appoggio
    int* B;
    int m;
    for(int i=0; i<n; i++){
        B = bucket[i].data();
        m = bucket[i].size();
        insertionsort(B,m);
    }

    //concateno i bucket in ordine
    int k=0;
    for(int i=0; i<n; i++)
        for(int j=0; j<bucket[i].size(); j++)
            A[k++] = bucket[i][j]; 
}