#pragma once
 
#include <vector>
#include <queue>
#include <memory>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <future>
#include <functional>
#include <stdexcept>
class threadpool{
private:
std::vector<std::thread> workers_;          // 工作线程
std::queue<std::function<void()>>tasks_;    // 任务队列，存放匿名函数
std::mutex queue_mutex_;                    // 任务队列的互斥锁
std::condition_variable condition_;         // 条件变量，用来唤醒工作线程
bool stop_;                                 // 线程池是否正在工作
public:
threadpool(size_t t):stop_(false){
    for(size_t i=0;i<t;i++){
        workers_.emplace_back([this](){         //emplacement_back创建进程等价于pushback(thread 线程(函数))
            while(true){
                std::function<void()>curtask;
                {
                    std::unique_lock<std::mutex>lock(this->queue_mutex_);
                    this->condition_.wait(lock,[this](){
                        if(this->stop_||!this->tasks_.empty()){
                            return true;
                        }
                        else return false;
                    });
                    if(this->stop_&&this->tasks_.empty()){
                        return ;
                    }
                    curtask = std::move(tasks_.front());
                    this->tasks_.pop();
                }
                curtask();
            }
        });
    }

}
~threadpool(){
    {
        std::unique_lock<std::mutex>loc(this->queue_mutex_);
        stop_=true;
    }
    condition_.notify_all();
    for(auto &woker:this->workers_){
        if(woker.joinable())
            woker.join();
    }
}
template<typename T,typename... A>
auto addtask(T&& atask,A&&... a)
->std::future<typename std::result_of<T(A...)>::type>{
    using return_type=typename std::result_of<T(A...)>::type;
    auto task=std::make_shared<std::packaged_task<return_type()>>(
        std::bind(std::forward<T>(atask),std::forward<A>(a)...)
    );
    std::future<return_type>res=task->get_future();
    {
        std::unique_lock<std::mutex>loc(this->queue_mutex_);
        if(this->stop_){
            throw std::runtime_error("enqueue on stopped ThreadPool.");
        }
        else{
            this->tasks_.emplace([task](){(*task)();});
        }
    }
    condition_.notify_one();
    return res;
    
}
};