#pragma once

#include <memory>

#include <string>
#include "tcp_socket.h"

#include "tcp_connection.h"

class tcpclient
{

public:
	tcpclient();
	~tcpclient();

	void connect(std::string adr, std::string port);
	void send(std::string msg);

	//void set_message_callback();

private:

	std::unique_ptr<tcp_connection> connection;
};