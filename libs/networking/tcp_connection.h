#pragma once

#include <memory>

#include "tcp_socket.h"
#include "channel.h"


class tcp_connection
{
public:
	tcp_connection(std::unique_ptr<tcpsocket> socket);
	~tcp_connection();

	void send(std::string msg);
	void connect(std::string adr, std::string port);


	channel& get_channel() const { return *m_Channel; }

private:
	std::unique_ptr<tcpsocket> m_Socket;
	std::unique_ptr<channel> m_Channel;
};