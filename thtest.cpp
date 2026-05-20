// TestDemo.cpp
 
#include <iostream>
#include <chrono>
#include<thread>
#include "th.h"
#include<mutex>
std::mutex printmutex;

int main() {
    threadpool pool(4);
    std::vector<std::future<int>> results;
 
    for (int i = 0; i < 8; ++i) {
        results.emplace_back(pool.addtask([i] {
            try {
                std::unique_lock<std::mutex>printlock(printmutex);
                std::cout << "hello " << i << std::endl;
                printlock.unlock();
                std::this_thread::sleep_for(std::chrono::seconds(1));
                printlock.lock();
                std::cout << "world " << i << std::endl;
                printlock.unlock();
                return i * i;
            } catch (const std::exception& e) {
                std::cerr << "Exception in task: " << e.what() << std::endl;
                return -1;  // or handle the exception in an appropriate way
            }
        }));
    }
    for(auto&f:results){
        f.wait();
    }
    for (auto&& result : results) {
        int value = result.get();
        std::cout << "Result: " << value << std::endl;
    }
 
    return 0;
}