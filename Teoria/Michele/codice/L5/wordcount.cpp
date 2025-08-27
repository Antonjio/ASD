#include <iostream>
#include <fstream>
#include <string>
#include <map>

using namespace std;

int main(){
    //creo lo stream in lettura e associo il file
    ifstream in;
    in.open("loremipsum.txt");
    if(in.fail()){ cout << "Errore apertura file\n"; return -1; }

    //dichiaro una map <parola/num_occorrenze>
    map<string,int> occurrences;
    string str;
    string word;
    while(in){
        getline(in,str);
        for(auto &ch : str){
            if((ch >= 65 && ch <= 90) || (ch >= 97 && ch <= 122)){ //A...Z o a...z
                word.push_back(ch);
            }
            else{
                if(word.length() > 0){      //controllo che non sia vuota, ovvero
                    occurrences[word]++;    //evito casi in cui compaiono più simboli di seguito
                    word.clear();           //incremento l'occorrenza di quella parola
                }
            }
        }
    }

    //stampo il risultato
    map<string,int>::iterator it;
    for(it=occurrences.begin(); it != occurrences.end(); it++)
        cout << "[ " << it->first << " ] = " << it->second << endl;

    return 0;
}