
/*\
 * Library of Console Tools (now primarily color tools) for Windows
 * Made by Lesz3k (WidziKasztany)
 * 
 * Do whatever you want with it
\*/

#pragma once

namespace ConsoleTools {
	enum class Color {
		BLACK = 0,
		DARK_BLUE = 1,
		DARK_GREEN = 2,
		DARK_AQUA = 3,
		DARK_RED = 4,
		DARK_PURPLE = 5,
		GOLD = 6,
		GRAY = 7,
		DARK_GRAY = 8,
		BLUE = 9,
		GREEN = 10,
		AQUA = 11,
		RED = 12,
		LIGHT_PURPLE = 13,
		YELLOW = 14,
		WHITE = 15,
	};

	Color colorToLight(Color color);
	Color colorToDark(Color color);

	void setConsoleColor(unsigned char color);
	void setConsoleColor(Color fg, Color bg);

	void setConsoleForegroundColor(Color color);
	void setConsoleBackgroundColor(Color color);

	void setConsoleForegroundColorDark();
	void setConsoleForegroundColorLight();

	void setConsoleBackgroundColorDark();
	void setConsoleBackgroundColorLight();

	Color getBackgroundColor();
	Color getForegroundColor();

	int getConsoleWidth();
}
