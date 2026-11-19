#pragma once

#include <vector>
#include "types.h"

class buffer
{
public:
	buffer();
	int read_fd(sock s);

private:

	std::vector<char> _buffer;
};