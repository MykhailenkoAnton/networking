#include "poller.h"

#include <iostream>

#include <algorithm>

#include "poller_factory.h"

poller::poller() : _p_poller(create_plarform_poller())
{
}	

void poller::update(const duration& dur)
{
	std::vector<poll_events> ready_fds;
	int result = _p_poller->update(dur, ready_fds);

	std::vector<channel*> active;
	for (auto iter = ready_fds.begin(); iter != ready_fds.end() && result > 0; iter++)
	{
		if (iter->revents == 0)
		{
			continue;
		}

		result--;

		if (auto it = _channels.find(iter->fd); it != _channels.end())
		{
			_channels[iter->fd]->update_revents(iter->revents);
			active.push_back(it->second);
		}
	}


	for (auto& channel : active)
	{
		channel->handle();
	}
}

void poller::add_channel(channel& chan)
{
	_p_poller->add_fds(chan);
	_channels[chan.get_fd()] = &chan;
}

void poller::remove_channel(const channel& chan)
{
	if (_channels.find(chan.get_fd()) != _channels.end())
	{
		_channels.erase(chan.get_fd());
	}

	_p_poller->remove_fds(chan);

}
