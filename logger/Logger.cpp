
/*\
 * Library for easily logging stuff into console with different
 * levels of error (such as INFO or SEVERE), optional categories and
 * colors in the console with some basic enum and number highlighting.
 * Made by Lesz3k (WidziKasztany)
 *
 * Do whatever you want with it
\*/

#include "Logger.h"

void Logger::registerCallback(std::function<void(LogMessageEvent& event)> callback) {
	messageEventCallbacks.push_back(callback);
}

void Logger::registerConsoleOutputCallback(bool colors) {
	// Its here so it both colored and not colored version use the same variable
	static int biggestPrefix = 0;

	// Kind of faster logging (no formatting)
	if (!colors) {\
		registerCallback([&](LogMessageEvent& event) {
			int currentPrefixWidth = 0;

			if (event.source != "" && !event.hideTags) {
				currentPrefixWidth += event.source.length() + 2;

				std::cout << "[";
				std::cout << event.source;
				std::cout << "]";
			}
			{

				// Calculate and add Prefix Width
				{
					if (event.level == LogLevel::_INFO) currentPrefixWidth += 4;
					else if (event.level == LogLevel::_WARN) currentPrefixWidth += 4;
					else if (event.level == LogLevel::_ERROR) currentPrefixWidth += 5;
					else if (event.level == LogLevel::_SEVERE) currentPrefixWidth += 6;
					else if (event.level == LogLevel::_UNKNOWN) currentPrefixWidth += 7;

					currentPrefixWidth += 2;

					if (biggestPrefix < currentPrefixWidth)
						biggestPrefix = currentPrefixWidth;

					for (int i = 0; i < biggestPrefix - (event.hideTags ? 0 : currentPrefixWidth); i++) {
						std::cout << ".";
					}
				}

				if (!event.hideTags) {
					std::cout << "[";


					if (event.level == LogLevel::_UNKNOWN) std::cout << "UNKNOWN";
					else if (event.level == LogLevel::_INFO) std::cout << "INFO";
					else if (event.level == LogLevel::_WARN) std::cout << "WARN";
					else if (event.level == LogLevel::_ERROR) std::cout << "ERROR";
					else if (event.level == LogLevel::_SEVERE) std::cout << "SEVERE";

					std::cout << "]";
				}

			}
			{
				// Warp text when it reaches end of line
				// Split message by space (or other chars and include that character in the list)
				std::vector<std::string> splittedMessage;

				{
					std::string current = "";
					for (int i = 0; i < event.message.length(); i++) {
						char c = event.message[i];

						if (c == '(' || c == ')' || c == ':' || c == '[' || c == ']' || c == '.' || c == ',' || c == '{' || c == '}' ||
							c == '\\' || c == '/' || c == ' ' || c == '<' || c == '>') {
							splittedMessage.push_back(current);

							current = "";
							current += c;
							splittedMessage.push_back(current);

							current = "";
						}
						else {
							current += event.message[i];
						}
					}
					splittedMessage.push_back(current);
				}

				// Print

				std::cout << ": ";

				int avalSpace = ConsoleTools::getConsoleWidth() - biggestPrefix - 2;
				int spaceTaken = 0;

				for (auto& part : splittedMessage) {

					spaceTaken += part.length();
					if (spaceTaken > avalSpace) {
						spaceTaken = part.length();

						std::cout << "\n";

						for (int i = 0; i < biggestPrefix; i++)
							std::cout << ".";

						std::cout << ". ";
					}

					std::cout << part;
				}
			}

			std::cout << std::endl;
		});
	}

	// Really slow formatting, but compared to speed of printing stuff to console it shouldn't be an issue
	else {
		registerCallback([&](LogMessageEvent& event) {
			ConsoleTools::Color originalColorFG = ConsoleTools::getForegroundColor();
			ConsoleTools::Color originalColorBG = ConsoleTools::getBackgroundColor();

			int currentPrefixWidth = 0;

			if (event.source != "" && !event.hideTags) {
				currentPrefixWidth += event.source.length() + 2;

				unsigned char hash = 0;
				for (int i = 0; i < event.source.length(); i++) {
					hash = (hash * 31) ^ hash;
					hash ^= event.source[i] ^ 0b10110101 ^ i;
				}
				ConsoleTools::Color color = (ConsoleTools::Color)((hash % 7) + 1); // Exclude black color

				ConsoleTools::setConsoleForegroundColor(ConsoleTools::colorToDark(color));
				std::cout << "[";
				ConsoleTools::setConsoleForegroundColor(ConsoleTools::colorToLight(color));
				std::cout << event.source;
				ConsoleTools::setConsoleForegroundColor(ConsoleTools::colorToDark(color));
				std::cout << "]";
			}
			ConsoleTools::Color dotPaddingColor = ConsoleTools::Color::DARK_GRAY;
			{
				ConsoleTools::Color lightColor = ConsoleTools::Color::GRAY;
				ConsoleTools::Color darkColor = ConsoleTools::Color::DARK_GRAY;
				ConsoleTools::Color backgroundColor = ConsoleTools::getBackgroundColor();

				if (event.level == LogLevel::_WARN) {
					lightColor = ConsoleTools::Color::YELLOW;
					darkColor = ConsoleTools::Color::GOLD;
				}
				else if (event.level == LogLevel::_ERROR) {
					lightColor = ConsoleTools::Color::RED;
					darkColor = ConsoleTools::Color::DARK_RED;
				}
				else if (event.level == LogLevel::_SEVERE) {
					lightColor = ConsoleTools::Color::WHITE;
					darkColor = ConsoleTools::Color::GRAY;
					backgroundColor = ConsoleTools::Color::DARK_RED;
				}


				ConsoleTools::setConsoleForegroundColor(darkColor);
				dotPaddingColor = darkColor;
				if (event.level == LogLevel::_SEVERE) {
					ConsoleTools::setConsoleForegroundColor(ConsoleTools::Color::DARK_RED);
					dotPaddingColor = ConsoleTools::Color::DARK_RED;
				}

				// Calculate and add Prefix Width
				{
					if (event.level == LogLevel::_INFO) currentPrefixWidth += 4;
					else if (event.level == LogLevel::_WARN) currentPrefixWidth += 4;
					else if (event.level == LogLevel::_ERROR) currentPrefixWidth += 5;
					else if (event.level == LogLevel::_SEVERE) currentPrefixWidth += 6;
					else if (event.level == LogLevel::_UNKNOWN) currentPrefixWidth += 7;

					currentPrefixWidth += 2;

					if (biggestPrefix < currentPrefixWidth)
						biggestPrefix = currentPrefixWidth;

					for (int i = 0; i < biggestPrefix - (event.hideTags ? 0 : currentPrefixWidth); i++) {
						std::cout << ".";
					}
				}

				if (!event.hideTags) {
					ConsoleTools::setConsoleForegroundColor(darkColor);
					ConsoleTools::setConsoleBackgroundColor(backgroundColor);
					std::cout << "[";

					ConsoleTools::setConsoleForegroundColor(lightColor);

					if (event.level == LogLevel::_UNKNOWN) std::cout << "UNKNOWN";
					else if (event.level == LogLevel::_INFO) std::cout << "INFO";
					else if (event.level == LogLevel::_WARN) std::cout << "WARN";
					else if (event.level == LogLevel::_ERROR) std::cout << "ERROR";
					else if (event.level == LogLevel::_SEVERE) std::cout << "SEVERE";

					ConsoleTools::setConsoleForegroundColor(darkColor);
					std::cout << "]";
				}

				ConsoleTools::setConsoleBackgroundColor(originalColorBG);
			}
			{
				ConsoleTools::Color lightColor = ConsoleTools::Color::GRAY;
				ConsoleTools::Color darkColor = ConsoleTools::Color::DARK_GRAY;

				ConsoleTools::Color enumColor = ConsoleTools::Color::WHITE;
				ConsoleTools::Color numberColor = ConsoleTools::Color::AQUA;

				if (event.level == LogLevel::_WARN) {
					lightColor = ConsoleTools::Color::YELLOW;
					darkColor = ConsoleTools::Color::GOLD;
				}
				else if (event.level == LogLevel::_ERROR || event.level == LogLevel::_SEVERE) {
					lightColor = ConsoleTools::Color::RED;
					darkColor = ConsoleTools::Color::DARK_RED;
					enumColor = ConsoleTools::Color::GOLD;
					numberColor = ConsoleTools::Color::BLUE;
				}

				ConsoleTools::setConsoleForegroundColor(darkColor);

				// Custom coloring for certain parts of message:

				// Split message by space (or other chars)
				std::vector<std::string> splittedMessage;

				{
					std::string current = "";
					for (int i = 0; i < event.message.length(); i++) {
						char c = event.message[i];

						if (c == '(' || c == ')' || c == ':' || c == '[' || c == ']' || c == '.' || c == ',' || c == '{' || c == '}' ||
							c == '\\' || c == '/' || c == ' ' || c == '<' || c == '>') {
							splittedMessage.push_back(current);

							current = "";
							current += c;
							splittedMessage.push_back(current);

							current = "";
						}
						else {
							current += event.message[i];
						}
					}
					splittedMessage.push_back(current);
				}

				// Categorize message parts
				enum class MessagePartType {
					MESSAGE, ENUM, NUMBER, HEX
				};

				struct MessagePart {
					std::string part;
					MessagePartType type = MessagePartType::MESSAGE;
				};

				std::vector<MessagePart> parts;

				for (auto& str : splittedMessage) {
					MessagePart p;
					p.part = str;

					bool isNumber = true;
					for (int i = 0; i < str.length(); i++) {
						if (str[i] < '0' || str[i] > '9') {
							isNumber = false;
							break;
						}
					}

					bool isHex = true;
					if (str.find("0x") != 0) isHex = false;
					else {
						for (int i = 2; i < str.length(); i++) {
							if (!((str[i] >= '0' && str[i] <= '9') || (str[i] >= 'a' && str[i] <= 'f'))) {
								isHex = false;
								break;
							}
						}
					}

					bool isEnum = true;
					for (int i = 0; i < str.length(); i++) {
						if (!(str[i] == '_' || (str[i] >= 'A' && str[i] <= 'Z'))) {
							isEnum = false;
							break;
						}
					}

					if (isNumber)
						p.type = MessagePartType::NUMBER;
					if (isHex)
						p.type = MessagePartType::HEX;
					if (isEnum)
						p.type = MessagePartType::ENUM;

					parts.push_back(p);
				}

				// Print

				ConsoleTools::setConsoleForegroundColor(darkColor);
				std::cout << ": ";

				int avalSpace = ConsoleTools::getConsoleWidth() - biggestPrefix - 2;
				int spaceTaken = 0;

				for (auto& part : parts) {

					spaceTaken += part.part.length();
					if (spaceTaken > avalSpace) {
						spaceTaken = part.part.length();

						std::cout << "\n";

						ConsoleTools::setConsoleForegroundColor(dotPaddingColor);
						for (int i = 0; i < biggestPrefix; i++)
							std::cout << ".";

						std::cout << ". ";
					}

					if (part.type == MessagePartType::MESSAGE) {
						for (int i = 0; i < part.part.length(); i++) {
							char c = part.part[i];

							if (c == '(' || c == ')' || c == ':' || c == '[' || c == ']' || c == '.' || c == ',' || c == '{' || c == '}' ||
								c == '\\' || c == '/' || c == '<' || c == '>')
								ConsoleTools::setConsoleForegroundColor(darkColor);
							else
								ConsoleTools::setConsoleForegroundColor(lightColor);

							std::cout << c;
						}
					}
					else if (part.type == MessagePartType::ENUM) {
						ConsoleTools::setConsoleForegroundColor(enumColor);
						std::cout << part.part;
					}
					else if (part.type == MessagePartType::NUMBER || part.type == MessagePartType::HEX) {
						ConsoleTools::setConsoleForegroundColor(numberColor);
						std::cout << part.part;
					}
				}
			}

			ConsoleTools::setConsoleColor(originalColorFG, originalColorBG);
			std::cout << std::endl;
		});
	}
}

void Logger::log(const std::string& source, LogLevel level, const std::string& message) {
	std::vector<std::string> messages;
	std::string current = "";

	for (int i = 0; i < message.length(); i++) {
		if (message[i] == '\n') {
			messages.push_back(current);
			current = "";
		}
		else {
			current += message[i];
		}
	}
	messages.push_back(current);

	for (int i = 0; i < messages.size(); i++) {
		LogMessageEvent event;

		event.source = source;
		event.level = level;
		event.message = messages[i];
		event.hideTags = i != 0;

		for (auto& cb : messageEventCallbacks) {
			cb(event);
		}
	}

	if (level >= debugBreakMinLevel) {
#ifdef _MSC_VER
#ifdef _DEBUG
		__debugbreak();
#endif
#endif
	}
}
void Logger::log(LogLevel level, const std::string& message) {
	log("", level, message);
}
void Logger::log(const std::string& message) {
		log("", LogLevel::_INFO, message);
}

void Logger::setDebugBreakMinLevel(LogLevel level) {
	debugBreakMinLevel = level;
}


void LogStream::close() {
	if (logger != nullptr) {
		std::string message = stream.str();
		if (message.length() != 0) {
			logger->log(category, level, message);
			stream = std::stringstream();
		}
	}
}

LogStream::~LogStream() {
	if (logger != nullptr && stream.str().length() != 0) {
		static bool warned = false;
		if (!warned) {
			logger->log("Logger", LogLevel::_WARN, "LogStream wasn't closed! Always close streams, or your logs might get printed/saved in the wrong order, wrong dates or they won't arrive at all!");
			warned = true;
		}
		close();
	}
}