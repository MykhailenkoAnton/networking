#include "tcp_connection.h"

#include <iostream>


tcp_connection::tcp_connection(std::unique_ptr<tcpsocket> socket) :
						m_Socket(std::move(socket)), m_Channel(std::make_unique<channel>(m_Socket->get_s())), _close_cb(nullptr), buff(16)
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

	if (r > 0)
	{
		if (_msg_cb)
			_msg_cb(shared_from_this(), buff);
	}
	else if (r == 0)
	{
		if(_close_cb)
			_close_cb(m_Socket->get_s());
	}
	else
	{
		hande_err();
	}
}

void tcp_connection::hande_err()
{
	std::cout << "socket " << m_Socket->get_s() << " failed with error: " << WSAGetLastError() << std::endl;

	if (_close_cb)
		_close_cb(m_Socket->get_s());
}
