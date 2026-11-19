
#include <iostream>
#include <cstdlib>
#include <ctime>

#include <thread>

#include "networking/types.h"
#include "networking/tcp_socket.h"

#include "networking/tlk.h"

#include "networking/tcp_client.h"

enum class packet_type
{
	welcome_msg = 0,
	server_ping
};

namespace
{
	void print_message(int bytes, const char* buff)
	{
		for (int i = 0; i < bytes; ++i)
		{
			std::cout << buff[i];
		}
	}
}

int main()
{
	network net;
	try
	{
		net.init();
	}
	catch (const std::runtime_error& wsa)
	{
		std::cout << wsa.what() << std::endl;
	}

	
	{
		//// client will be
		tcpclient cli;
		cli.connect("127.0.0.1", "27015");
		cli.send("hello from client");

		//cli.set_message_callback([]() 
		//{

		//});
	}


	net.deinit();


	return 0;
}

