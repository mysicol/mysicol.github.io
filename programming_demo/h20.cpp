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

// Protecting input and output
std::mutex ioLock;

// Room for bonding
std::mutex bondingLock;

// Allowing threads into the barrier for bonding
Semaphore hydrogenReady;
Semaphore oxygenReady;

// Tracking number of threads ready to bond
int hydrogenArrived;
int oxygenArrived;

/**
 Thread-safe printing.
 @param message the message to print.
 */
void print(std::string message);

/**
 Hydrogen thread procedure for bonding to make water.
 @param id is the name of this thread
 @param bondingRoom is a barrier to use for bonding.
 */
void hydrogenThread(std::string id, Barrier& bondingRoom);

/**
 Oxygen thread procedure for bonding to make water.
 @param id is the name of this thread
 @param bondingRoom is a barrier to use for bonding.
 */
void oxygenThread(std::string id, Barrier& bondingRoom);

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
	int desiredWaterCount = 3;

	// derived constants
	int oxygenCount = desiredWaterCount;
	int hydrogenCount = desiredWaterCount * 2;

	// initialize counts
	oxygenArrived = 0;
	hydrogenArrived = 0;

	// vector to hold threads
	std::vector<std::thread> threads;

	// Barrier for bonding
	Barrier bondingRoom(3);

	// add hydrogen threads to vector
	for (int i = 0; i < hydrogenCount; i++) {
		threads.emplace_back(hydrogenThread, "Hydrogen #" + std::to_string(i), std::ref(bondingRoom));
	}

	// add oxygen threads to vector
	for (int i = 0; i < oxygenCount; i++) {
		threads.emplace_back(oxygenThread, "Oxygen #" + std::to_string(i), std::ref(bondingRoom));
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

void randomSleep(int lower, int upper) {
	lower *= 1000;
	upper *= 1000;

	int waitFor = std::rand() % ((upper - lower) + 1) + 1;
	std::this_thread::sleep_for(std::chrono::milliseconds(waitFor));
}

void oxygenThread(std::string id, Barrier& bondingRoom) {
	// Take a while to get ready
	randomSleep(0, 10);
	print("Awake: " + id);

	// Approach the barrier.
	bondingLock.lock();
	oxygenArrived++;
	print("Approaching bonding room: " + id);

	// Check if bonding conditions have been met and let everyone through if so.
	if (oxygenArrived >= 1 && hydrogenArrived >= 2) {
		// Let one oxygen thread through
		oxygenReady.signal();
		oxygenArrived--;

		// Let two hydrogen threads through
		hydrogenReady.signal(); hydrogenReady.signal();
		hydrogenArrived--; hydrogenArrived--;
	}else{
		// Allow more threads to approach the barrier
		bondingLock.unlock();
	}
	
	// Wait to be allowed into the bonding room
	oxygenReady.wait();

	// Enter the bonding room with other threads.
	print("---- Bonding start! -----");
	bondingRoom.enter();

	// Simulate bonding process
	print("| Starting bond: " + id);
	randomSleep(0, 4);
	print("| Finished bond: " + id);

	// Leave the bonding room with other threads.
	bondingRoom.leave();

	// Allow more threads to approach the barrier
	print("---- Bonding completed. ----");
	bondingLock.unlock();
}

void hydrogenThread(std::string id, Barrier& bondingRoom) {
	// Take a while to get ready
	randomSleep(0, 10);
	print("Awake: " + id);

	// Approach the barrier.
	bondingLock.lock();
	hydrogenArrived++;
	print("Approaching bonding room: " + id);

	// Check if bonding conditions have been met and let everyone through if so.
	if (oxygenArrived >= 1 && hydrogenArrived >= 2) {
		// Let one oxygen thread through
		oxygenReady.signal();
		oxygenArrived--;

		// Let two hydrogen threads through
		hydrogenReady.signal(); hydrogenReady.signal();
		hydrogenArrived--; hydrogenArrived--;
	}else{
		// Allow more threads to approach the barrier
		bondingLock.unlock();
	}

	// Wait to be allowed into the bonding room.
	hydrogenReady.wait();

	// Enter the bonding room with other threads.
	bondingRoom.enter();

	// Simulate bonding process
	print("| Starting bond: " + id);
	randomSleep(0, 4);
	print("| Finished bond: " + id);

	// Leave the bonding room with other threads.
	bondingRoom.leave();
}

