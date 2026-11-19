#pragma once
#include <iostream>

#include "networking/tlk.h"

#include "networking/tcp_server.h"
#include "networking/tcp_connection.h"

enum class packet_type
{
	welcome_msg = 0,
	server_ping
};

void on_client_connected(const tcp_connection& connection)
{
	// client info
	std::cout << "connection added: ";
}


int main()
{
	try
	{
		network net;
		net.init();

		tcpserver serv(27015);
		serv.set_client_connection_callback([](const tcp_connection& connection) 
		{
			on_client_connected(connection);
		});

		serv.start();
		while (true)
		{
			serv.update();
		}

	}
	catch (const std::runtime_error& error)
	{
		std::cout << error.what() << std::endl;
	}

	return 0;
}
