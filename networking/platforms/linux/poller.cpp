
#if defined(__linux__)

#include "poller.h"

#include "networking/duration.h"



pollpoller::pollpoller()
{}

int pollpoller::update(const duration& dur, std::vector<poll_events>& pe)
{
    int numEvents = ::poll(_pollfds.data(), _pollfds.size(), dur.to_ms());

    if (numEvents > 0)
    {
        for(auto it = _pollfds.begin(); it != _pollfds.end(); ++it)
        {
            if(it->revents > 0)
            {
                pe.emplace_back(it->fd, it->revents);
            }
        }
    }


    return numEvents;
}

void pollpoller::add_fds(const channel& chan)
{
    _pollfds.push_back({ chan.get_fd(), chan.get_events(), chan.get_revents() });
}

void pollpoller::remove_fds(const channel & chan)
{
    _pollfds.erase(std::remove_if(_pollfds.begin(), _pollfds.end(), [&chan](const pollfd& data)
    {
        return data.fd == chan.get_fd();
    }), _pollfds.end());
}


#endif