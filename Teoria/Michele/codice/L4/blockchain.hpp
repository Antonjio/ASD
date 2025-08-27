#ifndef BLOCKCHAIN_HPP_INCLUDED
#define BLOCKCHAIN_HPP_INCLUDED

#include <string>
#include <iostream>
using namespace std;

//TRANSITION

class Transition{
    string from;
    string to;
    int qt;

public:
    Transition();
    Transition(string,string,int);
    void setFrom(string from){ this->from = from; }
    void setTo(string to){ this->to = to; }
    void setQt(int qt){ this->qt = qt; }
    string getFrom(){ return from; }
    string getTo(){ return to; }
    int getQt(){ return qt; }
};

Transition::Transition() : Transition("","",0){ }

Transition::Transition(string from, string to, int qt){
    this->from = from;
    this->to = to;
    this->qt = qt;
}


//NODE

template<class T>   //forward-declaration of LinkedList
class LinkedList;   //I need this so I can put it as "friend class" in Node

template<class T>
class Node{
    T data;
    Node<T>* next;

public:
    Node(T);
    void setData(T data){ this->data = data; }
    void setNext(Node<T>* next){ this->next = next; }
    T getData(){ return data; }
    Node* getNext(){ return next; }

    friend class LinkedList<T>;
};

template<class T>
Node<T>::Node(T data){
    this->data = data;
    next = nullptr;
}


//LINKED LIST

template<class T>
class LinkedList{
    Node<T>* head;

public:
    LinkedList();
    void insertNode(T);
    T getNode(int);
    bool deleteNode(int);
    void print();
};

template<class T>
LinkedList<T>::LinkedList(){
    head = nullptr;
}

template<class T>
void LinkedList<T>::insertNode(T data){

    Node<T>* newnode = new Node<T>(data);

    if(head==nullptr){      //check if head is empty
        head = newnode;
        return;
    }

    Node<T>* cur = head;            //check for the rest
    while(cur->next != nullptr){    //find a free spot
        cur = cur->next;
    }
    cur->next = newnode;
}

template<class T>
T LinkedList<T>::getNode(int idx){
    Node<T>* cur = head;
    for(int i=0; i<=idx; i++){
        if(cur == nullptr) return 0;    //not found
        if(i == idx) return cur->data;  //found
        cur = cur->next;
    }
    return 0;       //if idx is negative
}

template<class T>
bool LinkedList<T>::deleteNode(int idx){
    Node<T>* cur = head;
    if(idx==0){
        head = cur->next;   //set the new head
        delete cur;         //deallocate old head
        return true;
    }

    Node<T>* parent = head;
    cur = head->next;
    for(int i=1; i<=idx; i++){
        if(cur == nullptr) return false;    //not found
        if(i == idx){                       //found
            parent->next = cur->next;
            delete cur;
            return true;
        }
        parent = parent->next;
        cur = cur->next;
    }

    return false;       //negative idx
}

template<class T>
void LinkedList<T>::print(){
    Node<T>* cur = head;
    while(cur != nullptr){
        cout << cur->data << "\n";
        cur = cur->next;
    }
}


//TRANSITION SPECIFIC

template<>
Transition LinkedList<Transition>::getNode(int idx){
    Node<Transition>* cur = head;
    for(int i=0; i<=idx; i++){
        if(cur == nullptr) return Transition();    //not found
        if(i == idx) return cur->data;  //found
        cur = cur->next;
    }
    return Transition();       //if idx is negative
}

template<>
void LinkedList<Transition>::print(){
    Node<Transition>* cur = head;
    while(cur != nullptr){
        cout << "from: " << (cur->data).getFrom() << "\t";
        cout << "to: " << (cur->data).getTo() << "\t";
        cout << "qt: " << (cur->data).getQt() << "\n";
        cur = cur->next;
    }
}


#endif