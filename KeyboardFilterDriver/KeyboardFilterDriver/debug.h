#pragma once

#include <ntddk.h>
#include <ntstrsafe.h>

#define nullptr ((void*)0)

#define MAX_DEBUG_STR 512
#define DEBUG_ERROR_MSG "Failed to debug print"

void debugPrint(PCSTR msg, ...);