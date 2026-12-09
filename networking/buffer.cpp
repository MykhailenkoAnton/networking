#include "buffer.h"

#include <iostream>

#include <algorithm>
#include <cassert>
#include <cstring>

#if defined(_WIN32) || defined(_WIN64)
#include <winsock2.h>

#elif defined(__linux__)
#include <sys/uio.h>
#endif



buffer::buffer(size_t capacity) : write_index(0), read_index(0), _capacity(capacity)
{
	_buffer.resize(_capacity);
}

int buffer::read_fd(sock s)
{
	char temp_buff[65536];
	platform_buff buf[2];

#if defined(_WIN32) || defined(_WIN64)

	buf[0].buf = &_buffer[0] + write_index;
	buf[0].len = writeble_bytes();
	buf[1].buf = &temp_buff[0];
	buf[1].len = sizeof(temp_buff);

	DWORD received = 0;
	DWORD flags = 0;
	int buff_count = (writeble_bytes() < sizeof(temp_buff)) ? 2 : 1;
	int r = WSARecv(s, buf, buff_count, &received, &flags, nullptr, nullptr);
	if (r == SOCKET_ERROR)
	{
		return -1;
	}

	update_buffer_data(received, temp_buff);
	return received;

#elif defined(__linux__)

	buf[0].iov_base = &_buffer[0] + write_index;
	buf[0].iov_len = writeble_bytes();
	buf[1].iov_base = &temp_buff[0];
	buf[1].iov_len = sizeof temp_buff;

	int buff_count = (writeble_bytes() < sizeof temp_buff) ? 2 : 1;
	ssize_t n = ::readv(s, buf, buff_count);
	if (n > 0)
	{
		update_buffer_data(n, temp_buff);
	}
	
	return n;
#endif
}

int buffer::size() const
{
	return _capacity;
}

// mot readed bytes
size_t buffer::len() const
{
	assert(write_index >= read_index);
	return write_index - read_index;
}

void buffer::append(const std::string& m_str)
{
	append(m_str.data(), m_str.size());
}

void buffer::append(const char* data, int data_len)
{
	const auto copy_str = [this, &data, &data_len]()
	{
		char* cpy_start = _buffer.data() + write_index;
		std::memcpy(cpy_start, data, data_len);
		write_index += data_len;
	};

	size_t w_bytes = writeble_bytes();
	if (w_bytes < data_len)
	{
		// can move data to begin buffer
		size_t diff = data_len - w_bytes;
		if (read_index >= diff)
		{
			const size_t current_len = len();
			std::memmove(_buffer.data(), _buffer.data() + read_index, current_len);
			read_index = 0;
			write_index = current_len;
			copy_str();
		}
		else
		{
			size_t new_cpacity = ((_capacity * 2) > data_len + len()) ? _capacity * 2 : data_len + len();
			std::vector<char> to_switch;
			to_switch.resize(new_cpacity);
			const size_t current_len = len();
			std::memcpy(to_switch.data(), _buffer.data() + read_index, current_len);
			std::memcpy(to_switch.data() + current_len, data, data_len);
			std::swap(to_switch, _buffer);
			read_index = 0;
			write_index = current_len + data_len;
			_capacity = new_cpacity;
		}
	}
	else
	{
		copy_str();
	}


}

std::string buffer::read_next(size_t n)
{
	assert(len() >= n);

	std::string read_r = "";
	read_r.resize(n);

	const char* read_start = _buffer.data() + read_index;
	std::memcpy(read_r.data(), read_start, n);
	read_index += n;

	if (len() == 0)
	{
		write_index = 0;
		read_index = 0;
	}

	return read_r;
}

std::string buffer::read_all()
{
	std::string read_all_str = read_next(len());
	return read_all_str;
}

std::string_view buffer::get_unread_str() const
{
	assert(write_index >= read_index);

	const char* begin = _buffer.data() + read_index;
	const char* end = _buffer.data() + write_index;
	std::string_view str(begin, end);

	return str;
}

void buffer::update_buffer_data(int data_bytes, const char* buff)
{
	if (data_bytes <= writeble_bytes())
		write_index += data_bytes;
	else
	{
		int diff_to_write = _buffer.size() - write_index;
		write_index = size();
		append(buff, data_bytes - diff_to_write);
	}
}

size_t buffer::writeble_bytes() const
{
	assert(write_index <= _buffer.size());
	return _buffer.size() - write_index;
}
