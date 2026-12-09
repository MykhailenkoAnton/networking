
#if defined(_WIN32) || defined(_WIN64)
#include "wsapoller.h"


int wsapoller::update(const duration& dur, std::vector<poll_events>& pe)
{
	if (_fds.empty())
	{
		return -1;
	}

	const int dur_in_ms = dur.to_ms();
	int result = WSAPoll(_fds.data(), _fds.size(), dur_in_ms);


	for (auto iter = _fds.begin(); iter != _fds.end(); iter++)
	{
		if (result == 0)
		{
			break;
		}

		if (iter->revents == 0)
		{
			continue;
		}

		if (iter->revents > 0)
		{
			pe.emplace_back(iter->fd, iter->revents);
		}
	}

	return result;
}

void wsapoller::add_fds(const channel& chl)
{
	_fds.push_back({ chl.get_fd(), chl.get_events(), chl.get_revents() });
}


void wsapoller::remove_fds(const channel& chl)
{
	_fds.erase(std::remove_if(_fds.begin(), _fds.end(), [&chl](const WSAPOLLFD& data)
		{
			return data.fd == chl.get_fd();
		}), _fds.end());
}

#endif