#include "key_queue.h"

const KeyInput NULLKEYINPUT = { 0, 0, 0 };

void initQueue(KeyQueue* queue) {
	if (queue == nullptr)
		return;

	memset(queue, 0, sizeof(KeyQueue));
}

KeyInput getQueueHead(KeyQueue* queue) {
	if (queue == nullptr)
		return NULLKEYINPUT;
	if (queue->count <= 0)
		return NULLKEYINPUT;

	return queue->data[queue->head];
}

void pushToQueue(KeyQueue* queue, KeyInput keyInput) {
	if (queue == nullptr)
		return;
	if (queue->count >= MAX_QUEUE_SIZE)
		return;

	queue->data[queue->tail] = keyInput;
	queue->tail = (queue->tail + 1) % MAX_QUEUE_SIZE;
	queue->count++;
}

KeyInput popFromQueue(KeyQueue* queue) {
	if (queue == nullptr)
		return NULLKEYINPUT;
	if (queue->count <= 0)
		return NULLKEYINPUT;
	
	KeyInput key = queue->data[queue->head];
	queue->head = (queue->head + 1) % MAX_QUEUE_SIZE;
	queue->count--;
	return key;
}

BOOLEAN isQueueEmpty(KeyQueue* queue) {
	if (queue == nullptr)
		return TRUE;
	
	return queue->count <= 0;
}