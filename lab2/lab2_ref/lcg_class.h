#pragma once
#include "FileOutput.h"

class LCG_Class
{
private:
	ull a, x0, c, m;
	FileOutput *out;
	ull _euclide_algorithm(ull a, ull b);
	ull mul_mod(ull a, ull b, ull m);
	ull sum_mod(ull a, ull b, ull m);
	ull charToUll(char *str);
	ull rand_get_next();
	ull getMean(char *inp_file);
	void getCounts(char *inp_file, ull *serCount, ull *serLength, ull *length, ull mean);

public:
	LCG_Class(ull _a, ull _x0, ull _c, ull _m, FileOutput *_out);
	void get_c_wm();

	void get_a_wm();

	void lcg_wm(ull n);

	void test_wm(char *inp_file);
};