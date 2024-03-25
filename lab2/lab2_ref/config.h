#pragma once
#ifndef CONFIG_H
#define CONFIG_H

#define _CRT_SECURE_NO_WARNINGS
// #define DEBUG

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <time.h>
#include <stdint.h>
#include <locale.h>
#include <sys/stat.h>
#include <algorithm>

using namespace std;

// files
#define INPUT_FILENAME "input.txt"
#define OUTPUT_FILENAME "output.txt"
#define FILE_OPENING_ERROR "Cannot open the %s file.\n"

// boolean
#define BOOL int
#define TRUE 1
#define FALSE 0

/// <summary>
/// Exit codes for exit()
/// </summary>
enum EXIT_CODE
{
	SUCCESS,
	FAILURE,
	ARGUMENT_FAILURE,
	FILE_OPEN_FAILURE,
	DEBUG_EXIT_CODE = 100
};

// fast funcs
#define swap(a, b) \
	;              \
	b = a + b;     \
	a = b - a;     \
	b = b - a;
#define ull unsigned long long

#endif // !CONFIG_H