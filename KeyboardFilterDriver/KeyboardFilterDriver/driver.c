#include "driver.h"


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

void driver_ServiceCallback(
	PDEVICE_OBJECT deviceObject,
	PKEYBOARD_INPUT_DATA inputDataStart,
	PKEYBOARD_INPUT_DATA inputDataEnd,
	PULONG inputDataConsumed
) {
	debugPrint("In ServiceCallback");
	WDFDEVICE hDevice;
	PDEVICE_EXTENSION devExt;

	hDevice = WdfWdmDeviceGetWdfDeviceHandle(deviceObject);
	devExt = FilterGetData(hDevice);


	((PSERVICE_CALLBACK_ROUTINE)(ULONG_PTR)devExt->upperConnectData.ClassService)(
		devExt->upperConnectData.ClassDeviceObject,
		inputDataStart,
		inputDataEnd,
		inputDataConsumed
	);
}

void driver_EvtIoInternalDeviceControl(
	WDFQUEUE queue,
	WDFREQUEST request,
	size_t outputLen,
	size_t inputLen,
	ULONG IoControlCode
) {
	debugPrint("In EvtIoInternalDeviceControl");
	UNREFERENCED_PARAMETER(outputLen);
	NTSTATUS status = STATUS_SUCCESS;
	WDFDEVICE hDevice;
	PDEVICE_EXTENSION devExt;
	PCONNECT_DATA connectData = NULL;
	size_t connectDataLength;
	WDF_REQUEST_SEND_OPTIONS requestOptions;
	
	hDevice = WdfIoQueueGetDevice(queue);
	devExt = FilterGetData(hDevice);

	switch (IoControlCode) {
	case IOCTL_INTERNAL_KEYBOARD_CONNECT:
		if (devExt->upperConnectData.ClassService != NULL) {
			debugPrint("Error: Keyboard is already connected");
			status = STATUS_SHARING_VIOLATION;
			break;
		}

		debugPrint("Retrieving input buffer");
		status = WdfRequestRetrieveInputBuffer(
			request,
			sizeof(CONNECT_DATA),
			&connectData,
			&connectDataLength
		);
		if (!NT_SUCCESS(status)) {
			debugPrint("Error: Faield to retrieve input buffer");
			break;
		}

		NT_ASSERT(connectDataLength == inputLen);

		devExt->upperConnectData = *connectData;
		connectData->ClassDeviceObject = WdfDeviceWdmGetDeviceObject(hDevice);
		connectData->ClassService = (PVOID)driver_ServiceCallback;
		break;
	case IOCTL_INTERNAL_KEYBOARD_DISCONNECT:
		status = STATUS_NOT_IMPLEMENTED;
		break;
	}

	WDF_REQUEST_SEND_OPTIONS_INIT(
		&requestOptions,
		WDF_REQUEST_SEND_OPTION_SEND_AND_FORGET
	);

	debugPrint("Forwarding request");
	if (!WdfRequestSend(request, WdfDeviceGetIoTarget(hDevice), &requestOptions)) {
		status = WdfRequestGetStatus(request);
		debugPrint("Failed to send request");
		WdfRequestComplete(request, status);
	}

	return;
}

NTSTATUS driver_EvtDeviceAdd(
	WDFDRIVER driver,
	PWDFDEVICE_INIT deviceInit
) {
	debugPrint("In EvtDeviceAdd");
	UNREFERENCED_PARAMETER(driver);

	NTSTATUS status = STATUS_SUCCESS;
	WDFDEVICE hDevice;
	WDF_OBJECT_ATTRIBUTES deviceAttr;
	WDF_IO_QUEUE_CONFIG queueConfig;

	WDF_OBJECT_ATTRIBUTES_INIT_CONTEXT_TYPE(&deviceAttr, DEVICE_EXTENSION);
	WdfFdoInitSetFilter(deviceInit);
	WdfDeviceInitSetDeviceType(deviceInit, FILE_DEVICE_KEYBOARD);

	debugPrint("Creating device with WdfDeviceCreate");
	status = WdfDeviceCreate(
		&deviceInit,
		&deviceAttr,
		&hDevice
	);
	if (!NT_SUCCESS(status)) {
		debugPrint("Failed to create device");
		return status;
	}

	WDF_IO_QUEUE_CONFIG_INIT_DEFAULT_QUEUE(&queueConfig, WdfIoQueueDispatchParallel);

	queueConfig.EvtIoInternalDeviceControl = driver_EvtIoInternalDeviceControl;

	debugPrint("Creating queue with WdfIoQueueCreate");
	status = WdfIoQueueCreate(
		hDevice,
		&queueConfig,
		WDF_NO_OBJECT_ATTRIBUTES,
		WDF_NO_HANDLE
	);
	if (!NT_SUCCESS(status)) {
		debugPrint("Failed to create queue");
		return status;
	}

	return status;
}

NTSTATUS DriverEntry(
	PDRIVER_OBJECT driver,
	PUNICODE_STRING registryPath
) {
	debugPrint("In DriverEntry");
	NTSTATUS status = STATUS_SUCCESS;

	WDF_DRIVER_CONFIG driverConfig;

	WDF_DRIVER_CONFIG_INIT(&driverConfig, driver_EvtDeviceAdd);

	debugPrint("Creating driver with WdfDriverCreate");
	status = WdfDriverCreate(
		driver,
		registryPath,
		WDF_NO_OBJECT_ATTRIBUTES,
		&driverConfig,
		WDF_NO_HANDLE
	);
	if (!NT_SUCCESS(status)) {
		debugPrint("Failed to create driver");
	}

	return status;
}