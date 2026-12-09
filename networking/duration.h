#pragma once

#include <cmath>

#include <iostream>

class duration
{
	static constexpr int ms_in_sec = 1000;

public:
	explicit duration(int ms) : _ms(ms)
	{
	}

	explicit duration(double s) : _ms(std::lround(s * ms_in_sec))
	{
	}

	inline int to_ms() const
	{
		return _ms;
	}

private:
	int64_t _ms;
};