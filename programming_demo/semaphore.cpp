#include "semaphore.h"

void Semaphore::wait() {
	std::unique_lock<std::mutex> lk(sem_lock);
	cv.wait(lk, [this]{ return counter > 0; });
	counter--;
}

void Semaphore::signal() {
	std::lock_guard<std::mutex> lk(sem_lock);
	counter++;
	cv.notify_all();
}

