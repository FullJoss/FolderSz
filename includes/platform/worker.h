#pragma once
// worker/defs.h

typedef struct Worker Worker;
typedef struct WorkerInternal* WorkerInternal;
typedef enum WorkerState WorkerState;
typedef void (*TaskEvent)(void* arg);

enum WorkerState {
	WORKER_IDLE,
	WORKER_BUSY,
	WORKER_EXIT
};

struct Worker {
	TaskEvent funcTask;
	void* arg;
	WorkerState state;
	WorkerInternal impl;
};

Worker* worker_create();
void worker_wake_up(Worker* worker, TaskEvent event, void* arg);