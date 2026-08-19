#pragma once
#include <iostream>

#include <unordered_map>

#include "networking/types.h"
#include "networking/tcp_socket.h"

#include "networking/sock_addr.h"

#include "networking/tlk.h"



struct client_info
{
	std::shared_ptr<tcpsocket> tcpsock;
	std::string name;
	std::string ip;
	int port;
};
class server
{
public:

	server()
	{
		std::memset(get_buffer(), 0, get_buffer_size());
	}

	void proccess(int bytes_count)
	{
		if (bytes_count > 0)
		{
			for (int i = 0; i < bytes_count; ++i)
			{
				std::cout << buffer[i];
			}
		}
		else if (bytes_count == 0)
		{
			std::cout << "close connection!" << std::endl;
		}
		else
		{
			std::cout << "something went wrong" << std::endl;
		}
	}


	char* get_buffer() { return &buffer[0]; }
	int get_buffer_size() const { return 4096; }

	void clear_buffer()
	{
		std::memset(get_buffer(), 0, get_buffer_size());
	}

	std::unordered_map<sock, client_info> clients;

private:


	char buffer[4096];
};

int main()
{
	try
	{
		network net;
		net.init();

		server serv;
		auto listen_socket = tcpsocket::create(address_family_info::INET);
		auto addr_info = utils::create_address_info("", "27015");
		listen_socket->bind(*addr_info);
		listen_socket->listen();
		

		fd_set master;
		FD_ZERO(&master);

		FD_SET(listen_socket->get_s(), &master);

		
		int receive_result;


		do
		{

			fd_set temp_master = master;
			int socket_count = select(0, &temp_master, nullptr, nullptr, nullptr);

			for (int i = 0; i < socket_count; ++i)
			{
				client_info info;
				SOCKET ready_socket = temp_master.fd_array[i];
				if (ready_socket == listen_socket->get_s())
				{
					// need save??
					auto new_client_socket = listen_socket->accept();
					FD_SET(new_client_socket->get_s(), &master);

					//
					sockaddr_in addr{};
					socklen_t addressLength = sizeof(addr);

					int result = getpeername(
						new_client_socket->get_s(),
						reinterpret_cast<sockaddr*>(&addr),
						&addressLength
					);

					if (result == SOCKET_ERROR)
					{
						std::cout << "getpeername failed: "
							<< WSAGetLastError()
							<< std::endl;
					}
					else
					{
						info.ip = inet_ntoa(addr.sin_addr);
						info.port = ntohs(addr.sin_port);

						std::cout << "Socket is " << new_client_socket->get_s() << " " << info.ip << ":" << info.port << " " << std::endl;
					}


					//
					info.tcpsock = new_client_socket;
					new_client_socket->send("welcome to chat, its from server");
					serv.clients[new_client_socket->get_s()] = info;
				}
				else
				{
					bool is_need_remove = false;

					const auto& begin = serv.clients.begin();
					const auto& end = serv.clients.end();
					auto it = serv.clients.find(ready_socket);
					if (it != end)
					{
						const auto& info = it->second;
						int received = info.tcpsock->receive(
							serv.get_buffer(),
							serv.get_buffer_size()
						);

						if (received <= 0)
						{
							is_need_remove = true;
							FD_CLR(ready_socket, &master);
						}
						else
						{
							serv.proccess(received);
							std::cout << std::endl;

							for (const auto& pair : serv.clients)
							{
								const auto& tcpsock = pair.second.tcpsock;
								if (tcpsock->get_s() != ready_socket)
								{
									tcpsock->send(serv.get_buffer());
								}
							}

							serv.clear_buffer();
						}
					}

					if (is_need_remove)
					{
						serv.clients.erase(ready_socket);
					}


				}

			}

		} while (serv.clients.size() > 0);


	}
	catch (const std::runtime_error& error)
	{
		std::cout << error.what() << std::endl;
	}



	return 0;
}




