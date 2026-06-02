#include <stdio.h>
#include <stdlib.h>

#define MAX_CLASSES 3  // 最大支持班级数（可根据需求调整）

// 主菜单函数
int displayMenu(int classIdx) {
    printf("学生成绩统计系统\n");
    printf("1. 录入成绩\n");
    printf("2. 输出成绩\n");
    printf("3.选择班级(当前班级：%d)\n", classIdx + 1);
    printf("4. 退出\n");
    printf("请输入您的选择：");
    int choice;
    scanf("%d", &choice);
    return choice;
}

// 成绩录入函数 (指定班级)
int inputScores(int classIdx, int* classCountArr, int** classScoreArr) {
    int count;
    // 仅负责录入指定班级的学生人数
    printf("请输入班级 %d 的学生人数：", classIdx + 1);
    //输入学生人数(并判断是否有效整数)
       if (0 == scanf("%d", &count)) {
        printf("输入错误！请输入一个整数。\n");
        return -1;
    } else if (count <= 0) {
        printf("输入错误！请输入一个大于0的整数。\n");
        return -1;
    }
    //清理输入缓冲区
    scanf("%*c");

    classScoreArr[classIdx] = (int*)malloc(count * sizeof(int));// 为当前班级分配成绩数组内存
    classCountArr[classIdx] = count;//  记录当前班级人数

    printf("请输入班级 %d 的学生成绩(空格分隔)：", classIdx + 1);
    for (int i = 0; i < count; i++) {
        //输入成绩(并判断是否有效整数和0-100之间)
        if (0 == scanf("%d", &classScoreArr[classIdx][i])) {
            printf("输入错误！请输入一个整数。\n");
            free(classScoreArr[classIdx]);// 释放当前班级成绩数组内存
            classScoreArr[classIdx] = NULL;// 重置当前班级成绩数组指针
            return -1;
        } else if (classScoreArr[classIdx][i] < 0 || classScoreArr[classIdx][i] > 100) {
            printf("输入错误！请输入一个0-100之间的整数。\n");
            free(classScoreArr[classIdx]);// 释放当前班级成绩数组内存
            classScoreArr[classIdx] = NULL;// 重置当前班级成绩数组指针
            return -1;
        }
    }
    return 0;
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
void outputResults(int classIdx, const int scores[], int count, int sum, int avg, int max, int min, int pass) {
    // 仅负责格式化输出
    printf("班级 %d 的成绩统计结果：\n", classIdx + 1);
    printf("学生成绩：");
    for (int i = 0; i < count; i++) {
        printf("%d-%s ", scores[i], getGrade(scores[i]));
    }
    printf("共%d个学生\n", count);
    printf("总成绩：%d，平均成绩：%d，最高分：%d，最低分：%d，及格人数：%d\n\n", sum, avg, max, min, pass);
}

// 选择班级函数

int selectClass(int* classIdx) {
    // 仅负责选择班级
    printf("请输入要操作的班级编号（1-%d）：", MAX_CLASSES);
    int choice;
    scanf("%d", &choice);
    if (choice < 1 || choice > MAX_CLASSES) {
        printf("输入错误！请输入一个1到%d之间的整数。\n", MAX_CLASSES);
        return -1;
    }
    *classIdx = choice - 1;
    return 0;
}


int main(void) {
    // 初始化变量
    int sum = 0; //总成绩
    int avg = 0; //平均成绩
    int max = 0; //最高分
    int min = 0; //最低分
    int pass = 0; //及格人数
    int classCountArr[MAX_CLASSES] = {0};  // 每个班级的学生人数（下标对应班级1~MAX_CLASSES）
    int* classScoreArr[MAX_CLASSES] = {NULL};  // 二维指针：classScoreArr[班级下标][学生下标]
    int classIdx = 0; //默认班级编号为0


    // 显示菜单
    while (1) {
        int choice = displayMenu(classIdx);
        if (choice == 4) {
            break;
        }
        // 其他选项的处理
        switch (choice) {
            case 1:{//录入指定班级成绩

                // 如果该班级已有数据，先释放旧内存
                if (classScoreArr[classIdx] != NULL) {
                    free(classScoreArr[classIdx]);
                    classScoreArr[classIdx] = NULL;
                    classCountArr[classIdx] = 0;
                }
                int ret = inputScores(classIdx, classCountArr, classScoreArr);
                // 成绩录入验证
                if (ret == 0) {
                    printf("【班级%d】成绩录入完成！\n", classIdx + 1);
                } else {
                    printf("【班级%d】成绩录入失败！\n", classIdx + 1);
                }
                break;
            }
            case 2: {//输出指定班级成绩
                if (classScoreArr[classIdx] == NULL) {
                    printf("请先录入成绩\n\n");
                } else {
                    calculateStats(classScoreArr[classIdx], classCountArr[classIdx], &sum, &avg, &max, &min, &pass);
                    outputResults(classIdx, classScoreArr[classIdx], classCountArr[classIdx], sum, avg, max, min, pass);
                }
                break;
            }
            case 3: {//选择班级
                int ret = selectClass(&classIdx);
                if (ret == 0) {
                    printf("【班级%d】已选择！\n", classIdx + 1);
                } else {
                    printf("选择班级失败！\n");
                }
                break;
            }
            default:
                printf("无效选择！\n");
                break;
        }
        //清理输入缓冲区
        scanf("%*c");
    }

    //释放内存
    for (int i = 0; i < MAX_CLASSES; i++) {
        if (classScoreArr[i] != NULL) {
            free(classScoreArr[i]);
        }
    }
    return 0;
}
