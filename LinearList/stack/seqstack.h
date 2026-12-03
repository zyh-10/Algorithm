#ifndef SEQSTACK_H
#define SEQSTACK_H

const int stacksize = 30;

template<typename T>
class seqstack{
    private:
        T stack[stacksize];
        int top;
    public:
        seqstack();
        seqstack(T data[], int n);
        ~seqstack();
        void push(T x);
        T pop();
        T gettop();
        int empty();
        void print();
};

#endif
