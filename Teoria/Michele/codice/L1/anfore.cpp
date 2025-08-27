#include "anfore.hpp"
#include <iostream>
using namespace std;

//CONTENITORE

Contenitore::Contenitore(int qt){
    this->qt = qt;
}

void Contenitore::versa(int qt){
    this->qt += qt;
}

void Contenitore::togli(int qt){
    this->qt -= qt;
}

int Contenitore::getQt(){
    return qt;
}


//ANFORA

Anfora::Anfora(int capacita) : Contenitore(0) {  //qt=0, all'inizio è vuota
    this->capacita = capacita;
}

void Anfora::riempi(){
    versa(getCapacita() - getQt());
}

void Anfora::svuota(){
    togli(getQt());
}

bool Anfora::isPiena(){
    return (getQt() == getCapacita())? true : false;
}

bool Anfora::isVuota(){
    return (getQt() == 0)? true : false;
}

int Anfora::getCapacita(){
    return capacita;
}

void Anfora::spostaContenuto(Anfora &B){
    while( !(isVuota()) && !(B.isPiena()) ){
        togli(1);   //da A
        B.versa(1);
    }
}

/* variante più efficiente
void Anfora::spostaContenuto(Anfora &B){
    int capRimanenteB = B.getCapacita() - B.getQt();
    int qtA = getQt();
    
    if(qtA <= capRimanenteB){   //se in A c'è meno acqua della capRim di B
        B.versa(qtA);           //verso tutto A in B
        svuota();               //di conseguenza A si svuota
    }
    else{                       //se in A c'è più acqua della capRimanente di B
        B.riempi();             //riempo tutto B
        togli(capRimanenteB);   //Calcolo quanta acqua è rimasta in A
    }
}
*/



//INDOVINELLO

Indovinello::Indovinello() : A(3), B(5){}   //Members Initializer List

void Indovinello::risolvi(){          //dove A=3 e B=5
    cout <<"Inizio:\t A=0 B=0\n\n";
    
    B.riempi();
    cout<<"Passo 1:\t A="<<A.getQt()<<" B="<<B.getQt()<<"\t(Riempi B)\n";

    B.spostaContenuto(A);
    cout<<"Passo 2:\t A="<<A.getQt()<<" B="<<B.getQt()<<"\t(Sposta B in A)\n";

    A.svuota();
    cout<<"Passo 3:\t A="<<A.getQt()<<" B="<<B.getQt()<<"\t(Svuota A) \n";

    B.spostaContenuto(A);
    cout<<"Passo 4:\t A="<<A.getQt()<<" B="<<B.getQt()<<"\t(Sposta B in A)\n";

    B.riempi();
    cout<<"Passo 5:\t A="<<A.getQt()<<" B="<<B.getQt()<<"\t(Riempi B)\n";

    B.spostaContenuto(A);
    cout<<"Passo 6:\t A="<<A.getQt()<<" B="<<B.getQt()<<"\t(Sposta B in A)\n\n";
}