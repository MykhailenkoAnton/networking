#pragma once

#include <string>
#include <memory>


#include "types.h"



class address_info;

class tcpsocket
{
public:
	~tcpsocket();
	static std::unique_ptr<tcpsocket> create(address_family_info family_info);

	int connect(std::string address, std::string port);
	int send(std::string message);
	void bind(const address_info& ai);
	void listen(int backlog = 32);
	bool set_is_blocking(bool is_blocking);
	void shutdown();

	std::unique_ptr<tcpsocket> accept();
private:
	explicit tcpsocket(sock s_t) : s(s_t)
	{}

public:
	inline const sock& get_s() const { return s; }
private:
	sock s;
};