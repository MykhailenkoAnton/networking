#pragma once



#if defined(_WIN32) || defined(_WIN64)

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#elif defined(__linux__)
//
#endif

#include "types.h"



class channel
{
public:

	channel(sock socket);
	channel(sock socket, int revents, int events);

	inline short get_revents() const { return _revents; }
	inline short get_events() const { return _events; }

	inline void set_revents(short events) { _revents = events; }
	inline sock get_fd() const { return _fd; }
	inline void update_revents(short r_events) { _revents = r_events; }
	inline void update_events(short events) { _events = events; }

	inline void set_read_callback(const ready_callback& cb) { _ready_cb = cb; }
	inline void set_error_callback(const error_callback& cb) { _error_cb = cb; }

	void handle();

private:
	sock _fd;
	short _revents;
	short _events;

	ready_callback _ready_cb;
	error_callback _error_cb;
};