#include "profiler.h"

#include <iostream>

Profiler::Profiler(const std::string& name) : name_(name), scoped_(true)
{
	Start();
}

Profiler::~Profiler() noexcept
{
	if (!scoped_) return;

	const auto results = Stop();

	std::printf("[Profiler] %s: %.3f ms\n", name_.c_str(),
	            results.wall_time_ms);
}

void Profiler::Start()
{
	start_time_ = Clock::now();
}

Profiler::Results Profiler::Stop()
{
	const auto end_time = Clock::now();
	const auto duration = end_time - start_time_;
	const auto wall_time_ms =
	    std::chrono::duration<double, std::milli>(duration).count();

	return {wall_time_ms};
}
