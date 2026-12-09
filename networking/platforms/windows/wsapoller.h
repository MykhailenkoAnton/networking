#pragma once
#if defined(_WIN32) || defined(_WIN64)
#include <vector>
#include "networking/Iplatform_poller.h"


#include "networking/channel.h"
#include "networking/duration.h"

#if defined(_WIN32) || defined(_WIN64)
#include <winsock2.h>
#endif

class wsapoller final : public platform_poller
{

public:

	int update(const duration& dur, std::vector<poll_events>& pe) override;
	void add_fds(const channel& chl) override;
	void remove_fds(const channel& chl) override;

private:

	std::vector<WSAPOLLFD> _fds;
};

#endif