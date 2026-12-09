#pragma once

#if defined(__linux__)

#include <vector>
#include "networking/Iplatform_poller.h"
#include "networking/channel.h"

#include <sys/poll.h>


class duration;

class pollpoller final : public platform_poller
{
public:
    pollpoller();

    int update(const duration& dur, std::vector<poll_events>& pe) override;
    void add_fds(const channel& chan) override;
    void remove_fds(const channel& chan) override;

    int _epollfd;
    std::vector<pollfd> _pollfds;
};

#endif