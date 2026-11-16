#include"linkedlist.h"
#include<iostream>

template<typename T>
linkedlist<T>::linkedlist(){
    head = new node<T>;//initialize the head pointer
    head->next = nullptr;//pointer domain is null
}

template <typename T>
linkedlist<T>::linkedlist(T data[], int length, construction_type type)
{//attention:the default value of construction_type need to be declared in the header file
    head = new node<T>;
    head->next = nullptr;
    switch(type){
        case head_insertion:
        //1. create a new node
        //2. assign the data to the new node
        //3. insert the new node after the head pointer(attention the order of the steps)
            for (int i = 0; i < length;i++){
                node<T> *s = new node<T>;
                s->data = data[i];
                s->next = head->next;
                head->next = s;
            }
            break;
        case tail_insertion:
        //1.create tail node and assign it to the head pointer
        //2.create a new node
        //3.assign the data to the new node
        //4.insert the new node after the tail pointer
            node<T> *tail = head;
            for (int i = 0; i < length;i++){
                node<T> *s = new node<T>;
                s->data = data[i];
                s->next = nullptr;
                tail->next = s;
                tail = s;
            }
            tail->next = nullptr;
            break;
        }
}

template<typename T>
linkedlist<T>::~linkedlist(){
    //1.create a working pointer p and assign it to the head pointer
    //2.create a temporary pointer q to store the next node of p to prevent the loss of the next node
    //3.delete the node 
    node<T> *p = head;
    while (p != nullptr){
        node<T> *q = p->next;
        delete p;
        p = q;
    }
}

template<typename T>
int linkedlist<T>::getlength(){
    int length = 0;         // ⚠️initialize the length with the value 0
    node<T> *p = head->next;//also the working pointer
    while (p != nullptr){
        length++;
        p = p->next;
    }
    return length;
}

template<typename T>
int linkedlist<T>::empty(){
    if(head->next != nullptr)
        return 1;
    else
        return 0;
}

template<typename T>
T linkedlist<T>::find(int i){
    if (i <= 0)throw "invalid location";
    node<T> *p = head->next;
    int location = 1;
    while (p!= nullptr && location < i){
        p = p->next;
        location++;
    }
    if (p == nullptr) throw "location out of bounds";
    return p->data;
}

template<typename T>
int linkedlist<T>::locate(T data){
    node<T> *p = head->next;
    int location = 1;
    while(p!=nullptr){
        if(p->data == data)
            return location;
        p = p->next;
        location++;
    }
    throw "data not found";
}

template<typename T>
void linkedlist<T>::insert(T data, int i){
    if (i <= 0)throw "invalid location";
    node<T> *p = head;
    int count = 0;
    while (p != nullptr && count < i - 1){
        p = p->next;
        count++;
    }
    if(p == nullptr) throw "location out of bounds";
    else{
        node<T> *s = new node<T>;
        s->data = data;
        s->next = p->next;
        p->next = s;
    }
}

template<typename T>
int linkedlist<T>::remove(int i){
    if (i <= 0)throw "invalid location";
    node<T> *p = head;
    int count = 0;
    while (p != nullptr && count < i - 1){
        p = p->next;
        count++;
    }
    if(p == nullptr || p->next == nullptr) throw "location out of bounds";
    else{
        node<T> *q = p->next;//temporarily store the node to be deleted
        p->next = q->next;//link the previous node to the next node
        delete q;
    }
}

template<typename T>
void linkedlist<T>::print(){
    node<T> *p = head->next;
    while(p != nullptr){
        std::cout << p->data << std::endl;
        p = p->next;
    }
}

int main(){
    using namespace std;
    int arr1[5] = {1,2,3,4,5};
    int arr2[5] = {6,7,8,9,10};
    linkedlist<int> list(arr1, 5, head_insertion);
    linkedlist<int> list2(arr2, 5, tail_insertion);

    cout<< "The length of the list is: " << list.getlength() << endl;
    cout << "the data in the list is: " << endl;
    list.print();
    cout << endl;

    cout << "The length of the list is: " << list2.getlength() << endl;
    cout << "the data in the list is: " << endl;
    list2.print();
    cout << endl;

    cout<< "After inserting 7 at position 3: " << endl;
    list.insert(7, 3);
    list.print();
    cout << endl;

    cout << "Finding element at position 4: ";
    cout << list.find(4) << endl;

    cout << "Locating element 3: ";
    cout << list.locate(3) << endl;
}