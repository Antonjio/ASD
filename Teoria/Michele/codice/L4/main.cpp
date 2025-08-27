#include <iostream>
#include <string>
#include "blockchain.hpp"

using namespace std;

int main(){

    LinkedList<Transition> blockchain;

    cout<<"Inizio:\n";
    blockchain.insertNode(Transition("A","B",200));
    blockchain.insertNode(Transition("C","B",300));
    blockchain.insertNode(Transition("D","C",600));
    blockchain.insertNode(Transition("C","A",600));
    blockchain.insertNode(Transition("A","D",400));
    blockchain.print();

    cout<<"\nCancellazione di due transazioni\n";
    blockchain.deleteNode(0);
    blockchain.deleteNode(1);
    blockchain.print();

    cout<<"\nTutte le transazioni di A + bilancio\n";
    Transition tmp;
    int bilancio = 0;
    for(int i=0; i>-1 ;i++){
        tmp = blockchain.getNode(i);
        if(tmp.getFrom() == "A" || tmp.getTo() == "A"){
            cout << "from: " << tmp.getFrom() << "\t";
            cout << "to: " << tmp.getTo() << "\t";
            cout << "qt: " << tmp.getQt() << "\n";
            bilancio += tmp.getQt();
        }
        
        if((tmp.getFrom() == "") && (tmp.getTo() == "") && tmp.getQt()==0)
            break;
    }
    cout<<"bilancio: "<<bilancio<<endl;


    return 0;
}