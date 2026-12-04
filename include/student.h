
#ifndef STUDENT_H
#define STUDENT_H

/*------------------------- 常量宏定义 -------------------------*/
#define MAX_NAME_LEN    20              /* 姓名最大长度 */
#define MAX_ID_LEN      20              /* 学号最大长度 */
#define MAX_SCHOOL_LEN  30              /* 学校最大长度 */
#define SUBJECT_COUNT   3               /* 科目数量(语文/数学/英语) */
#define PASS_SCORE      60              /* 及格分数线 */
#define FULL_SCORE      100             /* 满分 */
#define INIT_CAPACITY   10              /* 顺序表初始容量 */
#define DEFAULT_SCHOOL  "重庆工商大学"   

/* 科目名称, 供各模块打印提示使用(在 student.cpp 中定义) */
extern const char *const SUBJECT_NAMES[SUBJECT_COUNT];

//单个学生信息
typedef struct
{
    char name[MAX_NAME_LEN];            /* 姓名 */
    char id[MAX_ID_LEN];                /* 学号(唯一键) */
    char school[MAX_SCHOOL_LEN];        /* 学校 */
    int  score[SUBJECT_COUNT];          /* 三门课程成绩 */
    double average;                     /* 平均分 */
} StuInfo;

//顺序表: 动态数组 + 长度 + 容量
typedef struct
{
    StuInfo *data;                      /* 指向动态分配的数组 */
    int      length;                    /* 当前学生人数 */
    int      capacity;                  /* 当前容量 */
    double   totalAverage;              /* 全体学生的平均分 */
} SeqList;

/*------------------------- 函数声明 -------------------------*/

//初始化顺序表, capacity 为初始容量
int  initSeqList(SeqList *list, int capacity);

//销毁顺序表, 释放动态内存
void destroySeqList(SeqList *list);

//在顺序表尾部追加一名学生(自动扩容并重算平均分)
int  appendStudent(SeqList *list, const StuInfo *stu);

//删除下标为 index 的学生, 被删数据通过 removed 带回
int  removeStudentAt(SeqList *list, int index, StuInfo *removed);

//计算单个学生的平均分
void calcAverage(StuInfo *stu);

//计算全体学生的平均分
void calcTotalAverage(SeqList *list);

//打印表头
void printHeader(void);

//打印单个学生信息
void printStudent(const StuInfo *stu);

//打印顺序表中全部学生
void displayAll(const SeqList *list);

#endif
