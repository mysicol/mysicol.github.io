#include "barrier.h"

void Barrier::enter() {
	{ std::lock_guard<std::mutex> lk(count_lock);
		count++;

		if (count >= n) {
			for (int i = 0; i < n; i++) {
				entrance.signal();
			}
		}
	}

	entrance.wait();
}

void Barrier::leave() {
	{ std::lock_guard<std::mutex> lk(count_lock);
		count--;

		if (count <= 0) {
			for (int i = 0; i < n; i++) {
				exit.signal();
			}
		}
	}

	exit.wait();
}

