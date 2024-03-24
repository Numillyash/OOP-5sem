#include "Model.hpp"

Model::Model()
{
	screen_content_.clear();
	Command nn(&(this->ff));
	this->cmd = nn;
	int __ = 0;
}
// ����� ��� ����������
WorkingMode Model::currentMode() const
{
	return mode_;
}
// ������ ������� � ��������� ������
void Model::cmdModeProc(MyString userWrite)
{
	screen_.display(screen_content_, screen_idx_, cursor_, currentMode(), file_idx_, total_, cmd, true, userWrite);
}
// ����������� ����� �� ��������� ���� ��� ���
bool Model::checkChanges(bool success)
{
	if (!success && is_edit_)
	{
		cmdModeProc("file was edited. type \"q!\" to quit without saving\n");
		return false;
	}
	screen_.~View();
	return true;
}
// ����� ����� ����� ��� ��������, ������������ ��� ����������� �����
int Model::wordUnderTheCursor()
{
	int cur_x = cursor_.get_x();
	if (cur_x && screen_content_[file_idx_][cur_x - 1] != ' ')
	{
		moveCursorTtbotw();
	}
	cur_x = cursor_.get_x();
	int end_pos = screen_content_[file_idx_].find(" ", cur_x);
	int word_len = 0;
	if (end_pos == -1)
	{
		for (int i = cur_x; i < (int)screen_content_[file_idx_].size(); i++)
		{
			if (!isalpha(screen_content_[file_idx_][i]))
			{
				break;
			}
			word_len++;
		}
	}
	else
	{
		word_len = end_pos - cur_x;
	}
	return word_len;
}

void Model::deleteWord()
{
	int word_len = wordUnderTheCursor();
	screen_content_[file_idx_].erase(cursor_.get_x(), word_len + 1);
}

void Model::copyWord()
{
	int word_len = wordUnderTheCursor();
	copied_line_ = MyString(screen_content_[file_idx_].substr(cursor_.get_x(), word_len));
}
// ���������� ����� ����������
void Model::showFileContent()
{
	screen_.display(screen_content_, screen_idx_, cursor_, currentMode(), file_idx_, total_, cmd);
}
// �������� ����� ��� ����� ������� � ��������� "yy"
void Model::clearLine()
{
	is_edit_ = true;
	moveCursorStartLine();
	screen_content_[file_idx_].erase(0, screen_content_[file_idx_].size());
}
// �������� ����� �� ��� ����� �������
void Model::deleteChar(bool back)
{
	is_edit_ = true;
	int cur_x = cursor_.get_x();
	if (screen_content_[file_idx_].size())
	{
		if (!back)
		{
			screen_content_[file_idx_].erase(cur_x, 1);
		}
		else if (cur_x)
		{
			screen_content_[file_idx_].erase(cur_x - 1, 1);
			moveCursorLeft();
		}
	}
}

void Model::copyLine()
{
	copied_line_ = screen_content_[file_idx_];
}

void Model::pasteLine()
{
	if (copied_line_ != "")
	{
		for (int i = 0; i < (int)copied_line_.size(); i++)
		{
			insert(copied_line_[i]);
		}
	}
}
// �������� �����
void Model::cutLine()
{
	copyLine();
	clearLine();
	is_edit_ = true;
}
// �������� ������
void Model::insert(int ch)
{
	is_edit_ = true;
	if (isprint(ch))
	{
		int cur_y = cursor_.get_y(), cur_line_idx = screen_.curLineIdx(file_idx_ - screen_idx_);
		int shift = cur_y - cur_line_idx;
		if (repl_)
		{
			if (cursor_.get_x() + screen_.getMaxX() * shift >= screen_content_[file_idx_].size())
			{
				screen_content_[file_idx_].append(MyString(1, static_cast<char>(ch)).c_str());
			}
			else
			{
				screen_content_[file_idx_].replace(cursor_.get_x() + screen_.getMaxX() * shift,
												   1,
												   MyString(1, static_cast<char>(ch)).c_str());
			}
		}
		else
		{
			screen_content_[file_idx_].insert(cursor_.get_x() + screen_.getMaxX() * shift, 1, static_cast<char>(ch));
		}

		showFileContent();
		moveCursorRight();
	}
	else if (ch == '\n')
	{
		MyString new_line = screen_content_[file_idx_].substr(cursor_.get_x());
		screen_content_[file_idx_].erase(cursor_.get_x(), new_line.size());
		screen_content_.insert(screen_content_.begin() + file_idx_ + 1, new_line);
		total_++;
		moveCursorRight();
	}
}

/*navigation buttons */

// ���������� ����� ������� ������ �� ����� ������ ���  ������ ��������� � ������������ ������
int Model::shiftCount()
{
	int shift = 0, i = screen_idx_, max_x = screen_.getMaxX();
	for (auto line = screen_content_.begin() + screen_idx_; i < file_idx_; line++, i++)
	{
		shift += 1 + (int)(line->size() / max_x);
	}
	return shift;
}
// ��������� �������� ������
void Model::moveCursorRight()
{
	int new_x = cursor_.get_x(), new_y = cursor_.get_y();
	int line_size = screen_content_[file_idx_].size();
	int screen_line_size = screen_.curLineLen(new_y);

	if (new_x + 1 > screen_line_size)
	{
		if (screen_line_size != (line_size % screen_.getMaxX()))
		{
			new_y++;
			new_x = 0;
		}
	}
	else
	{
		new_x++;
	}

	cursor_.set_pos(new_x, new_y);
}

void Model::moveCursorLeft()
{
	int new_x = cursor_.get_x(), new_y = cursor_.get_y();
	int line_size = screen_content_[file_idx_].size();
	int screen_line_size = screen_.curLineLen(new_y);

	if (screen_line_size < line_size)
	{
		if (new_x)
		{
			new_x--;
		}
		else if (new_y)
		{
			new_y--;
			new_x = screen_.curLineLen(new_y) - 1;
		}
	}
	else if (new_x)
	{
		new_x--;
	}

	cursor_.set_pos(new_x, new_y);
}

void Model::moveCursorUp()
{
	int new_x = cursor_.get_x(), new_y = cursor_.get_y();
	int max_x = screen_.getMaxX();
	if (file_idx_)
	{
		int cur_line_idx = screen_.curLineIdx(file_idx_ - screen_idx_);
		file_idx_--;
		int next_line_size = screen_content_[file_idx_].size();
		int shift = new_y - cur_line_idx;
		if (screen_idx_ == file_idx_ + 1)
		{
			screen_idx_--;
		}
		else
		{
			new_y -= (1 + static_cast<int>(next_line_size / max_x) + shift);
		}
		if (next_line_size && new_x >= next_line_size)
		{
			new_x = next_line_size - 1;
		}
		else if (!next_line_size)
		{
			new_x = 0;
		}
		cursor_.set_pos(new_x % screen_.getMaxX(), new_y);
	}
}

void Model::moveCursorDown()
{
	int new_x = cursor_.get_x(), new_y = cursor_.get_y();
	int max_x = screen_.getMaxX(), max_y = screen_.getMaxY();

	if (file_idx_ + 1 < total_)
	{
		int cur_line_size = screen_content_[file_idx_].size();
		int cur_line_idx = screen_.curLineIdx(file_idx_ - screen_idx_);
		file_idx_++;
		int next_line_size = screen_content_[file_idx_].size();
		int shift = 1 + int(cur_line_size / max_x) - (new_y - cur_line_idx);
		new_y += shift;
		if (new_y >= max_y - 1)
		{
			screen_idx_ += (1 + static_cast<int>(next_line_size / max_x));
			new_y = shiftCount();
		}
		if (next_line_size && new_x >= next_line_size)
		{
			new_x = next_line_size - 1;
		}
		else if (!next_line_size)
		{
			new_x = 0;
		}
		cursor_.set_pos(new_x, new_y);
	}
}
// ��������� � ����� ������ ����� (��� ������� � ��������� gg)
void Model::moveCursorFirstPage(int fidx)
{
	screen_idx_ = fidx;
	file_idx_ = fidx;
	cursor_.set_pos(0, 0);
	showFileContent();
}
// ��������� � ����� ����� ����� (G)
void Model::moveCursorLastPage()
{
	if (total_ > screen_.getMaxLineOnScreen())
	{
		moveCursorFirstPage(total_ - screen_.getMaxLineOnScreen() + 1);
	}
	else
	{
		moveCursorFirstPage();
	}
}

void Model::pageUp()
{
	if (file_idx_ > screen_.getMaxY())
	{
		moveCursorFirstPage(file_idx_ - screen_.getMaxY() + 1);
	}
	else
	{
		moveCursorFirstPage();
	}
}

void Model::pageDown()
{
	if (file_idx_ + screen_.getMaxLineOnScreen() < total_)
	{
		moveCursorFirstPage(file_idx_ + screen_.getMaxLineOnScreen());
	}
	else
	{
		moveCursorLastPage();
	}
}

/*navigation command buttons*/
// ��������� �� ������ ������� (15G - ������� �� 15-�� �������)
void Model::goToNLine(int lineNum)
{
	if (lineNum > 0 && lineNum <= total_)
	{
		if ((lineNum - file_idx_) > 0)
		{
			while ((lineNum - file_idx_ - 1) > 0)
			{
				moveCursorDown();
			}
			moveCursorStartLine();
		}
		else
		{
			while ((lineNum - file_idx_) <= 0)
			{
				moveCursorUp();
			}
			moveCursorStartLine();
		}
	}
}

// �������� ������ � ����� �����
void Model::moveCursorTteotw()
{
	if (screen_content_[file_idx_][cursor_.get_x() + 1] == ' ')
	{
		moveCursorRight();
	}
	int new_pos = screen_content_[file_idx_].find(" ", cursor_.get_x() + 1);
	if (new_pos != -1)
	{
		while (new_pos - cursor_.get_x())
		{
			moveCursorRight();
		}
	}
}

// �������� ������ � ������ �����
void Model::moveCursorTtbotw()
{
	if (screen_content_[file_idx_][cursor_.get_x() - 1] == ' ')
	{
		moveCursorLeft();
	}
	for (int j = cursor_.get_x() - 1; screen_content_[file_idx_][j] != ' '; j--)
	{
		moveCursorLeft();
	}
}

void Model::moveCursorStartLine()
{
	int cur_line_idx = screen_.curLineIdx(file_idx_ - screen_idx_);
	cursor_.set_pos(0, cur_line_idx);
}

void Model::moveCursorEndLine()
{
	int cur_line_idx = screen_.curLineIdx(file_idx_ - screen_idx_);
	int cur_line_len = screen_content_[file_idx_].size();
	if (cur_line_len > screen_.getMaxX())
	{
		int new_y = cursor_.get_y() + (cursor_.get_y() - cur_line_idx + int(cur_line_len / screen_.getMaxX()));
		cursor_.set_pos(screen_.curLineLen(new_y) - 1, new_y);
	}
	else if (cur_line_len)
	{
		cursor_.set_pos(cur_line_len, cursor_.get_y());
	}
}

void Model::openFile(const char *fileName)
{
	if (!is_edit_)
	{
		currentOpenFile(fileName);
		std::ifstream input{fileName, std::ios::binary};

		if (input.is_open())
		{
			MyString tmp;
			auto size{std::experimental::filesystem::file_size(fileName)};
			auto buf{std::make_unique<char[]>(size + 1)};
			input.read(buf.get(), size);
			file_content_ = MyString(buf.get());
			parseMystring();
			input.close();
		}
		showFileContent();
	}
}
// ����������� ��� �����, ������� �������
void Model::currentOpenFile(const char *fileName)
{
	file_name_ = fileName;
	screen_.curOpenFile(fileName);
}
// ������ �������� �����
void Model::parseMystring()
{
	screen_content_.clear();
	int i = 0, flag = 0;
	while ((i = file_content_.find("\n", flag)) != -1)
	{
		screen_content_.emplace_back(file_content_.substr(flag, i - flag));
		flag = i + 1;
	}
	screen_content_.emplace_back(file_content_.substr(flag));
	total_ = screen_content_.size();
	file_idx_ = 0;
}
// ��� �������� ����� ���������� ��� ��������� � ����
void Model::writeToFile(MyString fname, bool close)
{
	if (fname == "")
	{
		fname = file_name_;
	}
	std::ofstream output{fname.c_str(), std::ios::binary};
	if (output.is_open())
	{
		for (auto &&line : screen_content_)
		{
			output << line << "\n";
		}
		output.close();
	}
	is_edit_ = false;
	if (close)
	{
		screen_content_.clear();
		buf_.clear();
		buf_.push_back("please, open file with command \"o <flle name>\". to quit press \"q\"");
		resetFileContent();
	}
}
// �������� ������ ������
void Model::removeZeroLine()
{
	MyString current_string = screen_content_[file_idx_];
	if (!cursor_.get_x() && cursor_.get_y())
	{
		int t = file_idx_;
		moveCursorUp();
		screen_content_[file_idx_].append(current_string.c_str());
		moveCursorEndLine();
		screen_content_.erase(screen_content_.begin() + t);
		total_ = screen_content_.size();
	}
}

void Model::printHelp()
{
	buf_ = screen_content_;
	file_content_ = "\t\t\t\t\t\t----text editor----\n\
1) i - enter before the cursor          15) I - go to the beggining line and start editing\n\
2) A - clear the line and start editing 16) r - replace a caharacter under the cursor 29) : - enable command mode\n\
3) / - enable forward search mode       17) ? - enable back search mode \n\
4) gg - move the cursor to the first pg 18) G - move the cursor to the last pg\n\
5) ^ - cursor to the start of a line    19) $ - cursor to the end of a line 30) w - cursor to the end of the word\n\
6) b - cursor to the start of the word  20) x - delete the char after the cursor\n\
7) S - go to the end and start editing  21) diw - delete the word under the cursor+space\n\
8)dd - cut cur line y! - copy cur line 22) yw - copy the word under the cursor 31) p - insert after the cursor\n\
9) NG - go to the <N> line              23) / <text> - forward search <text>\n\
10) ?<text> - back search <text>   24) n - repeat search forward 32) N - repeat search back\n\
11) o <filename> - open <filename> 25) x - write to the current file and close it 33) w - write to the current file\n\
12) q - exit program               26) q! - exit program without saving current file\n\
13) wq! - write to the current file and close it 27) w <filename> - write to the <filename>\n\
14) num - go to the <num> line     28) h - show program help    34)  esc - return to navigation mode";
	parseMystring();
}
// ������� � ������ �����
void Model::resetFileContent()
{
	screen_content_ = buf_;
	total_ = screen_content_.size();
	file_idx_ = 0;
	screen_idx_ = 0;
}

void Model::changeMode(WorkingMode newMode)
{
	mode_ = newMode;
}
// �����, ����� �� ������ "/"
void Model::searchDown(MyString findStr, int len)
{
	if (!len)
	{
		last_find_x_ = last_find_y_ = 0;
	}
	find_string_ = findStr;
	int i = last_find_y_, pos = 0;
	int shift = last_find_y_;
	if (file_idx_ >= last_find_y_)
	{
		shift = file_idx_;
		i = file_idx_;
	}
	for (auto line = screen_content_.begin() + shift; line != screen_content_.end(); line++, i++)
	{
		if (line->empty() || (int)line->size() < (last_find_x_ + len))
		{
			continue;
		}
		if (i == last_find_y_)
		{
			pos = line->find(find_string_.c_str(), last_find_x_ + len);
		}
		else
		{
			pos = line->find(findStr.c_str());
		}
		if (pos != -1)
		{
			goToNLine(i + 1);
			for (auto j = 0; j < pos; j++)
				moveCursorRight();
			last_find_x_ = pos;
			last_find_y_ = i;
			break;
		}
	}
}
// ����� ���������� �������� (� ������ "n")
void Model::reDown()
{
	if (find_string_ != "")
	{
		searchDown(find_string_, find_string_.size());
	}
}

void Model::searchUp(MyString findStr, int len)
{
	if (file_idx_)
	{
		int i = file_idx_, pos = 0, shift = file_idx_;
		if (!len)
		{
			last_find_x_ = last_find_y_ = 0;
		}
		else if (file_idx_ > last_find_y_)
		{
			shift = last_find_y_;
			i = last_find_y_;
		}
		find_string_ = findStr;
		for (auto line = screen_content_.begin() + shift - 1; line != screen_content_.begin(); line--, i--)
		{
			if (line->empty() || (int)line->size() < (last_find_x_ + len))
			{
				continue;
			}
			if (i == last_find_y_)
			{
				pos = line->find(find_string_.c_str(), last_find_x_ + len);
			}
			else
			{
				pos = line->find(findStr.c_str());
			}
			if (pos != -1)
			{
				goToNLine(i);
				for (auto j = 0; j < pos; j++)
					moveCursorRight();
				last_find_x_ = pos;
				last_find_y_ = i;
				break;
			}
		}
	}
}
// ����� ���������� �������� (� ������ "N")
void Model::reUp()
{
	if (find_string_ != "")
	{
		searchUp(find_string_, find_string_.size());
	}
}

void Model::setCommand(Command cmd)
{
	this->cmd = cmd;
}

Command Model::getCommand()
{
	return cmd;
}