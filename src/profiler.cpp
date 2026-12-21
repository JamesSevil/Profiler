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
	            "ms\nCPU Utilization: %.2f %\nUser CPU: %.3f ms\nSystem CPU: "
	            "%.3f ms\nVoluntary Context Switches: %ld\nInvoluntary Context "
	            "Switches: %ld\n",
	            name_.c_str(), results.wall_time_ms, results.cpu_time_ms,
	            results.off_cpu_time_ms, results.cpu_utilization_percent,
	            results.user_cpu_time_ms, results.system_cpu_time_ms,
	            results.voluntary_context_switches,
	            results.involuntary_context_switches);
}

void Profiler::Start()
{
	start_wall_time_ = GetWallTime();
	start_cpu_time_valid_ = GetCpuTime(start_cpu_time_);
	start_usage_valid_ = GetResourceUsage(start_usage_);
}

Profiler::Results Profiler::Stop()
{
	rusage end_usage;
	bool end_usage_valid = GetResourceUsage(end_usage);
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
	double user_cpu_time_ms = CalculateUserCpuTime(
	    start_usage_, end_usage, start_usage_valid_, end_usage_valid);
	double system_cpu_time_ms = CalculateSystemCpuTime(
	    start_usage_, end_usage, start_usage_valid_, end_usage_valid);
	long voluntary_context_switches = CalculateVoluntaryContextSwitches(
	    start_usage_, end_usage, start_usage_valid_, end_usage_valid);
	long involuntary_context_switches = CalculateInvoluntaryContextSwitches(
	    start_usage_, end_usage, start_usage_valid_, end_usage_valid);

	return {wall_time_ms,
	        cpu_time_ms,
	        off_cpu_time_ms,
	        cpu_utilization_percent,
	        user_cpu_time_ms,
	        system_cpu_time_ms,
	        voluntary_context_switches,
	        involuntary_context_switches};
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

double Profiler::CalculateOffCpuTime(double wall_time, double cpu_time)
{
	return wall_time - cpu_time;
}

double Profiler::CalculateCpuUtilization(double wall_time, double cpu_time)
{
	if (wall_time <= 0.0) return std::numeric_limits<double>::quiet_NaN();
	else return (cpu_time / wall_time) * 100;
}

bool Profiler::GetResourceUsage(rusage& usage)
{
	return getrusage(RUSAGE_THREAD, &usage) == 0;
}

double Profiler::CalculateUserCpuTime(const rusage& start_usage,
                                      const rusage& end_usage,
                                      bool start_usage_valid,
                                      bool end_usage_valid)
{
	if (start_usage_valid && end_usage_valid)
	{
		return ((end_usage.ru_utime.tv_sec - start_usage.ru_utime.tv_sec) *
		        1000.0) +
		       ((end_usage.ru_utime.tv_usec - start_usage.ru_utime.tv_usec) /
		        1000.0);
	}
	else return std::numeric_limits<double>::quiet_NaN();
}

double Profiler::CalculateSystemCpuTime(const rusage& start_usage,
                                        const rusage& end_usage,
                                        bool start_usage_valid,
                                        bool end_usage_valid)
{
	if (start_usage_valid && end_usage_valid)
	{
		return ((end_usage.ru_stime.tv_sec - start_usage.ru_stime.tv_sec) *
		        1000.0) +
		       ((end_usage.ru_stime.tv_usec - start_usage.ru_stime.tv_usec) /
		        1000.0);
	}
	else return std::numeric_limits<double>::quiet_NaN();
}

long Profiler::CalculateVoluntaryContextSwitches(const rusage& start_usage,
                                                 const rusage& end_usage,
                                                 bool start_usage_valid,
                                                 bool end_usage_valid)
{
	if (start_usage_valid && end_usage_valid)
	{
		return end_usage.ru_nvcsw - start_usage.ru_nvcsw;
	}
	else return -1;
}

long Profiler::CalculateInvoluntaryContextSwitches(const rusage& start_usage,
                                                   const rusage& end_usage,
                                                   bool start_usage_valid,
                                                   bool end_usage_valid)
{
	if (start_usage_valid && end_usage_valid)
	{
		return end_usage.ru_nivcsw - start_usage.ru_nivcsw;
	}
	else return -1;
}
