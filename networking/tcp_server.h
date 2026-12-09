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
	void update(const duration& dur);

	void set_client_connection_callback(const tcp_connection_callback& callback);
	void set_client_remove_connection_callback(const tcp_connection_callback& callback);
	void set_message_callback(const msg_callback& callback);

private:
	void on_connected(std::unique_ptr<tcpsocket> new_connection_sock);
	void remove_closed();
private:

	uint16_t m_Port;
	std::unique_ptr<poller> m_Poller;
	std::unique_ptr<acceptor> m_Acceptor;

	std::unordered_map<sock, std::shared_ptr<tcp_connection>> connections;

	std::vector<sock> to_remove;

	tcp_connection_callback _connection_callback;
	tcp_connection_callback _connection_remove_callback;
	msg_callback _message_callback;
};
