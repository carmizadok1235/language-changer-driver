#pragma once
#include "debug.h"

#define MAX_QUEUE_SIZE 64

typedef enum {
	KEY_MAKE,
	KEY_BREAK,
	KEY_E0,
	KEY_E1
};

typedef struct {
	unsigned short unitId;
	unsigned short makeCode;
	unsigned short flags;
} KeyInput, *PKeyInput;

typedef struct {
	KeyInput data[MAX_QUEUE_SIZE];
	UINT8 head;
	UINT8 tail;
	UINT8 count;
} KeyQueue;

extern const KeyInput NULLKEYINPUT;

void initQueue(KeyQueue* queue);
KeyInput getQueueHead(KeyQueue* queue);
void pushToQueue(KeyQueue* queue, KeyInput keyInput);
KeyInput popFromQueue(KeyQueue* queue);
BOOLEAN isQueueEmpty(KeyQueue* queue);