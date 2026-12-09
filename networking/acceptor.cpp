#include "acceptor.h"
#include "sock_addr.h"


acceptor::acceptor(poller& poller, uint16_t port, listen_address ctx) : _poller(poller), m_listen_socket(tcpsocket::create(address_family_info::INET)),
														m_acceptor_channel(std::make_unique<channel>(m_listen_socket->get_s()))
{
	std::string ip;
	switch (ctx)
	{
	case listen_address::local_only:
		ip = "127.0.0.1";
		break;
	case listen_address::local_net:
		break;
	case listen_address::all:
		ip = "0.0.0.0";
		break;
	default:
		break;
	}

	m_listen_socket->set_is_blocking(false);

	address_info adr_inf(ip, port);
	m_listen_socket->bind(adr_inf);

	m_acceptor_channel->set_read_callback([this]()
	{
		std::unique_ptr<tcpsocket> accpted_sock = m_listen_socket->accept();
		if (_connection_callback)
		{
			_connection_callback(std::move(accpted_sock));
		}

	});

	m_acceptor_channel->update_events(READ_EVENTS);
	_poller.add_channel(*m_acceptor_channel);
}

acceptor::~acceptor()
{
	_poller.remove_channel(*m_acceptor_channel);
}

void acceptor::set_new_connection_callback(const new_connection_callback& new_connection_cb)
{
	_connection_callback = new_connection_cb;
}

void acceptor::listen()
{
	m_listen_socket->listen();
}
