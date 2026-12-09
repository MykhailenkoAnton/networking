#pragma once
#include <iostream>
#include <fstream>

#include <utility>
#include <format>

#include <chrono>

#include <filesystem>

#include <concepts>

enum class verbocity_level
{
	none,
	info,
	warning,
	error,
	critical
};

class no_copyble
{
public:
	no_copyble() = default;
	no_copyble(const no_copyble&) = delete;
	no_copyble& operator=(const no_copyble&) = delete;
	no_copyble(no_copyble&&) = default;
	no_copyble& operator=(no_copyble&&) = default;

	virtual ~no_copyble() {}
};

class base_logger : public no_copyble
{
public:
	inline bool should_log(verbocity_level level) const { return m_level <= level; };
	inline void set_level(verbocity_level level) { m_level = level; }

	virtual void log(verbocity_level level, std::string&& message) = 0;

	template <typename ... Args>
	void log_common(verbocity_level level, const std::format_string<Args...> fmt, Args&& ... args)
	{
		if (!should_log(level))
		{
			return;
		}

		log(level, std::vformat(fmt.get(), std::make_format_args(args...)));
	}

protected:
	std::string make_formatted_msg(verbocity_level level, const std::string& message)
	{
		std::string message_with_verbocity = "";

		switch (level)
		{
		case verbocity_level::info:
			message_with_verbocity = " [INFO]: ";
			break;
		case verbocity_level::warning:
			message_with_verbocity = " [WARNING]: ";
			break;
		case verbocity_level::error:
			message_with_verbocity = " [ERROR]: ";
			break;
		case verbocity_level::critical:
			message_with_verbocity = " [CRITICAL]: ";
			break;
		default:
			break;
		}

		auto now_time = std::chrono::floor<std::chrono::milliseconds>(std::chrono::system_clock::now());
		std::string fmt_str = std::format("{:%Y-%m-%d %H:%M:%S}{}{}\n", now_time, message_with_verbocity, message);

		return fmt_str;
	}

private:
	verbocity_level m_level{ verbocity_level::info };
};


class conole_logger : public base_logger
{
	conole_logger(std::ostream& stream) : m_stream(stream) {}

public:
	static conole_logger& get_console_logger()
	{
		static conole_logger consolse_logger(std::cout);
		return consolse_logger;
	}
	

	void log(verbocity_level level, std::string&& message) override
	{
		m_stream << make_formatted_msg(level, message);
		m_stream.flush();
	}


private:
	std::ostream& m_stream;
};



class file_logger : public base_logger
{
	file_logger(std::ofstream& s) : m_stream(s)
	{
	}
	
	static std::string make_path()
	{
		static std::string log_d = "logs";

		static std::filesystem::path path;
		std::error_code ec;
		std::filesystem::create_directory(std::filesystem::current_path() / log_d, ec);
		if (ec)
		{
			path = std::filesystem::current_path() / "debug.txt";
			return path.string();
		}

		path = std::filesystem::current_path() / log_d / "debug.txt";
		return path.string();
	}

public:
	static file_logger& get_file_logger()
	{
		static std::string path = make_path();

	    static std::ofstream fout(path, std::ios::app);
	    static file_logger file_logg(fout);
	    return file_logg;
	}

	void log(verbocity_level level, std::string&& message) override
	{
		if (m_stream.is_open())
		{
			m_stream << make_formatted_msg(level, message);
			m_stream.flush();
		}
	}

private:
	std::ofstream& m_stream;

};

template <verbocity_level T>
concept IsValidVerbocityLevel = (T == verbocity_level::critical || T == verbocity_level::error || T == verbocity_level::warning || T == verbocity_level::info);


#define LOG_NET(level, ...)																	\
do {																						\
	static_assert(IsValidVerbocityLevel<verbocity_level::level>, "its not valid category");	\
	conole_logger::get_console_logger().log_common(verbocity_level::level, __VA_ARGS__);	\
	file_logger::get_file_logger().log_common(verbocity_level::level, __VA_ARGS__);			\
} while (0)					

