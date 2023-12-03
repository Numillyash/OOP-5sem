#ifndef _CONTROLLER_
#define _CONTROLLER_
#define KEY_BACKSPACE_ 0x08
#define KEY_ESC 27
#define KEY_ENTER_ 10

#include "model.hpp"
#include <deque>
#include <cctype>

class Controller;

class ControllerState {
protected:
	Controller* controller_;
public:
	virtual ~ControllerState() {
	};

	void setController(Controller* controller) {
		this->controller_ = controller;
	}

	virtual void changeProcessing() = 0;

	virtual WorkingMode getMode() = 0;
};

class NavigationState : public ControllerState {
	void changeProcessing() override;

	WorkingMode getMode() override {
		return mode_;
	}

private:
	const WorkingMode mode_ = WorkingMode::NAVIGATION;
};

class CommandState : public ControllerState {
	void changeProcessing() override;

	WorkingMode getMode() override {
		return mode_;
	}

private:
	const WorkingMode mode_ = WorkingMode::COMMAND;
};

class WritingState : public ControllerState {
	void changeProcessing() override;

	WorkingMode getMode() override {
		return mode_;
	}

private:
	const WorkingMode mode_ = WorkingMode::WRITE;
};

class SearchState : public ControllerState {
	void changeProcessing() override;

	WorkingMode getMode() override {
		return mode_;
	}

private:
	const WorkingMode mode_ = WorkingMode::FIND;
};

class Controller {
public:
	Controller(Model* model);

	~Controller();

	void clearCmdq();

	void commandProcessing();
	// берет команду (введенную)
	auto& getCommands() {
		return command_;
	}

	auto& getModel() {
		return model_;
	}

	void changeState(ControllerState* state);

	void setHelpFlag() {
		show_help_ = true;
	}

	bool getHelpFlag() const {
		return show_help_;
	}

	void setExiting() {
		exiting_ = true;
	}

	MyString cmd_str_;
private:
	ControllerState* cur_state_ = nullptr;
	Model* model_;
	bool show_help_ = false;
	bool exiting_ = false;
	std::deque <int> command_{};
};

#endif