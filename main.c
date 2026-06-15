#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLASSES 3  // 最大支持班级数（可根据需求调整）
#define SORT_TYPE 1 // 排序类型：1-冒泡排序,2-选择排序
#define MAX_NAME_LEN 20 // 新增：学生名字最大长度

// 主菜单函数
int displayMenu(int classIdx, int order) {
    printf("学生成绩统计系统\n");
    printf("1. 录入成绩\n");
    printf("2. 输出成绩\n");
    printf("3.选择班级(当前班级：%d)\n", classIdx + 1);
    printf("5. 排序类型(当前顺序：%s)\n", order == 1 ? "升序" : "降序");
    printf("6. 查找学生成绩\n");
    printf("7. 修改学生姓名\n");
    printf("8. 复制班级信息\n");
    printf("9. 按姓名关键字模糊查找\n");
    printf("0. 退出\n");
    printf("请输入您的选择：");
    int choice;
    scanf("%d", &choice);
    return choice;
}

// 成绩录入函数 (指定班级)
int inputScores(int classIdx, int* classCountArr, int** classScoreArr, int** studentIdArr, char** studentNameArr[]) {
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
    studentIdArr[classIdx] = (int*)malloc(count * sizeof(int));// 为当前班级分配学号数组内存
    studentNameArr[classIdx] = (char**)malloc(count * sizeof(char*));// 为当前班级分配姓名数组内存
    classCountArr[classIdx] = count;//  记录当前班级人数

    printf("请输入班级 %d 的学生成绩(格式：学号+姓名+成绩)（姓名长度不超过%d个字符，成绩范围0-100之间）(空格分隔)：", classIdx + 1, MAX_NAME_LEN);
    for (int i = 0; i < count; i++) {
        //分配名字内存并读取名字
        studentNameArr[classIdx][i] = (char*)malloc(MAX_NAME_LEN * sizeof(char));
        //输入成绩(并判断是否有效整数和0-100之间)
        if (0 == scanf("%d %s %d", &studentIdArr[classIdx][i], studentNameArr[classIdx][i], &classScoreArr[classIdx][i])) {
            printf("输入错误！请按 学号+姓名+成绩格式输入。\n");
            //释放已分配的内存
            for (int j = 0; j < i; j++) {
                free(studentNameArr[classIdx][j]);// 释放当前班级姓名数组内存
            }
            free(studentIdArr[classIdx]);// 释放当前班级学号数组内存
            free(classScoreArr[classIdx]);// 释放当前班级成绩数组内存
            classScoreArr[classIdx] = NULL;// 重置当前班级成绩数组指针
            studentIdArr[classIdx] = NULL;// 重置当前班级学号数组指针
            studentNameArr[classIdx] = NULL;// 重置当前班级姓名数组指针
            return -1;
        }
        if (classScoreArr[classIdx][i] < 0 || classScoreArr[classIdx][i] > 100) {
            printf("输入错误！请输入一个0-100之间的整数。\n");
            //释放已分配的内存
            for (int j = 0; j < i; j++) {
                free(studentNameArr[classIdx][j]);// 释放当前班级姓名数组内存
            }
            free(studentIdArr[classIdx]);// 释放当前班级学号数组内存
            free(classScoreArr[classIdx]);// 释放当前班级成绩数组内存
            classScoreArr[classIdx] = NULL;// 重置当前班级成绩数组指针
            studentIdArr[classIdx] = NULL;// 重置当前班级学号数组指针
            studentNameArr[classIdx] = NULL;// 重置当前班级姓名数组指针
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

// 冒泡排序函数(order:1-升序,2-降序)
void bubbleSort(int nums[], int numsSize, int order, int studentIds[], char* studentNames[]) {
    // 仅负责冒泡排序
    if (order == 1){
        // 升序排序
        for (int i = 0; i < numsSize - 1; i++) {
            for (int j = 0; j < numsSize - 1 - i; j++) {
                if (nums[j] > nums[j + 1]) {
                    int temp = nums[j];
                    int tempStudentId = studentIds[j];
                    char* tempStudentName = studentNames[j];
                    studentNames[j] = studentNames[j + 1];
                    studentNames[j + 1] = tempStudentName;
                    studentIds[j] = studentIds[j + 1];
                    studentIds[j + 1] = tempStudentId;
                    nums[j] = nums[j + 1];
                    nums[j + 1] = temp;
                }
            }
        }
    } else {
        // 降序排序
        for (int i = 0; i < numsSize - 1; i++) {
            for (int j = 0; j < numsSize - 1 - i; j++) {
                if (nums[j] < nums[j + 1]) {
                    int temp = nums[j];
                    int tempStudentId = studentIds[j];
                    char* tempStudentName = studentNames[j];
                    studentNames[j] = studentNames[j + 1];
                    studentNames[j + 1] = tempStudentName;
                    studentIds[j] = studentIds[j + 1];
                    studentIds[j + 1] = tempStudentId;
                    nums[j] = nums[j + 1];
                    nums[j + 1] = temp;
                }
            }
        }
       }


}

//选择排序函数(order:1-升序,2-降序)
void selectSort(int nums[], int numsSize, int order, int studentIds[], char* studentNames[]) {
    // 仅负责选择排序
    if (order == 1){
        // 升序排序
        for (int i = 0; i < numsSize - 1; i++) {
            int minIndex = i;
            for (int j = i + 1; j < numsSize; j++) {
                if (nums[j] < nums[minIndex]) {
                    minIndex = j;
                }
            }
            if (minIndex != i) {
                int temp = nums[i];
                int tempStudentId = studentIds[i];
                char* tempStudentName = studentNames[i];
                studentNames[i] = studentNames[minIndex];
                studentNames[minIndex] = tempStudentName;
                studentIds[i] = studentIds[minIndex];
                studentIds[minIndex] = tempStudentId;
                nums[i] = nums[minIndex];
                nums[minIndex] = temp;
            }
        }
    } else {
        // 降序排序
        for (int i = 0; i < numsSize - 1; i++) {
            int maxIndex = i;
            for (int j = i + 1; j < numsSize; j++) {
                if (nums[j] > nums[maxIndex]) {
                    maxIndex = j;
                }
            }
            if (maxIndex != i) {
                int temp = nums[i];
                int tempStudentId = studentIds[i];
                char* tempStudentName = studentNames[i];
                studentNames[i] = studentNames[maxIndex];
                studentNames[maxIndex] = tempStudentName;
                studentIds[i] = studentIds[maxIndex];
                studentIds[maxIndex] = tempStudentId;
                nums[i] = nums[maxIndex];
                nums[maxIndex] = temp;
            }
        }
    }
}

//成绩排序函数(sortType:1-冒泡排序,2-选择排序;order:1-升序,2-降序)
void sortScores(int scores[], int studentIds[], int count, char* studentNames[], int order  ,int sortType) {
    // 仅负责成绩排序
    if (sortType == 1){
        bubbleSort(scores, count, order, studentIds, studentNames);
    } else {
        selectSort(scores, count, order, studentIds, studentNames);
    }
}


// 结果输出函数
void outputResults(int classIdx, const int scores[], const int studentIds[], char* studentNames[], int count, int sum, int avg, int max, int min, int pass) {
    // 仅负责格式化输出
    printf("班级 %d 的成绩统计结果：\n", classIdx + 1);
    printf("学生成绩：");
    for (int i = 0; i < count; i++) {
        printf("%d-%s-%d-%s ", studentIds[i], studentNames[i], scores[i], getGrade(scores[i]));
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

// 学号查找函数
int searchStudent(int searchStudentId, const int studentIds[], int count) {
    // 仅负责定位并显示对应成绩和等级
    for (int i = 0; i < count; i++) {
        if (studentIds[i] == searchStudentId) {
            return i;
        }
    }
    return -1;
}

// 修改学生姓名功能函数
int midModifyStudentName( int studentIdx, char* studentNames[], char* newStudentName) {
    // 仅负责修改学生姓名
    // 先释放旧内存
    free(studentNames[studentIdx]);
    studentNames[studentIdx] = NULL;
    // 再分配新内存
    studentNames[studentIdx] = malloc(strlen(newStudentName) + 1);
    if (studentNames[studentIdx] == NULL) {
        printf("内存分配失败！\n");
        return -1;
    }
    // 复制新姓名到新内存
    strcpy(studentNames[studentIdx], newStudentName);
    printf("姓名修改成功！\n");
    return 0;
}

// 修改学生姓名菜单函数
int modifyStudentNameMenu(const int studentIds[], int count, char* studentNames[]) {
    // 仅负责显示修改学生姓名菜单
    printf("【修改学生姓名】\n");
    printf("请输入学号：");
    int newStudentId;
    scanf("%d", &newStudentId);
    printf("请输入新姓名：");
    char* newStudentName = malloc(MAX_NAME_LEN);
    scanf("%s", newStudentName);
    printf("确认修改吗？（1.确认 2.取消）：");
    int choice;
    scanf("%d", &choice);
    if (choice == 1) {
        printf("确认修改！\n");
        int studentIdx = searchStudent(newStudentId, studentIds, count);
        if (studentIdx == -1) {
            printf("未找到该学号的学生！\n");
        } else {
            midModifyStudentName(studentIdx, studentNames, newStudentName);
            free(newStudentName);
        }
    } else {
        printf("取消修改！\n");
    }
    return 0;




}

//班级信息复制功能函数
int copyClassInfo(int copyClassIdx, int pasteClassIdx, int classCountArr[], int* classScoreArr[], int* studentIdArr[], char** studentNameArr[]) {
    // 仅负责复制班级信息
    classCountArr[pasteClassIdx] = classCountArr[copyClassIdx]; // 复制学生人数
    // 先释放旧内存
    free(studentIdArr[pasteClassIdx]);
    free(studentNameArr[pasteClassIdx]);
    free(classScoreArr[pasteClassIdx]);
    classScoreArr[pasteClassIdx] = NULL;
    studentIdArr[pasteClassIdx] = NULL;
    studentNameArr[pasteClassIdx] = NULL;
    // 分配内存
    studentIdArr[pasteClassIdx] = malloc(classCountArr[pasteClassIdx] * sizeof(int));
    if (studentIdArr[pasteClassIdx] == NULL) {
        printf("内存分配失败！\n");
        return -1;
    }
    studentNameArr[pasteClassIdx] = malloc(classCountArr[pasteClassIdx] * sizeof(char*));
    if (studentNameArr[pasteClassIdx] == NULL) {
        printf("内存分配失败！\n");
        return -1;
    }
    classScoreArr[pasteClassIdx] = malloc(classCountArr[pasteClassIdx] * sizeof(int));
    if (classScoreArr[pasteClassIdx] == NULL) {
        printf("内存分配失败！\n");
        return -1;
    }
    // 开始复制
    for (int i = 0; i < classCountArr[pasteClassIdx]; i++) {
        studentNameArr[pasteClassIdx][i] = malloc(strlen(studentNameArr[copyClassIdx][i]) + 1);
        if (studentNameArr[pasteClassIdx][i] == NULL) {
            printf("内存分配失败！\n");
            return -1;
        }
        strcpy(studentNameArr[pasteClassIdx][i], studentNameArr[copyClassIdx][i]); // 复制姓名
        studentIdArr[pasteClassIdx][i] = studentIdArr[copyClassIdx][i]; // 复制学号
        classScoreArr[pasteClassIdx][i] = classScoreArr[copyClassIdx][i]; // 复制成绩
    }
    printf("班级信息复制成功！\n");
    return 0;
}

//班级信息复制菜单函数
int copyClassInfoMenu(int classCountArr[], int* classScoreArr[], int* studentIdArr[], char** studentNameArr[]){
    // 仅负责显示班级信息复制菜单
    printf("【班级信息复制】\n");
    printf("请输入要复制的班级编号（1-%d）：", MAX_CLASSES);
    int copyClassId, pasteClassId;
    scanf("%d", &copyClassId);
    if (copyClassId < 1 || copyClassId > MAX_CLASSES) {
        printf("输入错误！请输入一个1到%d之间的整数。\n", MAX_CLASSES);
        return -1;
    }
    printf("请输入要粘贴的班级编号（1-%d）：", MAX_CLASSES);
    scanf("%d", &pasteClassId);
    if (pasteClassId < 1 || pasteClassId > MAX_CLASSES) {
        printf("输入错误！请输入一个1到%d之间的整数。\n", MAX_CLASSES);
        return -1;
    }
    printf("是否覆盖目标班级数据（1.是 2.否）：");
    int choice;
    scanf("%d", &choice);
    if (choice != 1 && choice != 2) {
        printf("输入错误！请输入1或2。\n");
        return -1;
    }
    copyClassInfo(copyClassId - 1, pasteClassId - 1, classCountArr, classScoreArr, studentIdArr, studentNameArr);
    return 0;

}

// 按姓名关键字模糊查找菜单函数
int searchStudentByNameMenu(int studentIds[], int count, char* studentNames[]) {
    // 仅负责显示按姓名关键字模糊查找菜单
    printf("【按姓名关键字模糊查找】\n");
    printf("请输入要查找的姓名关键字：");
    char keyword[MAX_NAME_LEN];
    scanf("%s", keyword);
    int j = 0;
    for (int i = 0; i < count; i++) {
        if (strstr(studentNames[i], keyword) != NULL) {
            printf("学号：%d 姓名：%s\n", studentIds[i], studentNames[i]);
            j++;
        }
    }
    printf("共找到%d个学生！\n", j);
    if (j == 0) {
        printf("未找到该姓名关键字的学生！\n");
    }
    printf("\n");
    return 0;
}

// 主函数
int main(void) {
    // 初始化变量
    int sum = 0; //总成绩
    int avg = 0; //平均成绩
    int max = 0; //最高分
    int min = 0; //最低分
    int pass = 0; //及格人数
    int classCountArr[MAX_CLASSES] = {0};  // 每个班级的学生人数（下标对应班级1~MAX_CLASSES）
    int* classScoreArr[MAX_CLASSES] = {NULL};  // 二维指针：classScoreArr[班级下标][学生下标]
    int* studentIdArr[MAX_CLASSES] = {NULL};  // 二维指针：studentIdArr[班级下标][学生下标]
    char** studentNameArr[MAX_CLASSES] = {NULL};  // 三维指针：studentNameArr[班级下标][学生下标][姓名]
    int classIdx = 0; //默认班级编号为0
    int order = 1; //默认排序顺序为升序


    // 显示菜单
    while (1) {
        int choice = displayMenu(classIdx, order);
        if (choice == 0) {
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
                int ret = inputScores(classIdx, classCountArr, classScoreArr, studentIdArr, studentNameArr);
                // 成绩录入验证
                if (ret == 0) {
                    printf("【班级%d】成绩录入完成！\n", classIdx + 1);
                } else {
                    printf("【班级%d】成绩录入失败！\n", classIdx + 1);
                }
                // 排序
                sortScores(classScoreArr[classIdx], studentIdArr[classIdx], classCountArr[classIdx], studentNameArr[classIdx], order, SORT_TYPE);
                break;
            }
            case 2: {//输出指定班级成绩
                if (classScoreArr[classIdx] == NULL) {
                    printf("请先录入成绩\n\n");
                } else {
                    calculateStats(classScoreArr[classIdx], classCountArr[classIdx], &sum, &avg, &max, &min, &pass);
                    outputResults(classIdx, classScoreArr[classIdx], studentIdArr[classIdx], studentNameArr[classIdx], classCountArr[classIdx], sum, avg, max, min, pass);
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
            case 5: {//排序类型
                order = order == 1 ? 2 : 1;
                printf("排序顺序已切换为：%s\n", order == 1 ? "升序" : "降序");
                break;
            }
            case 6: {//查找学生成绩
                int searchStudentId;
                printf("请输入要查找的学号：");
                scanf("%d", &searchStudentId);
                int ret = searchStudent(searchStudentId, studentIdArr[classIdx],
                                        classCountArr[classIdx]);
                if (ret == -1) {
                    printf("未找到该学号的学生！\n");
                } else {
                    printf("学号：%d，成绩：%d，等级：%s\n", studentIdArr[classIdx][ret], classScoreArr[classIdx][ret], getGrade(classScoreArr[classIdx][ret]));
                }
                break;
            }
            case 7: {//修改学生姓名
                modifyStudentNameMenu(studentIdArr[classIdx], classCountArr[classIdx], studentNameArr[classIdx]);
                break;
            }
            case 8: {//复制班级信息
                copyClassInfoMenu(classCountArr, classScoreArr, studentIdArr, studentNameArr);
                break;
            }
            case 9: {//按姓名关键字模糊查找
                searchStudentByNameMenu(studentIdArr[classIdx], classCountArr[classIdx], studentNameArr[classIdx]);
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
