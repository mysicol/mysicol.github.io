#ifndef BARRIER_H_
#define BARRIER_H_

#include "semaphore.h"

class Barrier {
    public:
	/**
	 Barrier constructor.
	 @param n is the number of threads required to enter the barrier
	 */
        Barrier(int n) : n(n), count(0) {}
        
	/**
	 Enter the barrier.
	 */
	void enter();

	/**
	 Leave the barrier.
	 */
        void leave();
    private:
	Semaphore entrance; // communicates with threads entering the barrier
	Semaphore exit; // communicates with threads leaving the barrier

        const int n; // number of threads required to enter the barrier
        int count; // number of threads waiting for/busy in the barrier

	std::mutex count_lock; // to protect count
};

#endif // BARRIER_H_

