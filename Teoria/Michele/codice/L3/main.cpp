#include "impiegato.hpp"
#include <iostream>
#include <list>

using namespace std;

int main(){

    list<Impiegato*> impiegati;
    impiegati.push_back(new Impiegato("Franco",1500));
    impiegati.push_back(new Impiegato("Carlo",1500));
    impiegati.push_back(new Manager("Maria",2000,300));
    impiegati.push_back(new Impiegato("Luigi",1500));
    impiegati.push_back(new Manager("Laura",2000,200));

    Impiegato tmp("",0);
    list<Impiegato*>::iterator it;
    for(it=impiegati.begin(); it!=impiegati.end(); it++){
        (*it)->printInfo();
        tmp = tmp + *(*it);
    }
    tmp.printInfo();

    return 0;
}