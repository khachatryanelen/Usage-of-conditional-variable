#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>

class Pahest {
private:
    std::queue<int> q;       
    const int MAX_SIZE;        

public:
    Pahest() : MAX_SIZE(10) {}
    Pahest(int maxSize) : MAX_SIZE(maxSize) {}

    bool isFull() const {
        return q.size() >= MAX_SIZE;
    }

    bool isEmpty() const {
        return q.empty();
    }

    void push() {
        q.push(1); 
        std::cout << "Produced. Total in pahest: " << q.size() << std::endl;
    }

    void pop() {
        q.pop();
        std::cout << "Consumed. Total in pahest: " << q.size() << std::endl;
    }
};

Pahest p(5);                  
std::mutex mtx;
std::condition_variable cvProducer, cvConsumer;

void producer() {
    while (true) {
        std::unique_lock<std::mutex> ul(mtx);

        cvProducer.wait(ul, [](){ return !p.isFull(); });

        p.push();

        ul.unlock();         
        cvConsumer.notify_one(); 
    }
}

void consumer() {
    while (true) {
        std::unique_lock<std::mutex> ul(mtx);

        cvConsumer.wait(ul, [](){ return !p.isEmpty(); });

        p.pop();

        ul.unlock();          
        cvProducer.notify_one(); 
    }
}

int main() {
    std::thread pThread(producer);
    std::thread cThread(consumer);

    pThread.join();
    cThread.join();

    return 0;
}