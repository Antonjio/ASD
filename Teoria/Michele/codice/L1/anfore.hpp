#ifndef ANFORE_HPP_INCLUDED
#define ANFORE_HPP_INCLUDED

class Contenitore{
    int qt;

public:
    Contenitore(int qt);
    void versa(int lt);
    void togli(int lt);
    int getQt();
};

class Anfora : public Contenitore{
    int capacita;

public:
    Anfora(int capacita);
    void riempi();
    void svuota();
    bool isPiena();
    bool isVuota();
    int getCapacita();
    void spostaContenuto(Anfora &B);
};

class Indovinello{
    Anfora A; 
    Anfora B;

public:
    Indovinello();
    void risolvi();
};

#endif