#include "tcp_connection.h"

#include <iostream>


tcp_connection::tcp_connection(std::unique_ptr<tcpsocket> socket) :
						m_Socket(std::move(socket)), m_Channel(std::make_unique<channel>(m_Socket->get_s()))
{
	m_Channel->set_read_callback([this]() 
	{
			std::cout << " READ !!! " << std::endl;
			//m_So m_Channel->get_fd()
	});

	//m_Channel->set_error_callback([this]() 
	//{
	//	 // process errorа
	//});

}

tcp_connection::~tcp_connection()
{
	m_Channel.reset();
	m_Socket.reset();
}

void tcp_connection::send(std::string msg)
{
	m_Socket->send(std::move(msg));
}

void tcp_connection::connect(std::string adr, std::string port)
{
	m_Socket->connect(std::move(adr), std::move(port));
}
