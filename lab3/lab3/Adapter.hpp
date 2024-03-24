#ifndef ADAPTER_H
#define ADAPTER_H

// Здесь поместите объявления классов, функций и других элементов вашего Adapter
#pragma comment(lib, "lib/pdcurses.lib")
#include "include/curses.h"
#include "Cursor.hpp"

class Adapter
{
public:
	auto getMaxX() const
	{
		return max_x_;
	}

	auto getMaxY() const
	{
		return max_y_;
	}

	Adapter();

	~Adapter()
	{
		endwin();
	}

	void cleanScreen()
	{
		clear();
	}

	void print(const char *str)
	{
		printw("%s", str);
	}

	void printFormatCmd(const char *format, const char *modeLine, int curLine, int total);

	void printFormatEnterCmd(const char *format,
							 const char *fileName,
							 const char *modeLine,
							 int curLine,
							 int total,
							 const char *userWrite);

	void printBarMsg(const char *format, const char *msg);

	void moveCursor(const Cursor &cursor) const
	{
		move(cursor.get_y(), cursor.get_x());
	}

	void moveCursor(const Cursor &cursor, int num) const
	{
		move(cursor.get_y(), cursor.get_x() + num);
	}

private:
	int max_x_ = 0;
	int max_y_ = 0;
};

#endif // ADAPTER_H