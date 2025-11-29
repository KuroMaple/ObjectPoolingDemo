// ObjectPoolingDemo.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <chrono>
#include <vector>


class Droid
{
public:
	int x, y, z;
	bool active;
	int lifetime;

	Droid()
		: x(0), y(0), z(0), active(false), lifetime(0)
	{
	}
};


long long TestNoPooling(const int waveCount, const int waveSize) {
    auto start = std::chrono::high_resolution_clock::now();

	std::vector <Droid*> droids;
    droids.reserve(waveSize); 

    for(int i = 0; i < waveCount; ++i){
		// Spawn wave
        for (int j = 0; j < waveSize; ++j) {
			Droid* d = new Droid(); // Expensive allocation
			droids.push_back(d);
        }

		// Game logic here...
		
		// Despawn wave
        for(Droid * d : droids){
			delete d; // Expensive deallocation
		}

		droids.clear();
    }
    auto end = std::chrono::high_resolution_clock::now();
	return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
}

long long TestWithPooling(const int waveCount, const int waveSize) {
    auto start = std::chrono::high_resolution_clock::now();
	std::vector<Droid*> pool;
	std::vector<Droid*> freeList;

	// preload pool
	int poolSize = waveSize / 10; 
    pool.reserve(poolSize);
	freeList.reserve(poolSize);

    for (int i = 0; i < poolSize; ++i) {
		Droid* d = new Droid();
		pool.push_back(d);
		freeList.push_back(d);
    }
    
	// Simulate waves
    for(int i = 0; i < waveCount; ++i){

		// Spawn wave
        for (int j = 0; j < waveSize; ++j) {

            Droid* d = nullptr;

			if (!freeList.empty()) {
				d = freeList.back();
				freeList.pop_back();
			} else {
				d = new Droid();
				pool.push_back(d);
			}

			d->active = true; // Activate droid
			d->lifetime = 1; 

        }

		// Game logic here
		
		// Update lifetimes
		for (Droid* dp: pool) {
			if (dp->active) {
				--dp->lifetime;
				if (dp->lifetime <= 0) {
					dp->active = false;
					freeList.push_back(dp); // Return to pool
				}
			}
		}

	}


	for (Droid * dp: pool) {
		delete dp; // Clean up pool
	}



    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
}

int main()
{
	int waveCount = 100;
    int waveSize = 100000;
	// Total 10 million droids

	long long testNoPoolingTime = TestNoPooling(waveCount, waveSize);
	long long testWithPoolingTime = TestWithPooling(waveCount, waveSize);
    std::cout << "=== PERFORMANCE RESULTS ===\n";
    std::cout << "No Pooling:   " << testNoPoolingTime << " milliseconds\n";
	std::cout << "With Pooling: " << testWithPoolingTime << " milliseconds\n";
}
