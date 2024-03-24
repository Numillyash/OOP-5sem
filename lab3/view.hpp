#ifndef VIEW_H
#define VIEW_H

// Здесь поместите объявления классов, функций и других элементов вашего View

#include "MyString.hpp"
#include "adapter.hpp"
#include <vector>
#include <algorithm>
#include "Command.hpp"

enum class WorkingMode
{
	NAVIGATION = 0,
	WRITE,
	COMMAND,
	FIND
};
using MystringT = std::vector<MyString>;

class View
{
public:
	int getMaxX() const
	{
		return max_x_;
	}

	int getMaxY() const
	{
		return max_y_;
	}

	int getMaxLineOnScreen() const
	{
		return max_line_on_screen;
	}

	int getCountLineOnScreen() const
	{
		return line_on_screen;
	}

	View();

	~View() = default;

	void display(MystringT text, int screenIdx, const Cursor &cursor, WorkingMode mode, int currentLine, int total, Command &com,
				 bool cmd = false, const MyString &cmdLine = "");

	void printCmdLine(const char *modeName, MyString cmd, int currentLine, int total)
	{
		view_adapter_.printFormatEnterCmd("file: %s %s line %d|%d >>%s",
										  file_name_.c_str(),
										  modeName,
										  currentLine,
										  total,
										  cmd.c_str());
	}

	void printMsg(const char *msg)
	{
		view_adapter_.printBarMsg("%s", msg);
	}

	void printModeLine(WorkingMode mode, int currentLine, int total);

	void curOpenFile(const char *fileName)
	{
		file_name_ = fileName;
	}

	void moveCursor(const Cursor &cursor)
	{
		view_adapter_.moveCursor(cursor);
	}

	int curLineLen(int idx) const;

	int curLineIdx(int idx) const;

private:
	MyString file_name_ = "";
	Adapter view_adapter_;
	int *line_len_ = nullptr;
	int *line_idx_ = nullptr;
	int max_x_ = 0, max_y_ = 0, max_line_on_screen = 0, line_on_screen = 0;
};

#endif // VIEW_H