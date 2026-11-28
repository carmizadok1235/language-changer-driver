#pragma once

#include <ntddk.h>
#include <wdf.h>
#include <ntddkbd.h>
#include <kbdmou.h>
#include <ntstrsafe.h>
#include <stdarg.h>

#define MAX_DEBUG_STR 512
#define DEBUG_ERROR_MSG "Failed to debug print"

typedef struct _DEVICE_EXTENSION {
	WDFDEVICE hdevice;
	CONNECT_DATA upperConnectData;

	BOOLEAN isTarget;

} DEVICE_EXTENSION, * PDEVICE_EXTENSION;

WDF_DECLARE_CONTEXT_TYPE_WITH_NAME(DEVICE_EXTENSION, FilterGetData);

void debugPrint(PCSTR msg, ...);

NTSTATUS DriverEntry(
	PDRIVER_OBJECT driver,
	PUNICODE_STRING registryPath
);

NTSTATUS driver_EvtDeviceAdd(
	WDFDRIVER driver,
	PWDFDEVICE_INIT deviceInit
);

void driver_EvtIoInternalDeviceControl(
	WDFQUEUE queue,
	WDFREQUEST request,
	size_t outputLen,
	size_t inputLen,
	ULONG IoControlCode
);

void driver_ServiceCallback(
	PDEVICE_OBJECT deviceObject,
	PKEYBOARD_INPUT_DATA inputDataStart,
	PKEYBOARD_INPUT_DATA inputDataEnd,
	PULONG inputDataConsumed
);