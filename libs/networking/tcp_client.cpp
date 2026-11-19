#include "tcp_client.h"

tcpclient::tcpclient() : connection(std::make_unique<tcp_connection>(std::move(tcpsocket::create(address_family_info::INET))))
{
}

tcpclient::~tcpclient()
{
	connection.reset();
}

void tcpclient::connect(std::string adr, std::string por)
{
	connection->connect(adr, por);
}

void tcpclient::send(std::string msg)
{
	connection->send(msg);
}