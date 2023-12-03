#include "Adapter.hpp"
// инициализация экрана, размер окна и пр.
NcursAdapter::NcursAdapter() {
	initscr(); /* Start curses mode 		  */
	start_color();
	noecho();
	cbreak();
	getmaxyx(stdscr, max_y_, max_x_); // получаем размер окна типа
	keypad(stdscr, true);
}
// вывод различных характеристик (расположение в строкек, на какой линии)
void NcursAdapter::printFormatCmd(const char* format, const char* modeLine, int curLine, int total) {
	mvprintw(max_y_ - 1, 0, format, modeLine, curLine, total);
	clrtoeol();
}

void NcursAdapter::printFormatEnterCmd(const char* format, const char* fileName, const char* modeLine, int curLine, int total, const char* userWrite) {
	mvprintw(max_y_ - 1, 0, format, fileName, modeLine, curLine, total, userWrite);
	clrtoeol();
}

void NcursAdapter::printBarMsg(const char* format, const char* msg) {
	mvprintw(max_y_ - 1, 0, format, msg);
	clrtoeol(); // чтобы ничего не высвечивалось больше
}
