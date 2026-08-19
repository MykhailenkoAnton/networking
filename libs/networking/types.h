#pragma once

#if defined(_WIN32) || defined(_WIN64)

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#elif defined(__linux__)

#endif

enum class address_family_info
{
	UNSPEC = AF_UNSPEC,
	INET = AF_INET,
	INET6 = AF_INET6
};

#if defined(_WIN32) || defined(_WIN64)
using sock = SOCKET;
#else
using sock = int;
#endif