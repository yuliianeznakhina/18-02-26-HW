//------------- Task 1.

#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <semaphore>

std::counting_semaphore<3> parking(3);

class Car
{
	std::string name;
	int num;
public:
	Car() {}
	Car(std::string n, int _n) { name = n; num = _n; }
	std::string GetName() { return name; }
	int GetNum() { return num; }
};

void Park(Car car)
{
	std::cout << "Car " << car.GetName() << " " << car.GetNum() << " has arrived.\n";
	parking.acquire();
	std::cout << "Car " << car.GetName() << " " << car.GetNum() << " has parked.\n";
	std::this_thread::sleep_for(std::chrono::seconds(1));
	std::cout << "Car " << car.GetName() << " " << car.GetNum() << " has left.\n";
	parking.release();
}

int main()
{
	std::vector<std::thread>threads;
	std::vector<Car>cars;
	cars.emplace_back(Car("one", 1234));
	cars.emplace_back(Car("two", 5678));
	cars.emplace_back(Car("three", 9012));
	cars.emplace_back(Car("four", 3445));
	cars.emplace_back(Car("five", 6789));
	cars.emplace_back(Car("six", 1123));
	
	for (int i = 0; i < 6; i++)
	{
		threads.emplace_back(Park, cars[i]);
	}
	for (auto& t : threads)
	{
		t.join();
	}
}
