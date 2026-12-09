#pragma once

#if defined(_WIN32) || defined(_WIN64)
#include <winsock2.h>
#elif defined(__linux__)
#include <sys/uio.h>
#include <sys/socket.h>
#include <poll.h>
#endif

#include <functional>
#include <memory>


enum class listen_address
{
	local_only = 0,
	local_net,
	all
};

enum class address_family_info
{
	UNSPEC = AF_UNSPEC,
	INET = AF_INET,
	INET6 = AF_INET6
};


#if defined(_WIN32) || defined(_WIN64)
using sock = SOCKET;
constexpr sock invalid_sock = INVALID_SOCKET;
constexpr sock sock_error = SOCKET_ERROR;
constexpr auto shutdown_send = SD_SEND;
#elif defined(__linux__)
using sock = int;
constexpr sock invalid_sock = -1;
constexpr sock sock_error = -1;
constexpr auto shutdown_send = SHUT_WR;
#endif



#if defined(_WIN32) || defined(_WIN64)
using platform_buff = WSABUF;
#elif defined(__linux__)
using platform_buff = iovec;
#endif


// brynet
#if defined(_WIN32) || defined(_WIN64)
constexpr short READ_EVENTS = POLLIN;
constexpr short WRITE_EVENTS = POLLOUT;
constexpr short ERROR_EVENTS = POLLERR | POLLHUP;

const static int CHECK_READ_FLAG = (POLLIN | POLLRDNORM | POLLRDBAND);
const static int CHECK_WRITE_FLAG = (POLLOUT | POLLWRNORM);
const static int CHECK_ERROR_FLAG = (POLLERR | POLLHUP);
#elif defined(__linux__)
constexpr short READ_EVENTS = POLLIN;
constexpr short WRITE_EVENTS = POLLOUT;
constexpr short ERROR_EVENTS = POLLERR | POLLHUP;

const static int CHECK_READ_FLAG = (POLLIN | POLLRDNORM | POLLRDBAND | POLLPRI);
const static int CHECK_WRITE_FLAG = (POLLOUT | POLLWRNORM | POLLWRBAND);
const static int CHECK_ERROR_FLAG = (POLLERR | POLLHUP);
#endif



// callbacks

using ready_callback = std::function<void()>;
using error_callback = std::function<void()>;
using tcp_connection_callback = std::function<void(const class tcp_connection&)>;
using new_connection_callback = std::function<void(std::unique_ptr<class tcpsocket>)>;
using close_callback = std::function<void(sock s)>;
using msg_callback = std::function<void(const std::shared_ptr<tcp_connection>&, class buffer& buffer)>;


//
struct poll_events
{
	sock fd;
	int revents = 0;
};