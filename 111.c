#include <stdio.h>
#include <stdlib.h>
#include "queue.h"
#include "scheduler.h"

// 从文件读取任务数据
int read_input_file(const char *filename, Task tasks[], float *speed) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("错误：无法打开文件 %s\n", filename);
        return -1;
    }
    
    // 读取打印速度
    if (fscanf(file, "%f", speed) != 1) {
        printf("错误：读取打印速度失败\n");
        fclose(file);
        return -1;
    }
    
    if (*speed <= 0) {
        printf("错误：打印速度必须大于0\n");
        fclose(file);
        return -1;
    }
    
    // 读取任务数量
    int n;
    if (fscanf(file, "%d", &n) != 1) {
        printf("错误：读取任务数量失败\n");
        fclose(file);
        return -1;
    }
    
    if (n <= 0) {
        printf("错误：任务数量必须大于0\n");
        fclose(file);
        return -1;
    }
    
    if (n > MAX_SIZE) {
        printf("警告：任务数量超过队列容量，只读取前%d个任务\n", MAX_SIZE);
        n = MAX_SIZE;
    }
    
    // 读取每个任务的信息
    for (int i = 0; i < n; i++) {
        if (fscanf(file, "%d %d %f", 
                   &tasks[i].id,
                   &tasks[i].pages,
                   &tasks[i].arrive) != 3) {
            printf("错误：读取第%d个任务信息失败\n", i + 1);
            fclose(file);
            return -1;
        }
        
        // 验证数据
        if (tasks[i].pages <= 0) {
            printf("错误：任务%d的页数必须大于0\n", tasks[i].id);
            fclose(file);
            return -1;
        }
        
        if (tasks[i].arrive < 0) {
            printf("错误：任务%d的到达时间不能为负数\n", tasks[i].id);
            fclose(file);
            return -1;
        }
        
        // 初始化其他字段
        tasks[i].start = 0;
        tasks[i].finish = 0;
        tasks[i].wait = 0;
    }
    
    fclose(file);
    return n;
}

// 显示调度结果
void display_results(Task tasks[], int n) {
    printf("\n========== 任务执行详情 ==========\n");
    printf("ID   到达时间   页数   开始时间   完成时间   等待时间\n");
    printf("----------------------------------------------------------\n");
    
    float total_wait = 0;
    float max_wait = 0;
    float total_time = 0;
    
    for (int i = 0; i < n; i++) {
        printf("%-4d %-9.1f %-6d %-9.1f %-9.1f %-9.1f\n",
               tasks[i].id,
               tasks[i].arrive,
               tasks[i].pages,
               tasks[i].start,
               tasks[i].finish,
               tasks[i].wait);
        
        total_wait += tasks[i].wait;
        if (tasks[i].wait > max_wait) {
            max_wait = tasks[i].wait;
        }
        if (tasks[i].finish > total_time) {
            total_time = tasks[i].finish;
        }
    }
    
    printf("\n========== 系统性能统计 ==========\n");
    printf("总任务数: %d\n", n);
    printf("系统运行总时间: %.2f\n", total_time);
    printf("总等待时间: %.2f\n", total_wait);
    printf("平均等待时间: %.2f\n", total_wait / n);
    printf("最大等待时间: %.2f\n", max_wait);
    
    // 计算打印机利用率
    float busy_time = 0;
    for (int i = 0; i < n; i++) {
        busy_time += (tasks[i].finish - tasks[i].start);
    }
    
    if (total_time > 0) {
        float utilization = (busy_time / total_time) * 100;
        printf("打印机利用率: %.1f%%\n", utilization);
        printf("系统吞吐量: %.2f 任务/单位时间\n", n / total_time);
    }
}

// 创建示例输入文件
void create_sample_input() {
    FILE *file = fopen("input.txt", "w");
    if (file == NULL) {
        printf("错误：无法创建输入文件\n");
        return;
    }
    
    fprintf(file, "5.0\n");     // 打印速度：5页/单位时间
    fprintf(file, "4\n");       // 任务数量：4个
    
    // 任务数据：ID 页数 到达时间
    fprintf(file, "1 10 0\n");  // 任务1：10页，时间0到达
    fprintf(file, "2 5 1\n");   // 任务2：5页，时间1到达
    fprintf(file, "3 8 2\n");   // 任务3：8页，时间2到达
    fprintf(file, "4 6 5\n");   // 任务4：6页，时间5到达
    
    fclose(file);
    printf("已创建示例输入文件：input.txt\n");
}

// 主函数
int main() {
    Queue queue;           // 等待队列
    Task tasks[MAX_SIZE];  // 任务数组
    float speed;          // 打印速度
    int n;                // 任务数量
    
    printf("========================================\n");
    printf("     单机打印任务调度系统\n");
    printf("========================================\n");
    
    // 创建示例输入文件（如果不存在）
    FILE *test = fopen("input.txt", "r");
    if (test == NULL) {
        create_sample_input();
    } else {
        fclose(test);
    }
    
    // 读取输入文件
    n = read_input_file("input.txt", tasks, &speed);
    if (n <= 0) {
        printf("程序结束。\n");
        return 1;
    }
    
    printf("成功读取输入数据：\n");
    printf("  打印速度：%.1f 页/单位时间\n", speed);
    printf("  任务数量：%d 个\n", n);
    
    // 初始化队列
    init_queue(&queue);
    
    // 运行调度算法
    run_scheduler(&queue, tasks, n, speed);
    
    // 显示结果
    display_results(tasks, n);
    
    printf("\n========================================\n");
    printf("程序运行结束。\n");
    printf("========================================\n");
    
    return 0;
}
