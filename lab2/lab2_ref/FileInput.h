#pragma once
#include "FileIO.h"

// check digit
#define min_digit '0'
#define max_digit '9'

// arguments
#define get_c "get_c"
#define get_a "get_a"
#define lcg "lcg"
#define test "test"

class FileInput : public FileIO
{
private:
    int getch();                                                                   // ˜˜˜˜˜˜˜˜˜ ˜˜˜˜˜ getch
    int check_integer(char *string, ull *integer);                                 // ˜˜˜˜˜˜˜˜˜ ˜˜˜˜˜ check_integer
    int check_inp(char *string);                                                   // ˜˜˜˜˜˜˜˜˜ ˜˜˜˜˜ check_inp
    int find_param(int _args_count, char _args[7][30], const char *param_name);    // ˜˜˜˜˜˜˜˜˜ ˜˜˜˜˜ find_param
    int check_args_wm(char *wm, char _args[7][30], ull *pr_index, char *inp_file); // ˜˜˜˜˜˜˜˜˜ ˜˜˜˜˜ check_args_wm
    int get_wm(char _args[7][30], int _args_count, char *wm);                      // ˜˜˜˜˜˜˜˜˜ ˜˜˜˜˜ get_wm
    int get_param(char *argument);                                                 // ˜˜˜˜˜˜˜˜˜ ˜˜˜˜˜ get_param
public:
    FileInput();
    int check_input(char *wm, ull *array, char *inp_file); // ˜˜˜˜˜˜˜˜˜ ˜˜˜˜˜ check_input
    ~FileInput();
};