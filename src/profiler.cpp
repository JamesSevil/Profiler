#include "profiler.h"

Profiler::Profiler(const std::string& name) : name_(name), scoped_(true)
{
	Start();
}

Profiler::~Profiler() noexcept
{
	if (!scoped_) return;

	Results results = Stop();

	std::printf("[Profiler] %s\nWall: %.3f ms\nCPU: %.3f ms\nOff-CPU: %.3f "
	            "ms\nCPU Utilization: %.2f %\n",
	            name_.c_str(), results.wall_time_ms, results.cpu_time_ms,
	            results.off_cpu_time_ms, results.cpu_utilization_percent);
}

void Profiler::Start()
{
	start_wall_time_ = GetWallTime();
	start_cpu_time_valid_ = GetCpuTime(start_cpu_time_);
}

Profiler::Results Profiler::Stop()
{
	timespec end_cpu_time;
	bool end_cpu_time_valid = GetCpuTime(end_cpu_time);
	Clock::time_point end_wall_time = GetWallTime();

	double wall_time_ms = CalculateWallTime(start_wall_time_, end_wall_time);
	double cpu_time_ms =
	    CalculateCpuTime(start_cpu_time_, end_cpu_time, start_cpu_time_valid_,
		                 end_cpu_time_valid);
	double off_cpu_time_ms = CalculateOffCpuTime(wall_time_ms, cpu_time_ms);
	double cpu_utilization_percent =
	    CalculateCpuUtilization(wall_time_ms, cpu_time_ms);

	return {wall_time_ms, cpu_time_ms, off_cpu_time_ms,
	        cpu_utilization_percent};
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

bool Profiler::GetCpuTime(timespec& time)
{
	return clock_gettime(CLOCK_THREAD_CPUTIME_ID, &time) == 0;
}

double Profiler::CalculateCpuTime(const timespec& start_time,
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

double Profiler::CalculateOffCpuTime(const double& wall_time,
                                     const double& cpu_time)
{
	return wall_time - cpu_time;
}

double Profiler::CalculateCpuUtilization(const double& wall_time,
                                         const double& cpu_time)
{
	if (wall_time <= 0.0) return std::numeric_limits<double>::quiet_NaN();
	else return (cpu_time / wall_time) * 100;
}
