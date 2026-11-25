#pragma once

#if defined(_WIN32) || defined(_WIN64)

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>


#elif defined(__linux__)

#endif

#include <functional>
#include <memory>






enum class listen_address
{
	local_onl = 0,
	local_net,
	all
};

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

// callbacks

using ready_callback = std::function<void()>;
using error_callback = std::function<void()>;
using tcp_connection_callback = std::function<void(const class tcp_connection&)>;
using new_connection_callback = std::function<void(std::unique_ptr<class tcpsocket>)>;
using close_callback = std::function<void(sock s)>;
using msg_callback = std::function<void(const std::shared_ptr<tcp_connection>&, class buffer& buffer)>;