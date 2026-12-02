#include "debug.h"

void debugPrint(PCSTR msg, ...) {
	CHAR buff[512];
	va_list args;
	va_start(args, msg);

	NTSTATUS status = RtlStringCbVPrintfA(
		buff,
		sizeof(buff),
		msg,
		args
	);
	va_end(args);

	if (NT_SUCCESS(status) || status == STATUS_BUFFER_OVERFLOW)
		KdPrintEx((DPFLTR_IHVDRIVER_ID, DPFLTR_INFO_LEVEL, "[>] %s\n", buff));
	else
		KdPrintEx((DPFLTR_IHVDRIVER_ID, DPFLTR_INFO_LEVEL, "[X] %s\n", DEBUG_ERROR_MSG));
}