#include "tcp_client.h"

#include <iostream>

tcpclient::tcpclient() : connection(std::make_shared<tcp_connection>(std::move(tcpsocket::create(address_family_info::INET)))), _poller(std::make_unique<poller>())
{
	
	connection->get_channel().update_events(READ_EVENTS);
	_poller->add_channel(connection->get_channel());
	//
	connection->set_close_cb([this](sock s) 
	{
		connection.reset();
		// reconnect???
	});
}

tcpclient::~tcpclient()
{
	_poller->remove_channel(connection->get_channel());

	connection.reset();
}

void tcpclient::update(const duration& time_in_ms)
{
	_poller->update(time_in_ms);
}

void tcpclient::connect(std::string adr, std::string por)
{
	connection->connect(adr, por);
}

void tcpclient::send(std::string msg)
{
	connection->send(msg);
}

void tcpclient::set_message_callback(msg_callback cb)
{
	if (connection)
	{
		connection->set_msg_cb(std::move(cb));
	}
}