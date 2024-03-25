#ifndef OUTPUT_H
#define OUTPUT_H

#include "config.h"

void save_init();

void save_int(ull number);

void save_bin(ull number);

void save_text(const char *str);

void save_close();
#endif