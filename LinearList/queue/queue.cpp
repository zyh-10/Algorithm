#include "queue.h"
#include <iostream>

template<typename T>
queue<T>::queue(){
    front = 0;
    rear = 0;
}
template <typename T>
queue<T>::queue(T data[],int length)
{
    if(length >= buffer_size)
        throw "too much data";
    for (int i = 0; i < length;i++){
        buffer[++rear] = data[i];
    }
}

template<typename T>
void queue<T>::push(T data){
    if(iffull())
        throw "the queue is full";
    return;

    rear = (rear + 1) % buffer_size;
    buffer[rear = data];
    return;
}

template<typename T>
T queue<T>::pop(){
    if(isempty())
        throw "the queue is empty";
    return;

    front = (front + 1) % buffer_size;
    return buffer[front];
}

template<typename T>
void queue<T>::print(){
    using std::cout;
    using std::endl;

    int ptr = front;
    while(ptr != rear){
        ptr = (ptr + 1) % buffer_size;
        cout << buffer[ptr] << "   ";
    }
    cout << endl;
    return;
}