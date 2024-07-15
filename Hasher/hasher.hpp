#include <iostream>
#include <windows.h>
#include <string>

typedef struct uint512_t
{
	uint64_t Low1;
	uint64_t Low2;
	uint64_t Low3;
	uint64_t Low4;
	uint64_t High1;
	uint64_t High2;
	uint64_t High3;
	uint64_t High4;
};

std::string Hasher_CreateHashOf(uint64_t* data, uint64_t len, bool UseSalts, uint64_t salt, uint64_t salt2);