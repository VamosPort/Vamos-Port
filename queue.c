#include <stdio.h>
#include "queue.h"

// 初始化队列
void init_queue(Queue *q) {
    q->front = 0;
    q->rear = -1;
    q->size = 0;
}

// 入队操作
int enqueue(Queue *q, Task t) {
    if (q->size >= MAX_SIZE) {
        printf("错误：队列已满，无法添加任务 %d\n", t.id);
        return -1;
    }
    
    q->rear = (q->rear + 1) % MAX_SIZE;
    q->data[q->rear] = t;
    q->size++;
    
    return 0;
}

// 出队操作
int dequeue(Queue *q, Task *t) {
    if (q->size <= 0) {
        printf("错误：队列为空，无法出队\n");
        return -1;
    }
    
    *t = q->data[q->front];
    q->front = (q->front + 1) % MAX_SIZE;
    q->size--;
    
    return 0;
}

// 判断队列是否为空
int is_empty(Queue *q) {
    return q->size == 0;
}

// 获取队列大小
int queue_size(Queue *q) {
    return q->size;
}

// 打印队列内容（用于调试）
void print_queue(Queue *q) {
    if (is_empty(q)) {
        printf("队列为空\n");
        return;
    }
    
    printf("等待队列（%d个任务）：", q->size);
    for (int i = 0; i < q->size; i++) {
        int idx = (q->front + i) % MAX_SIZE;
        printf("任务%d ", q->data[idx].id);
    }
    printf("\n");
}