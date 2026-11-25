#pragma once

#include <memory>

#include "tcp_socket.h"
#include "channel.h"

#include "buffer.h"


class tcp_connection : public std::enable_shared_from_this<tcp_connection>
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

	inline void set_msg_cb(msg_callback cb)
	{
		_msg_cb = cb;
	}

private:
	void read();
	void hande_err();

private:
	std::unique_ptr<tcpsocket> m_Socket;
	std::unique_ptr<channel> m_Channel;
	close_callback _close_cb;
	msg_callback _msg_cb;

	buffer buff;
};