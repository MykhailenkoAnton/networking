#include "poller.h"

#include <iostream>

#include <algorithm>

poller::poller()
{
}


void poller::update(int duration)
{
	if (_fds.empty())
	{
		return;
	}

	int result = WSAPoll(_fds.data(), _fds.size(), duration);
	if (result < 0)
	{
		std::cerr << "Unable to poll, error: " << WSAGetLastError() << '\n';
		return;
	}

	std::vector<channel*> active;
	for (auto iter = _fds.begin(); iter != _fds.end() && result > 0; iter++)
	{
		if (result == 0)
		{
			break;
		}

		if (iter->revents == 0)
		{
			continue;
		}

		result--;

		if (iter->revents > 0)
		{
			if (auto it = _channels.find(iter->fd); it != _channels.end())
			{
				_channels[iter->fd]->update_revents(iter->revents);
				active.push_back(it->second);
			}
		}
	}

	for (auto& channel : active)
	{
		channel->handle();
	}
}

void poller::add_channel(channel& chan)
{
	_fds.push_back({chan.get_fd(), chan.get_events(), chan.get_revents() });
	_channels[chan.get_fd()] = &chan;
}

void poller::remove_channel(const channel& chan)
{
	if (_channels.find(chan.get_fd()) != _channels.end())
	{
		_channels.erase(chan.get_fd());
	}

	_fds.erase(std::remove_if(_fds.begin(), _fds.end(), [&chan](const WSAPOLLFD& data)
	{
		return data.fd == chan.get_fd();
	}), _fds.end());
}
