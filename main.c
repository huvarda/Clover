#include "Windows.h"
#include "stdio.h"

#include "input.h"

void printBits(size_t const size, void const* const ptr)
{
	unsigned char* b = (unsigned char*)ptr;
	unsigned char byte;
	int i, j;

	for (i = size - 1; i >= 0; i--) {
		for (j = 7; j >= 0; j--) {
			byte = (b[i] >> j) & 1;
			printf("%u", byte);
		}
	}
	puts("");
}

int connectCom() {
	HANDLE com;
	com = CreateFileA("\\\\.\\COM3",
		GENERIC_READ,
		0,
		NULL,
		OPEN_EXISTING,
		0,
		NULL
	);

	if (com == INVALID_HANDLE_VALUE) {
		printf("Unable to open com\n");
		return 1;
	}
	printf("success\n");

	DCB com_conf = { 0 };
	com_conf.DCBlength = sizeof(com_conf);

	if (!GetCommState(com, &com_conf)) {
		printf("Error in GetCommState\n");
	}
	else {
		printf("Successfully retreived com state\n");
	}

	com_conf.BaudRate = 115200;
	if (!SetCommState(com, &com_conf)) {
		printf("Error in SetCommState\n");
	}
	else {
		printf("Successfully set com state\n");
	}

	COMMTIMEOUTS timeouts = { 0 };
	timeouts.ReadIntervalTimeout = 20; // Max time between bytes (ms)
	timeouts.ReadTotalTimeoutMultiplier = 1;  // Per-byte timeout
	timeouts.ReadTotalTimeoutConstant = 50; // Constant timeout (ms)
	SetCommTimeouts(com, &timeouts);

	DWORD bytes_read;
	char buffer[32] = { 0 };
	BOOL reading = TRUE;
	while (reading) {
		ReadFile(com, buffer, sizeof(buffer), &bytes_read, NULL);

		if (bytes_read > 0) {
			for (int b = 0; b < 6; b++) {
				printBits(1, buffer + b);
			}
			reading = FALSE;
		}
		Sleep(100);
	}

	CloseHandle(com);
	return 0;
}

int main() {
	//Connect to COM device
	while (TRUE) {
		input_string(6, "PIIIAS");
		Sleep(1000);
	}

	return 0;
}