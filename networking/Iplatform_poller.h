#pragma once

#include <vector>

#include "networking/types.h"

class duration;
class channel;


class platform_poller
{
public:
    virtual ~platform_poller() {}

    virtual int update(const duration& dur, std::vector<poll_events>& pe) = 0;
    virtual void add_fds(const channel& chan) = 0;
    virtual void remove_fds(const channel& chan) = 0;
};