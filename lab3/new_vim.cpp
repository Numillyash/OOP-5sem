#define _SILENCE_EXPERIMENTAL_FILESYSTEM_DEPRECATION_WARNING

#include "controller.hpp"

int main(int argc, char** argv) {
	Model* model{ new Model };
	Controller controller(model);
	model->openFile("D:\\file.txt");
	controller.commandProcessing();
	return 0;
}