#include "buffer.h"

#include <iostream>

#if defined(_WIN32) || defined(_WIN64)

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>


#elif defined(__linux__)

#endif



buffer::buffer()
{
	_buffer.resize(64);
}

int buffer::read_fd(sock s)
{
	//char testbuff[64];
	WSABUF buf;
	buf.buf = &_buffer[0];
	buf.len = sizeof(_buffer) - 1;

	DWORD received = 0;
	DWORD flags = 0;
	int r = WSARecv(s, &buf, 1, &received, &flags, nullptr, nullptr);
	if (r == SOCKET_ERROR)
	{
		return -1;
	}

	return received;
}