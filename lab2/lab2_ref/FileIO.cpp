#include "FileIO.h"

FileIO::FileIO(bool type, const char* filename) : file(nullptr) {
    if (type)
        file = fopen(filename, "r");
    else
        file = fopen(filename, "w");
    if (file == nullptr) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
}

FileIO::~FileIO() {
    if (file != nullptr) {
        fclose(file);
    }
}

FILE* FileIO::getFile() const {
    return file;
}