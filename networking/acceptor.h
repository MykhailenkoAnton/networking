#pragma once

#include <memory>
#include "tcp_socket.h"
#include "types.h"

#include "channel.h"

#include "poller.h"

class acceptor
{
public:
	acceptor(poller& poller, uint16_t port, listen_address ctx);
	~acceptor();

	void set_new_connection_callback(const new_connection_callback& new_connection);
	void listen();

private:

	new_connection_callback _connection_callback;
	std::unique_ptr<tcpsocket> m_listen_socket;
	std::unique_ptr<channel> m_acceptor_channel;
	poller& _poller;

};