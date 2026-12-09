#include<gtest/gtest.h>

#if defined(_WIN32) || defined(_WIN64)
#include <winsock2.h>
#elif defined(__linux__)
#include <poll.h>
#endif


#include "networking/buffer.h"
#include "networking/tcp_socket.h"
#include "networking/sock_addr.h"
#include "networking/tlk.h"

TEST(append_buff, append_buff_bytes)
{
	buffer buff(1024);

	int cached_buffer_len = buff.len();
	std::string t0 = "";
	buff.append(t0);
	EXPECT_TRUE(cached_buffer_len == buff.len());

	std::string t1(50, 'x');
	buff.append(t1);
	EXPECT_TRUE(buff.len() == t1.size());
	std::string t1_res = buff.read_next(50);
	EXPECT_TRUE(buff.len() == 0);
	EXPECT_TRUE(t1 == t1_res);
}

TEST(see_raw_data, check_data_and_size)
{
	buffer buff(1024);

	std::string t1(50, 'x');
	buff.append(t1);
	
	std::string_view stv = buff.get_unread_str();
	EXPECT_TRUE(stv == t1);
	EXPECT_TRUE(stv.size() == buff.len());
	
	std::string t1_res = buff.read_next(50);
	EXPECT_TRUE(t1_res == t1);

	std::string_view stv2 = buff.get_unread_str();
	EXPECT_TRUE(stv2.size() == buff.len());
}

TEST(collect_data, collect_buffer_data)
{
	buffer buff(1024);

	std::string t1(50, 'x');
	buff.append(t1);

	std::string t2(30, 'y');
	buff.append(t2);

	std::string t3(10, 'a');
	buff.append(t3);

	int strs_len = t1.size() + t2.size() + t3.size();
	EXPECT_TRUE(buff.len() == strs_len);

	std::string res1 = buff.read_next(50);
	strs_len -= res1.size();
	EXPECT_TRUE(buff.len() == strs_len);
	EXPECT_TRUE(res1 == t1);

	std::string t4(30, 'b');
	buff.append(t4);
	strs_len += 30;

	std::string res2 = buff.read_all();
	EXPECT_TRUE(res2.size() == strs_len);
	EXPECT_TRUE(buff.len() == 0);

	int size = 30;
	std::string sub_res2 = res2.substr(0, size);
	EXPECT_TRUE(sub_res2 == t2);

	std::string sub_res3 = res2.substr(size, 10);
	EXPECT_TRUE(sub_res3 == t3);
	size += 10;
	
	std::string sub_res4 = res2.substr(size, 30);
	EXPECT_TRUE(sub_res4 == t4);
}

TEST(check_user_readeble_space, use_readeble_bytes)
{
	buffer buff(16);

	std::string t1(8, 'x');
	buff.append(t1);

	std::string t2(7, 'y');
	buff.append(t2);

	std::string readed_str = buff.read_all();
	EXPECT_TRUE(readed_str == (t1 + t2));

	std::string t3(7, 'y');
	buff.append(t3);
	EXPECT_TRUE(buff.size() == 16);

	readed_str = buff.read_all();
	EXPECT_TRUE(readed_str == t3);

	// part read
	std::string t4(8, 'a');
	buff.append(t4);

	std::string t5(7, 'b');
	buff.append(t5);

	readed_str = buff.read_next(10);
	EXPECT_TRUE(readed_str == (t4 + t5.substr(0, 2)));

	std::string t6(7, 'c');
	buff.append(t6);

	EXPECT_TRUE(buff.size() == 16);

	readed_str = buff.read_next(5);
	EXPECT_TRUE(readed_str == "bbbbb");

	readed_str = buff.read_next(7);
	EXPECT_TRUE(readed_str == "ccccccc");

	//
	buffer buff2(16);
	std::string t7(15, 'd');
	buff2.append(t7);

	readed_str = buff2.read_next(10);
	EXPECT_TRUE(readed_str == t7.substr(0, 10));

	std::string t8(8, 'f');
	buff2.append(t8);

	std::string s_a = "dddddffffffff";
	readed_str = buff2.read_all();
	EXPECT_TRUE(readed_str == s_a);
	EXPECT_TRUE(buff2.size() == 16);
}

TEST(buffer_overflow, growth_readeble_bytes)
{
	buffer buff(16);

	std::string t1(15, 'a');
	buff.append(t1);

	std::string readed_str = buff.read_next(5);
	EXPECT_TRUE(readed_str == t1.substr(0, 5));
	EXPECT_TRUE(buff.size() >= readed_str.size());

	std::string t2(15, 'b');
	buff.append(t2);

	readed_str = buff.read_all();
	EXPECT_TRUE(readed_str == (t1.substr(5, 10) + t2));
	EXPECT_TRUE(buff.size() >= readed_str.size());


	std::string t3(100, 'c');
	buff.append(t3);
	readed_str = buff.read_all();
	EXPECT_TRUE(readed_str == t3);
	EXPECT_TRUE(buff.size() >= 100);

	std::string t4(100, 'x');
	buff.append(t4);
	readed_str = buff.read_next(1);
	EXPECT_TRUE(readed_str == "x");
	std::string t5(100, 'y');
	buff.append(t5);
	readed_str = buff.read_all();
	std::string to_validate1(99, 'x');
	std::string to_validate2(100, 'y');
	EXPECT_TRUE(readed_str == (to_validate1 + to_validate2));


	buffer buff2(16);
	std::string t6(15, 'a');
	buff2.append(t6);
	readed_str = buff2.read_next(1);
	std::string t7(20, 'b');
	buff2.append(t7);
	readed_str = buff2.read_all();
	std::string to_validate11(14, 'a');
	std::string to_validate22(20, 'b');
	EXPECT_TRUE(readed_str == (to_validate11 + to_validate22));
	EXPECT_TRUE(buff2.size() >= 34);
}


TEST(read_fd, read_fd_more_than_max)
{
	buffer buff(16);
	std::string t1 = "fiveb";
	buff.append(t1);
	network net;

	try
	{
		// listen
		std::unique_ptr<tcpsocket> listen_sock = tcpsocket::create(address_family_info::INET);
		ASSERT_TRUE(listen_sock != nullptr);

		listen_sock->set_is_blocking(false);
		address_info adr_inf("0.0.0.0", 27015);
		listen_sock->bind(adr_inf);
		listen_sock->listen();

		//
		std::unique_ptr<tcpsocket> client_sock = tcpsocket::create(address_family_info::INET);
		ASSERT_TRUE(client_sock != nullptr);
		client_sock->connect("127.0.0.1", "27015");
		std::string to_send = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa!!!!!!!!!!!!!!!!!!!";
		client_sock->send(to_send);

		auto accepted_sock = listen_sock->accept();
		ASSERT_TRUE(accepted_sock != nullptr);
		accepted_sock->set_is_blocking(false);

		int result = 0;
#if defined(_WIN32) || defined(_WIN64)
		WSAPOLLFD fd;
		fd.fd = accepted_sock->get_s();
		fd.events = POLLRDNORM;
		result = WSAPoll(&fd, 1, 1000);
#elif defined(__linux__)
		pollfd fd{};
		fd.fd = accepted_sock->get_s();
		fd.events = POLLIN;
		result = poll(&fd, 1, 1000);
#endif
		ASSERT_EQ(1, result);

		int n = buff.read_fd(accepted_sock->get_s());
		std::string res_read;
		if(n > 0)
			res_read = buff.read_next(t1.size() + n);

		EXPECT_TRUE((t1 + to_send) == res_read);

	}
	catch (const std::runtime_error& e)
	{
		std::cout << e.what() << std::endl;
		ASSERT_TRUE(false);
	}
}


TEST(read_fd, read_fd_empty)
{
	buffer buff(16);
	std::string t1 = "fiveb";
	buff.append(t1);

	try
	{
		network net;
		std::unique_ptr<tcpsocket> accepted_sock = nullptr;
		// listen
		std::unique_ptr<tcpsocket> listen_sock = tcpsocket::create(address_family_info::INET);
		ASSERT_TRUE(listen_sock != nullptr);

		listen_sock->set_is_blocking(false);
		address_info adr_inf("0.0.0.0", 27015);
		listen_sock->bind(adr_inf);
		listen_sock->listen();

		//
		std::unique_ptr<tcpsocket> client_sock = tcpsocket::create(address_family_info::INET);
		ASSERT_TRUE(client_sock != nullptr);
		client_sock->connect("127.0.0.1", "27015");
		std::string to_send = "";
		client_sock->send(to_send);

		accepted_sock = listen_sock->accept();
		ASSERT_TRUE(accepted_sock != nullptr);
		accepted_sock->set_is_blocking(false);

		client_sock->shutdown();

		int result = 0;
#if defined(_WIN32) || defined(_WIN64)
		WSAPOLLFD fd;
		fd.fd = accepted_sock->get_s();
		fd.events = POLLRDNORM;
		result = WSAPoll(&fd, 1, 1000);
#elif defined(__linux__)
		pollfd fd{};
		fd.fd = accepted_sock->get_s();
		fd.events = POLLIN;
		result = poll(&fd, 1, 1000);
#endif
		ASSERT_EQ(1, result);

		int n = buff.read_fd(accepted_sock->get_s());
		EXPECT_TRUE(n == 0);

		std::string check_buff = buff.read_all();
		EXPECT_TRUE(t1 == check_buff);
	}
	catch (const std::runtime_error& e)
	{
		std::cout << e.what() << std::endl;
		ASSERT_TRUE(false);
	}


}
