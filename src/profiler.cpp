#include "profiler.h"

Profiler::Profiler(const std::string& name) : name_(name), scoped_(true)
{
	Start();
}

Profiler::~Profiler() noexcept
{
	if (!scoped_) return;

	Results results = Stop();

	std::printf("[Profiler] %s\nWall: %.3f ms\nCPU: %.3f ms\n", name_.c_str(),
	            results.wall_time_ms, results.cpu_time_ms);
}

void Profiler::Start()
{
	start_wall_time_ = GetWallTime();
	start_cpu_time_valid_ = GetCPUTime(start_cpu_time_);
}

Profiler::Results Profiler::Stop()
{
	timespec end_cpu_time;
	bool end_cpu_time_valid = GetCPUTime(end_cpu_time);
	Clock::time_point end_wall_time = GetWallTime();

	double wall_time_ms = CalculateWallTime(start_wall_time_, end_wall_time);
	double cpu_time_ms =
	    CalculateCPUTime(start_cpu_time_, end_cpu_time, start_cpu_time_valid_,
		                 end_cpu_time_valid);

	return {wall_time_ms, cpu_time_ms};
}

Profiler::Clock::time_point Profiler::GetWallTime()
{
	return Clock::now();
}

double Profiler::CalculateWallTime(const Clock::time_point& start_time,
                                   const Clock::time_point& end_time)
{
	return std::chrono::duration<double, std::milli>(end_time - start_time)
	    .count();
}

bool Profiler::GetCPUTime(timespec& time)
{
	return clock_gettime(CLOCK_THREAD_CPUTIME_ID, &time) == 0;
}

double Profiler::CalculateCPUTime(const timespec& start_time,
                                  const timespec& end_time,
                                  bool start_time_valid, bool end_time_valid)
{
	if (start_time_valid && end_time_valid)
	{
		return ((end_time.tv_sec - start_time.tv_sec) * 1000.0) +
		       ((end_time.tv_nsec - start_time.tv_nsec) / 1000000.0);
	}
	else return std::numeric_limits<double>::quiet_NaN();
}
