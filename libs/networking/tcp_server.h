#pragma once

#include <memory>

#include <map>


#include <unordered_map>

#include "acceptor.h"
#include "poller.h"

#include "buffer.h"

#include "tcp_socket.h"

#include "types.h"

#include "tcp_connection.h"







class tcpserver
{
public:
	tcpserver(uint16_t port);

	void start();
	void update();

	void set_client_connection_callback(const tcp_connection_callback& callback);

private:
	void on_connected(std::unique_ptr<tcpsocket> new_connection_sock);

private:

	uint16_t m_Port;
	std::unique_ptr<poller> m_Poller;
	std::unique_ptr<acceptor> m_Acceptor;

	std::unordered_map<sock, std::unique_ptr<tcp_connection>> connections;

	std::vector<sock> to_remove;

	buffer temp_buffer;

	tcp_connection_callback _connection_callback;
};
