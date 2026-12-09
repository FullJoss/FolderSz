#include "worker.h"
#include <Windows.h>
#include <process.h>

static unsigned __stdcall Worker_MainTask(void* arg);

struct WorkerInternal {
	HANDLE hEvent;
};

Worker* worker_create() {
	Worker* wrk = calloc(1U, sizeof(Worker));
	wrk->state = WORKER_IDLE;
	wrk->arg = NULL;

	wrk->impl = calloc(1U, sizeof(WorkerInternal));
	wrk->impl->hEvent = CreateEventW(NULL, FALSE, FALSE, NULL);

	HANDLE h = (HANDLE)_beginthreadex(NULL, 0, Worker_MainTask, wrk, 0, NULL);
	if (h) CloseHandle(h); 
	return wrk;
}

void worker_wake_up(Worker* worker, TaskEvent event, void* arg) {
	worker->funcTask = event;
	worker->arg = arg;
	worker->state = WORKER_BUSY;
	SetEvent(worker->impl->hEvent);
}

static unsigned __stdcall Worker_MainTask(void* arg) {
	Worker* wrk = (Worker*)arg;

	while (wrk->state != WORKER_EXIT) {
		WaitForSingleObject(wrk->impl->hEvent, INFINITE);
		if (wrk->funcTask) wrk->funcTask(wrk->arg);
		wrk->state = WORKER_IDLE;
	}

	_endthreadex(0);
	return 0;
}