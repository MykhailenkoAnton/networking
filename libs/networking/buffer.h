#pragma once

#include <vector>

class buffer
{
public:

	const char* get() const { return &_buffer[0]; }
	int get_size() const { return _buffer.size(); }

private:

	std::vector<char> _buffer;
};