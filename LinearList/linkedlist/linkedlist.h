#ifndef LINKEDLIST_H
#define LINKEDLIST_H

template<typename T>
struct node{
    T data;//data domain
    node *next;//pointer domain
};

enum construction_type{
    head_insertion,
    tail_insertion
};
 
template<typename T>
class linkedlist{
    private:
        node<T> *head;//head pointer
    public:
        linkedlist();//default construction
        linkedlist(T data[], int length, construction_type type = head_insertion);//construction with known data
        ~linkedlist();//deconstruction
        int getlength();//get the length of the list
        int empty();//check if empty
        T find(int i);//find element with location
        int locate(T data);//find element with value
        void insert(T data, int i);//insert an element at specified location
        int remove(int i);//delete element at specified location
        void print();//print all element
};

#endif // LINKEDLIST_H
