#include "tcp_socket.h"

#include "sock_addr.h"


#if defined(_WIN32) || defined(_WIN64)
#include <winsock2.h>
#elif defined(__linux__)
#include <fcntl.h>
#endif


tcpsocket::~tcpsocket()
{
#if defined(_WIN32) || defined(_WIN64)
	::closesocket(s);
#elif defined(__linux__)
	::close(s);
#endif
}

std::unique_ptr<tcpsocket> tcpsocket::create(address_family_info family_info)
{
	sock s_t = ::socket(static_cast<int>(family_info), SOCK_STREAM, IPPROTO_TCP);
	if (s_t == invalid_sock)
	{
		return nullptr;
	}

	return std::unique_ptr<tcpsocket>(new tcpsocket(s_t));
}

int tcpsocket::connect(std::string address, std::string port)
{
	address_info info(address, std::stoi(port));
	return ::connect(s, info.get_soc_addrinfo(), info.get_size());
}

int tcpsocket::send(std::string message)
{
	return ::send(s, message.c_str(), message.length(), 0);
}

void tcpsocket::shutdown()
{
	::shutdown(s, shutdown_send);
}

void tcpsocket::bind(const address_info& ai)
{
	::bind(s, ai.get_soc_addrinfo(), ai.get_size());
}

void tcpsocket::listen(int backlog)
{
	::listen(s, backlog);
}

bool tcpsocket::set_is_blocking(bool is_blocking) 
{
#if defined(_WIN32) || defined(_WIN64)
	unsigned long non_blocking = is_blocking ? 0 : 1;
	return ioctlsocket(s, FIONBIO, &non_blocking) == 0;

#elif defined(__linux__)
	int flags = ::fcntl(s, F_GETFL, 0);
	if (flags == -1)
	{
		return false;
	}
	if (is_blocking)
		flags &= ~O_NONBLOCK;
	else
		flags |= O_NONBLOCK;

	return ::fcntl(s, F_SETFL, flags);
#endif
}

std::unique_ptr<tcpsocket> tcpsocket::accept()
{
	sock accepted_socket = ::accept(s, nullptr, nullptr);
	if (accepted_socket == invalid_sock)
	{
		return nullptr;
	}

	return std::unique_ptr<tcpsocket>(new tcpsocket(accepted_socket));
}