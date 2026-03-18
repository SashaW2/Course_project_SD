#include "BASLib.h"

extern "C" {
    char* __stdcall concatstr(const char* a, const char* b) {
        if (a == nullptr || *a == '\0') {
            size_t len = 0;
            while (b[len] != '\0') {
                ++len;
            }
            char* result = (char*)malloc((len + 1) * sizeof(char));
            for (size_t i = 0; i <= len; ++i) {
                result[i] = b[i];
            }
            return result;
        }
        else if (b == nullptr || *b == '\0') {
            size_t len = 0;
            while (a[len] != '\0') {
                ++len;
            }
            char* result = (char*)malloc((len + 1) * sizeof(char));;
            for (size_t i = 0; i <= len; ++i) {
                result[i] = a[i];
            }
            return result;
        }

        size_t len_a = 0;
        size_t len_b = 0;
        while (a[len_a] != '\0') {
            ++len_a;
        }
        while (b[len_b] != '\0') {
            ++len_b;
        }

        char* result = (char*)malloc((len_a + len_b + 1) * sizeof(char));

        for (size_t i = 0; i < len_a; ++i) {
            result[i] = a[i];
        }
        for (size_t i = 0; i < len_b; ++i) {
            result[len_a + i] = b[i];
        }
        result[len_a + len_b] = '\0';

        return result;
    }

    char* __stdcall copystr(char* a, const char* b) {
        if (a == nullptr || b == nullptr) {
            return nullptr;
        }

        size_t len = 0;
        while (b[len] != '\0') {
            ++len;
        }

        a = (char*)malloc((len + 1) * sizeof(char));

        for (size_t i = 0; i <= len; ++i) {
            a[i] = b[i];
        }

        return a;
    }



	bool __stdcall isnegative(int number) {
		if (number < 0) {
			return true;
		}
		return false;
	}

	int _stdcall getsum(int a, int b) {
		return a + b;
	}

	int __stdcall getmax(int a, int b) {
		if (b > a) {
			return b;
		}
		return a;
	}

	void __stdcall outstr(const char* str) {
		if (str != nullptr) {
			std::cout << str << std::endl;
		}
	}

	void __stdcall outint(int num) {
		std::cout << num << std::endl;
	}
}