#ifndef _SEMAPHORE_H_
#define _SEMAPHORE_H_

#include <mutex>
#include <condition_variable>

class Semaphore {
    private:
        int counter;
        mutable std::mutex sem_lock;
        std::condition_variable cv;
    public:
	Semaphore() { counter = 0; }
	Semaphore(int n) { counter = n; }
        void wait();
        void signal();
};

#endif
