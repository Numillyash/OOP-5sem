#pragma once

#include "config.h"

class FileIO
{
private:
    FILE *file;

public:
    FileIO(bool type, const char *filename);

    ~FileIO();

    // Getter for file
    FILE *getFile() const;
};