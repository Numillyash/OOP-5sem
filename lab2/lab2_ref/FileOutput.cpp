#include "FileOutput.h"



FileOutput::FileOutput() : FileIO(false, OUTPUT_FILENAME) {}

void FileOutput::save_int(ull number) {
    fprintf(getFile(), "%llu\n", number);
}

void FileOutput::save_bin(ull number) {
    char bin_f[65] = "\0";
    ull del = ((ull)1) << 63;

    for (int i = 0; i < 64; i++) {
        if (number >= del) {
            bin_f[i] = '1';
            number -= del;
        }
        else
            bin_f[i] = '0';
        del >>= 1;
    }

    char* st = strchr(bin_f, '1');

    fprintf(getFile(), "%s\n", st);
}

void FileOutput::save_text(const char* str) {
    fprintf(getFile(), "%s\n", str);
}

FileOutput::~FileOutput() {
    // Destructor implementation, if any
};