#include <stdio.h>
#include <stdlib.h>

// 菜单函数
int displayMenu() {
    printf("学生成绩统计系统\n");
    printf("1. 录入成绩\n");
    printf("2. 输出成绩\n");
    printf("3. 退出\n");
    printf("请输入您的选择：");
    int choice;
    scanf("%d", &choice);
    return choice;
}

// 成绩录入函数
int* inputScores(int* count) {
    // 仅负责录入成绩
    printf("请输入学生人数：");
    //输入学生人数(大于0)
       if (0 == scanf("%d", count)) {
        printf("输入错误！请输入一个整数。\n");
        return NULL;
    } else if (*count <= 0) {
        printf("输入错误！请输入一个大于0的整数。\n");
        return NULL;
    }
    //清理输入缓冲区
    scanf("%*c");

    int* score = (int*)malloc(*count * sizeof(int));//动态分配内存

    printf("请输入学生成绩(空格分隔)：");
    for (int i = 0; i < *count; i++) {
        //输入成绩(0-100)
        if (0 == scanf("%d", &score[i])) {
            printf("输入错误！请输入一个整数。\n");
            return NULL;
        } else if (score[i] < 0 || score[i] > 100) {
            printf("输入错误！请输入一个0-100之间的整数。\n");
            return NULL;
        }
    }
    return score;
}

// 成绩计算函数
void calculateStats(const int scores[], int count,
                    int *sum, int *average, int *max, int *min, int *passCount) {
    // 仅负责统计计算
    *passCount = 0; // 初始化及格人数为0
    *sum = 0; // 初始化总成绩为0
    *average = 0; // 初始化平均成绩为0
    *max = scores[0]; // 初始化最高分为第一个成绩
    *min = scores[0]; // 初始化最低分为第一个成绩

    for (int i = 0; i < count; i++) {
        *sum += scores[i];
        if (scores[i] >= 60) {
            (*passCount)++; // 及格人数增加
        }
        if (scores[i] > *max) {
            *max = scores[i]; // 更新最高分
        }
        if (scores[i] < *min) {
            *min = scores[i]; // 更新最低分
        }
    }
    *average = *sum / count; // 计算平均成绩
}

// 成绩等级判断函数
char* getGrade(int score){
    // 仅根据分数返回等级(A/B/C/D/F)
    if (score >= 90) {
        return "优秀";
    } else if (score >= 80) {
        return "良好";
    } else if (score >= 70) {
        return "中等";
    } else if (score >= 60) {
        return "及格";
    } else {
        return "不及格";
    }
}

// 结果输出函数
void outputResults(const int scores[], int count, int sum, int avg, int max, int min, int pass) {
    // 仅负责格式化输出
    printf("学生成绩：");
    for (int i = 0; i < count; i++) {
        printf("%d-%s ", scores[i], getGrade(scores[i]));
    }
    printf("共%d个学生\n", count);
    printf("总成绩：%d，平均成绩：%d，最高分：%d，最低分：%d，及格人数：%d\n\n", sum, avg, max, min, pass);
}


int main(void) {
    // 初始化变量
    int count = 0; //学生人数
    int sum = 0; //总成绩
    int avg = 0; //平均成绩
    int max = 0; //最高分
    int min = 0; //最低分
    int pass = 0; //及格人数
    int* score = NULL; //成绩数组指针


    // 显示菜单
    while (1) {
        int choice = displayMenu();
        if (choice == 3) {
            break;
        }
        // 其他选项的处理
        if (choice == 1) {
            //输入成绩
            score = inputScores(&count); //成绩录入函数的调用

            // 计算成绩统计
            if (score != NULL) {
                calculateStats(score, count, &sum, &avg, &max, &min, &pass);
                printf("成绩录入完成\n");
            }
            else {
                printf("请先录入成绩\n");
            }
        }
        else if (choice == 2) {
            //输出成绩
            if (score == NULL) {
                printf("请先录入成绩\n\n");
            } else {
                outputResults(score, count, sum, avg, max, min, pass);
            }
        }
        //清理输入缓冲区
        scanf("%*c");
    }

    //释放内存
    free(score);
    return 0;
}
