//-------------- Task 2.

#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <fstream>
#include <semaphore>

std::counting_semaphore<2> sem(2);

void Write(std::string s, int i)
{
    
	std::cout << "Thread " << i << " is waiting.\n";
	sem.acquire();
    std::ofstream file("log.txt", std::ios::app);
    if (file.is_open())
    {
        file << s << "\n";
    }
    else {
        std::cout << "Could not open file.\n";
    }
	std::cout << "Thread " << i << " wrote data.\n";
    std::this_thread::sleep_for(std::chrono::seconds(1));
	sem.release();
}

int main()
{
    std::vector<std::thread> threads;

    for (int i = 1; i <= 5; ++i)
    {
        threads.emplace_back(Write, "hello", i);
    }

    for (int i = 0; i < 5; i++)
    {
        threads[i].join();
    }
}