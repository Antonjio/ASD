#ifndef IMPIEGATO_HPP_INCLUDED
#define IMPIEGATO_HPP_INCLUDED

#include <string>
using namespace std;

class Impiegato{
    string nome;
    float salario;
public:
    Impiegato(string,float);
    void setNome(string);
    void setSalario(float);
    string getNome();
    float getSalario();

    Impiegato operator+(Impiegato);
    virtual void printInfo();
};

class Manager : public Impiegato{
    float bonus;
public:
    Manager(string, float, float);
    void setBonus(float);
    float getBonus();

    Impiegato operator+(Impiegato);
    void printInfo();
};


#endif