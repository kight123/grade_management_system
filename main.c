#include <stdio.h>

int main(void) {
    int score[10] = {60, 70, 49, 90, 100, 85, 95, 88, 92, 89};//10个学生的成绩
    int count = sizeof(score) / sizeof(score[0]);//学生人数
    //总成绩
    int sum = 0;
    for (int i = 0; i < 10; i++) {
        sum += score[i];
    }
    //平均成绩
    int avg = sum / count;
    //最高分
    int max = score[0];
    for (int i = 0; i < 10; i++) {
        if (score[i] > max) {
            max = score[i];
        }
    }
    //最低分
    int min = score[0];
    for (int i = 0; i < 10; i++) {
        if (score[i] < min) {
            min = score[i];
        }
    }
    //及格人数
    int pass = 0;
    for (int i = 0; i < 10; i++) {
        if (score[i] >= 60) {
            pass++;
        }
    }
    //输出
    printf("学生成绩统计系统\n");
    printf("学生成绩：");
    for (int i = 0; i < 10; i++) {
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

}
