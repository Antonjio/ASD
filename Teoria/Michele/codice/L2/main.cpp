#include <fstream>
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

bool compareProbSol(string pstr, string sstr){
    
    //Iteriamo su sstr e estraiamone le componenti
    string tempNumStr;
    vector<int> numbers;
    string solVerses;
    bool charWasNumber = false; //per controllo della forma

    for(auto &ch : sstr){
        if(ch >= 48 && ch <= 57){       //in ASCII, simboli da 0 a 9
            tempNumStr.push_back(ch);
            charWasNumber = true;
        }
        else if(ch == '<' || ch == '>'){
            if(!charWasNumber) return false;
            numbers.push_back(stoi(tempNumStr));    //converto in numero e aggiungo a numbers
            tempNumStr.clear();
            solVerses.push_back(ch);
            charWasNumber = false;
        }
        else{
            return false; //carattere non valido
        }
    }
    numbers.push_back(stoi(tempNumStr)); //ultimo numero da aggiungere

    //Controlli preliminari
    if(pstr.length() != solVerses.length())     //numero di versi non coincide
        return false;

    for(int i=0; i<pstr.length(); i++)          //versi della stessa pos non coincidono
        if(pstr[i] != solVerses[i])
           return false;                        

    int n = numbers.size();
    for(int i=0; i<n; i++){                  //controlliamo tutti i numeri
        if(numbers[i] < 1 || numbers[i] > n) //fuori range
            return false; 
        for(int j=0; j<i; j++){             //controlliamo duplicati
            if(numbers[j] == numbers[i])    //duplicato
                return false;
        }
    }

    //Verifica della soluzione. Abbiamo già appurato che i versi sono corretti
    for(int i=0; i<solVerses.length(); i++){
        if(solVerses[i] == '<'){
            if( !(numbers[i] < numbers[i+1]) )
                return false;
        }
        else{ // '>'
            if( !(numbers[i] > numbers[i+1]) )
                return false;
        }
    }

    //è tutto corretto
    return true;
}

int main(){

    //creo gli stream
    ifstream prob;
    ifstream sol;
    ofstream esito;

    //assoccio un file agli stream
    prob.open("Problema.txt");
    if(prob.fail()){ cout<<"Errore apertura Problema.txt\n"; exit(1); }

    sol.open("Soluzione.txt");
    if(sol.fail()){ cout<<"Errore apertura Soluzione.txt\n"; exit(1); }

    esito.open("Esito.txt", ios::trunc);
    if(esito.fail()){ cout<<"Errore apertura Esito.txt\n"; exit(1); }

    
    //leggo riga per riga
    bool res;
    string pstr, sstr;  //stringhe di appoggio
    while(true){ //continua sempre finché...
        getline(prob, pstr);
        getline(sol, sstr);
        res = compareProbSol(pstr, sstr);
        if(res)
            esito << "Corretta";
        else
            esito << "Sbagliata";

        if(prob.eof() || sol.eof()) break; //...fine del file di uno dei due
        
        esito<<"\n";
    }

    //chisura file
    prob.close();
    sol.close();
    esito.close();

    return 0;
}