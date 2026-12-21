#pragma once

namespace slade
{
class ScopedTimer
{
public:
	explicit ScopedTimer(std::string name):
		name_(name),
		start_(std::chrono::steady_clock::now())
	{}
	~ScopedTimer()
	{
		auto end = std::chrono::steady_clock::now();
		auto duration = end - start_;
		auto duration_us = std::chrono::duration_cast<std::chrono::microseconds>(duration).count();
		log::debug(fmt::format("{}: {} µs", name_, duration_us));
	}
protected:
	std::string                           name_;
	std::chrono::steady_clock::time_point start_;
};
} // namespace slade
