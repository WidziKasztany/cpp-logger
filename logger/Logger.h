
/*\
 * Library for easily logging stuff into console with different
 * levels of error (such as INFO or SEVERE), optional categories and
 * colors in the console with some basic enum and number highlighting.
 * Made by Lesz3k (WidziKasztany)
 *
 * Do whatever you want with it
\*/

#pragma once

#include <functional>
#include <vector>
#include <string>
#include <iostream>
#include <sstream>

#include "ConsoleTools.h"

enum class LogLevel : int {
	_SEVERE = 4, 
	_ERROR = 3, 
	_WARN = 2, 
	_INFO = 1, 
	_UNKNOWN = 0
};

class Logger;

class LogStream {
private:

	std::string category = "";
	LogLevel level = LogLevel::_UNKNOWN;
	Logger* logger = nullptr;

	std::stringstream stream;

public:

	static struct End {};

	LogStream(const std::string& _category, LogLevel _level, Logger* _logger) :
		category(_category), level(_level), logger(_logger) {
	}

	// Closes the stream and sends the log message into the logger, although
	// the stream still can be 'reopened' later by sending more messages.
	void close();

	~LogStream();

	template<typename T>
	LogStream& operator<<(const T& data) {
		stream << data;
		return *this;
	}

	// Different Manipulators
	LogStream& operator<<(std::ostream& (*manip)(std::ostream&)) {
		manip(stream);
		return *this;
	}

	LogStream& operator<<(const LogStream::End&) {
		close();
		return *this;
	}

	LogStream& operator<<(LogLevel level) {
		this->level = level;
		return *this;
	}

};

struct LogMessageEvent {
	std::string source;
	LogLevel level = LogLevel::_UNKNOWN;
	std::string message;

	// Helper variables:
	bool hideTags = false; // Hide [OpenGL][SEVERE] tags
};

class Logger {
private:

	std::vector<std::function<void(LogMessageEvent& event)>> messageEventCallbacks;
	LogLevel debugBreakMinLevel = (LogLevel)1000;

public:

	// Registers callback that fires whenever some message is logged
	void registerCallback(std::function<void(LogMessageEvent& event)> callback);

	// Make logs show in console... with colors...?
	void registerConsoleOutputCallback(bool colors = true);

	// Log something
	// INFO: If message is splitted into multiple lines, then the callback is fired multiple times for each line
	void log(const std::string& source, LogLevel level, const std::string& message);
	void log(LogLevel level, const std::string& message);
	void log(const std::string& message);

	// Returns global Logger
	static Logger& get() {
		static Logger logger;
		return logger;
	}

	// Sets minimum level for debug break to be triggered
	void setDebugBreakMinLevel(LogLevel level);
	
	// Returns stream that you can send data into, just like std::stringstream or std::cout!
	LogStream stream(const std::string& source, LogLevel level) {
		return LogStream(source, level, this);
	}

	inline LogStream stream(const std::string& source) { return stream(source, LogLevel::_INFO); }
	inline LogStream stream(LogLevel level) { return stream("", level); }

	// Always send this to your LogStream at the end!
	static LogStream::End end() { return LogStream::End{}; }

};

