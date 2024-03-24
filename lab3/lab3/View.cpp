#define _CRT_SECURE_NO_WARNINGS
#include "View.hpp"

View::View() {
	max_x_ = view_adapter_.getMaxX();
	max_y_ = view_adapter_.getMaxY();
	max_line_on_screen = max_y_ - 1;
	line_on_screen = 0;

	line_len_ = new int[max_line_on_screen];
	line_idx_ = new int[max_line_on_screen];
}
// отобрадение строк в cmd (определяет, нужно ли дробить строки или нет)
void View::display(MystringT text,
	int screenIdx,
	const Cursor& cursor,
	WorkingMode mode,
	int currentLine,
	int total,
	Command& com,
	bool cmd,
	const MyString& cmdLine) {
	line_on_screen = 0;
	view_adapter_.cleanScreen();
	int i = 0;
	for (auto line = text.begin() + screenIdx; i < max_y_ - 1 && line != text.end(); line++, i++, line_on_screen++) {
		int lineSize = line->size();
		line_idx_[line_on_screen] = i;
		if (lineSize < max_x_) {
			if (com.comd->get()) {
				char lines[32];
				_itoa(line_on_screen, lines, 10);
				MyString a = MyString(lines) + " ";
				line->insert(0, a.c_str());
			}
			view_adapter_.print(line->c_str());
			line_len_[i] = lineSize;
		}
		else {//Для того, чтобы был перенос строки при очень длинной строке
			if (com.comd->get()) {
				char lines[32];
				_itoa(line_on_screen, lines, 10);
				line->insert(0, lines);
			}
			for (int pos = 0; pos < lineSize; pos += max_x_, i++) {
				MyString line__ = line->substr(pos, (max_x_ < (lineSize - pos)) ? (max_x_) : (lineSize - pos));
				view_adapter_.print(line__.c_str());
				line_len_[i] = line__.size();
			}
			i--;
			
		}
		view_adapter_.print("\n");
	}
	if (cmd) {// Тут проверка на то, нужно ли выводить команду в консоль.
		if (mode == WorkingMode::COMMAND) {
			//com.comd->Execute
			printCmdLine("CMD mode", cmdLine, currentLine + 1, total);//  currentLine + 1 чтобы не с 0 начинать счёт
		}
		else {
			printCmdLine("SEARCH mode", cmdLine, currentLine + 1, total);
		}
	}
	else {
		printModeLine(mode, currentLine + 1, total);
	}
	/*if (com.comd->get()) {
		int num = 1, copy=currentLine;
		while (currentLine > 0) {
			num += 1;
			copy /= 10;
		}
		view_adapter_.moveCursor(cursor, num);
	}*/
	//else {
		view_adapter_.moveCursor(cursor);
	//}
}
// вывод определенного формата строки при переключеннии режима
void View::printModeLine(WorkingMode mode, int currentLine, int total) {
	switch (mode) {
	case WorkingMode::NAVIGATION:
		view_adapter_.printFormatCmd("file: %s NAV mode line %d|%d",
			file_name_.c_str(),
			currentLine,
			total);
		break;
	case WorkingMode::COMMAND:
		view_adapter_.printFormatCmd("file: %s CMD mode line %d|%d >>",
			file_name_.c_str(),
			currentLine,
			total);
		break;
	case WorkingMode::FIND:
		view_adapter_.printFormatCmd("file: %s SEARCH mode line %d|%d >>",
			file_name_.c_str(),
			currentLine,
			total);
		break;
	case WorkingMode::WRITE:
		view_adapter_.printFormatCmd("file: %s WRITE mode line %d|%d",
			file_name_.c_str(),
			currentLine,
			total);
		break;
	}
}
// вывод длины всей строки в панели навигации
int View::curLineLen(int idx) const {
	if (line_len_ != nullptr) {
		return line_len_[idx];
	}
	else {
		return -1;
	}
}
// корректная отрисовка на следующую строку (смещение по строкам вывода одинаковое)
int View::curLineIdx(int idx) const {
	if (line_len_ != nullptr) {
		return line_idx_[idx];
	}
	else {
		return -1;
	}
}


