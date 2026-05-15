#include <stdio.h>
#include <stdlib.h>

int main(void) {

    //输入成绩
    int count;//学生人数

    printf("请输入学生人数：");
    scanf("%d", &count); //输入学生人数

    int* score = (int*)malloc(count * sizeof(int));//动态分配内存

    printf("请输入学生成绩(空格分隔)：");
    for (int i = 0; i < count; i++) {
        scanf("%d", &score[i]); //输入成绩
    }                                   //示例：60 70 49 90 100 85 95 88 92 89
    //清理输入缓冲区
    scanf("%*c");

    //总成绩
    int sum = 0;
    for (int i = 0; i < count; i++) {
        sum += score[i];
    }
    //平均成绩
    int avg = sum / count;
    //最高分
    int max = score[0];
    for (int i = 0; i < count; i++) {
        if (score[i] > max) {
            max = score[i];
        }
    }
    //最低分
    int min = score[0];
    for (int i = 0; i < count; i++) {
        if (score[i] < min) {
            min = score[i];
        }
    }
    //及格人数
    int pass = 0;
    for (int i = 0; i < count; i++) {
        if (score[i] >= 60) {
            pass++;
        }
    }
    //输出
    printf("学生成绩统计系统\n");
    printf("学生成绩：");
    for (int i = 0; i < count; i++) {
        if (score[i] >= 90) {
            printf("%d-优秀 ", score[i]);
        } else if (score[i] < 90 && score[i] >= 80) {
            printf("%d-良好 ", score[i]);
        } else if (score[i] < 80 && score[i] >= 70) {
            printf("%d-中等 ", score[i]);
        } else if (score[i] < 70 && score[i] >= 60) {
            printf("%d-及格 ", score[i]);
        } else {
            printf("%d-不及格 ", score[i]);
        }
    }
    printf("共%d个学生\n", count);
    printf("总成绩：%d，平均成绩：%d，最高分：%d，最低分：%d，及格人数：%d\n", sum, avg, max, min, pass);

    //释放内存
    free(score);
    return 0;
}
