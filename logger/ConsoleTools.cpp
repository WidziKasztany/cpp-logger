
/*\
 * Library of Console Tools (now primarily color tools) for Windows
 * Made by Lesz3k (WidziKasztany)
 *
 * Do whatever you want with it
\*/

#pragma once
#include "ConsoleTools.h"

#include <Windows.h>

namespace ConsoleTools {

	Color colorToLight(Color color) {
		if ((int)color < 8) return (Color)((int)color + 8);
		return color;
	}

	Color colorToDark(Color color) {
		if ((int)color >= 8) return (Color)((int)color - 8);
		return color;
	}

	int __CONSOLE_CURRENT_FOREGROUND = -1;
	int __CONSOLE_CURRENT_BACKGROUND = -1;

	void setConsoleColor(unsigned char color) {
		int foreground = color & 0x0F;
		int background = (color & 0xF0) >> 4;

		if (foreground != __CONSOLE_CURRENT_FOREGROUND || background != __CONSOLE_CURRENT_BACKGROUND) {
			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
		}

		__CONSOLE_CURRENT_FOREGROUND = foreground;
		__CONSOLE_CURRENT_BACKGROUND = background;
	}
	void setConsoleColor(Color fg, Color bg) {
		setConsoleColor((int)fg + ((int)bg << 4));
	}

	void setConsoleForegroundColor(Color color) {
		setConsoleColor(color, (Color)(__CONSOLE_CURRENT_BACKGROUND != -1 ? __CONSOLE_CURRENT_BACKGROUND : (int)Color::BLACK));
	}
	void setConsoleBackgroundColor(Color color) {
		setConsoleColor((Color)(__CONSOLE_CURRENT_FOREGROUND != -1 ? __CONSOLE_CURRENT_FOREGROUND : (int)Color::GRAY), color);
	}

	void setConsoleForegroundColorDark() {
		setConsoleForegroundColor(colorToDark((Color)(__CONSOLE_CURRENT_FOREGROUND != -1 ? __CONSOLE_CURRENT_FOREGROUND : (int)Color::GRAY)));
	}
	void setConsoleForegroundColorLight() {
		setConsoleForegroundColor(colorToLight((Color)(__CONSOLE_CURRENT_FOREGROUND != -1 ? __CONSOLE_CURRENT_FOREGROUND : (int)Color::GRAY)));
	}

	void setConsoleBackgroundColorDark() {
		setConsoleBackgroundColor(colorToDark((Color)(__CONSOLE_CURRENT_BACKGROUND != -1 ? __CONSOLE_CURRENT_BACKGROUND : (int)Color::BLACK)));
	}
	void setConsoleBackgroundColorLight() {
		setConsoleBackgroundColor(colorToLight((Color)(__CONSOLE_CURRENT_BACKGROUND != -1 ? __CONSOLE_CURRENT_BACKGROUND : (int)Color::BLACK)));
	}

	Color getBackgroundColor() {
		return (Color)(__CONSOLE_CURRENT_BACKGROUND != -1 ? __CONSOLE_CURRENT_BACKGROUND : (int)Color::BLACK);
	}
	Color getForegroundColor() {
		return (Color)(__CONSOLE_CURRENT_FOREGROUND != -1 ? __CONSOLE_CURRENT_FOREGROUND : (int)Color::GRAY);
	}

	// AI
	int getConsoleWidth() {
		// Get the standard output handle
		HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

		// Structure to hold the console information
		CONSOLE_SCREEN_BUFFER_INFO csbi;

		if (GetConsoleScreenBufferInfo(hConsole, &csbi)) {
			// The width of the visible console window is calculated as:
			// csbi.srWindow.Right - csbi.srWindow.Left + 1
			return csbi.srWindow.Right - csbi.srWindow.Left + 1;
		}
		else {
			// Handle error (e.g., if running without a console)
			return 80; // Default to 80 columns on failure
		}
	}
}
