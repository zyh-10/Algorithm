#include "seqstack.h"
#include <iostream>

int main()
{

    int data[3] = {4, 5, 6};
    seqstack<int> mystack1;
    seqstack<int> mystack2(data, 3);
    std::cout << "the stack1 is empty 0" << mystack1.empty() << std::endl;
    mystack1.push(10);
    std::cout << "the stack1 is not empty 1" << mystack1.empty() << std::endl;
    std::cout << "**********************\n";
    mystack1.print();
    mystack2.print();
    std::cout << "**********************\n";
    std::cout << "the top of stack2 is:" << mystack2.gettop() << std::endl;
    mystack2.pop();
    mystack2.print();

    return 0;
}
