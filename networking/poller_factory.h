#pragma once

#include <memory>

#include "Iplatform_poller.h"

#if defined(_WIN32) || defined(_WIN64)
#include "platforms/windows/wsapoller.h"
#elif defined(__linux__)
#include "platforms/linux/poller.h"
#endif



std::unique_ptr<platform_poller> create_plarform_poller()
{
#if defined(_WIN32) || defined(_WIN64)
	return std::make_unique<wsapoller>();
#elif defined(__linux__)
	return std::make_unique<pollpoller>();
#endif
}