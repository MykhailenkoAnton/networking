#pragma once

#if defined(_WIN32) || defined(_WIN64)

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#elif defined(__linux__)

#endif


class address_info
{
public:
	address_info(uint32_t adrres, uint16_t port)
	{
		sockaddr_in* addr = reinterpret_cast<sockaddr_in*>(&_ai_info);
		if (addr)
		{
			addr->sin_family = AF_INET;
#if defined(_WIN32) || defined(_WIN64)
			addr->sin_addr.S_un.S_addr = htonl(adrres);
#elif defined(__linux__)
			addr->sin_addr.s_addr = htonl(adrres);
#endif
			addr->sin_port = htons(port);
		}
	}

	address_info(const sockaddr& in_addr)
	{
		memcpy(&_ai_info, &in_addr, sizeof(sockaddr));
	}

	size_t get_size() const
	{
		return sizeof(sockaddr);
	}

	const sockaddr& get_soc_addrinfo() const
	{
		return _ai_info;
	}

private:
	sockaddr _ai_info;
};


namespace utils
{
	static std::shared_ptr<address_info> create_address_info(std::string in_adr, std::string in_port)
	{
		addrinfo* addr_info = nullptr, hints;
		memset(&hints, 0, sizeof(hints));

		hints.ai_family = AF_INET;
		hints.ai_socktype = SOCK_STREAM;
		hints.ai_protocol = IPPROTO_TCP;
		if (in_adr.empty())
			hints.ai_flags = AI_PASSIVE;

		int addr_info_result = getaddrinfo(in_adr.empty() ? nullptr : in_adr.c_str(), in_port.c_str(), &hints, &addr_info);
		if (addr_info_result != 0)
		{
			freeaddrinfo(addr_info);
			return nullptr;
		}

		addrinfo* ptr = addr_info;
		while (ptr->ai_addr && ptr->ai_next)
		{
			ptr = ptr->ai_next;
		}

		if (!ptr->ai_addr)
		{
			freeaddrinfo(addr_info);
			return nullptr;
		}

		std::shared_ptr<address_info> ai = std::make_shared<address_info>(*ptr->ai_addr);
		freeaddrinfo(addr_info);

		return ai;
	}
}
