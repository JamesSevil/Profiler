#ifndef INC_PROFILER_H_
#define INC_PROFILER_H_

#include <chrono>
#include <string>
#include <sys/resource.h>

/**
 * @brief Утилита для измерения характеристик производительности участков кода
 */
class Profiler
{
public:
	/**
	 * @brief Структура результатов измерений
	 * @param wall_time_ms общее время выполнение, мс
	 * @param cpu_time_ms процессорное время потока, мс
	 * @param off_cpu_time_ms время вне процессора, мс
	 * @param cpu_utilization_percent доля времени выполнения потока на CPU, %
	 * @param user_cpu_time_ms время выполнения в режиме пользователя, мс
	 * @param system_cpu_time_ms время выполнения в режиме ядра, мс
	 * @param voluntary_context_switches добровольные перекл. контекста, шт
	 * @param involuntary_context_switches принудительные перекл. контекста, шт
	 */
	struct Results
	{
		double wall_time_ms{};
		double cpu_time_ms{};
		double off_cpu_time_ms{};
		double cpu_utilization_percent{};
		double user_cpu_time_ms{};
		double system_cpu_time_ms{};
		long voluntary_context_switches{};
		long involuntary_context_switches{};
	};

	Profiler() = default;
	~Profiler() noexcept;
	Profiler(const Profiler&) = delete;
	Profiler& operator=(const Profiler&) = delete;
	Profiler(Profiler&&) = delete;
	Profiler& operator=(Profiler&&) = delete;

	/**
	 * @brief Конструктор начала измерения и вывода результатов
	 * @param name название измеряемого участка
	 * @note Использование методов Start и Stop не нужно, завершает измерение и
	 * выводит результаты при вызове деструктора
	 */
	explicit Profiler(const std::string& name);

	/**
	 * @brief Начальная точка измерений
	 * */
	void Start();

	/**
	 * @brief Завершение измерений и сохранение результатов
	 */
	Results Stop();

private:
	using Clock = std::chrono::steady_clock;

	Clock::time_point start_wall_time_{};
	timespec start_cpu_time_{};
	bool start_cpu_time_valid_{false};
	rusage start_usage_{};
	bool start_usage_valid_{false};

	std::string name_;
	bool scoped_{false};
	bool started_{false};

	Clock::time_point GetWallTime();
	double CalculateWallTime(const Clock::time_point& start_time,
	                         const Clock::time_point& end_time);

	bool GetCpuTime(timespec& time);
	double CalculateCpuTime(const timespec& start_time,
	                        const timespec& end_time, bool start_time_valid,
	                        bool end_time_valid);

	double CalculateOffCpuTime(double wall_time, double cpu_time);

	double CalculateCpuUtilization(double wall_time, double cpu_time);

	bool GetResourceUsage(rusage& usage);
	double CalculateUserCpuTime(const rusage& start_usage,
	                            const rusage& end_usage, bool start_usage_valid,
	                            bool end_usage_valid);
	double CalculateSystemCpuTime(const rusage& start_usage,
	                              const rusage& end_usage,
	                              bool start_usage_valid, bool end_usage_valid);
	long CalculateVoluntaryContextSwitches(const rusage& start_usage,
	                                       const rusage& end_usage,
	                                       bool start_usage_valid,
	                                       bool end_usage_valid);
	long CalculateInvoluntaryContextSwitches(const rusage& start_usage,
	                                         const rusage& end_usage,
	                                         bool start_usage_valid,
	                                         bool end_usage_valid);
};

#endif