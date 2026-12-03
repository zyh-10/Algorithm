#include "Seqstack.h"
#include <iostream>

template <typename T>
seqstack<T>::seqstack()
{
    top = -1;
}

template <typename T>
seqstack<T>::seqstack(T data[], int n)
{
    if (n > stacksize)
        throw "too muck data";
    for (int i  = 0; i < n; i++)
    {
        stack[i] = data[i];
    }
    top = n - 1;
}

template <typename T>
seqstack<T>::~seqstack() {};

template <typename T>
void seqstack<T>::push(T x)
{
    if (top == stacksize -1)
        throw "the stack is full";
    stack[++top] = x;
}

template <typename T>
T seqstack<T>::pop()
{
    if (top == -1)
        throw "the stack is empty";
    return stack[top--];
}

template <typename T>
T seqstack<T>::gettop()
{
    if(top == -1){
        throw "the stack is empty";
    }

    return stack[top];
}

template <typename T>
int seqstack<T>::empty()
{
    return (top == -1) ? 0 : 1;
}

template <typename T>
void seqstack<T>::print()
{
    using namespace std;
    for (int i = top; i >= 0; i--)
    {
        cout << stack[i] << endl;
    }
}
