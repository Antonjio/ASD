#include "impiegato.hpp"
#include <string>
#include <iostream>
using namespace std;

//IMPIEGATO

Impiegato::Impiegato(string nome, float salario){
    this->nome = nome;
    this->salario = salario;
}

void Impiegato::setNome(string nome){
    this->nome = nome;
}

void Impiegato::setSalario(float salario){
    this->salario = salario;
}

string Impiegato::getNome(){
    return nome;
}

float Impiegato::getSalario(){
    return salario;
}

void Impiegato::printInfo(){
    cout<<"nome: "<<getNome()<<"\t"<<"salario: "<<getSalario()<<"\n";
}

Impiegato Impiegato::operator+(Impiegato B){
    Impiegato tmp("somma salari", getSalario() + B.getSalario());
    return tmp;
}


// MANAGER

Manager::Manager(string nome, float salario, float bonus) 
:Impiegato(nome,salario){
    this->bonus = bonus;
}

void Manager::setBonus(float bonus){
    this->bonus = bonus;
}

float Manager::getBonus(){
    return bonus;
}

void Manager::printInfo(){
    cout<<"nome: "<<getNome()<<"\t"<<"salario: "<<getSalario();
    cout<<"\tbonus: "<<getBonus()<<"\n";
}

Impiegato Manager::operator+(Impiegato B){
    Impiegato tmp("somma salari", getSalario() + B.getSalario());
    return tmp;
}