#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "queue.h"

// 调度函数
void run_scheduler(Queue *q, Task tasks[], int n, float speed);

#endif