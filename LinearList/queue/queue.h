#ifndef QUEUE_H
#define QUEUE_H



template<typename T>
class queue{
    private:
        static constexpr int buffer_size = 5;//just for test circulation
        T buffer[buffer_size];
        int front;
        int rear;
    public:
        queue();
        queue(T data[], int length);
        bool isempty() { return rear == front; };
        bool iffull() { return (front + 1) % buffer_size == rear; };
        void push(T data);
        T pop();
        void print();
};

#endif
