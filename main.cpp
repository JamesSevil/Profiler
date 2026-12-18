#include <iostream>
#include <thread>
#include "profiler.h"

// Пример использования утилиты
int main()
{
	Profiler profiler;

	profiler.Start();
	std::this_thread::sleep_for(std::chrono::milliseconds(100));
	const auto results = profiler.Stop();

	std::cout << results.wall_time_ms << std::endl;

	Profiler profiler2("test");
	std::this_thread::sleep_for(std::chrono::milliseconds(200));
}