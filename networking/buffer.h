#pragma once

#include <vector>
#include <string>
#include "types.h"

class buffer
{
	constexpr static size_t initial_size = 16;
	constexpr static size_t extra_size = 16;

public:	
	explicit buffer(size_t capacity);
	int read_fd(sock s);
	
	int size() const;
	size_t len() const;
	void append(const std::string& m_str);
	void append(const char* data, int len);
	std::string read_next(size_t n);
	std::string read_all();

	std::string_view get_unread_str() const;

private:

	void update_buffer_data(int data_bytes, const char* buff);

	size_t writeble_bytes() const;

	int _capacity = 1024;

	int write_index;
	int read_index;
	std::vector<char> _buffer;
};