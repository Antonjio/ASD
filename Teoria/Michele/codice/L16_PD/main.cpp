#include <iostream>
#include <vector>
#include <string>

using namespace std;


//LEVENSHTEIN EDITING DISTANCE

void printVecMatrix(vector<vector<int>> M){
    for(int i=0; i<M.size(); i++){
        for(int j=0; j<M[i].size(); j++){
            cout << M[i][j] << "\t";
        }
        cout << endl;
    }
}

int min(int a, int b){
    return (a<b? a : b);
}

int min(int a, int b, int c){
    return min(a,min(b,c));
}

/*
void printPathLevED(string X, int m, string Y, int n, vector<vector<int>> d){
    vector<vector<char>> action; //operation, letter
    int i = m; 
    int j = n;
    while(i!=0 and j!=0){
        if(X[i-1] != Y[j-1]){   //sono diversi, eseguiamo una delle 3 op.

            int minAdj = min(d[i][j-1], d[i-1][j-1], d[i-1][j]);

            if(minAdj == d[i][j-1]){    //insert 'i'
                action[0].insert(action[0].begin(), 'i');
                action[1].insert(action[1].begin(), Y[j-1]);
                j--;
            }
            else if(minAdj == d[i-1][j-1]){ //substitute 's'
                action[0].insert(action[0].begin(), 's');
                action[1].insert(action[1].begin(), X[i-1]);
                i--;
                j--;
            }
            else{   //delete 'd'
                action[0].insert(action[0].begin(), 'd');
                action[1].insert(action[1].begin(), X[i-1]);
                i--;
            }
        }
        else{   //correspondence 'c', nessuna operazione da fare
                action[0].insert(action[0].begin(), 'c');
                action[1].insert(action[1].begin(), X[i-1]);
                i--;
                j--;
        }
    }

    //ora sappiamo cosa fare ad ogni passo per trasformare X in Y
    cout << "\nstringa iniziale:\t" << X;
    cout << "\nda trasformare in:\t" << Y <<endl<<endl;

    i = 0;
    while(i < m){
        if(action[i][0] == 'i'){
            X.insert(i, 1, action[i][1]);
        }
        else if(action[i][0] == 's'){
            X[i] = action[i][1];
            i++;
        }
        else if(action[i][0] == 'd'){
            X.erase(i, 1);
        }
        else{ //'c'
            i++;
        }

        cout << "passo: " << i+1 << " :\t" << X << endl;
    }

}
*/

int levED(string X, int m, string Y, int n){
    vector<vector<int>> d(m+1, vector<int>(n+1)); //crea matrice d MxN
    for(int i=0; i<=m; i++)    //caso base j=0
        d[i][0] = i;
    for(int j=0; j<=n; j++)    //caso base i=0
        d[0][j] = j;
    
    for(int i=1; i<=m; i++)
        for(int j=1; j<=n; j++)
            if(X[i-1] == Y[j-1])
                d[i][j] = d[i-1][j-1];
            else
                d[i][j] = min(d[i][j-1], d[i-1][j-1], d[i-1][j]) + 1;
    
    printVecMatrix(d);
    return d[m][n];
}

int levEDFerone(string X, int m, string Y, int n){
    vector<vector<int>> d(m+1, vector<int>(n+1)); //crea matrice d MxN
    for(int i=0; i<=m; i++)    //caso base j=0
        d[i][0] = i;
    for(int j=0; j<=n; j++)    //caso base i=0
        d[0][j] = j;
    
    for(int i=1; i<=m; i++){
        for(int j=1; j<=n; j++){
            int delta = (X[i-1] == Y[j-1])? 0 : 1;
            d[i][j] = min(d[i][j-1]+1, d[i-1][j]+1,d[i-1][j-1]+delta);
        }
    }
    
    printVecMatrix(d);
    return d[m][n];
}

//ZAINO O1

int max(int a, int b){
    return (a>b? a : b);
}

int** createMatrix(int m, int n){
    int** M = new int*[m];
    for(int i=0; i<m; i++)
        M[i] = new int[n];
    return M;
}

void deleteMatrix(int** M, int m){
    for(int i=0; i<m; i++)
        delete[] M[i];
    delete[] M;
}

void printMatrix(int** M, int m, int n){
    for(int i=0; i<m; i++){
        for(int j=0; j<n; j++)
            cout << M[i][j] << "\t";
        cout << endl;
    }
}

int knapsack01(int V[], int W[], int n, int TOT){
    int** S = createMatrix(n+1, TOT+1); //sovradim di 1

    for(int i=0; i<=n; i++)
        S[i][0] = 0;
    for(int w=1; w<=TOT; w++)
        S[0][w] = 0;
    
    for(int i=1; i<=n; i++)
        for(int w=1; w<=TOT; w++)
            if(W[i-1] <= w)
                S[i][w] = max(S[i-1][w], S[i-1][w-W[i-1]]+V[i-1]);
            else
                S[i][w] = S[i-1][w];
    
    int res = S[n][TOT];
    printMatrix(S,n+1,TOT+1);
    deleteMatrix(S,n);
    return res;
}

int main(){
    string X = "ATCTGAT";
    int m = X.length();
    string Y = "TGCATA";
    int n = Y.length();

    int led = levEDFerone(X,m,Y,n);
    cout << "\n\nla distanza di Editing di Levenshtein e\': " << led << endl;

    /*int W[] = {2,3,4,5};
    int V[] = {3,4,5,6};
    int n = 4;
    int TOT = 5;

    int maxVal = knapsack01(V,W,n,TOT);
    cout << "\nValore zaino 01: " << maxVal << endl;*/

    return 0;
}