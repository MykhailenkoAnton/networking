#pragma once

#include <memory>

#include <string>
#include "tcp_socket.h"

#include "tcp_connection.h"

#include "poller.h"

#include "types.h"

#include "duration.h"

class tcpclient
{

public:
	tcpclient();
	~tcpclient();

	void update(const duration& time_in_ms);

	void connect(std::string adr, std::string port);
	void send(std::string msg);

	void set_message_callback(msg_callback cb);
	
private:

	std::shared_ptr<tcp_connection> connection;
	std::unique_ptr<poller> _poller; // temp. future will be in loop
	msg_callback _msg_cb;
};