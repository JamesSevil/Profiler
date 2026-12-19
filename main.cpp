#include <thread>
#include "profiler.h"

// Пример использования утилиты
int main()
{
	Profiler profiler2("test");
	std::this_thread::sleep_for(std::chrono::milliseconds(100));
}