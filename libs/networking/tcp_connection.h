#pragma once

#include <memory>

#include "tcp_socket.h"
#include "channel.h"

#include "buffer.h"


class tcp_connection
{
public:
	tcp_connection(std::unique_ptr<tcpsocket> socket);
	~tcp_connection();

	void send(std::string msg);
	void connect(std::string adr, std::string port);


	channel& get_channel() const { return *m_Channel; }

	inline void set_close_cb(close_callback cb)
	{
		_close_cb = cb;
	}
private:
	void read();

	void handleClose();

private:
	std::unique_ptr<tcpsocket> m_Socket;
	std::unique_ptr<channel> m_Channel;
	close_callback _close_cb;

	buffer buff;
};