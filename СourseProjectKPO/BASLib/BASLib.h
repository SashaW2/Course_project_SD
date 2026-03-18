#include <iostream>
#include <cstring>
#include <cstdlib>

extern "C" {
	char* __stdcall concatstr(const char* a, const char* b);
	char* __stdcall copystr(char* a, const char* b);
	bool __stdcall isnegative(int number);
	int _stdcall getsum(int a, int b);
	int __stdcall getmax(int a, int b);
	void __stdcall outstr(const char* str);
	void __stdcall outint(int num);
}