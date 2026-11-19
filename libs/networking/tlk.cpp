#include "tlk.h"

#include <string>
#include <stdexcept>

#if defined(_WIN32) || defined(_WIN64)

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#elif defined(__linux__)

#endif

void network::init()
{
#if defined(_WIN32) || defined(_WIN64)
	WSADATA wsa_data;
	int wsa_result = WSAStartup(MAKEWORD(2, 2), &wsa_data);
	if (wsa_result != 0)
	{
		std::string error_msg = "WSAStartup failed with error:  " + std::to_string(WSAGetLastError());
		throw std::runtime_error(error_msg);
	}
#endif
}

void network::deinit()
{
#if defined(_WIN32) || defined(_WIN64)
	WSACleanup();
#endif
}
