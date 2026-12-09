
#include <iostream>
#include <cstdlib>
#include <ctime>

#include <thread>
#include "networking/types.h"
#include "networking/tcp_socket.h"

#include "networking/tlk.h"

#include "networking/tcp_client.h"

#include "networking/duration.h"

enum class packet_type
{
	welcome_msg = 0,
	server_ping
};


int main()
{
	network net;
	try
	{
		//net.init();
	}
	catch (const std::runtime_error& wsa)
	{
		std::cout << wsa.what() << std::endl;
	}

	
	{
		//// client will be
		tcpclient cli;
		cli.connect("127.0.0.1", "27015");
		cli.send("ping");

		cli.set_message_callback([](const std::shared_ptr<tcp_connection>&, buffer& buffer)
		{
			std::cout << buffer.read_all() << std::endl;
		});


		duration dur(-1);
		while (true)
		{
			cli.update(dur);
	
		}
	}


	//net.deinit();


	return 0;
}

