#define _SILENCE_EXPERIMENTAL_FILESYSTEM_DEPRECATION_WARNING
#include "Controller.hpp"
int main(int argc, char** argv)
{
	Model* model{ new Model };

	Controller controller(model);
	if (argc == 2)
	{
		model->openFile(argv[1]);
	}
	else
	{
		exit(1);
	}
	controller.commandProcessing();
	return 0;
}