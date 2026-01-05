#ifndef QUEUE_H
#define QUEUE_H

#define MAX_SIZE 100

// 打印任务结构体
typedef struct {
    int id;          // 任务ID
    int pages;       // 页数
    float arrive;    // 到达时间
    float start;     // 开始时间
    float finish;    // 完成时间
    float wait;      // 等待时间
} Task;

// 队列结构体（循环队列）
typedef struct {
    Task data[MAX_SIZE];  // 任务数组
    int front;           // 队首索引
    int rear;            // 队尾索引
    int size;            // 当前队列大小
} Queue;

// 函数声明
void init_queue(Queue *q);           // 初始化队列
int enqueue(Queue *q, Task t);       // 入队操作
int dequeue(Queue *q, Task *t);      // 出队操作
int is_empty(Queue *q);              // 判断队列是否为空
int queue_size(Queue *q);            // 获取队列大小
void print_queue(Queue *q);          // 打印队列内容（调试用）

#endif