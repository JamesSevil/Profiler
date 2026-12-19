#ifndef INC_PROFILER_H_
#define INC_PROFILER_H_

#include <chrono>
#include <string>

/**
 * @brief Утилита для измерения характеристик производительности участков кода
 */
class Profiler
{
public:
	/**
	 * @brief Структура результатов измерений
	 * @param wall_time_ms общее время выполнение
	 * @param cpu_time_ms время выполнения процессором (текущий поток)
	 */
	struct Results
	{
		double wall_time_ms{};
		double cpu_time_ms{};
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

	Clock::time_point start_wall_time_;
	timespec start_cpu_time_;
	bool start_cpu_time_valid_{false};

	std::string name_;
	bool scoped_{false};

	Clock::time_point GetWallTime();
	double CalculateWallTime(const Clock::time_point& start_time,
	                         const Clock::time_point& end_time);

	bool GetCPUTime(timespec& time);
	double CalculateCPUTime(const timespec& start_time,
	                        const timespec& end_time, bool start_time_valid,
	                        bool end_time_valid);
};

#endif