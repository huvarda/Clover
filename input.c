#include "Windows.h"
#include "WinUser.h"

void input_char(char c) {
	INPUT input;
	input.type = 1;
	input.ki.wVk = c;

	SendInput(1,&input, sizeof(INPUT));
}

void input_string(int len, char* s) {
	PINPUT input = calloc(len, sizeof(INPUT));

	for (int i = 0; i < len; i++) {
		input[i].type = 1;
		input[i].ki.wVk = 0;
		input[i].ki.wScan = s[i];
		input[i].ki.dwFlags = KEYEVENTF_UNICODE;
	}

	SendInput(len, input, sizeof(INPUT));
}