#pragma once
#include "FileIO.h"

class FileOutput : public FileIO
{
public:
    FileOutput();
    void save_int(ull number);
    void save_bin(ull number);
    void save_text(const char *str);
    ~FileOutput();
};