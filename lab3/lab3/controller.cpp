#include <cctype>
#include <conio.h>

#include "Controller.hpp"

#define KEY_PAGE_UP 451
#define KEY_PAGE_DOWN 457

Controller::Controller(Model* model) {
	model_ = model;
	changeState(new NavigationState);
}

Controller::~Controller() {
	clearCmdq();
	delete cur_state_;
}

void Controller::clearCmdq() {
	if (!command_.empty()) {
		command_.clear();
	}
}
// определние режима работы от вводимой команды
void Controller::commandProcessing() {
	int ch;
	while (true) {
		if (exiting_) {
			return;
		}
		ch = getch();
		if (cur_state_->getMode() != WorkingMode::WRITE && ch == KEY_BACKSPACE_) {
			if (!command_.empty()) {
				command_.pop_back();
			}
			if (!cmd_str_.empty()) {
				cmd_str_.erase(cmd_str_.size() - 1, 1);
				model_->cmdModeProc(cmd_str_);
			}
		}
		else if (ch == KEY_ESC) {
			if (show_help_) {
				model_->resetFileContent();
				show_help_ = false;
			}
			model_->replacing(false);
			clearCmdq();
			cmd_str_.clear();
			changeState(new NavigationState);
			model_->showFileContent();
		}
		else {
			command_.push_back(ch);
			cur_state_->changeProcessing();
		}
	}
}
// зменение состояния контроллера (навигация - перемещение курсора, запись текста - пишим текст, поиск, ввод команды)
void Controller::changeState(ControllerState* state) {
	delete cur_state_;
	cur_state_ = state;
	cur_state_->setController(this);
	model_->changeMode(cur_state_->getMode());
}
// отработка команды (текущее состояние)
void NavigationState::changeProcessing() {
	auto& cmd = controller_->getCommands();
	auto& model{ controller_->getModel() };
	if (cmd.size() == 1) {
		switch (cmd.back()) {
		case 'G': model->moveCursorLastPage();
			controller_->clearCmdq();
			break;
		case KEY_RIGHT: model->moveCursorRight();
			controller_->clearCmdq();
			break;
		case KEY_LEFT: model->moveCursorLeft();
			controller_->clearCmdq();
			break;
		case KEY_DOWN: model->moveCursorDown();
			controller_->clearCmdq();
			break;
		case KEY_UP: model->moveCursorUp();
			controller_->clearCmdq();
			break;
		case KEY_NPAGE: model->pageDown();
			controller_->clearCmdq();
			break;
		case KEY_PPAGE: model->pageUp();
			controller_->clearCmdq();
			break;
		case ':': controller_->clearCmdq();
			controller_->changeState(new CommandState);
			break;
		case '^': model->moveCursorStartLine();
			controller_->clearCmdq();
			break;
		case '$': model->moveCursorEndLine();
			controller_->clearCmdq();
			break;
		case 'w': model->moveCursorTteotw();
			controller_->clearCmdq();
			break;
		case 'b': model->moveCursorTtbotw();
			controller_->clearCmdq();
			break;
		case 'x': model->deleteChar();
			controller_->clearCmdq();
			break;
		case 'p': model->pasteLine();
			controller_->clearCmdq();
			break;
		case 'i': controller_->changeState(new WritingState);
			break;
		case 'I': model->moveCursorStartLine();
			controller_->changeState(new WritingState);
			break;
		case 'S': model->moveCursorEndLine();
			controller_->changeState(new WritingState);
			break;
		case 'A': model->clearLine();
			controller_->changeState(new WritingState);
			break;
		case 'r': model->replacing(true);
			controller_->changeState(new WritingState);
			break;
		case '/':
		case '?': controller_->clearCmdq();
			controller_->changeState(new SearchState());
			break;
		default: break;
		}
	}
	else if (cmd.back() == 'G') {
		int lineNum = 0;
		char c;
		while ((c = cmd.front()) != 'G') {
			lineNum *= 10;
			lineNum += (c - '0');
			cmd.pop_front();
		}
		model->goToNLine(lineNum);
		controller_->clearCmdq();
	}
	else {
		MyString cmdStr;
		for (auto& e : cmd) {
			cmdStr.append(1, static_cast<char>(e));
		}
		if (cmdStr == "gg") {
			model->moveCursorFirstPage();
			controller_->clearCmdq();
		}
		else if (cmdStr == "diw") {
			model->deleteWord();
			controller_->clearCmdq();
		}
		else if (cmdStr == "dd") {
			model->cutLine();
			controller_->clearCmdq();
		}
		else if (cmdStr == "yy") {
			model->copyLine();/// yw - останется
			controller_->clearCmdq();//y! yy yl
		}
		else if (cmdStr == "yw") {
			model->copyWord();
			controller_->clearCmdq();
		}
	}
	model->showFileContent();
}
// обработка команд в нижней панели (через ":")
void CommandState::changeProcessing() {
	bool numCmd = true;
	auto& cmd = controller_->getCommands();
	auto& model{ controller_->getModel() };

	if (cmd.back() == KEY_ENTER_) {
		cmd.pop_back();
		for (auto& e : cmd) {
			if (!isdigit(e)) {
				numCmd = false;
				break;
			}
		}
		if (numCmd) {
			int lineNum = 0;
			while (!cmd.empty()) {
				lineNum *= 10;
				lineNum += (static_cast<char>(cmd.front()) - '0');
				cmd.pop_front();
			}
			model->goToNLine(lineNum);
		}
		else {
			auto cmdStr = controller_->cmd_str_;
			if (cmdStr == "x") {
				model->writeToFile(MyString(""), true);
			}
			else if (cmdStr == "w") {
				model->writeToFile();
			}
			else if (cmdStr == "q") {
				if (model->checkChanges()) {
					controller_->setExiting();
				}
			}
			else if (cmdStr == "h") {
				if (!controller_->getHelpFlag()) {
					controller_->setHelpFlag();
					model->printHelp();
				}
			}
			else if (cmdStr.substr(0, 2) == "o ") {
				cmdStr.erase(0, 2);
				model->openFile(cmdStr.c_str());
			}
			else if (cmdStr.substr(0, 2) == "w ") {
				cmdStr.erase(0, 2);
				model->writeToFile(cmdStr);
			}
			else if (cmdStr == "q!") {
				if (model->checkChanges(true)) {
					controller_->setExiting();
				}
			}
			else if (cmdStr == "wq!") {
				model->writeToFile(MyString(""), true);
				if (model->checkChanges()) {
					controller_->setExiting();
				}
			}
			else if (cmdStr == "set num") {
				if (model->getCommand().comd->get()) {
					model->cmd.comd->Undo();
				}
				else{
					model->cmd.comd->Execute();
				}
			}
		}
		controller_->clearCmdq();
		controller_->cmd_str_.clear();
		model->cmdModeProc(controller_->cmd_str_);
	}
	else {
		controller_->cmd_str_.append(1, static_cast<char>(cmd.back()));
		model->cmdModeProc(controller_->cmd_str_);
	}
}

void WritingState::changeProcessing() {
	auto& cmd = controller_->getCommands();
	auto& model{ controller_->getModel() };
	switch (cmd.back()) {
	case KEY_BACKSPACE_: model->deleteChar(true);
		model->removeZeroLine();
		break;
	case KEY_RIGHT: model->moveCursorRight();
		break;
	case KEY_LEFT: model->moveCursorLeft();
		break;
	case KEY_DOWN: model->moveCursorDown();
		break;
	case KEY_UP: model->moveCursorUp();
		break;
	case KEY_ENTER_: model->insert(cmd.back());
		model->showFileContent();
		model->moveCursorDown();
		model->moveCursorStartLine();

		break;
	default: model->insert(cmd.back());
		break;
	}
	controller_->clearCmdq();
	model->showFileContent();
}
// отработка команд поиска (через ?)
void SearchState::changeProcessing() {
	auto& cmd = controller_->getCommands();
	auto& model{ controller_->getModel() };
	if (cmd.back() == KEY_ENTER_) {
		MyString cmdStr = controller_->cmd_str_;
		if (cmdStr.size() >= 2) {
			cmdStr.erase(0, 2);
		}
		switch (cmd.front()) {
		case '?': model->searchUp(cmdStr);
			break;
		case '/': model->searchDown(cmdStr, cmdStr.size());
			break;
		case 'n': model->reDown();
			break;
		case 'N': cmdStr.clear();
			model->reUp();
			break;
		default: break;
		}
		controller_->cmd_str_.clear();
		controller_->clearCmdq();
	}
	else {
		controller_->cmd_str_.append(1, static_cast<char>(cmd.back()));
	}
	model->cmdModeProc(controller_->cmd_str_);
}