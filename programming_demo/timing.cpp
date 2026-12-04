/**
 @file
 @author Abigail Hatcher
 @date October 26, 2025
 @section Description

 Simulate the H20 bonding problem.
 */

#include <chrono>
#include <iostream>
#include <mutex>
#include <random>
#include <thread>
#include <vector>

#include "barrier.h"


// protect print
std::mutex ioLock;

// Barrier object
std::mutex barrierLock;

/**
 Thread-safe printing.
 @param message the message to print.
 */
void print(std::string message);

/**
 Thread activities
 */
void threadActivities(Barrier& barrier);

/**
 Sleep for a random amount of time in range.
 @param lower is the lower bound (in seconds)
 @param upper is the upper bound (in seconds)
 */
void randomSleep(int lower, int upper);

/**
 Create a main function 
 */
int main(int argc, char* argv[]) {
	// start by seeding rand
	std::srand(time(0));

	// constants
	const int requiredThreads = 5;
	const int threadCount = requiredThreads;

	// Barrier object
	Barrier barrier(requiredThreads);

	// vector to hold threads
	std::vector<std::thread> threads;

	// add threads to vector
	for (int i = 0; i < threadCount; i++) {
		threads.emplace_back(threadActivities, std::ref(barrier));
	}

	// join threads
	for (auto& t: threads) {
		t.join();
	}
}

void print(std::string message) {
	std::lock_guard<std::mutex> lk(ioLock);
	std::cout << message << std::endl;
}

void threadActivities(Barrier& barrier) {
	// Walk to the barrier.
	randomSleep(0, 6);
	print("Arrived at the barrier.");

	// Entering the barrier. (synced)
	barrier.enter();
	print("Got through the barrier door.");

	// Walk to the barrier exit.
	randomSleep(0, 6);
	print("Arrived at the barrier exit.");	

	// Leave the barrier. (synced)
	barrier.leave();
	print("Leaving the barrier.");
}

void randomSleep(int lower, int upper) {
	lower *= 1000;
	upper *= 1000;

	int waitFor = std::rand() % ((upper - lower) + 1) + 1;
	std::this_thread::sleep_for(std::chrono::milliseconds(waitFor));
}

