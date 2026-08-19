#include "tcp_socket.h"

#include <stdexcept>

#include "sock_addr.h"


tcpsocket::~tcpsocket()
{
	closesocket(s);
}

std::unique_ptr<tcpsocket> tcpsocket::create(address_family_info family_info)
{
	SOCKET s_t = socket(static_cast<int>(family_info), SOCK_STREAM, IPPROTO_TCP);
	if (s_t == INVALID_SOCKET)
	{
		std::string error_msg = "failed to cteate socket with error " + std::to_string(WSAGetLastError());
		throw std::runtime_error(error_msg);
	}

	return std::unique_ptr<tcpsocket>(new tcpsocket(s_t));
}

std::unique_ptr<tcpsocket> tcpsocket::create(SOCKET sock)
{
	return std::unique_ptr<tcpsocket>(new tcpsocket(sock));
}

void tcpsocket::connect(std::string address, std::string port)
{
	std::shared_ptr<address_info> info = utils::create_address_info(address, port);
	int connect_result = ::connect(s, &info->get_soc_addrinfo(), info->get_size());
	if (connect_result == SOCKET_ERROR)
	{
		std::string error_msg = "unabled to connect: " + std::to_string(WSAGetLastError());
		throw std::runtime_error(error_msg);
	}
}

void tcpsocket::send(std::string message)
{
	int send_result = ::send(s, message.c_str(), message.length(), 0);
	if (send_result == SOCKET_ERROR)
	{
		std::string error_msg = "send failed with error " + std::to_string(WSAGetLastError());
		throw std::runtime_error(error_msg);
	}
}

void tcpsocket::shutdown()
{
	int send_result = ::shutdown(s, SD_SEND);
	if (send_result == SOCKET_ERROR)
	{
		std::string error_msg = "shutdown failed with error " + std::to_string(WSAGetLastError());
		throw std::runtime_error(error_msg);
	}
}

int tcpsocket::receive(void* buffer, int len)
{
	int bytes = ::recv(s, static_cast<char*>(buffer), len, 0);
	if (bytes < 0)
	{
		std::string error_msg = "recv faield with error: " + std::to_string(WSAGetLastError());
	}

	return bytes;
}

void tcpsocket::bind(const address_info& ai)
{
	int bind_result = ::bind(s, &ai.get_soc_addrinfo(), ai.get_size());
	if (bind_result == SOCKET_ERROR)
	{
		std::string error_msg = "bind failed with error " + std::to_string(WSAGetLastError());
		throw std::runtime_error(error_msg);
	}
}

void tcpsocket::listen(int backlog)
{
	int listen_result = ::listen(s, backlog);
	if (listen_result == SOCKET_ERROR)
	{
		std::string error_msg = "listen failed with error " + std::to_string(WSAGetLastError());
		throw std::runtime_error(error_msg);
	}
}

std::shared_ptr<tcpsocket> tcpsocket::accept()
{
	SOCKET accepted_socket = ::accept(s, nullptr, nullptr);
	if (accepted_socket == INVALID_SOCKET)
	{
		std::string error_msg = "accept failed with error " + std::to_string(WSAGetLastError());
		throw std::runtime_error(error_msg);
	}

	return std::shared_ptr<tcpsocket>(new tcpsocket(accepted_socket));
}