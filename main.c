#include "Windows.h"
#include "stdio.h"

int main() {
	//Connect to COM device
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
	CloseHandle(com);
	return 0;
}