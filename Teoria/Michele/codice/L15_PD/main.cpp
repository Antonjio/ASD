#include <iostream>
#include <tuple>

using namespace std;

//FIBONACCI

//RICORSIVO

int fibo_ric(int i){
    return (i>1? fibo_ric(i-1)+fibo_ric(i-2) : 1);
}

//PD CON TABULAZIONE

int fibo_tab(int i){
    int KnFibonacci[i+2]{0};            //contiene almeno fibo(1) e fibo(2)
    KnFibonacci[0] = KnFibonacci[1] = 1;
    for(int j=2; j<=i; j++)
        KnFibonacci[j] = KnFibonacci[j-1] + KnFibonacci[j-2];
    return KnFibonacci[i];
}

//PD CON MEMOIZZAZIONE

int realFibo(int i);

const int MAXNUM = 256;
int KnFibo[MAXNUM];
int fibo_mem(int i){
    for(int j=0; j<=i; j++)
        KnFibo[j] = 0;
    return realFibo(i);
}

int realFibo(int i){
    if(KnFibo[i] != 0)
        return KnFibo[i];
    if(i==0 or i==1)
        KnFibo[i] = 1;
    else
        KnFibo[i] = realFibo(i-1) + realFibo(i-2);
    return KnFibo[i];
}


//FASTESTWAY

const int MAXN = 100;

void printFW(bool l1[], bool l2[], int l, int n){
    if(l==0)
        for(int i=0; i<n-1; i++)
            cout << l1[i] << " - ";
    else
        for(int i=0; i<n-1; i++)
            cout << l2[i] << " - ";
    cout << l << endl;
}

//IMPLEMENTAZIONE FEDELE ALLO PSEUDO-CODICE

void fastestWay(int a[][MAXN], int t[2][MAXN], int e[2], int x[2], int n){
    int f1[n], f2[n], f;
    bool l1[n-1], l2[n-1], l;

    f1[0] = e[0]+a[0][0];
    f2[0] = e[1]+a[1][0];

    for(int j=1; j<n; j++){

        if(f1[j-1] <= f2[j-1]+t[1][j-1]){       //Catena 1
            f1[j] = f1[j-1]+a[0][j];
            l1[j-1] = 0; 
        }
        else{
            f1[j] = f2[j-1]+t[1][j-1]+a[0][j];
            l1[j-1] = 1;
        }

        if(f2[j-1] <= f1[j-1]+t[0][j-1]){       //Catena 2
            f2[j] = f2[j-1]+a[1][j];
            l2[j-1] = 1; 
        }
        else{
            f2[j] = f1[j-1]+t[0][j-1]+a[1][j];
            l2[j-1] = 0;
        }

    }

    if( f1[n-1]+x[0] <= f2[n-1]+x[1]){
        f = f1[n-1]+x[0];
        l = 0;
    }
    else{
        f = f2[n-1]+x[1];
        l = 1;
    }

    printFW(l1,l2,l,n);
}

//include <tuple>

tuple<int,int> minTuple(int a, int b){
    return (a<=b? make_tuple(a,0) : make_tuple(b,1)); 
}


void myFastestWay(int a[][MAXN], int t[2][MAXN], int e[2], int x[2], int n){

    int f1[n], f2[n], f;
    bool l1[n-1], l2[n-1], l;

    f1[0] = e[0]+a[0][0];
    f2[0] = e[1]+a[1][0];

    for(int j=1; j<n; j++){
        tie(f1[j],l1[j-1]) = minTuple(f1[j-1], f2[j-1]+t[1][j-1]); //Catena 1
        f1[j] += a[0][j];

        tie(f2[j],l2[j-1]) = minTuple(f2[j-1], f1[j-1]+t[0][j-1]); //Catena 2
        f2[j] += a[1][j];
    }

    tie(f,l) = minTuple(f1[n-1]+x[0], f2[n-1]+x[1]);
    
    printFW(l1,l2,l,n);
}



//percorso massimo data una scacchiera NxN

int max(int a, int b){
    return (a>b? a : b);
}

const int N = 5;

int maxPathChessboardNXN(int S[N][N], int n){

    int V[N+1][N+1];    //tabella di appoggio
    
    for(int i=0; i<n+1; i++) V[i][0] = 0;   //caso base j=0
    for(int j=0; j<n+1; j++) V[0][j] = 0;   //caso base i=0

    for(int i=1; i<n+1; i++)
        for(int j=1; j<n+1; j++)
            V[i][j] = max(V[i-1][j],V[i][j-1]) + S[i-1][j-1];

    for(int i=0; i<n+1; i++){
        for(int j=0; j<n+1; j++){
            cout << V[i][j] << "\t";
        }
        cout<<endl;
    }
    cout<<endl;

    return V[n][n];
}

int main(){
    /*int i = 10;
    cout << fibo_ric(i) << endl;
    cout << fibo_tab(i) << endl;
    cout << fibo_mem(i) << endl;*/

    /*int n=6;
    int a[2][MAXN] = {
        {7,9,3,4,8,4},
        {8,5,6,4,5,7}
    };
    int t[2][MAXN] = {
        {2,3,1,1,4},
        {2,1,2,2,1}
    };
    int e[2] = {2,4};
    int x[2] = {3,2};

    fastestWay(a,t,e,x,n);
    myFastestWay(a,t,e,x,n);*/

    int S[N][N] = {
        {6,7,4,7,8},
        {7,6,1,1,4},
        {3,5,7,8,2},
        {2,6,7,0,2},
        {7,3,5,6,1}
    };

    int maxPath = maxPathChessboardNXN(S,N);
    cout << "Max Path: " << maxPath << endl;

    return 0;
}