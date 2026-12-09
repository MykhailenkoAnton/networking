#pragma once

#include <string>
#include <iostream>

#include <logger/log.h>

#if defined(_WIN32) || defined(_WIN64)
#include <winsock2.h>
#include <ws2tcpip.h>
#elif defined(__linux__)
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#endif



class address_info
{
public:
	address_info(std::string address, uint16_t port)
	{
		_ai_info.sin_family = AF_INET;
		_ai_info.sin_port = htons(port);

		if (int err = inet_pton(AF_INET, address.c_str(), &_ai_info.sin_addr); err != 1)
		{
			LOG_NET(error, "InerPton faied with err {}", err);
		}
	}

	size_t get_size() const
	{
		return sizeof(sockaddr_in);
	}

	const sockaddr* get_soc_addrinfo() const
	{
		return reinterpret_cast<const sockaddr*>(&_ai_info);
	}

private:
	sockaddr_in _ai_info{};
};


//namespace utils
//{
//	static std::shared_ptr<address_info> create_address_info(std::string in_adr, std::string in_port)
//	{
//		addrinfo* addr_info = nullptr, hints;
//		memset(&hints, 0, sizeof(hints));
//
//		hints.ai_family = AF_INET;
//		hints.ai_socktype = SOCK_STREAM;
//		hints.ai_protocol = IPPROTO_TCP;
//		if (in_adr.empty())
//			hints.ai_flags = AI_PASSIVE;
//
//		int addr_info_result = getaddrinfo(in_adr.empty() ? nullptr : in_adr.c_str(), in_port.c_str(), &hints, &addr_info);
//		if (addr_info_result != 0)
//		{
//			freeaddrinfo(addr_info);
//			return nullptr;
//		}
//
//		addrinfo* ptr = addr_info;
//		while (ptr->ai_addr && ptr->ai_next)
//		{
//			ptr = ptr->ai_next;
//		}
//
//		if (!ptr->ai_addr)
//		{
//			freeaddrinfo(addr_info);
//			return nullptr;
//		}
//
//		std::shared_ptr<address_info> ai = std::make_shared<address_info>(*ptr->ai_addr);
//		freeaddrinfo(addr_info);
//
//		return ai;
//	}
//}
