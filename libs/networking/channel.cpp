#include "channel.h"

channel::channel(sock socket) : _fd(socket)
{
	_revents = 0;
	_events = 0;
}

channel::channel(sock socket, int revents, int events) : _fd(socket), _revents(revents), _events(events)
{
}

void channel::handle()
{
	if (_revents & POLLNVAL)
	{
		// _error_cb
		return;
	}

	if (_revents & (POLLERR | POLLHUP | POLLRDNORM))
	{
		// broadcast raeady
		_ready_cb();
	}

	if (_revents & POLLWRNORM)
	{
		// broadcast error
		// write ();
	}
}