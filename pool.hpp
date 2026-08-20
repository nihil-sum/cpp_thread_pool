#pragma once
#include <cstdint>
#include <thread>
#include <functional>
#include <deque>
#include <mutex>
#include <condition_variable>
//Deprecate the old define style,embrace the using keyword!
using wid_t = std::uint32_t;
class task;
using tq_t = std::deque<task>;
class worker;
class thread_pool;
class scheduler;
//define the worker thread type
class thread_pool {
	friend class worker;
private:
	int		        count;
	std::vector<worker> 	threads;
	tq_t		   	shared_q;
	std::mutex		lock;
	std::condition_variable cv;
	bool get_task(task& t);
	thread_pool();
public:
	thread_pool(const thread_pool& pool) = delete;
	thread_pool& operator=(const thread_pool& pool) = delete;
	thread_pool(const thread_pool&& pool) = delete;
	thread_pool& operator=(const thread_pool&& pool) = delete;
	static thread_pool& get_instance();
	template <typename F> bool submit_task(F&& Callable);

};
class worker{
private:
	wid_t	 	id;
	std::jthread    thread;
	thread_pool&	pool;
public:
	worker();
	bool run();
};
class task {
private:
	std::function<void()> todo;
public:
	void  operator()();
};
void job();
void counter(int& a);

template <typename F>
bool thread_pool::submit_task(F&& Callable){
	{
		std::lock_guard lock(this->lock);
		shared_q.emplace_back(std::forward<F> (Callable));
	}
	cv.notify_one();
	return true;
}


