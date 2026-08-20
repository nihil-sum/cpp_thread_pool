#include "pool.hpp"
#include <iostream>
void counter(int& a){
	a += 1;
	std::cout << a << std::endl;
}
int main () {
	auto& pool = thread_pool::get_instance();
	int failed = pool.submit_task(job);
		
	return failed;
}
thread_pool& thread_pool::get_instance(){
	static thread_pool pool;
	return pool;
}
bool thread_pool::get_task(task& t) {
	std::unique_lock lock(this->lock);
	cv.wait(lock,[&] {
		return !this->shared_q.empty();
	});
	t = std::move(shared_q.front());
	shared_q.pop_front();
	return true;
}
bool worker::run() {
	task t;
	while(true){
		if(!pool.get_task(t)) {
			std::cout << "Can't get task from the queue" << std::endl;
			return false;
		}
		t();
	}	
	return true;
}
void task::operator()() {
	std::invoke(this->todo);
}
