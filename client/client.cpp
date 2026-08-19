
#include <iostream>

#include <thread>

#include "networking/types.h"
#include "networking/tcp_socket.h"

#include "networking/tlk.h"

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
	try
	{
		network net;
		net.init();
		auto client_socket = tcpsocket::create(address_family_info::INET);
		client_socket->connect("127.0.0.1", "27015");


		int receive_result;


		std::thread input([&client_socket]() {
			do
			{
				std::string buffer;
				std::getline(std::cin, buffer);



				if (buffer.size() > 0)
				{
					if (buffer == "quit chat")
					{
						client_socket.reset();
						break;
					}

					client_socket->send(buffer);
					buffer.clear();
				}

			} while (true);

		});



		std::thread recv([&client_socket]() {

			char receive_buffer[4096];
			do
			{
				int bytesReceived = client_socket->receive(receive_buffer, 4096);
				if (bytesReceived > 0)
				{
					print_message(bytesReceived, receive_buffer);
					std::memset(receive_buffer, 0, 4096);
					std::cout << std::endl;
				}
				else if (bytesReceived == 0)
				{
					client_socket.reset();
					break;
				}
				else if (bytesReceived < 0)
				{
					client_socket.reset();
					break;
				}

			} while (true);

		});

		input.join();
		recv.join();


		std::cout << std::endl;

	}
	catch (const std::runtime_error& wsa)
	{
		std::cout << wsa.what() << std::endl;
	}


	return 0;
}

