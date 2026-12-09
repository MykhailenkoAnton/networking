
#include <iostream>
#include <string>
#include <memory>
#include "networking/tlk.h"

#include "networking/tcp_server.h"
#include "networking/tcp_connection.h"

#include "networking/buffer.h"

enum class packet_type
{
	welcome_msg = 0,
	server_ping
};

void on_peer_connected(const tcp_connection& connection)
{
	// client info
	std::cout << "server: connection added: " << std::endl;
}

void on_peer_removed(const tcp_connection& connection)
{
	// client info
	std::cout << "server: connection removed: " << std::endl;
}

void on_message_received(std::string message)
{

	std::cout << message << std::endl;
}


int main()
{
	try
	{
		network net;
		//net.init();

		tcpserver serv(27015);
		serv.set_client_connection_callback([](const tcp_connection& connection) 
		{
			on_peer_connected(connection);
		});

		serv.set_client_remove_connection_callback([](const tcp_connection& connection)
		{
			on_peer_removed(connection);
		});

		serv.set_message_callback([](const std::shared_ptr<tcp_connection>& conn, buffer& buffer)
		{
				// client info
			std::string msg = buffer.read_all();
			on_message_received(msg);

			if(msg == "ping")
				conn->send("pong");
				

		});

		serv.start();
		duration dur(3.0); // default 3.0 sec;
		while (true)
		{
			serv.update(dur);
		}

	}
	catch (const std::runtime_error& error)
	{
		std::cout << error.what() << std::endl;
	}

	return 0;
}
