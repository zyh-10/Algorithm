#include "queue.h"
#include <iostream>

int main(){
    using std::cout;
    using std::endl;

    int temp[5] = {3, 20, 2, 4, 7};
    queue<int> myqueue(temp, 5);
    cout << "the first queue is" << endl;
    myqueue.print();

    int first = myqueue.pop();
    cout << "the first data is " << first;

    myqueue.push(200);
    myqueue.push(12);
    cout << "now the queue is :" << endl;
    myqueue.print();

}