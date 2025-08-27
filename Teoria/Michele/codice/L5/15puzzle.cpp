#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <vector>
#include <mutex>

using namespace std;

mutex mux;

void chech15Puzzle(string path){
    //creo lo stream di lettura e gli associo il file
    ifstream in;
    in.open(path);
    if(in.fail()) { 
        mux.lock();
        cout<<"Errore apertura\n"; 
        mux.unlock();
        return; 
    }

    //estraggo i numeri
    string str;
    string tempNumStr;
    vector<int> numbers;
    while(!(in.eof())){
        getline(in,str);
        for(auto &ch : str){
            if(ch >= 48 && ch <= 57){       //in ASCII, simboli da 0 a 9
                tempNumStr.push_back(ch);
            }
            else if(ch==' '){
                numbers.push_back(stoi(tempNumStr));    //converto in numero e aggiungo a numbers
                tempNumStr.clear();
            }
        }
        numbers.push_back(stoi(tempNumStr));    //ultimo numero riga
        tempNumStr.clear();
    }
    in.close();

    //Abbiamo letto tutte le righe, ora controlliamo
    //se sono in ordine
    vector<int>::iterator it;
    for(it=numbers.begin(); it!=numbers.end()-1; it++){
        if(*(it) > *(it+1)){
            mux.lock();
            cout << "Il file \""<< path <<"\" non rappresenta la soluzione\n";
            mux.unlock();
            return;
        }
    }

    mux.lock();
    cout << "Il file \""<< path <<"\" rappresenta la soluzione\n";
    mux.unlock();
}

int main(){
    //file da controllare
    string p1 = "p1.txt";
    string p2 = "p2.txt";
    string p3 = "p3.txt";
    string p4 = "p4.txt";

    thread t1(chech15Puzzle,p1);
    thread t2(chech15Puzzle,p2);
    thread t3(chech15Puzzle,p3);
    thread t4(chech15Puzzle,p4);

    t1.join();
    t2.join();
    t3.join();
    t4.join();

    return 0;
}