#include "channel.h"


channel::channel(sock socket) : _fd(socket), _revents(0), _events(0)
{
}

void channel::handle()
{
	if (_revents & CHECK_ERROR_FLAG)
	{
		// _error_cb
		return;
	}

	if (_revents & (CHECK_READ_FLAG))
	{
		// broadcast raeady
		_ready_cb();
	}

	if (_revents & CHECK_WRITE_FLAG)
	{
		// broadcast error
		// write ();
	}
}