#pragma once

#include <vector>
#include <memory>

#include <unordered_map>

#include "types.h"
#include "channel.h"

#include "duration.h"

#include "Iplatform_poller.h"



class poller
{
public:
	poller();

	virtual void update(const duration& dur);

	void add_channel(channel& chan);
	void remove_channel(const channel& chan);

protected:

	std::unordered_map<sock, channel*> _channels;
	std::unique_ptr<platform_poller> _p_poller;
};