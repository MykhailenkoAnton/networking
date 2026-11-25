#pragma once

#include <vector>
#include <memory>

#include <unordered_map>

#include "types.h"
#include "channel.h"

#if defined(_WIN32) || defined(_WIN64)

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#elif defined(__linux__)

#endif


class poller
{
public:
	poller();
	void update(int duration = -1);

	void add_channel(channel& chan);
	void remove_channel(const channel& chan);

private:
	std::vector<WSAPOLLFD> _fds;
	std::unordered_map<sock, channel*> _channels;
};