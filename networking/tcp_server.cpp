#include "tcp_server.h"

#include "sock_addr.h"
#include <vector>
#include <algorithm>

#if defined(_WIN32) || defined(_WIN64)

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#elif defined(__linux__)

#endif

tcpserver::tcpserver(uint16_t port) : 
	m_Port(port),
	m_Poller(std::make_unique<poller>()),
	m_Acceptor(std::make_unique<acceptor>(*m_Poller, m_Port, listen_address::all))
{
	m_Acceptor->set_new_connection_callback([this](std::unique_ptr<tcpsocket> new_connection_sock)
	{
		on_connected(std::move(new_connection_sock));
	});
}

void tcpserver::start()
{
	m_Acceptor->listen();
}

void tcpserver::update()
{
	m_Poller->update();
	remove_closed();


	//for (sock& fd : ready_to_use)
	//{
	//	if (fd == m_Acceptor->get_listen_socket()->get_s())
	//	{
	//		auto client_socket = m_Acceptor->accept();
	//		//get client neccary info
	//		sockaddr_in addr{};
	//		socklen_t addressLength = sizeof(addr);

	//		int result = getpeername(
	//			client_socket->get_s(),
	//			reinterpret_cast<sockaddr*>(&addr),
	//			&addressLength
	//		);

	//		if (result == SOCKET_ERROR)
	//		{
	//			std::cout << "getpeername failed: "
	//				<< WSAGetLastError()
	//				<< std::endl;
	//		}
	//		else
	//		{
	//			std::string ip = inet_ntoa(addr.sin_addr);
	//			uint16_t port = ntohs(addr.sin_port);

	//			std::cout << "Socket is " << fd << " " << ip << ":" << port << " " << std::endl;
	//		}

	//		connections.emplace(client_socket->get_s(), client_socket);
	//	}
	//	else
	//	{
	//		if (std::find(ready_to_use.begin(), ready_to_use.end(), fd) != ready_to_use.end())
	//		{
	//			auto it = connections.find(fd);
	//			if (it != connections.end())
	//			{
	//				auto& existed_tcp_sock = it->second;
	//				existed_tcp_sock->receive((void*)temp_buffer.get(), temp_buffer.get_size());
	//			}
	//		}
	//	}
	//}
}

void tcpserver::set_client_connection_callback(const tcp_connection_callback& callback)
{
	_connection_callback = callback;
}

void tcpserver::set_client_remove_connection_callback(const tcp_connection_callback& callback)
{
	_connection_remove_callback = callback;
}

void tcpserver::set_message_callback(const msg_callback& callback)
{
	_message_callback = callback;

}

void tcpserver::on_connected(std::unique_ptr<tcpsocket> new_connection_sock)
{
	sock to_cache = new_connection_sock->get_s();
	std::unique_ptr<tcp_connection> new_conection(new tcp_connection(std::move(new_connection_sock)));
	new_conection->set_close_cb([this](sock s)
	{
		to_remove.emplace_back(s);
	});

	new_conection->set_msg_cb(_message_callback);

	m_Poller->add_channel(new_conection->get_channel());

	if (_connection_callback)
	{
		_connection_callback(*new_conection);
	}

	connections.insert({ to_cache, std::move(new_conection) });
}

void tcpserver::remove_closed()
{
	for (auto& s : to_remove)
	{
		auto it = connections.find(s);
		if (it == connections.end())
		{
			continue;
		}

		const std::shared_ptr<tcp_connection>& conn_to_remove = it->second;
		if (_connection_remove_callback)
			_connection_remove_callback(*conn_to_remove);


		m_Poller->remove_channel(conn_to_remove->get_channel());
		connections.erase(s);
	}
}
