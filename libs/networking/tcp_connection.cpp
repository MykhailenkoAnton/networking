#include "tcp_connection.h"

#include <iostream>


tcp_connection::tcp_connection(std::unique_ptr<tcpsocket> socket) :
						m_Socket(std::move(socket)), m_Channel(std::make_unique<channel>(m_Socket->get_s())), _close_cb(nullptr)
{
	m_Channel->set_read_callback([this]() 
	{
		read();
	});
}

tcp_connection::~tcp_connection()
{
	m_Channel.reset();
	m_Socket.reset();
	_close_cb = nullptr;
}

void tcp_connection::send(std::string msg)
{
	m_Socket->send(std::move(msg));
}

void tcp_connection::connect(std::string adr, std::string port)
{
	m_Socket->connect(std::move(adr), std::move(port));
}

void tcp_connection::read()
{
	int r = buff.read_fd(m_Socket->get_s());

	if (r == 0)
		_close_cb(m_Socket->get_s());
}
