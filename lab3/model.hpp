#ifndef MODEL_H
#define MODEL_H

// Здесь поместите объявления классов, функций и других элементов вашего Model

#include "cursor.hpp"
#include "view.hpp"
#include <fstream>
#include <experimental/filesystem>

class Model
{
public:
	Model();
	void openFile(const char *fileName);
	bool checkChanges(bool success = false);
	void parseMystring();
	void resetFileContent();
	int wordUnderTheCursor();
	void deleteWord();
	void copyWord();
	void showFileContent();
	void printHelp();
	void changeMode(WorkingMode newMode);
	WorkingMode currentMode() const;
	void clearLine();
	void deleteChar(bool back = false);
	// navigation buttons
	void moveCursorRight();
	void moveCursorLeft();
	void moveCursorUp();
	void moveCursorDown();
	void moveCursorFirstPage(int fidx = 0); // gg Moves the cursor to the first page of the text.
	void moveCursorLastPage();				// G Moves the cursor to the last page of the text.
	void pageUp();
	void pageDown();
	// navigation commands buttons;
	void moveCursorStartLine(); //^
	void moveCursorEndLine();	// $
	void moveCursorTteotw();	// w
	void moveCursorTtbotw();	// b
	void goToNLine(int lineNum);
	int shiftCount();
	void cutLine();
	void copyLine(); // y
	void pasteLine();
	void cmdModeProc(MyString userWrite = "");
	void insert(int ch);
	Model &operator=(const Model &model) = default;
	~Model() = default;
	void currentOpenFile(const char *fileName);
	void searchUp(MyString findStr, int len = 0);
	void searchDown(MyString findStr, int len = 0);
	void reUp();
	void reDown();
	void writeToFile(MyString fname = "", bool close = false);
	void removeZeroLine();
	bool repl_ = false;
	void replacing(bool value)
	{
		repl_ = value;
	}
	void setCommand(Command cmd);
	Command getCommand();
	Command cmd;
	ShowLine ff;

private:
	MyString copied_line_ = "";
	MyString find_string_ = "";
	bool is_edit_ = false;
	Cursor cursor_;
	MyString file_name_;

	MyString file_content_;

	MystringT screen_content_;
	MystringT buf_;
	int file_idx_ = 0, screen_idx_ = 0;
	int last_find_x_ = 0, last_find_y_ = 0;

	int total_ = 0;
	View screen_;
	WorkingMode mode_{WorkingMode::NAVIGATION};
};
#endif // MODEL_H