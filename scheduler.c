#include <stdio.h>
#include "scheduler.h"

// 核心调度算法
void run_scheduler(Queue *q, Task tasks[], int n, float speed) {
    int i = 0;               // 下一个要入队的任务索引
    float time = 0;          // 系统当前时间
    Task current;            // 当前正在处理的任务
    int completed = 0;       // 已完成的任务数
    
    // 初始化当前任务为空闲状态
    current.id = -1;
    
    printf("\n开始任务调度...\n");
    printf("========================================\n");
    
    // 主调度循环
    while (completed < n) {
        // 1. 将当前时间到达的任务加入等待队列
        while (i < n && tasks[i].arrive <= time) {
            enqueue(q, tasks[i]);
            printf("时间 %.1f: 任务%d到达系统（%d页）\n", 
                   time, tasks[i].id, tasks[i].pages);
            i++;
        }
        
        // 2. 如果打印机空闲且队列不为空，开始新任务
        if (current.id == -1 && !is_empty(q)) {
            dequeue(q, &current);
            current.start = time;
            current.wait = current.start - current.arrive;
            current.finish = current.start + current.pages / speed;
            
            printf("时间 %.1f: 开始打印任务%d\n", time, current.id);
            print_queue(q);
        }
        
        // 3. 如果当前任务已完成
        if (current.id != -1 && time >= current.finish) {
            printf("时间 %.1f: 任务%d完成打印\n", time, current.id);
            
            // 保存任务结果
            for (int j = 0; j < n; j++) {
                if (tasks[j].id == current.id) {
                    tasks[j] = current;
                    break;
                }
            }
            
            completed++;
            
            // 如果队列还有任务，立即开始下一个
            if (!is_empty(q)) {
                dequeue(q, &current);
                current.start = time;
                current.wait = current.start - current.arrive;
                current.finish = current.start + current.pages / speed;
                
                printf("时间 %.1f: 开始打印任务%d\n", time, current.id);
                print_queue(q);
            } else {
                current.id = -1;  // 打印机空闲
            }
        }
        
        // 4. 时间推进策略
        if (current.id != -1) {
            // 有任务正在打印，直接跳到完成时间
            time = current.finish;
        } else if (i < n) {
            // 打印机空闲，还有任务未到达，跳到下一个任务到达时间
            time = tasks[i].arrive;
        } else {
            // 所有任务都已处理完毕
            break;
        }
    }
    
    printf("========================================\n");
    printf("所有任务调度完成！\n");
}